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
#include <vector>

#include "gtest/gtest.h"

#define private public
#define protected public
#include "test/mock/frameworks/core/common/mock_theme_default.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"

#include "base/geometry/ng/size_t.h"
#include "base/memory/ace_type.h"
#include "core/components/button/button_theme.h"
#include "core/components/dialog/dialog_theme.h"
#include "core/components/theme/icon_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/date_picker/picker_theme.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/stack/stack_pattern.h"
#include "core/components_ng/pattern/text_picker/textpicker_column_pattern.h"
#include "core/components_ng/pattern/text_picker/textpicker_overscroll.h"
#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const SizeF COLUMN_SIZE { 100.0f, 200.0f };
constexpr float COLUMN_HEIGHT = 200.0f;
constexpr float HALF_HEIGHT = 100.0f;
constexpr float OVER_SCROLL_POS = 30.0f;
constexpr float OVER_SCROLL_NEG = -30.0f;
constexpr float DELTA_DOWN = 10.0f;
constexpr float DELTA_UP = -10.0f;
constexpr float SCROLL_DELTA = 5.0f;
constexpr float LOOP_TOSS_OFFSET = 50.0f;
constexpr float DELTA_SCROLL_NON_ZERO = 5.0f;
constexpr float FLOAT_TOLERANCE = 1.0f;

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

class TextPickerOverscrollTestNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;

    RefPtr<FrameNode> CreateColumnNode(uint32_t currentIndex, std::vector<NG::RangeContent>& options);

    RefPtr<FrameNode> columnNode_;
    RefPtr<TextPickerColumnPattern> columnPattern_;
};

RefPtr<FrameNode> TextPickerOverscrollTestNg::CreateColumnNode(
    uint32_t currentIndex, std::vector<NG::RangeContent>& options)
{
    auto node = FrameNode::GetOrCreateFrameNode(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<TextPickerColumnPattern>(); });
    auto pattern = node->GetPattern<TextPickerColumnPattern>();
    if (pattern) {
        pattern->SetCurrentIndex(currentIndex);
        pattern->SetOptions(options);
    }
    node->GetGeometryNode()->SetFrameSize(COLUMN_SIZE);
    return node;
}

void TextPickerOverscrollTestNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    MockContainer::Current()->pipelineContext_ = MockPipelineContext::GetCurrentContext();
}

void TextPickerOverscrollTestNg::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void TextPickerOverscrollTestNg::SetUp()
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
        return GetTheme(type);
    });
    EXPECT_CALL(*themeManager, GetTheme(_, _))
        .WillRepeatedly([](ThemeType type, int32_t themeScopeId) -> RefPtr<Theme> { return GetTheme(type); });
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
}

void TextPickerOverscrollTestNg::TearDown()
{
    columnNode_ = nullptr;
    columnPattern_ = nullptr;
    ElementRegister::GetInstance()->Clear();
    MockPipelineContext::GetCurrent()->themeManager_ = nullptr;
    ViewStackProcessor::GetInstance()->ClearStack();
}

/**
 * @tc.name: TextPickerOverscrollerApplyCurrentOffsetNullColumn001
 * @tc.desc: Test ApplyCurrentOffset when column_ is null (CHECK_NULL_RETURN column).
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerOverscrollTestNg, TextPickerOverscrollerApplyCurrentOffsetNullColumn001, TestSize.Level1)
{
    /**
     * @tc.step: step1. Create overscroller without setting column.
     * @tc.expected: ApplyCurrentOffset returns false because column_ upgrades to null.
     */
    TextPickerOverscroller overscroller;
    EXPECT_FALSE(overscroller.ApplyCurrentOffset(0.0f, OVER_SCROLL_POS, DELTA_DOWN));
    EXPECT_FALSE(overscroller.IsOverScroll());
}

