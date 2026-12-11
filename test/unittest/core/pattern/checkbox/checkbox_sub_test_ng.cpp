/*
 * Copyright (c) 2022-2025 Huawei Device Co., Ltd.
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

// Add the following two macro definitions to test the private and protected method.
#define private public
#define protected public
#include "core/components/checkable/checkable_theme.h"
#include "core/components_ng/base/view_abstract.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/checkbox/checkbox_accessibility_property.h"
#include "core/components_ng/pattern/checkbox/checkbox_model_ng.h"
#include "core/components_ng/pattern/checkbox/checkbox_paint_property.h"
#include "core/components_ng/pattern/checkbox/checkbox_pattern.h"
#include "core/components_ng/pattern/checkboxgroup/checkboxgroup_model_ng.h"
#include "core/components_ng/pattern/checkboxgroup/checkboxgroup_paint_property.h"
#include "core/components_ng/pattern/checkboxgroup/checkboxgroup_pattern.h"
#include "core/components_ng/pattern/linear_layout/column_model_ng.h"
#include "core/components_ng/pattern/stage/page_event_hub.h"
#include "core/components_ng/pattern/stage/stage_manager.h"
#include "core/components_ng/pattern/stage/stage_pattern.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/common/mock_container.h"

using namespace testing;
using namespace testing::ext;
using CheckboxBuilderFunc = std::optional<std::function<void()>>;

namespace OHOS::Ace::NG {
namespace {
const std::string NAME = "checkbox";
const std::string GROUP_NAME = "checkboxGroup";
const std::string TAG = "CHECKBOX_TAG";
RefPtr<PipelineContext> pipeline = nullptr;
const SizeF TEST_SIZE_0 = SizeF(0.0f, 0.0f);
const SizeF TEST_SIZE_100_200 = SizeF(100.0f, 200.0f);
const SizeF TEST_SIZE_100 = SizeF(100.0f, 100.0f);
const SizeF TEST_SIZE_200 = SizeF(200.0f, 200.0f);
const SizeF TEST_SIZE_60 = SizeF(60.0f, 60.0f);
constexpr float TEST_HORIZONPADDING = 5.0f;
constexpr float TEST_HEIGHT_60 = 60.0f;

// Constants for CheckBoxLayoutAlgorithm Measure/Layout/InitializeParam branch coverage.
const std::string TOGGLE_TAG = "Toggle";
constexpr int32_t CHECKBOX_CHILD_ID = 500;
constexpr int32_t CHECKBOX_MOD_NODE_ID = 501;
constexpr int32_t CHECKBOX_OTHER_CHILD_ID = 502;
constexpr float LAYOUT_FRAME_SIZE = 100.0f;
constexpr float LAYOUT_CHILD_SIZE = 40.0f;
constexpr float LAYOUT_CONTENT_SIZE = 20.0f;
constexpr float CHILD_CONTENT_BEFORE = 50.0f;
constexpr float THEME_PADDING_SIZE = 8.0f;
constexpr float THEME_HOT_ZONE_H = 6.0f;
constexpr float THEME_HOT_ZONE_V = 7.0f;
} // namespace

class CheckBoxSubTestNG : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    CheckboxBuilderFunc CheckboxBuilder();
};

void CheckBoxSubTestNG::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<CheckboxTheme>()));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(AceType::MakeRefPtr<CheckboxTheme>()));

    RefPtr<FrameNode> stageNode = AceType::MakeRefPtr<FrameNode>("STAGE", -1, AceType::MakeRefPtr<Pattern>());
    auto stageManager = AceType::MakeRefPtr<StageManager>(stageNode);
    MockPipelineContext::GetCurrent()->stageManager_ = stageManager;
}

void CheckBoxSubTestNG::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
}

CheckboxBuilderFunc CheckBoxSubTestNG::CheckboxBuilder()
{
    return []() {
        ColumnModelNG colModel;
        colModel.Create(Dimension(0), nullptr, "");
        ViewAbstract::SetWidth(CalcLength(10.f));
        ViewAbstract::SetHeight(CalcLength(10.f));
    };
}

/**
 * @tc.name: CheckBoxMeasureTest138
 * @tc.desc: Test CheckBox MeasureContent.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxSubTestNG, CheckBoxMeasureTest138, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Init CheckBox node.
     */
    CheckBoxModelNG checkBoxModelNG;
    checkBoxModelNG.Create(NAME, GROUP_NAME, TAG);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: create mock theme manager, set checkbox theme
     */
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    auto pipeline = MockPipelineContext::GetCurrent();
    pipeline->SetThemeManager(themeManager);
    auto checkboxTheme = AceType::MakeRefPtr<CheckboxTheme>();
    checkboxTheme->defaultWidth_ = Dimension(TEST_HEIGHT_60);
    checkboxTheme->defaultPaddingSize_ = Dimension(TEST_HORIZONPADDING);
    checkboxTheme->hotZoneHorizontalPadding_ = Dimension(TEST_HORIZONPADDING);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(checkboxTheme));

    /**
     * @tc.steps: step2. Create LayoutWrapperNode and set checkBoxLayoutAlgorithm.
     */
    RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    ASSERT_NE(geometryNode, nullptr);
    LayoutWrapperNode layoutWrapper = LayoutWrapperNode(frameNode, geometryNode, frameNode->GetLayoutProperty());
    auto checkBoxPattern = frameNode->GetPattern<CheckBoxPattern>();
    ASSERT_NE(checkBoxPattern, nullptr);
    auto checkBoxLayoutAlgorithm =
        AceType::DynamicCast<CheckBoxLayoutAlgorithm>(checkBoxPattern->CreateLayoutAlgorithm());
    ASSERT_NE(checkBoxLayoutAlgorithm, nullptr);
    layoutWrapper.SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(checkBoxLayoutAlgorithm));

    /**
     * @tc.steps: step3. set widthLayoutPolicy_ and heightLayoutPolicy_ to FIX_AT_IDEAL_SIZE.
     * @tc.expected: step3. switchSize is equal to TEST_SIZE_100.
     */
    LayoutConstraintF contentConstraint;
    contentConstraint.parentIdealSize.SetSize(TEST_SIZE_100_200);
    auto layoutProperty = layoutWrapper.GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    auto ret = checkBoxLayoutAlgorithm->MeasureContent(contentConstraint, &layoutWrapper);
    EXPECT_NE(ret, TEST_SIZE_200);

    LayoutPolicyProperty layoutPolicyProperty;
    layoutPolicyProperty.widthLayoutPolicy_ = LayoutCalPolicy::FIX_AT_IDEAL_SIZE;
    layoutPolicyProperty.heightLayoutPolicy_ = LayoutCalPolicy::FIX_AT_IDEAL_SIZE;
    layoutProperty->layoutPolicy_ = layoutPolicyProperty;
    ret = checkBoxLayoutAlgorithm->MeasureContent(contentConstraint, &layoutWrapper);
    EXPECT_NE(ret, TEST_SIZE_200);

    layoutPolicyProperty.widthLayoutPolicy_ = LayoutCalPolicy::FIX_AT_IDEAL_SIZE;
    layoutPolicyProperty.heightLayoutPolicy_ = LayoutCalPolicy::NO_MATCH;
    layoutProperty->layoutPolicy_ = layoutPolicyProperty;
    ret = checkBoxLayoutAlgorithm->MeasureContent(contentConstraint, &layoutWrapper);
    EXPECT_NE(ret, TEST_SIZE_200);

    contentConstraint.selfIdealSize.SetSize(TEST_SIZE_100_200);
    ret = checkBoxLayoutAlgorithm->MeasureContent(contentConstraint, &layoutWrapper);
    EXPECT_EQ(ret, TEST_SIZE_200);
}

