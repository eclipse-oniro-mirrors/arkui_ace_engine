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

#include "water_flow_test_ng.h"

#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/scrollable/scroll_snap_strategy.h"

namespace OHOS::Ace::NG {
class WaterFlowHeaderFooterTest : public WaterFlowTestNg {
protected:
    RefPtr<FrameNode> Edge(float height)
    {
        auto node = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(true));
        node->GetLayoutProperty()->UpdateUserDefinedIdealSize(CalcSize(std::nullopt, CalcLength(height)));
        return node;
    }

    void SetEdges(float header = 50.0f, float footer = 40.0f)
    {
        pattern_->SetEdge(true, Edge(header), pattern_->BeginEdgeUpdate(true));
        pattern_->SetEdge(false, Edge(footer), pattern_->BeginEdgeUpdate(false));
    }

};

/**
 * @tc.name: WFHF_FlowAndIndices
 * @tc.desc: All three algorithms exclude edges from data.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowHeaderFooterTest, WFHF_FlowAndIndices, TestSize.Level1)
{
    CreateWaterFlow();
    CreateWaterFlowItems(2);
    SetEdges();
    CreateDone();
    auto map = pattern_->GetEdgeIndexMap();
    EXPECT_EQ(map.DataToNode(0), 1);
    EXPECT_EQ(map.HeaderIndex(), 0);
    EXPECT_EQ(map.FooterIndex(), 3);
    EXPECT_EQ(map.NodeToData(3), -1);
    EXPECT_EQ(pattern_->GetDataCount(), 2);
    EXPECT_EQ(accessibilityProperty_->GetCollectionItemCounts(), 2);
    EXPECT_FLOAT_EQ(GetChildRect(frameNode_, map.HeaderIndex()).Top(), 0.0f);
    EXPECT_FLOAT_EQ(GetChildRect(frameNode_, map.DataToNode(0)).Top(), 50.0f);
    EXPECT_FLOAT_EQ(GetChildRect(frameNode_, map.FooterIndex()).Top(), 350.0f);
    EXPECT_EQ(pattern_->GetBeginIndex(), 0);
    EXPECT_EQ(pattern_->GetEndIndex(), 1);
}

/**
 * @tc.name: WFHF_SnapWithEdges
 * @tc.desc: A trailing edge footer still produces data-item snap anchors.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowHeaderFooterTest, WFHF_SnapWithEdges, TestSize.Level1)
{
    auto model = CreateWaterFlow();
    ScrollSnapStrategy strategy;
    strategy.align = ScrollSnapAlign::START;
    model.SetScrollSnapStrategy(strategy);
    CreateWaterFlowItems(8);
    SetEdges();
    CreateDone();

    ASSERT_FALSE(pattern_->snapItemGeometryCache_.empty());
    for (const auto& geometry : pattern_->snapItemGeometryCache_) {
        EXPECT_GE(geometry.index, 0);
        EXPECT_LT(geometry.index, pattern_->GetDataCount());
    }
}

/**
 * @tc.name: WFHF_ColumnReverseFlow
 * @tc.desc: ColumnReverse keeps logical order and places the header below item 0, footer above the last item.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowHeaderFooterTest, WFHF_ColumnReverseFlow, TestSize.Level1)
{
    CreateWaterFlow();
    CreateWaterFlowItems(2);
    layoutProperty_->UpdateWaterflowDirection(FlexDirection::COLUMN_REVERSE);
    SetEdges();
    CreateDone();
    auto map = pattern_->GetEdgeIndexMap();
    EXPECT_EQ(map.DataToNode(0), 1);
    EXPECT_EQ(pattern_->GetDataCount(), 2);
    EXPECT_FLOAT_EQ(GetChildRect(frameNode_, map.HeaderIndex()).Top(), 750.0f);
    EXPECT_FLOAT_EQ(GetChildRect(frameNode_, map.DataToNode(0)).Top(), 650.0f);
    EXPECT_FLOAT_EQ(GetChildRect(frameNode_, map.FooterIndex()).Top(), 410.0f);
}

/**
 * @tc.name: WFHF_RowHidesEdges
 * @tc.desc: Horizontal directions keep the new header and footer out of layout.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowHeaderFooterTest, WFHF_RowHidesEdges, TestSize.Level1)
{
    CreateWaterFlow();
    CreateWaterFlowItems(2);
    layoutProperty_->UpdateWaterflowDirection(FlexDirection::ROW);
    SetEdges();
    CreateDone();
    auto map = pattern_->GetEdgeIndexMap();
    auto header = frameNode_->GetChildByIndex(map.HeaderIndex());
    auto footer = frameNode_->GetChildByIndex(map.FooterIndex());
    ASSERT_TRUE(header);
    ASSERT_TRUE(footer);
    EXPECT_FALSE(header->IsActive());
    EXPECT_FALSE(footer->IsActive());
}

/**
 * @tc.name: WFHF_HorizontalFooterFollowsBody
 * @tc.desc: An uncontrolled legacy footer on a horizontal flow is placed after the body and stays active.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowHeaderFooterTest, WFHF_HorizontalFooterFollowsBody, TestSize.Level1)
{
    CreateWaterFlow();
    layoutProperty_->UpdateWaterflowDirection(FlexDirection::ROW);
    CreateWaterFlowItems(2);
    pattern_->SetEdge(true, Edge(50.0f), pattern_->BeginEdgeUpdate(true));
    auto footer = Edge(50.0f);
    footer->GetLayoutProperty()->UpdateUserDefinedIdealSize(CalcSize(CalcLength(40.0f), CalcLength(50.0f)));
    pattern_->AddFooter(footer);
    CreateDone();

    auto map = pattern_->GetEdgeIndexMap();
    ASSERT_TRUE(map.hasFooter);
    EXPECT_FALSE(pattern_->GetEdgeState().footerControlled);
    auto header = AceType::DynamicCast<FrameNode>(frameNode_->GetChildByIndex(map.HeaderIndex()));
    auto footerNode = AceType::DynamicCast<FrameNode>(frameNode_->GetChildByIndex(map.FooterIndex()));
    ASSERT_TRUE(header);
    ASSERT_TRUE(footerNode);
    EXPECT_FALSE(header->IsActive());
    EXPECT_TRUE(footerNode->IsActive());
    EXPECT_FLOAT_EQ(pattern_->layoutInfo_->edgeFooterHeight_, 40.0f);
    // body end = 100 + 200, no padding, offset = 0
    EXPECT_FLOAT_EQ(footerNode->GetGeometryNode()->GetMarginFrameOffset().GetX(), 300.0f);
    EXPECT_FLOAT_EQ(footerNode->GetGeometryNode()->GetMarginFrameOffset().GetY(), 0.0f);
}

/**
 * @tc.name: WFHF_HorizontalReverseFooterMirrors
 * @tc.desc: A reverse horizontal flow mirrors the footer to the main-axis start side of the body.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowHeaderFooterTest, WFHF_HorizontalReverseFooterMirrors, TestSize.Level1)
{
    CreateWaterFlow();
    layoutProperty_->UpdateWaterflowDirection(FlexDirection::ROW_REVERSE);
    CreateWaterFlowItems(2);
    pattern_->SetEdge(true, Edge(50.0f), pattern_->BeginEdgeUpdate(true));
    auto footer = Edge(50.0f);
    footer->GetLayoutProperty()->UpdateUserDefinedIdealSize(CalcSize(CalcLength(40.0f), CalcLength(50.0f)));
    pattern_->AddFooter(footer);
    CreateDone();

    auto map = pattern_->GetEdgeIndexMap();
    auto footerNode = AceType::DynamicCast<FrameNode>(frameNode_->GetChildByIndex(map.FooterIndex()));
    ASSERT_TRUE(footerNode);
    // mirrored: 480 (viewport) - 40 (footer main size) - 300 (body end)
    EXPECT_FLOAT_EQ(footerNode->GetGeometryNode()->GetMarginFrameOffset().GetX(), 140.0f);
    EXPECT_FLOAT_EQ(footerNode->GetGeometryNode()->GetMarginFrameOffset().GetY(), 0.0f);
    EXPECT_FLOAT_EQ(GetChildRect(frameNode_, map.DataToNode(0)).GetX(), 380.0f);
}

/**
 * @tc.name: WFHF_HorizontalFooterTracksOffset
 * @tc.desc: The horizontal footer follows the scrolled content offset after the body.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowHeaderFooterTest, WFHF_HorizontalFooterTracksOffset, TestSize.Level1)
{
    CreateWaterFlow();
    layoutProperty_->UpdateWaterflowDirection(FlexDirection::ROW);
    CreateWaterFlowItems(4);
    pattern_->SetEdge(true, Edge(50.0f), pattern_->BeginEdgeUpdate(true));
    auto footer = Edge(50.0f);
    footer->GetLayoutProperty()->UpdateUserDefinedIdealSize(CalcSize(CalcLength(40.0f), CalcLength(50.0f)));
    pattern_->AddFooter(footer);
    CreateDone();
    UpdateCurrentOffset(-100.0f);

    auto map = pattern_->GetEdgeIndexMap();
    auto footerNode = AceType::DynamicCast<FrameNode>(frameNode_->GetChildByIndex(map.FooterIndex()));
    ASSERT_TRUE(footerNode);
    // body end = 600, current offset = -100
    EXPECT_FLOAT_EQ(footerNode->GetGeometryNode()->GetMarginFrameOffset().GetX(), 500.0f);
    EXPECT_FLOAT_EQ(footerNode->GetGeometryNode()->GetMarginFrameOffset().GetY(), 0.0f);
}

} // namespace OHOS::Ace::NG