/**
 * @tc.name: TextPickerOverscrollerApplyCurrentOffsetNullHost001
 * @tc.desc: Test ApplyCurrentOffset when host node is null (CHECK_NULL_RETURN hostNode).
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerOverscrollTestNg, TextPickerOverscrollerApplyCurrentOffsetNullHost001, TestSize.Level1)
{
    /**
     * @tc.step: step1. Create a column pattern that is not attached to any FrameNode.
     * @tc.expected: ApplyCurrentOffset returns false because GetHost() returns null.
     */
    auto pattern = AceType::MakeRefPtr<TextPickerColumnPattern>();
    ASSERT_NE(pattern, nullptr);
    TextPickerOverscroller overscroller;
    overscroller.SetColumn(pattern);
    EXPECT_FALSE(overscroller.ApplyCurrentOffset(0.0f, OVER_SCROLL_POS, DELTA_DOWN));
}

/**
 * @tc.name: TextPickerOverscrollerApplyCurrentOffsetNullGeometry001
 * @tc.desc: Test ApplyCurrentOffset when geometry node is null (CHECK_NULL_RETURN geometryNode).
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerOverscrollTestNg, TextPickerOverscrollerApplyCurrentOffsetNullGeometry001, TestSize.Level1)
{
    /**
     * @tc.step: step1. Create column node and clear its geometry node.
     * @tc.expected: ApplyCurrentOffset returns false because GetGeometryNode() returns null.
     */
    std::vector<NG::RangeContent> range = { { "", "1" } };
    columnNode_ = CreateColumnNode(0, range);
    ASSERT_NE(columnNode_, nullptr);
    columnNode_->geometryNode_ = nullptr;
    columnPattern_ = columnNode_->GetPattern<TextPickerColumnPattern>();
    ASSERT_NE(columnPattern_, nullptr);

    TextPickerOverscroller overscroller;
    overscroller.SetColumn(columnPattern_);
    EXPECT_FALSE(overscroller.ApplyCurrentOffset(0.0f, OVER_SCROLL_POS, DELTA_DOWN));
}

/**
 * @tc.name: TextPickerOverscrollerApplyCurrentOffsetComeBackZero001
 * @tc.desc: Test ApplyCurrentOffset overScroll come back zero path and continuation path.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerOverscrollTestNg, TextPickerOverscrollerApplyCurrentOffsetComeBackZero001, TestSize.Level1)
{
    /**
     * @tc.step: step1. Create column with one option at index 0 and height 200.
     */
    std::vector<NG::RangeContent> range = { { "", "1" } };
    columnNode_ = CreateColumnNode(0, range);
    ASSERT_NE(columnNode_, nullptr);
    columnPattern_ = columnNode_->GetPattern<TextPickerColumnPattern>();
    ASSERT_NE(columnPattern_, nullptr);

    TextPickerOverscroller overscroller;
    overscroller.SetColumn(columnPattern_);
    EXPECT_EQ(overscroller.GetOverScroll(), 0.0f);

    /**
     * @tc.step: step2. Start overScroll from zero (else branch, !NearZero(overScroll_) false).
     * @tc.expected: overScroll_ becomes positive, IsOverScroll true.
     */
    EXPECT_TRUE(overscroller.ApplyCurrentOffset(0.0f, OVER_SCROLL_POS, DELTA_DOWN));
    EXPECT_TRUE(overscroller.IsOverScroll());
    EXPECT_GT(overscroller.GetOverScroll(), 0.0f);
    float firstOverScroll = overscroller.GetOverScroll();

    /**
     * @tc.step: step3. Continue scrolling in the same direction (else branch, !NearZero true && isBackZero false).
     * @tc.expected: overScroll_ keeps accumulating.
     */
    EXPECT_TRUE(overscroller.ApplyCurrentOffset(OVER_SCROLL_POS, OVER_SCROLL_POS + DELTA_DOWN, DELTA_DOWN));
    EXPECT_GT(overscroller.GetOverScroll(), firstOverScroll);

    /**
     * @tc.step: step4. Reverse direction with magnitude >= |overScroll_| (if branch, overScroll come back zero).
     * @tc.expected: overScroll_ becomes zero and backScrollOffset_ becomes non-zero.
     */
    float yLast = OVER_SCROLL_POS + DELTA_DOWN;
    EXPECT_TRUE(overscroller.ApplyCurrentOffset(yLast, 0.0f, -SCROLL_DELTA));
    EXPECT_FALSE(overscroller.IsOverScroll());
    EXPECT_TRUE(overscroller.IsBackOverScroll());
    EXPECT_NEAR(overscroller.GetOverScroll(), 0.0f, FLOAT_TOLERANCE);
    EXPECT_NEAR(overscroller.GetBackScroll(), -yLast, FLOAT_TOLERANCE);
}

