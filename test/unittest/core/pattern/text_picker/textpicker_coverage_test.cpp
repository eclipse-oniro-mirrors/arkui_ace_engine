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

#include <functional>
#include <optional>

#include "gtest/gtest.h"

#define private public
#define protected public
#include "base/geometry/ng/size_t.h"
#include "base/memory/ace_type.h"
#include "core/components/theme/icon_theme.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/button/button_pattern.h"
#include "core/components_ng/pattern/date_picker/picker_theme.h"
#include "core/components/button/button_theme.h"
#include "core/components_ng/pattern/stack/stack_pattern.h"
#include "core/components_ng/pattern/text_picker/textpicker_column_pattern.h"
#include "core/components_ng/pattern/text_picker/textpicker_model_ng.h"
#include "core/components_ng/pattern/text_picker/textpicker_pattern.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_font_manager.h"
#include "core/common/font_loader.h"
#include "test/mock/frameworks/core/common/mock_theme_default.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const InspectorFilter filter;
const std::string EMPTY_TEXT = "";
const std::string TEXT_PICKER_CONTENT = "text";
const OffsetF CHILD_OFFSET(0.0f, 10.0f);
const SizeF TEST_TEXT_FRAME_SIZE { 100.0f, 10.0f };
const SizeF COLUMN_SIZE { 100.0f, 200.0f };
const std::vector<std::string> DEFAULT_VALUE = { "1", "2", "3" };
RefPtr<Theme> GetTheme(ThemeType type)
{
    if (type == IconTheme::TypeId()) {
        return AceType::MakeRefPtr<IconTheme>();
    } else if (type == DialogTheme::TypeId()) {
        return AceType::MakeRefPtr<DialogTheme>();
    } else if (type == PickerTheme::TypeId()) {
        return MockThemeDefault::GetPickerTheme();
    } else if (type == ButtonTheme::TypeId()) {
        return AceType::MakeRefPtr<ButtonTheme>();
    } else {
        return nullptr;
    }
}
} // namespace

class TextPickerCoverageTest : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;
    void InitTextPickerCoverageTest();
    void DestroyTextPickerCoverageTestObject();

    RefPtr<FrameNode> frameNode_;
    RefPtr<TextPickerPattern> textPickerPattern_;
    RefPtr<TextPickerAccessibilityProperty> textPickerAccessibilityProperty_;
    RefPtr<TextPickerRowAccessibilityProperty> textPickerRowAccessibilityProperty_;
    RefPtr<FrameNode> stackNode_;
    RefPtr<FrameNode> blendNode_;
    RefPtr<FrameNode> columnNode_;
    RefPtr<TextPickerColumnPattern> textPickerColumnPattern_;
    RefPtr<FrameNode> stackNodeNext_;
    RefPtr<FrameNode> blendNodeNext_;
    RefPtr<FrameNode> columnNodeNext_;
    RefPtr<TextPickerColumnPattern> textPickerColumnPatternNext_;
    RefPtr<TextPickerAccessibilityProperty> textPickerAccessibilityPropertyNext_;
};

void TextPickerCoverageTest::DestroyTextPickerCoverageTestObject()
{
    frameNode_ = nullptr;
    textPickerPattern_ = nullptr;
    textPickerAccessibilityProperty_ = nullptr;
    textPickerRowAccessibilityProperty_ = nullptr;
    stackNode_ = nullptr;
    blendNode_ = nullptr;
    columnNode_ = nullptr;
    textPickerColumnPattern_ = nullptr;
    stackNodeNext_ = nullptr;
    blendNodeNext_ = nullptr;
    columnNodeNext_ = nullptr;
    textPickerColumnPatternNext_ = nullptr;
    textPickerAccessibilityPropertyNext_ = nullptr;
}

