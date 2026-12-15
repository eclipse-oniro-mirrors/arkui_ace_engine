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

#include "test/unittest/core/pattern/text/text_base.h"

#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/unittest/core/pattern/test_ng.h"

#include "core/components_ng/pattern/text/text_model_ng.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include <map>

#include "core/components_ng/manager/select_overlay/select_overlay_manager.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"
#include "core/components_ng/render/render_context.h"
#include "test/mock/frameworks/core/components_ng/render/mock_paragraph.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/selection_container/selection_container_model_ng.h"
#include "core/pipeline/base/element_register.h"
#include "base/json/json_util.h"
#include "core/components_ng/pattern/text/paragraph_manager.h"
#include "core/components_ng/pattern/text/text_selection_child.h"
#include "core/components/text/text_theme.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "core/components_ng/manager/select_content_overlay/select_content_overlay_manager.h"
#include "core/components_ng/pattern/scrollable/scrollable_paint_property.h"
#include "core/components_ng/property/measure_property.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
class TextStyleOptimizationTestNg : public TextBases {
};

// ======================== GetIncludeFontPadding tests ========================

/**
 * @tc.name: GetIncludeFontPadding_NotSet_ReturnsFalse
 * @tc.desc: Test GetIncludeFontPadding when property not set, returns false
 *           (getter uses bool value = false, not the pipeline flag).
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, GetIncludeFontPadding_NotSet_ReturnsFalse,
    TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    bool backup = pipeline->GetConfigTextStyleOptimizeFlag();
    pipeline->SetConfigTextStyleOptimizeFlag(false);

    TextModelNG textModel;
    textModel.Create(u"test");
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);

    EXPECT_FALSE(TextModelNG::GetIncludeFontPadding(frameNode));

    pipeline->SetConfigTextStyleOptimizeFlag(backup);
}

/**
 * @tc.name: GetIncludeFontPadding_PipelineTrue_NotSet_ReturnsFalse
 * @tc.desc: Test GetIncludeFontPadding when property not set and pipeline flag is true,
 *           still returns false (getter uses bool value = false, not the pipeline flag).
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, GetIncludeFontPadding_PipelineTrue_NotSet_ReturnsFalse,
    TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    bool backup = pipeline->GetConfigTextStyleOptimizeFlag();
    pipeline->SetConfigTextStyleOptimizeFlag(true);

    TextModelNG textModel;
    textModel.Create(u"test");
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);

    EXPECT_FALSE(TextModelNG::GetIncludeFontPadding(frameNode));

    pipeline->SetConfigTextStyleOptimizeFlag(backup);
}

/**
 * @tc.name: GetIncludeFontPadding_SetTrue_ReturnsTrue
 * @tc.desc: Test GetIncludeFontPadding when set to true, returns true.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, GetIncludeFontPadding_SetTrue_ReturnsTrue,
    TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    bool backup = pipeline->GetConfigTextStyleOptimizeFlag();
    pipeline->SetConfigTextStyleOptimizeFlag(false);

    TextModelNG textModel;
    textModel.Create(u"test");
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);

    TextModelNG::SetIncludeFontPadding(frameNode, true);
    EXPECT_TRUE(TextModelNG::GetIncludeFontPadding(frameNode));

    pipeline->SetConfigTextStyleOptimizeFlag(backup);
}

/**
 * @tc.name: GetIncludeFontPadding_SetFalse_ReturnsFalse
 * @tc.desc: Test GetIncludeFontPadding when set to false, returns false.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, GetIncludeFontPadding_SetFalse_ReturnsFalse,
    TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    bool backup = pipeline->GetConfigTextStyleOptimizeFlag();
    pipeline->SetConfigTextStyleOptimizeFlag(true);

    TextModelNG textModel;
    textModel.Create(u"test");
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);

    TextModelNG::SetIncludeFontPadding(frameNode, false);
    EXPECT_FALSE(TextModelNG::GetIncludeFontPadding(frameNode));

    pipeline->SetConfigTextStyleOptimizeFlag(backup);
}

/**
 * @tc.name: GetIncludeFontPadding_NullFrameNode_ReturnsFalse
 * @tc.desc: Test GetIncludeFontPadding returns false when frameNode is null.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, GetIncludeFontPadding_NullFrameNode_ReturnsFalse,
    TestSize.Level0)
{
    EXPECT_FALSE(TextModelNG::GetIncludeFontPadding(nullptr));
}

// ======================== GetFallbackLineSpacing tests ========================

/**
 * @tc.name: GetFallbackLineSpacing_NotSet_ReturnsFalse
 * @tc.desc: Test GetFallbackLineSpacing when property not set, returns false
 *           (getter uses bool value = false, not the pipeline flag).
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, GetFallbackLineSpacing_NotSet_ReturnsFalse,
    TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    bool backup = pipeline->GetConfigTextStyleOptimizeFlag();
    pipeline->SetConfigTextStyleOptimizeFlag(false);

    TextModelNG textModel;
    textModel.Create(u"test");
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);

    EXPECT_FALSE(TextModelNG::GetFallbackLineSpacing(frameNode));

    pipeline->SetConfigTextStyleOptimizeFlag(backup);
}

/**
 * @tc.name: GetFallbackLineSpacing_PipelineTrue_NotSet_ReturnsFalse
 * @tc.desc: Test GetFallbackLineSpacing when property not set and pipeline flag is true,
 *           still returns false (getter uses bool value = false, not the pipeline flag).
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, GetFallbackLineSpacing_PipelineTrue_NotSet_ReturnsFalse,
    TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    bool backup = pipeline->GetConfigTextStyleOptimizeFlag();
    pipeline->SetConfigTextStyleOptimizeFlag(true);

    TextModelNG textModel;
    textModel.Create(u"test");
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);

    EXPECT_FALSE(TextModelNG::GetFallbackLineSpacing(frameNode));

    pipeline->SetConfigTextStyleOptimizeFlag(backup);
}

/**
 * @tc.name: GetFallbackLineSpacing_SetTrue_ReturnsTrue
 * @tc.desc: Test GetFallbackLineSpacing when set to true, returns true.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, GetFallbackLineSpacing_SetTrue_ReturnsTrue,
    TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    bool backup = pipeline->GetConfigTextStyleOptimizeFlag();
    pipeline->SetConfigTextStyleOptimizeFlag(false);

    TextModelNG textModel;
    textModel.Create(u"test");
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);

    TextModelNG::SetFallbackLineSpacing(frameNode, true);
    EXPECT_TRUE(TextModelNG::GetFallbackLineSpacing(frameNode));

    pipeline->SetConfigTextStyleOptimizeFlag(backup);
}

/**
 * @tc.name: GetFallbackLineSpacing_SetFalse_ReturnsFalse
 * @tc.desc: Test GetFallbackLineSpacing when set to false, returns false.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, GetFallbackLineSpacing_SetFalse_ReturnsFalse,
    TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    bool backup = pipeline->GetConfigTextStyleOptimizeFlag();
    pipeline->SetConfigTextStyleOptimizeFlag(true);

    TextModelNG textModel;
    textModel.Create(u"test");
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);

    TextModelNG::SetFallbackLineSpacing(frameNode, false);
    EXPECT_FALSE(TextModelNG::GetFallbackLineSpacing(frameNode));

    pipeline->SetConfigTextStyleOptimizeFlag(backup);
}

/**
 * @tc.name: GetFallbackLineSpacing_NullFrameNode_ReturnsFalse
 * @tc.desc: Test GetFallbackLineSpacing returns false when frameNode is null.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, GetFallbackLineSpacing_NullFrameNode_ReturnsFalse,
    TestSize.Level0)
{
    EXPECT_FALSE(TextModelNG::GetFallbackLineSpacing(nullptr));
}

// ======================== Rendering path branch tests ========================

/**
 * @tc.name: Rendering_PipelineFalse_NotSet_ReturnsFalse
 * @tc.desc: Rendering path: pipeline=false, property not set →
 *           GetIncludeFontPaddingValue(pipeline_flag)=false, GetFallbackLineSpacingValue(pipeline_flag)=false
 *           (default value from pipeline flag is used when property not set).
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, Rendering_PipelineFalse_NotSet_ReturnsFalse, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    bool backup = pipeline->GetConfigTextStyleOptimizeFlag();
    pipeline->SetConfigTextStyleOptimizeFlag(false);

    TextModelNG textModel;
    textModel.Create(u"test");
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto textLayoutProperty = frameNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    EXPECT_FALSE(textLayoutProperty->GetIncludeFontPaddingValue(
        pipeline->GetConfigTextStyleOptimizeFlag()));
    EXPECT_FALSE(textLayoutProperty->GetFallbackLineSpacingValue(
        pipeline->GetConfigTextStyleOptimizeFlag()));

    pipeline->SetConfigTextStyleOptimizeFlag(backup);
}

/**
 * @tc.name: Rendering_PipelineTrue_NotSet_ReturnsTrue
 * @tc.desc: Rendering path: pipeline=true, property not set →
 *           GetIncludeFontPaddingValue(pipeline_flag)=true, GetFallbackLineSpacingValue(pipeline_flag)=true
 *           (default value from pipeline flag is used when property not set).
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, Rendering_PipelineTrue_NotSet_ReturnsTrue, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    bool backup = pipeline->GetConfigTextStyleOptimizeFlag();
    pipeline->SetConfigTextStyleOptimizeFlag(true);

    TextModelNG textModel;
    textModel.Create(u"test");
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto textLayoutProperty = frameNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    EXPECT_TRUE(textLayoutProperty->GetIncludeFontPaddingValue(
        pipeline->GetConfigTextStyleOptimizeFlag()));
    EXPECT_TRUE(textLayoutProperty->GetFallbackLineSpacingValue(
        pipeline->GetConfigTextStyleOptimizeFlag()));

    pipeline->SetConfigTextStyleOptimizeFlag(backup);
}

/**
 * @tc.name: Rendering_PipelineFalse_SetTrue_ReturnsTrue
 * @tc.desc: Rendering path: pipeline=false, property set to true →
 *           GetIncludeFontPaddingValue(pipeline_flag)=true, GetFallbackLineSpacingValue(pipeline_flag)=true
 *           (explicit value overrides pipeline default).
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, Rendering_PipelineFalse_SetTrue_ReturnsTrue, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    bool backup = pipeline->GetConfigTextStyleOptimizeFlag();
    pipeline->SetConfigTextStyleOptimizeFlag(false);

    TextModelNG textModel;
    textModel.Create(u"test");
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto textLayoutProperty = frameNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    TextModelNG::SetIncludeFontPadding(frameNode, true);
    TextModelNG::SetFallbackLineSpacing(frameNode, true);

    EXPECT_TRUE(textLayoutProperty->GetIncludeFontPaddingValue(
        pipeline->GetConfigTextStyleOptimizeFlag()));
    EXPECT_TRUE(textLayoutProperty->GetFallbackLineSpacingValue(
        pipeline->GetConfigTextStyleOptimizeFlag()));

    pipeline->SetConfigTextStyleOptimizeFlag(backup);
}

/**
 * @tc.name: Rendering_PipelineTrue_SetFalse_ReturnsFalse
 * @tc.desc: Rendering path: pipeline=true, property set to false →
 *           GetIncludeFontPaddingValue(pipeline_flag)=false, GetFallbackLineSpacingValue(pipeline_flag)=false
 *           (explicit value overrides pipeline default).
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, Rendering_PipelineTrue_SetFalse_ReturnsFalse, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    bool backup = pipeline->GetConfigTextStyleOptimizeFlag();
    pipeline->SetConfigTextStyleOptimizeFlag(true);

    TextModelNG textModel;
    textModel.Create(u"test");
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto textLayoutProperty = frameNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    TextModelNG::SetIncludeFontPadding(frameNode, false);
    TextModelNG::SetFallbackLineSpacing(frameNode, false);

    EXPECT_FALSE(textLayoutProperty->GetIncludeFontPaddingValue(
        pipeline->GetConfigTextStyleOptimizeFlag()));
    EXPECT_FALSE(textLayoutProperty->GetFallbackLineSpacingValue(
        pipeline->GetConfigTextStyleOptimizeFlag()));

    pipeline->SetConfigTextStyleOptimizeFlag(backup);
}
/**
 * @tc.name: TextBaseStringUtilBattery001
 * @tc.desc: Cover cold arms of ConvertStr8toStr16/TruncateText/CountUtf16Chars.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, TextBaseStringUtilBattery001, TestSize.Level1)
{
    auto [frameNode, pattern] = Init();
    EXPECT_NE(pattern, nullptr);
    // ===== 靶点 text_base.cpp:252 ConvertStr8toStr16 =====
    EXPECT_EQ(pattern->ConvertStr8toStr16("hello"), u"hello");
    EXPECT_EQ(pattern->ConvertStr8toStr16(""), u"");
    // ===== 靶点 text_base.cpp:265/267/271 TruncateText =====
    EXPECT_EQ(pattern->TruncateText(u"hello", 3), u"hel");
    EXPECT_EQ(pattern->TruncateText(u"hi", 5), u"hi");
    EXPECT_EQ(pattern->TruncateText(u"\xD83D\xDE00" u"ab", 2), u"\xD83D\xDE00" u"a");
    // ===== 靶点 text_base.cpp:281/283 CountUtf16Chars =====
    EXPECT_EQ(pattern->CountUtf16Chars(u"a\xD83D\xDE00" u"b"), 3u);
    EXPECT_EQ(pattern->CountUtf16Chars(u""), 0u);
}

/**
 * @tc.name: TextBaseHostScaleBattery001
 * @tc.desc: Cover cold arms of GetHostScale/RevertLocalPointWithTransform plus SetSelectionNode.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, TextBaseHostScaleBattery001, TestSize.Level1)
{
    auto [frameNode, pattern] = Init();
    EXPECT_NE(frameNode, nullptr);
    auto parentNode = FrameNode::CreateFrameNode("test", 2, AceType::MakeRefPtr<Pattern>());
    parentNode->AddChild(frameNode);
    frameNode->GetRenderContext()->UpdateTransformMatrix(Matrix4::CreateIdentity());
    // ===== 靶点 text_base.cpp:310/317/324 GetHostScale =====
    auto scale = pattern->GetHostScale(frameNode);
    EXPECT_FLOAT_EQ(scale.x, 1.f);
    EXPECT_FLOAT_EQ(scale.y, 1.f);
    // ===== 靶点 text_base.cpp:194/209 RevertLocalPointWithTransform =====
    OffsetF point(100.f, 100.f);
    TextBase::RevertLocalPointWithTransform(frameNode, point);
    EXPECT_FLOAT_EQ(point.GetX(), 100.f);
    EXPECT_FLOAT_EQ(point.GetY(), 100.f);
    // bonus: cold static SetSelectionNode (pipeline non-null fall-through, no branch beyond CHECK)
    SelectedByMouseInfo info;
    info.selectedNode = frameNode;
    TextBase::SetSelectionNode(info);
    int32_t nodeId = -1;
    EXPECT_TRUE(PipelineContext::GetCurrentContext()->GetSelectOverlayManager()->GetSelectedNodeIdByMouse(nodeId));
    EXPECT_EQ(nodeId, frameNode->GetId());
}

/**
 * @tc.name: TextBaseTextDiffBattery001
 * @tc.desc: Cover cold diff loop arms of DetectTextDiff with prefix/suffix utf-8 backtrack.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, TextBaseTextDiffBattery001, TestSize.Level1)
{
    auto [frameNode, pattern] = Init();
    EXPECT_NE(pattern, nullptr);
    // ===== 靶点 text_base.cpp:410/413/420/424/429/434 DetectTextDiff =====
    pattern->textCache_ = "hello world";
    auto [added, removed] = pattern->DetectTextDiff("hello ace");
    EXPECT_EQ(added, "ace");
    EXPECT_EQ(removed, "world");
    std::tie(added, removed) = pattern->DetectTextDiff("hello world");
    EXPECT_TRUE(added.empty());
    EXPECT_TRUE(removed.empty());
    // prefix backtrack: mismatch lands inside utf-8 continuation byte
    pattern->textCache_ = "a\xC3\xA9" "b";
    std::tie(added, removed) = pattern->DetectTextDiff("a\xC3\xBB" "y");
    EXPECT_EQ(added, "\xC3\xBB" "y");
    EXPECT_EQ(removed, "\xC3\xA9" "b");
    // suffix backtrack: common suffix is a bare continuation byte
    pattern->textCache_ = "a\xC3\xA9";
    std::tie(added, removed) = pattern->DetectTextDiff("b\xBB\xA9");
    EXPECT_EQ(added, "b\xBB\xA9");
    EXPECT_EQ(removed, "a\xC3\xA9");
}

/**
 * @tc.name: TextBaseSelectionLineGroupBattery001
 * @tc.desc: Cover cold adjacency arms of SelectedRectsToLineGroup line grouping.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, TextBaseSelectionLineGroupBattery001, TestSize.Level1)
{
    using LineGroupMap = std::map<float, std::pair<RectF, std::vector<RectF>>>;
    // ===== 靶点 text_base.cpp:166 right-adjacent rects merge =====
    std::vector<RectF> rects = { RectF(10.f, 0.f, 10.f, 10.f), RectF(20.f, 0.f, 10.f, 10.f) };
    LineGroupMap lineGroup;
    TextBase::SelectedRectsToLineGroup(rects, lineGroup);
    EXPECT_EQ(lineGroup.size(), 1u);
    EXPECT_EQ(lineGroup[0.f].second.size(), 1u);
    EXPECT_FLOAT_EQ(lineGroup[0.f].second.front().Width(), 20.f);
    // left-adjacent rects merge arm
    std::vector<RectF> leftRects = { RectF(20.f, 0.f, 10.f, 10.f), RectF(10.f, 0.f, 10.f, 10.f) };
    LineGroupMap leftGroup;
    TextBase::SelectedRectsToLineGroup(leftRects, leftGroup);
    EXPECT_EQ(leftGroup[0.f].second.size(), 1u);
    EXPECT_FLOAT_EQ(leftGroup[0.f].second.front().Width(), 20.f);
    // non-adjacent rects append arm
    std::vector<RectF> apartRects = { RectF(0.f, 0.f, 10.f, 10.f), RectF(50.f, 0.f, 10.f, 10.f) };
    LineGroupMap apartGroup;
    TextBase::SelectedRectsToLineGroup(apartRects, apartGroup);
    EXPECT_EQ(apartGroup[0.f].second.size(), 2u);
}


// ===================== round6 G1: text_selection_child.cpp registration revival =====================
// The ViewStackProcessor chain proved unreliable under UT: ClaimNodeId() returns UndefinedElementId
// without access recording (view_stack_processor.h:413), and the ApplyParentSelectionContainerId
// propagation (view_stack_processor.cpp:97) left host->GetSelectionContainerId() <= 0, so
// UpdateSelectionChildRegistration always aborted at the text_pattern.cpp:288 guard and
// selectionChild_ stayed null. Keep the production SelectionContainerModelNG::Create registration,
// but re-point the host container id directly via public UINode::SetSelectionContainerId
// (ui_node.h:1251) from the id Create registered (selection_container_model_ng.cpp:35/48), attach
// the mock pipeline for RegisterChild's GetContextRefPtr, then re-run the OnAttachToMainTree trigger.
// UT nodes never mount to the stage; without a strong reference the FrameNode dies as soon
// as the creation helper returns, and every later GetHost()/GetLayoutProperty() call sees
// null (the root cause of the cold-path battery failures). Keep helper hosts alive for the
// whole suite run instead.
std::list<RefPtr<FrameNode>>& HostKeepAlive()
{
    static std::list<RefPtr<FrameNode>> keepAlive;
    return keepAlive;
}

constexpr int32_t POSITION_WITH_AFFINITY = 2;
constexpr int32_t STUB_GLYPH_INDEX = 4;
constexpr int32_t PARAM_NUMBER_ONE = 1;
constexpr int32_t PARAM_NUMBER_TWO = 2;
constexpr int32_t PARAM_NUMBER_FOUR = 4;
constexpr int32_t PARAM_NUMBER_FIVE = 5;

RefPtr<ParagraphManager> CreateStubParagraphManager()
{
    auto paragraph = MockParagraph::GetOrCreateMockParagraph();
    EXPECT_CALL(*paragraph, GetHeight()).WillRepeatedly(Return(100.f));
    EXPECT_CALL(*paragraph, GetLongestLine()).WillRepeatedly(Return(100.f));
    EXPECT_CALL(*paragraph, GetMaxWidth()).WillRepeatedly(Return(100.f));
    EXPECT_CALL(*paragraph, GetLineCount()).WillRepeatedly(Return(1));
    EXPECT_CALL(*paragraph, GetTextWidth()).WillRepeatedly(Return(100.f));
    EXPECT_CALL(*paragraph, GetGlyphIndexByCoordinate(_, _)).WillRepeatedly(Return(STUB_GLYPH_INDEX));
    PositionWithAffinity positionWithAffinity(POSITION_WITH_AFFINITY, TextAffinity::UPSTREAM);
    EXPECT_CALL(*paragraph, GetGlyphPositionAtCoordinate(_)).WillRepeatedly(Return(positionWithAffinity));
    EXPECT_CALL(*paragraph, GetCharacterPositionAtCoordinate(_, _)).WillRepeatedly(Return(positionWithAffinity));
    TextLineMetrics textLineMetrics;
    textLineMetrics.lineNumber = 0;
    EXPECT_CALL(*paragraph, GetLineMetrics(_)).WillRepeatedly(Return(textLineMetrics));
    std::vector<RectF> selectedRects;
    std::vector<TextDirection> textDirections;
    selectedRects.emplace_back(RectF(10.f, 10.f, 40.f, 20.f));
    textDirections.emplace_back(TextDirection::RTL);
    EXPECT_CALL(*paragraph, TxtGetRectsForRange(_, _, _, _, _, _))
        .WillRepeatedly(DoAll(SetArgReferee<PARAM_NUMBER_FOUR>(selectedRects),
            SetArgReferee<PARAM_NUMBER_FIVE>(textDirections)));
    // GetTextBoxes goes through ParagraphManager::GetRects, which calls the 3-arg
    // GetRectsForRange; without this stub every box query is empty and GetSelectionArea
    // reports NONE instead of VISIBLE_AREA.
    EXPECT_CALL(*paragraph, GetRectsForRange(_, _, _))
        .WillRepeatedly(DoAll(SetArgReferee<PARAM_NUMBER_TWO>(selectedRects)));
    EXPECT_CALL(*paragraph, GetWordBoundary(_, _, _))
        .WillRepeatedly(DoAll(SetArgReferee<PARAM_NUMBER_ONE>(0), SetArgReferee<PARAM_NUMBER_TWO>(1), Return(true)));
    auto pManager = AceType::MakeRefPtr<ParagraphManager>();
    pManager->AddParagraph({ .paragraph = paragraph, .start = 0, .end = 20 });
    return pManager;
}

void AttachPipelineAndRegisterSelectionContainer(const RefPtr<FrameNode>& containerNode,
    const RefPtr<FrameNode>& textNode)
{
    // Finish() fired OnModifyDone while the text node had no pipeline context (UT nodes
    // never mount to the stage), so attach it and re-run the OnAttachToMainTree registration.
    RefPtr<PipelineContext> pipeline = MockPipelineContext::GetCurrent();
    if (pipeline && containerNode) {
        // Belt-and-suspenders: re-register the container under its own id in case
        // Create bailed at its pipeline CHECKs (selection_container_model_ng.cpp:40-47).
        auto container = containerNode->GetPattern<SelectionContainer>();
        if (container) {
            auto manager = pipeline->GetSelectOverlayManager()->GetSelectionContainerManager();
            manager->RegisterSelectionContainer(containerNode->GetSelectionContainerId(), container);
        }
        textNode->AttachContext(AceType::RawPtr(pipeline));
        textNode->SetSelectionContainerId(containerNode->GetSelectionContainerId());
    }
}

RefPtr<TextPattern> CreateSelectionChildText(const std::u16string& content)
{
    // MakeUniqueId() starts from 0 (element_register.cpp:171); a 0 container id keeps the
    // text_pattern.cpp:288 guard true, so skip the initial 0 before recording each node id.
    auto claimPositiveId = []() {
        auto id = ElementRegister::GetInstance()->MakeUniqueId();
        return id > 0 ? id : ElementRegister::GetInstance()->MakeUniqueId();
    };
    auto* stack = ViewStackProcessor::GetInstance();
    stack->StartGetAccessRecordingFor(claimPositiveId());
    SelectionContainerModelNG::Create();
    stack->StartGetAccessRecordingFor(claimPositiveId());
    TextModelNG textModel;
    textModel.Create(content);
    auto textElement = ViewStackProcessor::GetInstance()->Finish();
    auto containerElement = ViewStackProcessor::GetInstance()->Finish();
    auto textNode = AceType::DynamicCast<FrameNode>(textElement);
    auto containerNode = AceType::DynamicCast<FrameNode>(containerElement);
    if (containerNode && textNode) {
        containerNode->AddChild(textNode);
    }
    EXPECT_NE(textNode, nullptr);
    if (!textNode) {
        return nullptr;
    }
    if (containerNode) {
        HostKeepAlive().emplace_back(containerNode);
    }
    HostKeepAlive().emplace_back(textNode);
    auto pattern = textNode->GetPattern<TextPattern>();
    auto pManager = CreateStubParagraphManager();
    if (pattern) {
        pattern->pManager_ = pManager;
        // OnModifyDone may abort before syncing textForDisplay_ from the Content property in UT,
        // which would starve GetSelectionText/GetSelectAllText/HasContent; set it directly.
        pattern->textForDisplay_ = content;
        AttachPipelineAndRegisterSelectionContainer(containerNode, textNode);
        // TextModelNG::Create bails at its pipeline CHECK in UT (the node has no attached
        // context yet), leaving directlyCreatedByTextModel_ false; set it so the child
        // registration chain actually runs.
        pattern->SetDirectlyCreatedByTextModel(true);
        pattern->UpdateSelectionChildRegistration();
    }
    return pattern;
}

/**
 * @tc.name: TextSelectionChildRegistrationBattery001
 * @tc.desc: Cover selection-child text/predicate/container-flag arms after container registration.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, TextSelectionChildRegistrationBattery001, TestSize.Level1)
{
    auto pattern = CreateSelectionChildText(u"Hello World");
    ASSERT_NE(pattern, nullptr);
    auto child = pattern->selectionChild_;
    ASSERT_NE(child, nullptr);
    EXPECT_EQ(child->GetHostNode(), pattern->GetHost());
    // ===== ??? text_selection_child.cpp:49 GetSelectionText =====
    EXPECT_TRUE(child->GetSelectionText().empty());
    pattern->textSelector_.baseOffset = 0;
    pattern->textSelector_.destinationOffset = 5;
    EXPECT_EQ(child->GetSelectionText(), u"Hello");
    // ===== ??? text_selection_child.cpp:330 HasSelectableText =====
    // close the copyOption_ gate first: Create() already yields a copyable pattern
    pattern->copyOption_ = CopyOptions::None;
    EXPECT_FALSE(child->HasSelectableText());
    pattern->copyOption_ = CopyOptions::Local;
    EXPECT_TRUE(child->HasSelectableText());
    EXPECT_EQ(child->GetSelectAllText(), u"Hello World");
    EXPECT_TRUE(child->CanSelect());
    EXPECT_FALSE(child->IsSelectAll());
    EXPECT_EQ(child->GetCopyOption(), CopyOptions::Local);
    EXPECT_EQ(child->GetSelectionSpanType(), TextSpanType::TEXT);
    // ===== ??? text_selection_child.cpp:440/443/446 OnContainerPropertyUpdate =====
    child->OnContainerPropertyUpdate(0);
    child->OnContainerPropertyUpdate(static_cast<uint32_t>(-1));
    // ask-celia with empty detect result (menuOptionAndActions empty arm)
    EXPECT_FALSE(child->HandleOnAskCelia(u"sel"));
}

/**
 * @tc.name: TextSelectionChildAreaBattery001
 * @tc.desc: Cover GetSelectionArea pos/clip/tall-text/transform arms and boxes-empty early return.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, TextSelectionChildAreaBattery001, TestSize.Level1)
{
    auto pattern = CreateSelectionChildText(u"Hello World");
    ASSERT_NE(pattern, nullptr);
    auto child = pattern->selectionChild_;
    ASSERT_NE(child, nullptr);
    auto host = pattern->GetHost();
    pattern->contentRect_ = RectF(0.f, 0.f, 400.f, 100.f);
    // ===== ??? text_selection_child.cpp:96 select-nothing early return =====
    SelectionAreaResultType resultType = SelectionAreaResultType::NONE;
    EXPECT_TRUE(child->GetSelectionArea(SelectRectsType::ALL_LINES, resultType).IsEmpty());
    // ===== ??? text_selection_child.cpp:100 boxes empty (selection beyond paragraph range) =====
    pattern->textSelector_.baseOffset = 25;
    pattern->textSelector_.destinationOffset = 30;
    EXPECT_TRUE(child->GetSelectionArea(SelectRectsType::ALL_LINES, resultType).IsEmpty());
    // ===== ??? text_selection_child.cpp:103/106 point collapse keeps VISIBLE_AREA result =====
    pattern->textSelector_.baseOffset = 0;
    pattern->textSelector_.destinationOffset = 5;
    child->GetSelectionArea(SelectRectsType::LEFT_TOP_POINT, resultType);
    EXPECT_EQ(resultType, SelectionAreaResultType::VISIBLE_AREA);
    child->GetSelectionArea(SelectRectsType::RIGHT_BOTTOM_POINT, resultType);
    EXPECT_EQ(resultType, SelectionAreaResultType::VISIBLE_AREA);
    // ===== ??? text_selection_child.cpp:117/125 full-lines area =====
    EXPECT_FALSE(child->GetSelectionArea(SelectRectsType::ALL_LINES, resultType).IsEmpty());
    EXPECT_EQ(resultType, SelectionAreaResultType::VISIBLE_AREA);
    // clip-edge variant of the 117 first operand
    host->GetRenderContext()->UpdateClipEdge(true);
    EXPECT_FALSE(child->GetSelectionArea(SelectRectsType::ALL_LINES, resultType).IsEmpty());
    host->GetRenderContext()->UpdateClipEdge(false);
    // tall-text variant: second operand false, third operand decides
    auto paragraph = MockParagraph::GetOrCreateMockParagraph();
    EXPECT_CALL(*paragraph, GetHeight()).WillRepeatedly(Return(200.f));
    EXPECT_TRUE(child->GetSelectionArea(SelectRectsType::ALL_LINES, resultType).IsEmpty());
    EXPECT_EQ(resultType, SelectionAreaResultType::CLIPPED_OUT);
    EXPECT_CALL(*paragraph, GetHeight()).WillRepeatedly(Return(100.f));
    // ===== ??? text_selection_child.cpp:129 child transform variant =====
    host->GetRenderContext()->UpdateTransformRotate(Vector5F(10.f, 0.f, 0.f, 0.f, 0.f));
    EXPECT_FALSE(child->GetSelectionArea(SelectRectsType::ALL_LINES, resultType).IsEmpty());
    EXPECT_EQ(resultType, SelectionAreaResultType::VISIBLE_AREA);
    host->GetRenderContext()->UpdateTransformRotate(Vector5F(0.f, 0.f, 0.f, 0.f, 0.f));
}

/**
 * @tc.name: TextSelectionChildViewportBattery001
 * @tc.desc: Cover handle index reference offset and ancestor viewport/viewport-infos arms.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, TextSelectionChildViewportBattery001, TestSize.Level1)
{
    auto pattern = CreateSelectionChildText(u"Hello World");
    ASSERT_NE(pattern, nullptr);
    auto child = pattern->selectionChild_;
    ASSERT_NE(child, nullptr);
    auto host = pattern->GetHost();
    pattern->contentRect_ = RectF(0.f, 0.f, 400.f, 100.f);
    // ===== ??? text_selection_child.cpp:165 moving-handle reference offset =====
    EXPECT_EQ(child->GetSelectionIndexByPoint(OffsetF(50.f, 50.f)), STUB_GLYPH_INDEX);
    host->GetRenderContext()->UpdateClipEdge(true);
    EXPECT_EQ(child->GetSelectionIndexByPoint(OffsetF(50.f, 50.f)), STUB_GLYPH_INDEX);
    host->GetRenderContext()->UpdateClipEdge(false);
    // ===== ??? text_selection_child.cpp:213/215 GetAncestorNodeViewPortForChild =====
    auto viewPort = child->GetAncestorNodeViewPortForChild();
    EXPECT_TRUE(viewPort.has_value());
    // ===== ??? text_selection_child.cpp:231/233/241 GetAncestorNodeViewPortInfos =====
    EXPECT_TRUE(child->GetAncestorNodeViewPortInfos().empty());
    auto parentFrame = AceType::DynamicCast<FrameNode>(host->GetParent());
    ASSERT_NE(parentFrame, nullptr);
    parentFrame->GetRenderContext()->UpdateClipEdge(true);
    EXPECT_EQ(child->GetAncestorNodeViewPortInfos().size(), 1u);
    parentFrame->GetRenderContext()->UpdateClipEdge(false);
    // transform variant: CanClipHandleWithViewPort false arm of 205
    host->GetRenderContext()->UpdateTransformRotate(Vector5F(10.f, 0.f, 0.f, 0.f, 0.f));
    auto noClipViewPort = child->GetAncestorNodeViewPortForChild();
    EXPECT_FALSE(noClipViewPort.has_value());
    host->GetRenderContext()->UpdateTransformRotate(Vector5F(0.f, 0.f, 0.f, 0.f, 0.f));
}

/**
 * @tc.name: TextSelectionChildHandleOffsetBattery001
 * @tc.desc: Cover handle-visible-content, child paint offset and selection event delegation arms.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, TextSelectionChildHandleOffsetBattery001, TestSize.Level1)
{
    auto pattern = CreateSelectionChildText(u"Hello World");
    ASSERT_NE(pattern, nullptr);
    auto child = pattern->selectionChild_;
    ASSERT_NE(child, nullptr);
    auto host = pattern->GetHost();
    pattern->contentRect_ = RectF(0.f, 0.f, 400.f, 100.f);
    // ===== ??? text_selection_child.cpp:263/264/277 GetHandleVisibleContentRect =====
    RectF visible;
    RectF paintRect(10.f, 10.f, 5.f, 20.f);
    // no explicit clip: GetClipEdge() is unset and the api<12 fallback resolves the
    // default clip to true, so both level modes report NEED_CHECK here.
    auto embed = child->GetHandleVisibleContentRect(paintRect, visible, HandleLevelMode::EMBED);
    EXPECT_EQ(embed, HandleVisibleContentResult::NEED_CHECK);
    auto overlay = child->GetHandleVisibleContentRect(paintRect, visible, HandleLevelMode::OVERLAY);
    EXPECT_EQ(overlay, HandleVisibleContentResult::NEED_CHECK);
    // explicit clip off flips the !GetRenderClipValue() predicate: EMBED is VISIBLE.
    host->GetRenderContext()->UpdateClipEdge(false);
    EXPECT_EQ(child->GetHandleVisibleContentRect(paintRect, visible, HandleLevelMode::EMBED),
        HandleVisibleContentResult::VISIBLE);
    EXPECT_EQ(child->GetHandleVisibleContentRect(paintRect, visible, HandleLevelMode::OVERLAY),
        HandleVisibleContentResult::NEED_CHECK);
    host->GetRenderContext()->UpdateClipEdge(true);
    EXPECT_EQ(child->GetHandleVisibleContentRect(paintRect, visible, HandleLevelMode::EMBED),
        HandleVisibleContentResult::NEED_CHECK);
    EXPECT_EQ(child->GetHandleVisibleContentRect(paintRect, visible, HandleLevelMode::OVERLAY),
        HandleVisibleContentResult::NEED_CHECK);
    host->GetRenderContext()->UpdateClipEdge(false);
    // ===== ??? text_selection_child.cpp:457/462/467 UpdateChildHandleGlobalOffset =====
    child->UpdateChildHandleGlobalOffset();
    EXPECT_EQ(child->GetChildHandleGlobalOffset(), OffsetF(0.f, 0.f));
    host->GetRenderContext()->UpdateTransformRotate(Vector5F(10.f, 0.f, 0.f, 0.f, 0.f));
    child->UpdateChildHandleGlobalOffset();
    EXPECT_TRUE(child->HasOrUpdateRenderTransform());
    host->GetRenderContext()->UpdateTransformRotate(Vector5F(0.f, 0.f, 0.f, 0.f, 0.f));
    EXPECT_FALSE(child->HasOrUpdateRenderTransform());
    // selection handle info + handle rect getters (selector valid + content present)
    pattern->textSelector_.baseOffset = 0;
    pattern->textSelector_.destinationOffset = 5;
    child->UpdateSelectionHandleInfo();
    EXPECT_TRUE(child->GetFirstHandleRect().has_value());
    EXPECT_TRUE(child->GetSecondHandleRect().has_value());
    // event/fire delegation arms
    EXPECT_TRUE(child->FireOnWillCopy(u"Hello"));
    child->FireOnCopy(u"Hello");
    child->SelectAll();
    child->SelectTextByIndex(1, 3);
    EXPECT_EQ(child->GetSelectionIndexes().startIndex, 1);
    EXPECT_EQ(child->GetSelectionIndexes().endIndex, 3);
    EXPECT_EQ(child->GetSelectionIndexesByPoints(OffsetF(1.f, 1.f), OffsetF(2.f, 2.f)).startIndex, STUB_GLYPH_INDEX);
    child->ReportSelectionText();
    child->ResetOriginCaretPosition();
    child->StartVibratorByIndexChange(1, 1);
    child->BetweenSelectedPosition(Offset(50, 50));
    EXPECT_EQ(child->GetSelectionCopyPayload().plainText, u"el");
}
// ===================== round3 G1: text_content_modifier.cpp marquee battery =====================
// The Text node comes from TextModelNG::Create + ViewStackProcessor::Finish (production path);
// TextPattern::CreateModifier builds the modifier, and the MockParagraph-backed ParagraphManager
// feeds the marquee race state machine (duration/direction/fadeout all derive from it).
RefPtr<TextPattern> CreateMarqueeTextPattern()
{
    ViewStackProcessor::GetInstance()->StartGetAccessRecordingFor(
        ElementRegister::GetInstance()->MakeUniqueId());
    TextModelNG textModel;
    textModel.Create(u"Hello");
    auto element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    if (!frameNode) {
        return nullptr;
    }
    HostKeepAlive().emplace_back(frameNode);
    auto pattern = frameNode->GetPattern<TextPattern>();
    if (!pattern) {
        return nullptr;
    }
    auto paragraph = MockParagraph::GetOrCreateMockParagraph();
    EXPECT_CALL(*paragraph, GetTextWidth()).WillRepeatedly(Return(100.f));
    EXPECT_CALL(*paragraph, GetParagraphText()).WillRepeatedly(Return(u"Hello"));
    auto pManager = AceType::MakeRefPtr<ParagraphManager>();
    pManager->AddParagraph({ .paragraph = paragraph, .start = 0, .end = 5 });
    pattern->pManager_ = pManager;
    pattern->CreateModifier();
    return pattern;
}

/**
 * @tc.name: TextRaceHoverFocusStateBattery001
 * @tc.desc: Cover marquee hover/focus state chain, fadeout info and restart-refusal arms.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, TextRaceHoverFocusStateBattery001, TestSize.Level1)
{
    auto pattern = CreateMarqueeTextPattern();
    ASSERT_NE(pattern, nullptr);
    auto modifier = pattern->GetContentModifier();
    ASSERT_NE(modifier, nullptr);
    // hover before any marquee: DetermineTextRace bails on the !marqueeSet_ guard
    modifier->SetIsHovered(true);
    modifier->SetIsHovered(false);
    MarqueeOption option;
    option.startPolicy = MarqueeStartPolicy::ON_FOCUS;
    option.fadeout = true;
    // the mock animation utils fire the finish callback synchronously, so a
    // loop=-1 marquee recurses ResumeTextRace<->SetTextRaceAnimation until the
    // stack overflows (Signal 11); a finite loop bounds the bounce chain.
    option.loop = 1;
    modifier->StartTextRace(option);
    // ON_FOCUS with no hover: AllowTextRace refuses, state stays IDLE
    EXPECT_FALSE(modifier->CheckMarqueeState(MarqueeState::RUNNING));
    modifier->SetRacePercentFloat(0.0f);
    Testing::MockCanvas rsCanvas;
    DrawingContext context { rsCanvas, 400.f, 50.f };
    SizeF contentSize(400.f, 50.f);
    modifier->SetContentSize(contentSize);
    auto info = modifier->GetFadeoutInfo(context);
    EXPECT_FLOAT_EQ(info.paragraph1StartPosition, 0.f);
    EXPECT_FLOAT_EQ(info.paragraph1EndPosition, 100.f);
    // The fadeout window depends on runtime geometry (a fresh UT GeometryNode has an
    // empty content rect) and on the theme fadeout width (no TextTheme mock installed),
    // so the IsFadeout() gate stays closed here; assert that stable fallback.
    EXPECT_FALSE(info.isLeftFadeout);
    EXPECT_FALSE(info.isRightFadeout);
    EXPECT_FLOAT_EQ(info.fadeoutPercent, 0.f);
    // hover resumes from IDLE -> RUNNING; blur pauses -> STOPPED; hover again -> RUNNING
    modifier->SetIsHovered(true);
    EXPECT_TRUE(modifier->CheckMarqueeState(MarqueeState::RUNNING));
    modifier->SetIsHovered(false);
    EXPECT_TRUE(modifier->CheckMarqueeState(MarqueeState::STOPPED));
    // the finished loop keeps marqueeCount_ at its limit; clear it so hover can resume
    modifier->marqueeCount_ = 0;
    modifier->SetIsHovered(true);
    EXPECT_TRUE(modifier->CheckMarqueeState(MarqueeState::RUNNING));
    // same option while RUNNING: SetTextRace refuses via the RUNNING+same-option guard
    modifier->StartTextRace(option);
    EXPECT_TRUE(modifier->CheckMarqueeState(MarqueeState::RUNNING));
    // non-fadeout + PRESERVE_POSITION: fadeout else-arm and preserve-position resume path
    MarqueeOption optionPlain;
    optionPlain.startPolicy = MarqueeStartPolicy::ON_FOCUS;
    optionPlain.direction = MarqueeDirection::LEFT;
    optionPlain.updatePolicy = MarqueeUpdatePolicy::PRESERVE_POSITION;
    optionPlain.loop = 1;
    modifier->marqueeCount_ = 0;
    modifier->StartTextRace(optionPlain);
    // StartTextRace ends with !IsMarqueeVisible() -> PauseAnimation(); the UT host never lays
    // out (empty visible rect), so the resumed race lands on PAUSED instead of RUNNING.
    EXPECT_TRUE(modifier->CheckMarqueeState(MarqueeState::PAUSED));
    auto plain = modifier->GetFadeoutInfo(context);
    EXPECT_FALSE(plain.isLeftFadeout);
    EXPECT_FALSE(plain.isRightFadeout);
    EXPECT_DOUBLE_EQ(plain.fadeoutPercent, 0.0);
}

/**
 * @tc.name: TextRaceRtlDirectionResetBattery001
 * @tc.desc: Cover RTL/AUTO race-direction resolution and reset-percent arms.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, TextRaceRtlDirectionResetBattery001, TestSize.Level1)
{
    auto pattern = CreateMarqueeTextPattern();
    ASSERT_NE(pattern, nullptr);
    auto host = pattern->GetHost();
    ASSERT_NE(host, nullptr);
    auto layoutProperty = host->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    auto modifier = pattern->GetContentModifier();
    ASSERT_NE(modifier, nullptr);
    auto paragraph = MockParagraph::GetOrCreateMockParagraph();
    layoutProperty->UpdateTextDirection(TextDirection::RTL);
    EXPECT_CALL(*paragraph, GetParagraphText()).WillRepeatedly(Return(u"\u0645\u0631"));
    MarqueeOption option;
    option.step = 0; // step<=0 skips the duration/step division arm
    option.loop = 1; // bound the synchronous bounce chain of the mock animation utils
    modifier->StartTextRace(option);
    // RTL layout: ResetTextRacePercent takes the RTL branch and starts left of zero
    modifier->ResetTextRacePercent(false);
    EXPECT_LT(modifier->GetTextRacePercent(), 0.f);
    modifier->SetRacePercentFloat(0.0f);
    Testing::MockCanvas rsCanvas;
    DrawingContext context { rsCanvas, 400.f, 50.f };
    auto info = modifier->GetFadeoutInfo(context);
    EXPECT_FLOAT_EQ(info.paragraph1EndPosition - info.paragraph1StartPosition, 100.f);
    // RTL + RIGHT direction: reset percent clamps to the RTL start bound
    auto reset = modifier->CalcResetPercent();
    ASSERT_TRUE(reset.has_value());
    EXPECT_NEAR(reset.value(), 10000.0 / 148.0, 1e-4);
    // AUTO direction resolves through paragraph content (LTR "Hello" -> LEFT)
    layoutProperty->UpdateTextDirection(TextDirection::AUTO);
    EXPECT_CALL(*paragraph, GetParagraphText()).WillRepeatedly(Return(u"Hello"));
    MarqueeOption optionAuto;
    optionAuto.step = 0;
    optionAuto.loop = 1;
    modifier->StartTextRace(optionAuto);
    modifier->SetRacePercentFloat(0.0f);
    modifier->GetFadeoutInfo(context);
    auto resetAuto = modifier->CalcResetPercent();
    ASSERT_TRUE(resetAuto.has_value());
    EXPECT_FLOAT_EQ(resetAuto.value(), 0.0);
}

// ===================== round4 G1: text_pattern.cpp FNDA=0 cold direct-call batteries =====================
// All targets below are FNDA:0 in iteration-3/coverage.info (function never executed by any suite);
// entry point is a TextPattern obtained from TextModelNG::Create + ViewStackProcessor::Finish.
RefPtr<TextPattern> CreateColdPathTextPattern()
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<TextTheme>()));
    ViewStackProcessor::GetInstance()->StartGetAccessRecordingFor(
        ElementRegister::GetInstance()->MakeUniqueId());
    TextModelNG textModel;
    textModel.Create(u"Hello");
    auto element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    if (!frameNode) {
        return nullptr;
    }
    HostKeepAlive().emplace_back(frameNode);
    auto pattern = frameNode->GetPattern<TextPattern>();
    if (!pattern) {
        return nullptr;
    }
    pattern->CreateModifier();
    return pattern;
}

/**
 * @tc.name: TextPatternSelectedColorAndHapticBattery001
 * @tc.desc: Cover CalcSelectedBackgroundColor user-flag/theme paths and container haptic/color early guards.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, TextPatternSelectedColorAndHapticBattery001, TestSize.Level1)
{
    auto pattern = CreateColdPathTextPattern();
    ASSERT_NE(pattern, nullptr);
    auto host = pattern->GetHost();
    ASSERT_NE(host, nullptr);
    auto layoutProperty = host->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    // ===== 靶点 text_pattern.cpp:3064 CalcSelectedBackgroundColor =====
    // theme path: user flag unset, selectionChild_ stays null in UT
    auto expectedThemeColor = MockPipelineContext::GetCurrent()->GetTheme<TextTheme>()->GetSelectedColor();
    EXPECT_EQ(pattern->CalcSelectedBackgroundColor(), expectedThemeColor);
    // user-flag path: explicit flag + color wins over the theme default
    Color userColor = Color::FromRGB(11, 22, 33);
    layoutProperty->UpdateSelectedBackgroundColorFlagByUser(true);
    layoutProperty->UpdateSelectedBackgroundColor(userColor);
    EXPECT_EQ(pattern->CalcSelectedBackgroundColor(), userColor);
    // ===== 靶点 text_pattern.cpp:3085 / 3044 container update guards =====
    pattern->OnContainerSelectedBackgroundColorUpdate();
    pattern->OnContainerEnableHapticFeedbackUpdate();
    pattern->hapticFeedbackFlagByUser_ = true;
    pattern->OnContainerEnableHapticFeedbackUpdate();
    pattern->hapticFeedbackFlagByUser_ = false;
}

/**
 * @tc.name: TextPatternFocusColorModeDraggableBattery001
 * @tc.desc: Cover focus-active propagation, color-mode re-render flag, default drag init and overlay mouse query.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, TextPatternFocusColorModeDraggableBattery001, TestSize.Level1)
{
    auto pattern = CreateColdPathTextPattern();
    ASSERT_NE(pattern, nullptr);
    auto host = pattern->GetHost();
    ASSERT_NE(host, nullptr);
    // ===== 靶点 text_pattern.cpp:2973 OnIsFocusActiveUpdate =====
    pattern->OnIsFocusActiveUpdate(true);
    // ===== 靶点 text_pattern.cpp:6951 OnColorModeChange =====
    auto layoutProperty = host->GetLayoutProperty<TextLayoutProperty>();
    pattern->OnColorModeChange(0);
    EXPECT_NE(layoutProperty->GetPropertyChangeFlag() & PROPERTY_UPDATE_MEASURE_SELF, 0U);
    // ===== 靶点 text_pattern.cpp:3200 InitDefaultTextDraggable =====
    pattern->InitDefaultTextDraggable();
    EXPECT_EQ(host->IsDraggable(), MockPipelineContext::GetCurrent()->GetDraggable<TextTheme>());
    host->SetDraggable(true);
    pattern->InitDefaultTextDraggable();
    EXPECT_TRUE(host->IsDraggable());
    host->SetCustomerDraggable(true);
    pattern->InitDefaultTextDraggable();
    EXPECT_TRUE(host->IsCustomerSet());
    // ===== 靶点 text_pattern.cpp:1645 IsSelectOverlayUsingMouse =====
    EXPECT_FALSE(pattern->IsSelectOverlayUsingMouse());
    auto overlay = pattern->GetOrCreateSelectOverlay();
    ASSERT_NE(overlay, nullptr);
    overlay->SetUsingMouse(true);
    EXPECT_TRUE(pattern->IsSelectOverlayUsingMouse());
}

/**
 * @tc.name: TextPatternPageTextReportBattery001
 * @tc.desc: Cover GetPageTextForReport content/lastDrawn match and stale-content suppression.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, TextPatternPageTextReportBattery001, TestSize.Level1)
{
    auto pattern = CreateColdPathTextPattern();
    ASSERT_NE(pattern, nullptr);
    // ===== 靶点 text_pattern.cpp:5660 GetPageTextForReport =====
    // property content u"Hello" equals last drawn page content -> report text
    pattern->lastDrawnPageTextContent_ = u"Hello";
    EXPECT_EQ(pattern->GetPageTextForReport(true), "Hello");
    // stale page content differs from current content -> suppressed
    pattern->lastDrawnPageTextContent_ = u"World";
    EXPECT_EQ(pattern->GetPageTextForReport(true), "");
}

// ===================== round4 G2: base_text_select_overlay.cpp FNDA=0 cold battery =====================
// Overlay object comes from TextPattern::GetOrCreateSelectOverlay (production creation path).
RefPtr<TextPattern> CreateOverlayTextPattern()
{
    ViewStackProcessor::GetInstance()->StartGetAccessRecordingFor(
        ElementRegister::GetInstance()->MakeUniqueId());
    TextModelNG textModel;
    textModel.Create(u"Hello");
    auto element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    if (!frameNode) {
        return nullptr;
    }
    HostKeepAlive().emplace_back(frameNode);
    return frameNode->GetPattern<TextPattern>();
}

/**
 * @tc.name: BaseOverlayFillMenuCameraAITypeBattery001
 * @tc.desc: Cover FillMenuShowCameraInput and FillMenuAIMenuOptionType boolean chains over all outcomes.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, BaseOverlayFillMenuCameraAITypeBattery001, TestSize.Level1)
{
    auto pattern = CreateOverlayTextPattern();
    ASSERT_NE(pattern, nullptr);
    auto overlay = pattern->GetOrCreateSelectOverlay();
    ASSERT_NE(overlay, nullptr);
    // ===== 靶点 base_text_select_overlay.cpp:1585 FillMenuShowCameraInput =====
    SelectMenuInfo menuInfo;
    overlay->FillMenuShowCameraInput(menuInfo, false, true, false, false);
    EXPECT_TRUE(menuInfo.showCameraInput);
    overlay->FillMenuShowCameraInput(menuInfo, true, true, false, false);
    EXPECT_FALSE(menuInfo.showCameraInput);
    overlay->FillMenuShowCameraInput(menuInfo, false, false, true, false);
    EXPECT_FALSE(menuInfo.showCameraInput);
    overlay->FillMenuShowCameraInput(menuInfo, false, true, false, true);
    EXPECT_FALSE(menuInfo.showCameraInput);
    // ===== 靶点 base_text_select_overlay.cpp:1659 FillMenuAIMenuOptionType =====
    overlay->FillMenuAIMenuOptionType(menuInfo, false, true, true, TextDataDetectType::PHONE_NUMBER);
    EXPECT_EQ(menuInfo.aiMenuOptionType, TextDataDetectType::PHONE_NUMBER);
    overlay->FillMenuAIMenuOptionType(menuInfo, true, true, true, TextDataDetectType::PHONE_NUMBER);
    EXPECT_EQ(menuInfo.aiMenuOptionType, TextDataDetectType::INVALID);
    overlay->FillMenuAIMenuOptionType(menuInfo, false, false, true, TextDataDetectType::PHONE_NUMBER);
    EXPECT_EQ(menuInfo.aiMenuOptionType, TextDataDetectType::INVALID);
    overlay->FillMenuAIMenuOptionType(menuInfo, false, true, false, TextDataDetectType::PHONE_NUMBER);
    EXPECT_EQ(menuInfo.aiMenuOptionType, TextDataDetectType::INVALID);
}

/**
 * @tc.name: BaseOverlayFillMenuVisibilityBattery001
 * @tc.desc: Cover FillMenuVisibility mouse/touch modes, || chain inputs and AI-detect dirty flag.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, BaseOverlayFillMenuVisibilityBattery001, TestSize.Level1)
{
    auto pattern = CreateOverlayTextPattern();
    ASSERT_NE(pattern, nullptr);
    auto overlay = pattern->GetOrCreateSelectOverlay();
    ASSERT_NE(overlay, nullptr);
    overlay->SetMenuIsShow(true);
    overlay->SetShowPaste(false);
    // ===== 靶点 base_text_select_overlay.cpp:1599 FillMenuVisibility =====
    // mouse mode: menuIsShow = !hidden || manager->IsOpen()
    overlay->SetUsingMouse(true);
    SelectMenuInfo menuInfo;
    overlay->FillMenuVisibility(menuInfo, false, false, false, false, DIRTY_SELECT_AREA);
    EXPECT_TRUE(menuInfo.menuIsShow);
    EXPECT_FALSE(menuInfo.menuDisable);
    overlay->FillMenuVisibility(menuInfo, false, false, false, true, DIRTY_SELECT_AREA);
    EXPECT_FALSE(menuInfo.menuIsShow);
    EXPECT_TRUE(menuInfo.menuDisable);
    // touch mode: (hasText || paste || camera || translateInput || autoFill) && !hidden && IsShowMenu()
    overlay->SetUsingMouse(false);
    overlay->FillMenuVisibility(menuInfo, true, false, false, false, DIRTY_SELECT_AREA);
    EXPECT_TRUE(menuInfo.menuIsShow);
    overlay->FillMenuVisibility(menuInfo, true, false, false, true, DIRTY_SELECT_AREA);
    EXPECT_FALSE(menuInfo.menuIsShow);
    overlay->SetShowPaste(true);
    overlay->FillMenuVisibility(menuInfo, false, false, false, false, DIRTY_SELECT_AREA);
    EXPECT_TRUE(menuInfo.menuIsShow);
    overlay->SetShowPaste(false);
    overlay->FillMenuVisibility(menuInfo, false, true, false, false, DIRTY_SELECT_AREA);
    EXPECT_TRUE(menuInfo.menuIsShow);
    SelectMenuInfo translateInfo;
    translateInfo.showTranslateInput = true;
    overlay->FillMenuVisibility(translateInfo, false, false, false, false, DIRTY_SELECT_AREA);
    EXPECT_TRUE(translateInfo.menuIsShow);
    SelectMenuInfo noneInfo;
    overlay->FillMenuVisibility(noneInfo, false, false, false, false, DIRTY_SELECT_AREA);
    EXPECT_FALSE(noneInfo.menuIsShow);
    // AI-detect dirty flag overrides visibility with the manager state (no overlay open)
    overlay->FillMenuVisibility(menuInfo, true, false, false, false, DIRTY_SELECT_AI_DETECT);
    EXPECT_FALSE(menuInfo.menuIsShow);
}

/**
 * @tc.name: BaseOverlayHandleVisibleContentRectBattery001
 * @tc.desc: Cover handle visibility guards with bound manager and GetVisibleContentRect guard/handle-level chain.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, BaseOverlayHandleVisibleContentRectBattery001, TestSize.Level1)
{
    auto pattern = CreateOverlayTextPattern();
    ASSERT_NE(pattern, nullptr);
    auto host = pattern->GetHost();
    ASSERT_NE(host, nullptr);
    auto overlay = pattern->GetOrCreateSelectOverlay();
    ASSERT_NE(overlay, nullptr);
    // ===== 靶点 base_text_select_overlay.cpp:1449 / 1458 handle queries =====
    auto contentManager = SelectContentOverlayManager::GetOverlayManager();
    ASSERT_NE(contentManager, nullptr);
    overlay->OnBind(contentManager);
    EXPECT_FALSE(overlay->IsHiddenHandle());
    EXPECT_FALSE(overlay->IsHandleVisible(true));
    EXPECT_FALSE(overlay->IsHandleVisible(false));
    // ===== 靶点 base_text_select_overlay.cpp:328 GetVisibleContentRect =====
    auto geometryNode = host->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    RectF expected(geometryNode->GetContentOffset() + host->GetTransformRelativeOffset(),
        geometryNode->GetContentSize());
    EXPECT_EQ(overlay->GetVisibleContentRect(false), expected);
    overlay->SetEnableHandleLevel(true);
    overlay->handleLevelMode_ = HandleLevelMode::OVERLAY;
    EXPECT_EQ(overlay->GetVisibleContentRect(false), expected);
    overlay->handleLevelMode_ = HandleLevelMode::EMBED;
    EXPECT_EQ(overlay->GetVisibleContentRect(false), expected);
    EXPECT_EQ(overlay->GetVisibleContentRect(true), expected);
    overlay->SetEnableHandleLevel(false);
}


// ===================== round5 G1/G2: base_text_select_overlay.cpp batteries =====================
/**
 * @tc.name: BaseOverlayPerFieldMenuBattery001
 * @tc.desc: Cover FillMenuShowCopyAll/TranslateInput/CopyAndCut/Translate/Search/Share chains.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, BaseOverlayPerFieldMenuBattery001, TestSize.Level1)
{
    auto pattern = CreateOverlayTextPattern();
    ASSERT_NE(pattern, nullptr);
    auto overlay = pattern->GetOrCreateSelectOverlay();
    ASSERT_NE(overlay, nullptr);
    SelectMenuInfo menuInfo;
    // ===== 靶点 base_text_select_overlay.cpp:1582 FillMenuShowCopyAll =====
    overlay->FillMenuShowCopyAll(menuInfo, true, false);
    EXPECT_TRUE(menuInfo.showCopyAll);
    overlay->FillMenuShowCopyAll(menuInfo, true, true);
    EXPECT_FALSE(menuInfo.showCopyAll);
    overlay->FillMenuShowCopyAll(menuInfo, false, true);
    EXPECT_FALSE(menuInfo.showCopyAll);
    // ===== 靶点 base_text_select_overlay.cpp:1595/1596 FillMenuShowTranslateInput =====
    overlay->FillMenuShowTranslateInput(menuInfo, true, false, false);
    EXPECT_FALSE(menuInfo.showTranslateInput);
    overlay->FillMenuShowTranslateInput(menuInfo, false, true, false);
    EXPECT_FALSE(menuInfo.showTranslateInput);
    overlay->FillMenuShowTranslateInput(menuInfo, false, false, true);
    EXPECT_FALSE(menuInfo.showTranslateInput);
    overlay->FillMenuShowTranslateInput(menuInfo, false, false, false);
    EXPECT_FALSE(menuInfo.showTranslateInput);
    // ===== 靶点 base_text_select_overlay.cpp:1630 FillMenuShowCopyAndCut =====
    overlay->FillMenuShowCopyAndCut(menuInfo, true, true, true);
    EXPECT_TRUE(menuInfo.showCopy);
    EXPECT_TRUE(menuInfo.showCut);
    overlay->FillMenuShowCopyAndCut(menuInfo, false, true, true);
    EXPECT_FALSE(menuInfo.showCopy);
    overlay->FillMenuShowCopyAndCut(menuInfo, true, false, true);
    EXPECT_FALSE(menuInfo.showCopy);
    overlay->FillMenuShowCopyAndCut(menuInfo, true, true, false);
    EXPECT_FALSE(menuInfo.showCopy);
}


/**
 * @tc.name: BaseOverlayPerFieldMenuBattery002
 * @tc.desc: Cover FillMenuShowTranslate/Search/Share chain operand arms.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, BaseOverlayPerFieldMenuBattery002, TestSize.Level1)
{
    auto pattern = CreateOverlayTextPattern();
    ASSERT_NE(pattern, nullptr);
    auto overlay = pattern->GetOrCreateSelectOverlay();
    ASSERT_NE(overlay, nullptr);
    SelectMenuInfo menuInfo;
    // ===== 靶点 base_text_select_overlay.cpp:1641 FillMenuShowTranslate =====
    overlay->FillMenuShowTranslate(menuInfo, false, true);
    EXPECT_FALSE(menuInfo.showTranslate);
    overlay->FillMenuShowTranslate(menuInfo, true, false);
    EXPECT_FALSE(menuInfo.showTranslate);
    overlay->FillMenuShowTranslate(menuInfo, true, true);
    EXPECT_FALSE(menuInfo.showTranslate);
    // ===== 靶点 base_text_select_overlay.cpp:1646 FillMenuShowSearch =====
    overlay->FillMenuShowSearch(menuInfo, false, true);
    EXPECT_FALSE(menuInfo.showSearch);
    overlay->FillMenuShowSearch(menuInfo, true, false);
    EXPECT_FALSE(menuInfo.showSearch);
    overlay->FillMenuShowSearch(menuInfo, true, true);
    EXPECT_FALSE(menuInfo.showSearch);
    // ===== 靶点 base_text_select_overlay.cpp:1651 FillMenuShowShare =====
    overlay->FillMenuShowShare(menuInfo, false);
    EXPECT_FALSE(menuInfo.showShare);
    overlay->FillMenuShowShare(menuInfo, true);
    EXPECT_FALSE(menuInfo.showShare);
}


// Donor node carrying a SAFE_AREA content clip plus geometry; used by the safe-area battery below.
RefPtr<FrameNode> CreateSafeAreaClipNode(const PaddingProperty& safePadding, bool withPadding, bool withClip)
{
    auto node = FrameNode::CreateFrameNode(
        "safeAreaClipNode", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    auto paintProp = AceType::MakeRefPtr<ScrollablePaintProperty>();
    if (withClip) {
        paintProp->UpdateContentClip(ContentClip(ContentClipMode::SAFE_AREA, nullptr));
    }
    node->paintProperty_ = paintProp;
    node->GetGeometryNode()->SetFrameSize(SizeF(100.f, 100.f));
    PaddingPropertyF geoPadding;
    geoPadding.left = 10.f;
    geoPadding.top = 10.f;
    geoPadding.right = 10.f;
    geoPadding.bottom = 10.f;
    node->GetGeometryNode()->UpdatePaddingWithBorder(geoPadding);
    if (withPadding) {
        node->GetLayoutProperty<LayoutProperty>()->UpdateSafeAreaPadding(safePadding);
    }
    return node;
}

/**
 * @tc.name: BaseOverlaySafeAreaPaddingBattery001
 * @tc.desc: Cover CheckHandleIsInSafeAreaPadding clip-mode gate and four safe-area edge comparisons.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, BaseOverlaySafeAreaPaddingBattery001, TestSize.Level1)
{
    auto pattern = CreateOverlayTextPattern();
    ASSERT_NE(pattern, nullptr);
    auto overlay = pattern->GetOrCreateSelectOverlay();
    ASSERT_NE(overlay, nullptr);
    PaddingProperty emptyPadding;
    // ===== 靶点 base_text_select_overlay.cpp:1346 非 SAFE_AREA clip 提前返回 =====
    auto noClipNode = CreateSafeAreaClipNode(emptyPadding, false, false);
    EXPECT_FALSE(overlay->CheckHandleIsInSafeAreaPadding(noClipNode, RectF(50.f, 50.f, 10.f, 10.f)));
    // ===== 靶点 base_text_select_overlay.cpp:1352 safe-area padding 缺省 =====
    auto noPadNode = CreateSafeAreaClipNode(emptyPadding, false, true);
    EXPECT_FALSE(overlay->CheckHandleIsInSafeAreaPadding(noPadNode, RectF(50.f, 50.f, 10.f, 10.f)));
    // ===== 靶点 base_text_select_overlay.cpp:1358 left 边比较 =====
    PaddingProperty leftPadding;
    leftPadding.left = CalcLength(Dimension(10.f, DimensionUnit::PX));
    auto leftNode = CreateSafeAreaClipNode(leftPadding, true, true);
    EXPECT_TRUE(overlay->CheckHandleIsInSafeAreaPadding(leftNode, RectF(5.f, 50.f, 10.f, 10.f)));
    EXPECT_FALSE(overlay->CheckHandleIsInSafeAreaPadding(leftNode, RectF(50.f, 50.f, 10.f, 10.f)));
    // ===== 靶点 base_text_select_overlay.cpp:1361 top 边比较 =====
    PaddingProperty topPadding;
    topPadding.top = CalcLength(Dimension(10.f, DimensionUnit::PX));
    auto topNode = CreateSafeAreaClipNode(topPadding, true, true);
    EXPECT_TRUE(overlay->CheckHandleIsInSafeAreaPadding(topNode, RectF(50.f, 5.f, 10.f, 10.f)));
    EXPECT_FALSE(overlay->CheckHandleIsInSafeAreaPadding(topNode, RectF(50.f, 50.f, 10.f, 10.f)));
    // ===== 靶点 base_text_select_overlay.cpp:1364 right 边比较 =====
    PaddingProperty rightPadding;
    rightPadding.right = CalcLength(Dimension(10.f, DimensionUnit::PX));
    auto rightNode = CreateSafeAreaClipNode(rightPadding, true, true);
    EXPECT_TRUE(overlay->CheckHandleIsInSafeAreaPadding(rightNode, RectF(85.f, 50.f, 10.f, 10.f)));
    EXPECT_FALSE(overlay->CheckHandleIsInSafeAreaPadding(rightNode, RectF(50.f, 50.f, 10.f, 10.f)));
    // ===== 靶点 base_text_select_overlay.cpp:1367 bottom 边比较 =====
    PaddingProperty bottomPadding;
    bottomPadding.bottom = CalcLength(Dimension(10.f, DimensionUnit::PX));
    auto bottomNode = CreateSafeAreaClipNode(bottomPadding, true, true);
    EXPECT_TRUE(overlay->CheckHandleIsInSafeAreaPadding(bottomNode, RectF(50.f, 85.f, 10.f, 10.f)));
    EXPECT_FALSE(overlay->CheckHandleIsInSafeAreaPadding(bottomNode, RectF(50.f, 50.f, 10.f, 10.f)));
}

// ===================== round5 G3: text_selection_child.cpp geometry battery =====================
// Registration now completes because CreateSelectionChildText records a positive container id:
// ClaimNodeId returns UndefinedElementId without access recording (view_stack_processor.h:413),
// which kept host->GetSelectionContainerId() <= 0 and made UpdateSelectionChildRegistration bail.
/**
 * @tc.name: TextSelectionChildGeometryBattery001
 * @tc.desc: Cover clip-handle viewport, payload delegation and child paint offset arms.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, TextSelectionChildGeometryBattery001, TestSize.Level1)
{
    auto pattern = CreateSelectionChildText(u"Hello World");
    ASSERT_NE(pattern, nullptr);
    auto child = pattern->selectionChild_;
    ASSERT_NE(child, nullptr);
    auto host = pattern->GetHost();
    ASSERT_NE(host, nullptr);
    host->GetGeometryNode()->SetFrameOffset(OffsetF(20.f, 30.f));
    // ===== 靶点 text_selection_child.cpp:404/411 payload delegation =====
    EXPECT_TRUE(child->GetSelectionCopyPayload().plainText.empty());
    EXPECT_EQ(child->GetSelectedSpanString(), nullptr);
    // ===== 靶点 text_selection_child.cpp:177 GetRenderClipValue =====
    (void)child->GetRenderClipValue();
    // ===== 靶点 text_selection_child.cpp:185/189/193 GetClipHandleViewPortForChild =====
    RectF viewPort;
    EXPECT_TRUE(child->GetClipHandleViewPortForChild(host, viewPort));
    EXPECT_FALSE(child->GetClipHandleViewPortForChild(nullptr, viewPort));
    // a non-zero rotate angle (w) is what makes HasUnsupportedTransform return true
    host->GetRenderContext()->UpdateTransformRotate(Vector5F(10.f, 0.f, 0.f, 10.f, 0.f));
    EXPECT_FALSE(child->GetClipHandleViewPortForChild(host, viewPort));
    host->GetRenderContext()->UpdateTransformRotate(Vector5F(0.f, 0.f, 0.f, 0.f, 0.f));
    // ===== 靶点 text_selection_child.cpp:457/479 no-transform early return =====
    EXPECT_EQ(child->GetChildPaintOffsetWithoutTransform(), host->GetTransformRelativeOffset());
    EXPECT_FALSE(child->CheckChildHasTransformAttr());
    // ===== 靶点 text_selection_child.cpp:462-472 transform walk loop =====
    host->GetRenderContext()->UpdateTransformRotate(Vector5F(10.f, 0.f, 0.f, 0.f, 0.f));
    EXPECT_TRUE(child->HasOrUpdateRenderTransform());
    auto expected = host->GetRenderContext()->GetPaintRectWithoutTransform().GetOffset();
    auto parentFrame = AceType::DynamicCast<FrameNode>(host->GetParent());
    if (parentFrame) {
        expected += parentFrame->GetRenderContext()->GetPaintRectWithoutTransform().GetOffset();
    }
    EXPECT_EQ(child->GetChildPaintOffsetWithoutTransform(), expected);
    host->GetRenderContext()->UpdateTransformRotate(Vector5F(0.f, 0.f, 0.f, 0.f, 0.f));
}

/**
 * @tc.name: TextSelectionChildGuardArmsBattery001
 * @tc.desc: Cover guard/predicate arms not declared by earlier selection-child batteries.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, TextSelectionChildGuardArmsBattery001, TestSize.Level1)
{
    auto pattern = CreateSelectionChildText(u"Hello World");
    ASSERT_NE(pattern, nullptr);
    auto child = pattern->selectionChild_;
    ASSERT_NE(child, nullptr);
    pattern->contentRect_ = RectF(0.f, 0.f, 400.f, 100.f);
    // ===== 靶点 text_selection_child.cpp:61 GetSelectAllText predicate =====
    // close the copyOption_ gate first so CanSelect() is false
    pattern->copyOption_ = CopyOptions::None;
    EXPECT_TRUE(child->GetSelectAllText().empty());
    pattern->copyOption_ = CopyOptions::Local;
    EXPECT_EQ(child->GetSelectAllText(), u"Hello World");
    // ===== 靶点 text_selection_child.cpp:307/308 UpdateSelectionHandleInfo guards =====
    child->UpdateSelectionHandleInfo();
    pattern->textSelector_.baseOffset = 0;
    pattern->textSelector_.destinationOffset = 5;
    child->UpdateSelectionHandleInfo();
    pattern->textForDisplay_ = u"Hello World";
    child->UpdateSelectionHandleInfo();
    EXPECT_TRUE(child->GetFirstHandleRect().has_value());
    // ===== 靶点 text_selection_child.cpp:155 GetSelectionIndexByPoint pManager guard =====
    auto savedManager = pattern->pManager_;
    pattern->pManager_ = nullptr;
    EXPECT_EQ(child->GetSelectionIndexByPoint(OffsetF(50.f, 50.f)), -1);
    pattern->pManager_ = savedManager;
    EXPECT_EQ(child->GetSelectionIndexByPoint(OffsetF(50.f, 50.f)), STUB_GLYPH_INDEX);
    // ===== 靶点 text_selection_child.cpp:360 HandleOnAskCelia detect-result arms =====
    EXPECT_FALSE(child->HandleOnAskCelia(u"sel"));
    pattern->GetDataDetectorAdapter()->textDetectResult_.menuOptionAndAction["askCelia"] =
        { { "menuOpt", FuncVariant() } };
    EXPECT_TRUE(child->HandleOnAskCelia(u"sel"));
}

/**
 * @tc.name: TextPatternDumpSimplifyFontStyleBattery001
 * @tc.desc: Cover DumpSimplifyInfo layout-font and span fontStyle ternary chains.
 * @tc.type: FUNC
 */