/**
 * @tc.name: TextPickerOverscrollerCanOverScrollNullColumn001
 * @tc.desc: Test CanOverScroll when column_ is null (CHECK_NULL_RETURN column).
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerOverscrollTestNg, TextPickerOverscrollerCanOverScrollNullColumn001, TestSize.Level1)
{
    /**
     * @tc.step: step1. Create overscroller without setting column and call CanOverScroll directly.
     * @tc.expected: CanOverScroll returns false because column_ upgrades to null.
     */
    TextPickerOverscroller overscroller;
    EXPECT_FALSE(overscroller.CanOverScroll(DELTA_DOWN));
    // NearZero(scrollDelta) true path also returns false.
    EXPECT_FALSE(overscroller.CanOverScroll(0.0f));
}

/**
 * @tc.name: TextPickerOverscrollerCanOverScrollEmptyOptions001
 * @tc.desc: Test CanOverScroll when optionCount is zero.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerOverscrollTestNg, TextPickerOverscrollerCanOverScrollEmptyOptions001, TestSize.Level1)
{
    /**
     * @tc.step: step1. Create column with no options.
     * @tc.expected: CanOverScroll returns false because optionCount == 0.
     */
    std::vector<NG::RangeContent> emptyRange;
    columnNode_ = CreateColumnNode(0, emptyRange);
    ASSERT_NE(columnNode_, nullptr);
    columnPattern_ = columnNode_->GetPattern<TextPickerColumnPattern>();
    ASSERT_NE(columnPattern_, nullptr);
    ASSERT_EQ(columnPattern_->GetOptionCount(), 0u);

    TextPickerOverscroller overscroller;
    overscroller.SetColumn(columnPattern_);
    EXPECT_FALSE(overscroller.CanOverScroll(DELTA_DOWN));
    EXPECT_FALSE(overscroller.CanOverScroll(DELTA_UP));
}

/**
 * @tc.name: TextPickerOverscrollerCanOverScrollBranches001
 * @tc.desc: Test CanOverScroll isDown/isUp branches at currentIndex 0.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerOverscrollTestNg, TextPickerOverscrollerCanOverScrollBranches001, TestSize.Level1)
{
    /**
     * @tc.step: step1. Create column with 3 options, currentIndex at 0.
     */
    std::vector<NG::RangeContent> range = { { "", "1" }, { "", "2" }, { "", "3" } };
    columnNode_ = CreateColumnNode(0, range);
    ASSERT_NE(columnNode_, nullptr);
    columnPattern_ = columnNode_->GetPattern<TextPickerColumnPattern>();
    ASSERT_NE(columnPattern_, nullptr);
    ASSERT_EQ(columnPattern_->GetOptionCount(), 3u);

    TextPickerOverscroller overscroller;
    overscroller.SetColumn(columnPattern_);

    /**
     * @tc.step: step2. overScroll_==0, scrollDelta>0 -> isDown true (&& both true), currentIdx==0 -> true.
     */
    overscroller.SetOverScroll(0.0f);
    EXPECT_TRUE(overscroller.CanOverScroll(DELTA_DOWN));

    /**
     * @tc.step: step3. overScroll_==0, scrollDelta<0 -> isUp true but currentIdx(0)!=optionCount-1(2) -> false.
     */
    EXPECT_FALSE(overscroller.CanOverScroll(DELTA_UP));

    /**
     * @tc.step: step4. overScroll_>0 -> isDown short-circuits true, currentIdx==0 -> true.
     */
    overscroller.SetOverScroll(OVER_SCROLL_POS);
    EXPECT_TRUE(overscroller.CanOverScroll(DELTA_DOWN));
}