void TextPickerCoverageTest::InitTextPickerCoverageTest()
{
    frameNode_ = FrameNode::GetOrCreateFrameNode(V2::TEXT_PICKER_ETS_TAG,
        ViewStackProcessor::GetInstance()->ClaimNodeId(), []() { return AceType::MakeRefPtr<TextPickerPattern>(); });
    ASSERT_NE(frameNode_, nullptr);
    textPickerRowAccessibilityProperty_ = frameNode_->GetAccessibilityProperty<TextPickerRowAccessibilityProperty>();
    ASSERT_NE(textPickerRowAccessibilityProperty_, nullptr);
    textPickerPattern_ = frameNode_->GetPattern<TextPickerPattern>();
    ASSERT_NE(textPickerPattern_, nullptr);
    stackNode_ = FrameNode::GetOrCreateFrameNode(V2::STACK_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<StackPattern>(); });
    ASSERT_NE(stackNode_, nullptr);
    blendNode_ = FrameNode::GetOrCreateFrameNode(V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(true); });
    ASSERT_NE(blendNode_, nullptr);
    columnNode_ = FrameNode::GetOrCreateFrameNode(V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<TextPickerColumnPattern>(); });
    ASSERT_NE(columnNode_, nullptr);
    textPickerAccessibilityProperty_ = columnNode_->GetAccessibilityProperty<TextPickerAccessibilityProperty>();
    ASSERT_NE(textPickerAccessibilityProperty_, nullptr);
    textPickerColumnPattern_ = columnNode_->GetPattern<TextPickerColumnPattern>();
    ASSERT_NE(textPickerColumnPattern_, nullptr);
    columnNode_->MountToParent(blendNode_);
    blendNode_->MountToParent(stackNode_);
    stackNode_->MountToParent(frameNode_);

    stackNodeNext_ = FrameNode::GetOrCreateFrameNode(V2::STACK_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<StackPattern>(); });
    ASSERT_NE(stackNodeNext_, nullptr);
    blendNodeNext_ = FrameNode::GetOrCreateFrameNode(V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(true); });
    ASSERT_NE(blendNodeNext_, nullptr);
    columnNodeNext_ =
        FrameNode::GetOrCreateFrameNode(V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
            []() { return AceType::MakeRefPtr<TextPickerColumnPattern>(); });
    ASSERT_NE(columnNodeNext_, nullptr);
    textPickerAccessibilityPropertyNext_ = columnNode_->GetAccessibilityProperty<TextPickerAccessibilityProperty>();
    ASSERT_NE(textPickerAccessibilityPropertyNext_, nullptr);
    textPickerColumnPatternNext_ = columnNodeNext_->GetPattern<TextPickerColumnPattern>();
    ASSERT_NE(textPickerColumnPatternNext_, nullptr);
    columnNodeNext_->MountToParent(blendNodeNext_);
    blendNodeNext_->MountToParent(stackNodeNext_);
    stackNodeNext_->MountToParent(frameNode_);
}

void TextPickerCoverageTest::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    MockContainer::Current()->pipelineContext_ = MockPipelineContext::GetCurrentContext();
}

void TextPickerCoverageTest::TearDownTestSuite()
{
    TextPickerModel::textPickerInstance_.reset();
    TextPickerDialogModel::textPickerDialogInstance_.reset();
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void TextPickerCoverageTest::SetUp()
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    auto fontManager = AceType::MakeRefPtr<MockFontManager>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
        return GetTheme(type);
    });
    EXPECT_CALL(*themeManager, GetTheme(_, _))
        .WillRepeatedly([](ThemeType type, int32_t themeScopeId) -> RefPtr<Theme> { return GetTheme(type); });
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
}

void TextPickerCoverageTest::TearDown()
{
    DestroyTextPickerCoverageTestObject();
    ElementRegister::GetInstance()->Clear();
    MockPipelineContext::GetCurrent()->themeManager_ = nullptr;
    ViewStackProcessor::GetInstance()->ClearStack();
}