/**
 * @tc.name: CheckBoxMeasureTest139
 * @tc.desc: Test CheckBox MeasureContent.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxSubTestNG, CheckBoxMeasureTest139, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Init CheckBox node.
     */
    CheckBoxModelNG checkBoxModelNG;
    checkBoxModelNG.Create(NAME, GROUP_NAME, TAG);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: create mock theme manager, set checkbox theme
     */
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    auto pipeline = MockPipelineContext::GetCurrent();
    pipeline->SetThemeManager(themeManager);
    auto checkboxTheme = AceType::MakeRefPtr<CheckboxTheme>();
    checkboxTheme->defaultWidth_ = Dimension(TEST_HEIGHT_60);
    checkboxTheme->defaultPaddingSize_ = Dimension(TEST_HORIZONPADDING);
    checkboxTheme->hotZoneHorizontalPadding_ = Dimension(TEST_HORIZONPADDING);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(checkboxTheme));

    /**
     * @tc.steps: step2. Create LayoutWrapperNode and set checkBoxLayoutAlgorithm.
     */
    RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    ASSERT_NE(geometryNode, nullptr);
    LayoutWrapperNode layoutWrapper = LayoutWrapperNode(frameNode, geometryNode, frameNode->GetLayoutProperty());
    auto checkBoxPattern = frameNode->GetPattern<CheckBoxPattern>();
    ASSERT_NE(checkBoxPattern, nullptr);
    auto checkBoxLayoutAlgorithm =
        AceType::DynamicCast<CheckBoxLayoutAlgorithm>(checkBoxPattern->CreateLayoutAlgorithm());
    ASSERT_NE(checkBoxLayoutAlgorithm, nullptr);
    layoutWrapper.SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(checkBoxLayoutAlgorithm));

    /**
     * @tc.steps: step3. set heightLayoutPolicy_ to FIX_AT_IDEAL_SIZE.
     */
    LayoutConstraintF contentConstraint;
    auto layoutProperty = layoutWrapper.GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    LayoutPolicyProperty layoutPolicyProperty;
    layoutPolicyProperty.widthLayoutPolicy_ = LayoutCalPolicy::NO_MATCH;
    layoutPolicyProperty.heightLayoutPolicy_ = LayoutCalPolicy::FIX_AT_IDEAL_SIZE;
    layoutProperty->layoutPolicy_ = layoutPolicyProperty;

    contentConstraint.parentIdealSize.SetSize(TEST_SIZE_100_200);
    auto ret = checkBoxLayoutAlgorithm->MeasureContent(contentConstraint, &layoutWrapper);
    EXPECT_NE(ret, TEST_SIZE_200);

    contentConstraint.selfIdealSize.SetSize(TEST_SIZE_100_200);
    ret = checkBoxLayoutAlgorithm->MeasureContent(contentConstraint, &layoutWrapper);
    EXPECT_EQ(ret, TEST_SIZE_100);

    /**
     * @tc.steps: step3. set widthLayoutPolicy_ and heightLayoutPolicy_ to NO_MATCH.
     */
    layoutPolicyProperty.widthLayoutPolicy_ = LayoutCalPolicy::NO_MATCH;
    layoutPolicyProperty.heightLayoutPolicy_ = LayoutCalPolicy::NO_MATCH;
    layoutProperty->layoutPolicy_ = layoutPolicyProperty;
    ret = checkBoxLayoutAlgorithm->LayoutPolicyIsFixAtIdelSize(contentConstraint, layoutPolicyProperty);
    EXPECT_EQ(ret, TEST_SIZE_0);
}