/**
 * @tc.name: TextPickerOverscrollerCanOverScrollBranches002
 * @tc.desc: Test CanOverScroll isDown/isUp branches at last index.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerOverscrollTestNg, TextPickerOverscrollerCanOverScrollBranches002, TestSize.Level1)
{
    /**
     * @tc.step: step1. Create column with 3 options, currentIndex at last (2).
     */
    std::vector<NG::RangeContent> range = { { "", "1" }, { "", "2" }, { "", "3" } };
    columnNode_ = CreateColumnNode(2, range);
    ASSERT_NE(columnNode_, nullptr);
    columnPattern_ = columnNode_->GetPattern<TextPickerColumnPattern>();
    ASSERT_NE(columnPattern_, nullptr);

    TextPickerOverscroller overscroller;
    overscroller.SetColumn(columnPattern_);

    /**
     * @tc.step: step2. overScroll_==0, scrollDelta<0 -> isUp true (&& both true), currentIdx==optionCount-1 -> true.
     */
    overscroller.SetOverScroll(0.0f);
    EXPECT_TRUE(overscroller.CanOverScroll(DELTA_UP));

    /**
     * @tc.step: step3. overScroll_==0, scrollDelta>0 -> isDown true but currentIdx!=0 -> false.
     */
    EXPECT_FALSE(overscroller.CanOverScroll(DELTA_DOWN));

    /**
     * @tc.step: step4. overScroll_<0 -> isUp short-circuits true, currentIdx==optionCount-1 -> true.
     */
    overscroller.SetOverScroll(OVER_SCROLL_NEG);
    EXPECT_TRUE(overscroller.CanOverScroll(DELTA_UP));
}

/**
 * @tc.name: TextPickerOverscrollerCanOverScrollBranches003
 * @tc.desc: Test CanOverScroll when currentIndex is in the middle (neither 0 nor optionCount-1).
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerOverscrollTestNg, TextPickerOverscrollerCanOverScrollBranches003, TestSize.Level1)
{
    /**
     * @tc.step: step1. Create column with 3 options, currentIndex in the middle (1).
     */
    std::vector<NG::RangeContent> range = { { "", "1" }, { "", "2" }, { "", "3" } };
    columnNode_ = CreateColumnNode(1, range);
    ASSERT_NE(columnNode_, nullptr);
    columnPattern_ = columnNode_->GetPattern<TextPickerColumnPattern>();
    ASSERT_NE(columnPattern_, nullptr);

    TextPickerOverscroller overscroller;
    overscroller.SetColumn(columnPattern_);
    overscroller.SetOverScroll(0.0f);

    /**
     * @tc.step: step2. Middle index -> neither boundary -> false in both directions.
     */
    EXPECT_FALSE(overscroller.CanOverScroll(DELTA_DOWN));
    EXPECT_FALSE(overscroller.CanOverScroll(DELTA_UP));
}

/**
 * @tc.name: TextPickerOverscrollerShouldStartReboundLoopTossOffset001
 * @tc.desc: Test ShouldStartRebound when loopTossOffset_ is non-zero (damping computed).
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerOverscrollTestNg, TextPickerOverscrollerShouldStartReboundLoopTossOffset001, TestSize.Level1)
{
    /**
     * @tc.step: step1. Set non-zero loopTossOffset_ so damping = LOOP_TOSS_DAMPING / |loopTossOffset_|.
     * @tc.expected: ShouldStartRebound returns true (canRebound true since velocity is zero < MIN_VELOCITY).
     */
    TextPickerOverscroller overscroller;
    overscroller.SetLoopTossOffset(LOOP_TOSS_OFFSET);
    EXPECT_TRUE(overscroller.ShouldStartRebound());
}

