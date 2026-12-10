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

} // namespace OHOS::Ace::NG