/**
 * @tc.name: CheckBoxMeasureTest140
 * @tc.desc: Test CheckBox MeasureContent.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxSubTestNG, CheckBoxMeasureTest140, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Init CheckBox node.
     */
    CheckBoxModelNG checkBoxModelNG;
    checkBoxModelNG.Create(NAME, GROUP_NAME, TAG);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: create mock theme manager, set checkbox theme
     */
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    auto pipeline = MockPipelineContext::GetCurrent();
    pipeline->SetThemeManager(themeManager);
    auto checkboxTheme = AceType::MakeRefPtr<CheckboxTheme>();
    checkboxTheme->defaultWidth_ = Dimension(TEST_HEIGHT_60);
    checkboxTheme->defaultPaddingSize_ = Dimension(TEST_HORIZONPADDING);
    checkboxTheme->hotZoneHorizontalPadding_ = Dimension(TEST_HORIZONPADDING);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(checkboxTheme));

    /**
     * @tc.steps: step2. Create LayoutWrapperNode and set checkBoxLayoutAlgorithm.
     */
    RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    ASSERT_NE(geometryNode, nullptr);
    LayoutWrapperNode layoutWrapper = LayoutWrapperNode(frameNode, geometryNode, frameNode->GetLayoutProperty());
    auto checkBoxPattern = frameNode->GetPattern<CheckBoxPattern>();
    ASSERT_NE(checkBoxPattern, nullptr);
    auto checkBoxLayoutAlgorithm =
        AceType::DynamicCast<CheckBoxLayoutAlgorithm>(checkBoxPattern->CreateLayoutAlgorithm());
    ASSERT_NE(checkBoxLayoutAlgorithm, nullptr);
    layoutWrapper.SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(checkBoxLayoutAlgorithm));

    /**
     * @tc.steps: step3. set widthLayoutPolicy_ and heightLayoutPolicy_ to WRAP_CONTENT.
     * @tc.expected: step3. switchSize is equal to TEST_SIZE_100.
     */
    LayoutConstraintF contentConstraint;
    contentConstraint.parentIdealSize.SetSize(TEST_SIZE_100_200);
    auto layoutProperty = layoutWrapper.GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    LayoutPolicyProperty layoutPolicyProperty;
    layoutPolicyProperty.widthLayoutPolicy_ = LayoutCalPolicy::WRAP_CONTENT;
    layoutPolicyProperty.heightLayoutPolicy_ = LayoutCalPolicy::WRAP_CONTENT;
    layoutProperty->layoutPolicy_ = layoutPolicyProperty;
    auto ret = checkBoxLayoutAlgorithm->MeasureContent(contentConstraint, &layoutWrapper);
    EXPECT_NE(ret, TEST_SIZE_200);

    layoutPolicyProperty.widthLayoutPolicy_ = LayoutCalPolicy::WRAP_CONTENT;
    layoutPolicyProperty.heightLayoutPolicy_ = LayoutCalPolicy::NO_MATCH;
    layoutProperty->layoutPolicy_ = layoutPolicyProperty;
    ret = checkBoxLayoutAlgorithm->MeasureContent(contentConstraint, &layoutWrapper);
    EXPECT_NE(ret, TEST_SIZE_200);

    contentConstraint.selfIdealSize.SetSize(TEST_SIZE_60);
    ret = checkBoxLayoutAlgorithm->MeasureContent(contentConstraint, &layoutWrapper);
    EXPECT_EQ(ret, TEST_SIZE_60);
}