HWTEST_F(TextStyleOptimizationTestNg, TextPatternDumpSimplifyFontStyleBattery001, TestSize.Level1)
{
    std::shared_ptr<JsonValue> json = JsonUtil::Create(true);
    auto patternA = CreateColdPathTextPattern();
    ASSERT_NE(patternA, nullptr);
    // ===== 靶点 text_pattern.cpp:6192 layout family unset/set arms =====
    patternA->DumpSimplifyInfo(json);
    auto layoutPropertyA = patternA->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(layoutPropertyA, nullptr);
    layoutPropertyA->UpdateFontFamily({ "MyFont" });
    patternA->DumpSimplifyInfo(json);
    // ===== 靶点 text_pattern.cpp:6202-6220 span default fontStyle else arms =====
    patternA->spans_.emplace_back(AceType::MakeRefPtr<SpanItem>());
    patternA->DumpSimplifyInfo(json);
    // fontStyle null arm of the 6202-6220 pointer checks
    auto nullStyleSpan = AceType::MakeRefPtr<SpanItem>();
    nullStyleSpan->fontStyle = nullptr;
    patternA->spans_.clear();
    patternA->spans_.emplace_back(nullStyleSpan);
    patternA->DumpSimplifyInfo(json);
    // ===== 靶点 text_pattern.cpp:6202-6220 span styled true arms =====
    auto styledSpan = AceType::MakeRefPtr<SpanItem>();
    if (!styledSpan->fontStyle) {
        styledSpan->fontStyle = std::make_unique<FontStyle>();
    }
    styledSpan->fontStyle->UpdateTextColor(Color::RED);
    styledSpan->fontStyle->UpdateFontFamily({ "SpanFont" });
    styledSpan->fontStyle->UpdateFontSize(Dimension(20.f));
    styledSpan->fontStyle->UpdateFontWeight(FontWeight::W400);
    styledSpan->fontStyle->UpdateFontVariations({ FontVariation{ "wght", 40.f } });
    styledSpan->fontStyle->UpdateStrokeJoinStyle(StrokeJoinStyle::BEVEL_JOIN);
    patternA->spans_.clear();
    patternA->spans_.emplace_back(styledSpan);
    patternA->DumpSimplifyInfo(json);
    // ===== 靶点 text_pattern.cpp:6200 non-NORMAL/null span skip arm + layout-unset innermost arm =====
    auto patternB = CreateColdPathTextPattern();
    ASSERT_NE(patternB, nullptr);
    patternB->spans_.emplace_back(nullptr);
    auto imageSpan = AceType::MakeRefPtr<SpanItem>();
    imageSpan->spanItemType = SpanItemType::IMAGE;
    patternB->spans_.emplace_back(imageSpan);
    patternB->spans_.emplace_back(AceType::MakeRefPtr<SpanItem>());
    patternB->DumpSimplifyInfo(json);
}

} // namespace OHOS::Ace::NG