/**
 * @tc.name: TextPickerOverscrollerShouldStartReboundAllFalse001
 * @tc.desc: Test ShouldStartRebound when canRebound, InMaxOverScroll and NearZero(deltaScrollOffset_) are all false.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerOverscrollTestNg, TextPickerOverscrollerShouldStartReboundAllFalse001, TestSize.Level1)
{
    /**
     * @tc.step: step1. Configure state so that every operand of the || chain is false.
     *           isFirstStart_ true -> canRebound false; overScroll_ < height_/2 -> InMaxOverScroll false;
     *           deltaScrollOffset_ >= MIN_SCROLL -> NearZero(deltaScrollOffset_, MIN_SCROLL) false.
     * @tc.expected: ShouldStartRebound returns false.
     */
    TextPickerOverscroller overscroller;
    overscroller.SetLoopTossOffset(0.0f);
    overscroller.SetOverScroll(OVER_SCROLL_POS);
    overscroller.height_ = COLUMN_HEIGHT;
    overscroller.deltaScrollOffset_ = DELTA_SCROLL_NON_ZERO;
    overscroller.isFirstStart_ = true;
    EXPECT_FALSE(overscroller.ShouldStartRebound());
}

/**
 * @tc.name: TextPickerOverscrollerGetReboundCurveAndTossSpring001
 * @tc.desc: Test GetReboundCurve returns a valid curve and UpdateTossSpring updates the tracker.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerOverscrollTestNg, TextPickerOverscrollerGetReboundCurveAndTossSpring001, TestSize.Level1)
{
    /**
     * @tc.step: step1. Get the rebound curve and feed the velocity tracker via UpdateTossSpring.
     * @tc.expected: curve is not null and the calls do not crash.
     */
    TextPickerOverscroller overscroller;
    auto curve = overscroller.GetReboundCurve();
    EXPECT_NE(curve, nullptr);

    overscroller.UpdateTossSpring(0.0f);
    overscroller.UpdateTossSpring(OVER_SCROLL_POS);
    overscroller.UpdateTossSpring(OVER_SCROLL_POS + DELTA_DOWN);
}

/**
 * @tc.name: TextPickerOverscrollerResetAndStateQueries001
 * @tc.desc: Test Reset, IsOverScroll, IsBackOverScroll and InMaxOverScroll state transitions.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerOverscrollTestNg, TextPickerOverscrollerResetAndStateQueries001, TestSize.Level1)
{
    /**
     * @tc.step: step1. Drive overScroll_ below and at the max boundary.
     * @tc.expected: InMaxOverScroll reflects whether |overScroll_| >= height_/2.
     */
    TextPickerOverscroller overscroller;
    overscroller.height_ = COLUMN_HEIGHT;

    overscroller.SetOverScroll(OVER_SCROLL_POS);
    EXPECT_TRUE(overscroller.IsOverScroll());
    EXPECT_FALSE(overscroller.InMaxOverScroll());

    overscroller.SetOverScroll(HALF_HEIGHT);
    EXPECT_TRUE(overscroller.InMaxOverScroll());

    /**
     * @tc.step: step2. Reset clears all overscroll state.
     * @tc.expected: overScroll_ and backScrollOffset_ are zero.
     */
    overscroller.Reset();
    EXPECT_EQ(overscroller.GetOverScroll(), 0.0f);
    EXPECT_EQ(overscroller.GetBackScroll(), 0.0f);
    EXPECT_FALSE(overscroller.IsOverScroll());
    EXPECT_FALSE(overscroller.IsBackOverScroll());
}
} // namespace OHOS::Ace::NG