/**
 * @tc.name: CheckBoxMeasureTest141
 * @tc.desc: Test CheckBox MeasureContent.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxSubTestNG, CheckBoxMeasureTest141, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Init CheckBox node.
     */
    CheckBoxModelNG checkBoxModelNG;
    checkBoxModelNG.Create(NAME, GROUP_NAME, TAG);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: create mock theme manager, set checkbox theme
     */
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    auto pipeline = MockPipelineContext::GetCurrent();
    pipeline->SetThemeManager(themeManager);
    auto checkboxTheme = AceType::MakeRefPtr<CheckboxTheme>();
    checkboxTheme->defaultWidth_ = Dimension(TEST_HEIGHT_60);
    checkboxTheme->defaultPaddingSize_ = Dimension(TEST_HORIZONPADDING);
    checkboxTheme->hotZoneHorizontalPadding_ = Dimension(TEST_HORIZONPADDING);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(checkboxTheme));

    /**
     * @tc.steps: step2. Create LayoutWrapperNode and set checkBoxLayoutAlgorithm.
     */
    RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    ASSERT_NE(geometryNode, nullptr);
    LayoutWrapperNode layoutWrapper = LayoutWrapperNode(frameNode, geometryNode, frameNode->GetLayoutProperty());
    auto checkBoxPattern = frameNode->GetPattern<CheckBoxPattern>();
    ASSERT_NE(checkBoxPattern, nullptr);
    auto checkBoxLayoutAlgorithm =
        AceType::DynamicCast<CheckBoxLayoutAlgorithm>(checkBoxPattern->CreateLayoutAlgorithm());
    ASSERT_NE(checkBoxLayoutAlgorithm, nullptr);
    layoutWrapper.SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(checkBoxLayoutAlgorithm));

    /**
     * @tc.steps: step3. set heightLayoutPolicy_ to WRAP_CONTENT.
     */
    LayoutConstraintF contentConstraint;
    contentConstraint.parentIdealSize.SetSize(TEST_SIZE_100_200);
    auto layoutProperty = layoutWrapper.GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    LayoutPolicyProperty layoutPolicyProperty;
    layoutPolicyProperty.widthLayoutPolicy_ = LayoutCalPolicy::NO_MATCH;
    layoutPolicyProperty.heightLayoutPolicy_ = LayoutCalPolicy::WRAP_CONTENT;
    layoutProperty->layoutPolicy_ = layoutPolicyProperty;

    auto ret = checkBoxLayoutAlgorithm->MeasureContent(contentConstraint, &layoutWrapper);
    EXPECT_NE(ret, TEST_SIZE_200);

    contentConstraint.selfIdealSize.SetSize(TEST_SIZE_60);
    ret = checkBoxLayoutAlgorithm->MeasureContent(contentConstraint, &layoutWrapper);
    EXPECT_EQ(ret, TEST_SIZE_60);

    /**
     * @tc.steps: step3. set widthLayoutPolicy_ and heightLayoutPolicy_ to NO_MATCH.
     */
    layoutPolicyProperty.widthLayoutPolicy_ = LayoutCalPolicy::NO_MATCH;
    layoutPolicyProperty.heightLayoutPolicy_ = LayoutCalPolicy::NO_MATCH;
    layoutProperty->layoutPolicy_ = layoutPolicyProperty;
    ret = checkBoxLayoutAlgorithm->LayoutPolicyIsFixAtIdelSize(contentConstraint, layoutPolicyProperty);
    EXPECT_EQ(ret, TEST_SIZE_0);
}