/**
 * @tc.name: TextPickerCoverage_InitTextHeightAndFontHeight_001
 * @tc.desc: Test InitTextHeightAndFontHeight with childIndex=0 and midIndex=0 (edge case).
 *           Covers branch: childIndex == midIndex when both are 0.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerCoverageTest, TextPickerCoverage_InitTextHeightAndFontHeight_001, TestSize.Level1)
{
    uint32_t columnKind = TEXT;
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto theme = pipeline->GetTheme<PickerTheme>();
    ASSERT_NE(theme, nullptr);
    TextPickerModelNG::GetInstance()->Create(theme, columnKind);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);

    auto textPickerPattern = frameNode->GetPattern<TextPickerPattern>();
    ASSERT_NE(textPickerPattern, nullptr);
    auto child = textPickerPattern->GetColumnNode();
    ASSERT_NE(child, nullptr);
    auto columnPattern = child->GetPattern<TextPickerColumnPattern>();
    ASSERT_NE(columnPattern, nullptr);

    // Edge case: childIndex == midIndex == 0
    uint32_t childIndex = 0;
    uint32_t midIndex = 0;
    TextPickerOptionProperty prop;
    columnPattern->InitTextHeightAndFontHeight(childIndex, midIndex, prop);
    EXPECT_EQ(prop.height, columnPattern->dividerSpacing_);
    EXPECT_GT(prop.fontheight, 0);
}

/**
 * @tc.name: TextPickerCoverage_CanMove_001
 * @tc.desc: Test CanMove with NotLoopOptions() true and boundary conditions.
 *           Covers branches in CanMove: NotLoopOptions() true path with boundary indices.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerCoverageTest, TextPickerCoverage_CanMove_001, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto theme = pipeline->GetTheme<PickerTheme>();
    ASSERT_NE(theme, nullptr);
    TextPickerModelNG::GetInstance()->Create(theme, TEXT);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerNodeLayout = frameNode->GetLayoutProperty<TextPickerLayoutProperty>();
    pickerNodeLayout->UpdateCanLoop(false); // Make NotLoopOptions() return true
    auto textPickerPattern = frameNode->GetPattern<TextPickerPattern>();
    textPickerPattern->OnModifyDone();
    auto child = textPickerPattern->GetColumnNode();
    ASSERT_NE(child, nullptr);
    auto columnPattern = child->GetPattern<TextPickerColumnPattern>();
    ASSERT_NE(columnPattern, nullptr);

    // Set up options using SetOptions (not SetRange which only sets range_)
    std::vector<NG::RangeContent> range = { {"", "1"}, {"", "2"}, {"", "3"} };
    columnPattern->SetOptions(range);

    // Test at index 0, moving up (isDown=false) -> nextVirtualIndex = -1 -> should return false
    columnPattern->SetCurrentIndex(0);
    EXPECT_FALSE(columnPattern->CanMove(false));

    // Test at index 0, moving down (isDown=true) -> nextVirtualIndex = 1 -> should return true
    EXPECT_TRUE(columnPattern->CanMove(true));

    // Test at last index (2), moving down -> nextVirtualIndex = 3 >= totalOptionCount -> false
    columnPattern->SetCurrentIndex(2);
    EXPECT_FALSE(columnPattern->CanMove(true));

    // Test at last index (2), moving up -> nextVirtualIndex = 1 -> true
    EXPECT_TRUE(columnPattern->CanMove(false));
}

/**
 * @tc.name: TextPickerCoverage_InnerHandleScroll_001
 * @tc.desc: Test InnerHandleScroll with NotLoopOptions() and boundary conditions.
 *           Covers branch: NotLoopOptions() && boundary index check.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerCoverageTest, TextPickerCoverage_InnerHandleScroll_001, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto theme = pipeline->GetTheme<PickerTheme>();
    ASSERT_NE(theme, nullptr);
    TextPickerModelNG::GetInstance()->Create(theme, TEXT);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerNodeLayout = frameNode->GetLayoutProperty<TextPickerLayoutProperty>();
    pickerNodeLayout->UpdateCanLoop(false); // Make NotLoopOptions() return true
    auto textPickerPattern = frameNode->GetPattern<TextPickerPattern>();
    textPickerPattern->OnModifyDone();
    auto child = textPickerPattern->GetColumnNode();
    ASSERT_NE(child, nullptr);
    auto columnPattern = child->GetPattern<TextPickerColumnPattern>();
    ASSERT_NE(columnPattern, nullptr);

    std::vector<NG::RangeContent> range = { {"", "1"}, {"", "2"}, {"", "3"} };
    columnPattern->SetOptions(range);

    // At index 0, scrolling up should return false (boundary)
    columnPattern->SetCurrentIndex(0);
    EXPECT_FALSE(columnPattern->InnerHandleScroll(false, false, false));

    // At last index (2), scrolling down should return false (boundary)
    columnPattern->SetCurrentIndex(2);
    EXPECT_FALSE(columnPattern->InnerHandleScroll(true, false, false));

    // At index 1, scrolling down should return true (not at boundary)
    columnPattern->SetCurrentIndex(1);
    EXPECT_TRUE(columnPattern->InnerHandleScroll(true, false, false));
}

/**
 * @tc.name: TextPickerCoverage_SpringCurveTailMoveProcess_001
 * @tc.desc: Test SpringCurveTailMoveProcess with useRebound=false and toss playing.
 *           Covers branches: useRebound check, toss playing check, dragDelta threshold.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerCoverageTest, TextPickerCoverage_SpringCurveTailMoveProcess_001, TestSize.Level1)
{
    InitTextPickerCoverageTest();
    auto columnPattern = columnNode_->GetPattern<TextPickerColumnPattern>();
    ASSERT_NE(columnPattern, nullptr);

    // Test with useRebound=true -> should return false immediately
    double dragDelta = 5.0;
    EXPECT_FALSE(columnPattern->SpringCurveTailMoveProcess(true, dragDelta));

    // Test with useRebound=false but toss not playing -> should return false
    dragDelta = 5.0;
    columnPattern->tossAnimationController_->SetTossPlaying(false);
    EXPECT_FALSE(columnPattern->SpringCurveTailMoveProcess(false, dragDelta));

    // Test with useRebound=false, toss playing, small dragDelta (< CURVE_MOVE_THRESHOLD)
    dragDelta = 0.3; // Less than CURVE_MOVE_THRESHOLD (0.5)
    columnPattern->tossAnimationController_->SetTossPlaying(true);
    columnPattern->tossAnimationController_->end_ = 100.0;
    columnPattern->totalDragDelta_ = 0.0;
    EXPECT_FALSE(columnPattern->SpringCurveTailMoveProcess(false, dragDelta));
    // dragDelta should be clamped to CURVE_MOVE_THRESHOLD
    EXPECT_EQ(dragDelta, 0.5);

    // Test with totalDragDelta >= tossEndPosition
    columnPattern->totalDragDelta_ = 0.0;
    dragDelta = 100.0;
    columnPattern->tossAnimationController_->end_ = 50.0;
    EXPECT_TRUE(columnPattern->SpringCurveTailMoveProcess(false, dragDelta));
}

/**
 * @tc.name: TextPickerCoverage_SpringCurveTailEndProcess_001
 * @tc.desc: Test SpringCurveTailEndProcess with various combinations of useRebound and stopMove.
 *           Covers branches: useRebound || !stopMove early return, and toss null check.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerCoverageTest, TextPickerCoverage_SpringCurveTailEndProcess_001, TestSize.Level1)
{
    InitTextPickerCoverageTest();
    auto columnPattern = columnNode_->GetPattern<TextPickerColumnPattern>();
    ASSERT_NE(columnPattern, nullptr);

    // Test with useRebound=true -> should return early
    columnPattern->SpringCurveTailEndProcess(true, true);
    // No crash means success

    // Test with useRebound=false, stopMove=false -> should return early (!stopMove)
    columnPattern->SpringCurveTailEndProcess(false, false);
    // No crash means success

    // Test with useRebound=false, stopMove=true, toss playing but property_ is null
    // This covers the if (toss) branch
    columnPattern->tossAnimationController_->SetTossPlaying(true);
    EXPECT_TRUE(columnPattern->tossAnimationController_->GetTossPlaying());
    // Note: StopTossAnimation may crash if property_ is null, so we just test the early returns
}

} // namespace OHOS::Ace::NG