/**
 * @tc.name: CheckBoxInitializeParamApi12Branch001
 * @tc.desc: Test InitializeParam VERSION_TWELVE branch takes padding from defaultPaddingSize.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxSubTestNG, CheckBoxInitializeParamApi12Branch001, TestSize.Level1)
{
    int32_t backupApi = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    AceApplicationInfo::GetInstance().SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    MockContainer::SetUp();
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));

    CheckBoxModelNG checkBoxModelNG;
    checkBoxModelNG.Create(NAME, GROUP_NAME, TAG);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);

    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    auto pipeline = MockPipelineContext::GetCurrent();
    pipeline->SetThemeManager(themeManager);
    auto checkboxTheme = AceType::MakeRefPtr<CheckboxTheme>();
    checkboxTheme->defaultWidth_ = Dimension(LAYOUT_FRAME_SIZE);
    checkboxTheme->defaultHeight_ = Dimension(LAYOUT_FRAME_SIZE);
    checkboxTheme->defaultPaddingSize_ = Dimension(THEME_PADDING_SIZE);
    checkboxTheme->hotZoneHorizontalPadding_ = Dimension(THEME_HOT_ZONE_H);
    checkboxTheme->hotZoneVerticalPadding_ = Dimension(THEME_HOT_ZONE_V);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(checkboxTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(checkboxTheme));

    auto checkBoxPattern = frameNode->GetPattern<CheckBoxPattern>();
    ASSERT_NE(checkBoxPattern, nullptr);
    auto layoutAlgorithm =
        AceType::DynamicCast<CheckBoxLayoutAlgorithm>(checkBoxPattern->CreateLayoutAlgorithm());
    ASSERT_NE(layoutAlgorithm, nullptr);
    layoutAlgorithm->InitializeParam(frameNode);

    // VERSION_TWELVE branch: padding comes from defaultPaddingSize, not the hot-zone paddings.
    EXPECT_FLOAT_EQ(layoutAlgorithm->horizontalPadding_, Dimension(THEME_PADDING_SIZE).ConvertToPx());
    EXPECT_FLOAT_EQ(layoutAlgorithm->verticalPadding_, Dimension(THEME_PADDING_SIZE).ConvertToPx());

    AceApplicationInfo::GetInstance().SetApiTargetVersion(backupApi);
    MockContainer::TearDown();
}

/**
 * @tc.name: CheckBoxInitializeParamApi12Branch002
 * @tc.desc: Test InitializeParam pre-TWELVE branch takes padding from hot-zone paddings.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxSubTestNG, CheckBoxInitializeParamApi12Branch002, TestSize.Level1)
{
    CheckBoxModelNG checkBoxModelNG;
    checkBoxModelNG.Create(NAME, GROUP_NAME, TAG);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);

    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    auto pipeline = MockPipelineContext::GetCurrent();
    pipeline->SetThemeManager(themeManager);
    auto checkboxTheme = AceType::MakeRefPtr<CheckboxTheme>();
    checkboxTheme->defaultWidth_ = Dimension(LAYOUT_FRAME_SIZE);
    checkboxTheme->defaultHeight_ = Dimension(LAYOUT_FRAME_SIZE);
    checkboxTheme->defaultPaddingSize_ = Dimension(THEME_PADDING_SIZE);
    checkboxTheme->hotZoneHorizontalPadding_ = Dimension(THEME_HOT_ZONE_H);
    checkboxTheme->hotZoneVerticalPadding_ = Dimension(THEME_HOT_ZONE_V);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(checkboxTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(checkboxTheme));

    auto checkBoxPattern = frameNode->GetPattern<CheckBoxPattern>();
    ASSERT_NE(checkBoxPattern, nullptr);
    auto layoutAlgorithm =
        AceType::DynamicCast<CheckBoxLayoutAlgorithm>(checkBoxPattern->CreateLayoutAlgorithm());
    ASSERT_NE(layoutAlgorithm, nullptr);
    layoutAlgorithm->InitializeParam(frameNode);

    // Pre-TWELVE branch: padding comes from the hot-zone paddings.
    EXPECT_FLOAT_EQ(layoutAlgorithm->horizontalPadding_, Dimension(THEME_HOT_ZONE_H).ConvertToPx());
    EXPECT_FLOAT_EQ(layoutAlgorithm->verticalPadding_, Dimension(THEME_HOT_ZONE_V).ConvertToPx());
}

/**
 * @tc.name: CheckBoxMeasureToggleTagBranch001
 * @tc.desc: Test Measure branch where host tag is Toggle and content modifier is unused.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxSubTestNG, CheckBoxMeasureToggleTagBranch001, TestSize.Level1)
{
    CheckBoxModelNG checkBoxModelNG;
    checkBoxModelNG.Create(NAME, GROUP_NAME, TOGGLE_TAG);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto checkBoxPattern = frameNode->GetPattern<CheckBoxPattern>();
    ASSERT_NE(checkBoxPattern, nullptr);
    EXPECT_FALSE(checkBoxPattern->UseContentModifier());

    RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    LayoutWrapperNode layoutWrapper = LayoutWrapperNode(frameNode, geometryNode, frameNode->GetLayoutProperty());
    auto checkBoxLayoutAlgorithm =
        AceType::DynamicCast<CheckBoxLayoutAlgorithm>(checkBoxPattern->CreateLayoutAlgorithm());
    ASSERT_NE(checkBoxLayoutAlgorithm, nullptr);
    layoutWrapper.SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(checkBoxLayoutAlgorithm));

    // Append a child wrapper with a pre-set content size so the branch's Reset()+SetContentSize(0)
    // is observable. No layout algorithm is set on the child so its Measure()/Layout() are no-ops.
    auto childFrame = FrameNode::CreateFrameNode("Child", CHECKBOX_CHILD_ID, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(childFrame, nullptr);
    auto childGeo = AceType::MakeRefPtr<GeometryNode>();
    childGeo->content_ = std::make_unique<GeometryProperty>();
    childGeo->content_->SetSize(SizeF(CHILD_CONTENT_BEFORE, CHILD_CONTENT_BEFORE));
    auto childWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(childFrame, childGeo, childFrame->GetLayoutProperty());
    layoutWrapper.AppendChild(childWrapper);
    EXPECT_FLOAT_EQ(childGeo->GetContentSize().Width(), CHILD_CONTENT_BEFORE);

    // OnModifyDone (run during Finish) installs a hot-zone margin via InitDefaultMargin; that
    // margin is subtracted from selfIdealSize inside UpdateLayoutConstraint. Reset it so the frame
    // equals the requested ideal size, isolating the Toggle-tag branch's self-measure behavior.
    frameNode->GetLayoutProperty()->margin_.reset();

    LayoutConstraintF layoutConstraint;
    layoutConstraint.selfIdealSize.SetSize(SizeF(LAYOUT_FRAME_SIZE, LAYOUT_FRAME_SIZE));
    layoutWrapper.GetLayoutProperty()->UpdateLayoutConstraint(layoutConstraint);
    layoutWrapper.GetLayoutProperty()->UpdateContentConstraint();

    checkBoxLayoutAlgorithm->Measure(&layoutWrapper);

    // Toggle-tag branch resets each child geometry and zeroes content size; host self-measured.
    EXPECT_FLOAT_EQ(childGeo->GetContentSize().Width(), 0.0f);
    EXPECT_FLOAT_EQ(childGeo->GetContentSize().Height(), 0.0f);
    EXPECT_EQ(layoutWrapper.GetGeometryNode()->GetFrameSize(), SizeF(LAYOUT_FRAME_SIZE, LAYOUT_FRAME_SIZE));
}

/**
 * @tc.name: CheckBoxMeasureContentModifierBranch001
 * @tc.desc: Test Measure else-if branch when the checkbox uses a content modifier.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxSubTestNG, CheckBoxMeasureContentModifierBranch001, TestSize.Level1)
{
    CheckBoxModelNG checkBoxModelNG;
    checkBoxModelNG.Create(NAME, GROUP_NAME, TAG);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto checkBoxPattern = frameNode->GetPattern<CheckBoxPattern>();
    ASSERT_NE(checkBoxPattern, nullptr);

    // Arm a content modifier node so UseContentModifier() is true -> else-if branch is taken.
    auto modifierNode =
        FrameNode::CreateFrameNode("Modifier", CHECKBOX_MOD_NODE_ID, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(modifierNode, nullptr);
    checkBoxPattern->contentModifierNode_ = modifierNode;
    EXPECT_TRUE(checkBoxPattern->UseContentModifier());

    RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    LayoutWrapperNode layoutWrapper = LayoutWrapperNode(frameNode, geometryNode, frameNode->GetLayoutProperty());
    auto checkBoxLayoutAlgorithm =
        AceType::DynamicCast<CheckBoxLayoutAlgorithm>(checkBoxPattern->CreateLayoutAlgorithm());
    ASSERT_NE(checkBoxLayoutAlgorithm, nullptr);
    layoutWrapper.SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(checkBoxLayoutAlgorithm));

    // A child whose id matches the modifier node is kept+measured; a different-id child is reset.
    auto matchFrame =
        FrameNode::CreateFrameNode("Match", CHECKBOX_MOD_NODE_ID, AceType::MakeRefPtr<Pattern>());
    auto otherFrame =
        FrameNode::CreateFrameNode("Other", CHECKBOX_OTHER_CHILD_ID, AceType::MakeRefPtr<Pattern>());
    auto matchGeo = AceType::MakeRefPtr<GeometryNode>();
    auto otherGeo = AceType::MakeRefPtr<GeometryNode>();
    otherGeo->content_ = std::make_unique<GeometryProperty>();
    otherGeo->content_->SetSize(SizeF(CHILD_CONTENT_BEFORE, CHILD_CONTENT_BEFORE));
    auto matchWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(matchFrame, matchGeo, matchFrame->GetLayoutProperty());
    auto otherWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(otherFrame, otherGeo, otherFrame->GetLayoutProperty());
    layoutWrapper.AppendChild(matchWrapper);
    layoutWrapper.AppendChild(otherWrapper);

    LayoutConstraintF layoutConstraint;
    layoutConstraint.selfIdealSize.SetSize(SizeF(LAYOUT_FRAME_SIZE, LAYOUT_FRAME_SIZE));
    layoutWrapper.GetLayoutProperty()->UpdateLayoutConstraint(layoutConstraint);
    layoutWrapper.GetLayoutProperty()->UpdateContentConstraint();

    checkBoxLayoutAlgorithm->Measure(&layoutWrapper);

    // The different-id child is reset; the matching-id child is kept (not reset).
    EXPECT_FLOAT_EQ(otherGeo->GetContentSize().Width(), 0.0f);
}

/**
 * @tc.name: CheckBoxLayoutChildPositioning001
 * @tc.desc: Test Layout positions the first child and content to center after measuring childSize.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxSubTestNG, CheckBoxLayoutChildPositioning001, TestSize.Level1)
{
    CheckBoxModelNG checkBoxModelNG;
    checkBoxModelNG.Create(NAME, GROUP_NAME, TAG);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto checkBoxPattern = frameNode->GetPattern<CheckBoxPattern>();
    ASSERT_NE(checkBoxPattern, nullptr);
    EXPECT_FALSE(checkBoxPattern->UseContentModifier());

    RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    LayoutWrapperNode layoutWrapper = LayoutWrapperNode(frameNode, geometryNode, frameNode->GetLayoutProperty());
    auto checkBoxLayoutAlgorithm =
        AceType::DynamicCast<CheckBoxLayoutAlgorithm>(checkBoxPattern->CreateLayoutAlgorithm());
    ASSERT_NE(checkBoxLayoutAlgorithm, nullptr);
    layoutWrapper.SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(checkBoxLayoutAlgorithm));

    // Child wrapper without a layout algorithm: its Measure()/Layout() are no-ops, so the offsets
    // assigned by the checkbox Layout code are preserved.
    auto childFrame = FrameNode::CreateFrameNode("Child", CHECKBOX_CHILD_ID, AceType::MakeRefPtr<Pattern>());
    auto childGeo = AceType::MakeRefPtr<GeometryNode>();
    childGeo->SetFrameSize(SizeF(LAYOUT_CHILD_SIZE, LAYOUT_CHILD_SIZE));
    auto childWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(childFrame, childGeo, childFrame->GetLayoutProperty());
    layoutWrapper.AppendChild(childWrapper);

    LayoutConstraintF layoutConstraint;
    layoutConstraint.selfIdealSize.SetSize(SizeF(LAYOUT_FRAME_SIZE, LAYOUT_FRAME_SIZE));
    layoutWrapper.GetLayoutProperty()->UpdateLayoutConstraint(layoutConstraint);
    layoutWrapper.GetLayoutProperty()->UpdateContentConstraint();
    // Measure first so the host frame size is established before Layout.
    checkBoxLayoutAlgorithm->Measure(&layoutWrapper);

    // Arm content on the host geometry node so the `if (content)` branch inside Layout runs.
    geometryNode->content_ = std::make_unique<GeometryProperty>();
    geometryNode->content_->SetSize(SizeF(LAYOUT_CONTENT_SIZE, LAYOUT_CONTENT_SIZE));

    checkBoxLayoutAlgorithm->Layout(&layoutWrapper);

    // Recompute the expected centered translates from the actual post-layout geometry values.
    auto size = layoutWrapper.GetGeometryNode()->GetFrameSize();
    auto childWrapperLaid = layoutWrapper.GetOrCreateChildByIndex(0);
    ASSERT_NE(childWrapperLaid, nullptr);
    auto childSize = childWrapperLaid->GetGeometryNode()->GetMarginFrameSize();
    Alignment align = Alignment::CENTER;
    OffsetF expectedChild((1.0f + align.GetHorizontal()) * (size.Width() - childSize.Width()) / 2.0f,
                          (1.0f + align.GetVertical()) * (size.Height() - childSize.Height()) / 2.0f);
    EXPECT_EQ(childWrapperLaid->GetGeometryNode()->GetMarginFrameOffset(), expectedChild);

    const auto& content = layoutWrapper.GetGeometryNode()->GetContent();
    ASSERT_TRUE(content);
    auto contentSize = content->GetRect().GetSize();
    OffsetF expectedContent((1.0f + align.GetHorizontal()) * (size.Width() - contentSize.Width()) / 2.0f,
                            (1.0f + align.GetVertical()) * (size.Height() - contentSize.Height()) / 2.0f);
    EXPECT_EQ(content->GetRect().GetOffset(), expectedContent);
}
} // namespace OHOS::Ace::NG
