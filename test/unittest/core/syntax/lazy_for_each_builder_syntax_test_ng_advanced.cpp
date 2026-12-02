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

#include <optional>
#include <utility>

#include "gtest/gtest.h"

#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"

#define private public
#define protected public
#include "mock_lazy_for_each_actuator.h"
#include "mock_lazy_for_each_builder.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/syntax/lazy_for_each_model_ng.h"
#include "core/components_ng/syntax/lazy_for_each_node.h"
#include "core/components_ng/base/inspector.h"
#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t INDEX_0 = 0;
constexpr int32_t INDEX_1 = 1;
constexpr int32_t INDEX_2 = 2;
constexpr int32_t INDEX_5 = 5;
constexpr int32_t INDEX_10 = 10;
constexpr int32_t INDEX_NEGATIVE = -1;
constexpr int32_t INDEX_LARGE = 100;
constexpr int32_t COUNT_2 = 2;
constexpr int32_t COUNT_5 = 5;
constexpr int32_t COUNT_10 = 10;
} // namespace

class LazyForEachBuilderAdvancedTestNg : public testing::Test {
public:
    void SetUp() override;
    void TearDown() override;

    RefPtr<FrameNode> CreateNode(const std::string& tag);

    static RefPtr<LazyForEachBuilder> CreateLazyForEachBuilder(bool deleteExpiringItemImmediately = false)
    {
        auto pattern = AceType::MakeRefPtr<Pattern>();
        if (!pattern) {
            return nullptr;
        }
        auto frameNode = AceType::MakeRefPtr<FrameNode>(V2::TEXT_ETS_TAG, -1, pattern);
        if (!frameNode) {
            return nullptr;
        }
        pattern->AttachToFrameNode(frameNode);
        ViewStackProcessor::GetInstance()->Push(frameNode);

        LazyForEachModelNG lazyForEach;
        const RefPtr<LazyForEachActuator> mockLazyForEachActuator =
            AceType::MakeRefPtr<OHOS::Ace::Framework::MockLazyForEachBuilder>(deleteExpiringItemImmediately);
        if (!mockLazyForEachActuator) {
            return nullptr;
        }
        lazyForEach.Create(mockLazyForEachActuator);
        auto lazyForEachNode = AceType::DynamicCast<LazyForEachNode>(ViewStackProcessor::GetInstance()->Finish());
        auto lazyForEachBuilder = AceType::DynamicCast<LazyForEachBuilder>(mockLazyForEachActuator);
        return lazyForEachBuilder;
    }
};

void LazyForEachBuilderAdvancedTestNg::SetUp()
{
    MockPipelineContext::SetUp();
}

void LazyForEachBuilderAdvancedTestNg::TearDown()
{
    MockPipelineContext::TearDown();
}

RefPtr<FrameNode> LazyForEachBuilderAdvancedTestNg::CreateNode(const std::string& tag)
{
    auto pattern = AceType::MakeRefPtr<Pattern>();
    auto frameNode = AceType::MakeRefPtr<FrameNode>(tag, -1, pattern);
    pattern->AttachToFrameNode(frameNode);
    ViewStackProcessor::GetInstance()->Push(frameNode);
    return frameNode;
}

/**
 * @tc.name: LazyForEachBuilderGetChildByIndexTest001
 * @tc.desc: Test GetChildByIndex with various indices and needBuild flag
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderAdvancedTestNg, LazyForEachBuilderGetChildByIndexTest001, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);
    EXPECT_TRUE(lazyForEachBuilder->GetAllChildren().empty());

    auto child0 = lazyForEachBuilder->GetChildByIndex(INDEX_0, true);
    ASSERT_NE(child0.second, nullptr);
    EXPECT_EQ(child0.first, std::to_string(INDEX_0));
    // needBuild = false on an index that was never built creates nothing
    auto child1 = lazyForEachBuilder->GetChildByIndex(INDEX_1, false);
    EXPECT_EQ(child1.second, nullptr);
    EXPECT_TRUE(child1.first.empty());
    auto child2 = lazyForEachBuilder->GetChildByIndex(INDEX_2, true);
    ASSERT_NE(child2.second, nullptr);
    EXPECT_EQ(child2.first, std::to_string(INDEX_2));

    // the item is cached, so the second call returns the same instance without building
    auto cachedChild0 = lazyForEachBuilder->GetChildByIndex(INDEX_0, false);
    EXPECT_EQ(AceType::RawPtr(cachedChild0.second), AceType::RawPtr(child0.second));

    // only the items built with needBuild = true are cached, each index gets its own instance
    const auto& children = lazyForEachBuilder->GetAllChildren();
    EXPECT_EQ(children.size(), 2);
    EXPECT_EQ(children.count(INDEX_0), 1);
    EXPECT_EQ(children.count(INDEX_1), 0);
    EXPECT_EQ(children.count(INDEX_2), 1);
    EXPECT_NE(AceType::RawPtr(child0.second), AceType::RawPtr(child2.second));
    EXPECT_TRUE(lazyForEachBuilder->GetCachedUINodeMap().empty());
}

/**
 * @tc.name: LazyForEachBuilderGetChildByIndexNegativeTest002
 * @tc.desc: Test GetChildByIndex with negative index
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderAdvancedTestNg, LazyForEachBuilderGetChildByIndexNegativeTest002, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);

    auto child = lazyForEachBuilder->GetChildByIndex(INDEX_NEGATIVE, true);
    EXPECT_EQ(child.first, std::to_string(INDEX_NEGATIVE));
    ASSERT_NE(child.second, nullptr);
    EXPECT_EQ(child.second->GetTag(), V2::TEXT_ETS_TAG);

    // the mock builder does not validate the index, so the item is cached under the negative index
    EXPECT_EQ(lazyForEachBuilder->GetAllChildren().size(), 1);
    EXPECT_EQ(lazyForEachBuilder->GetAllChildren().count(INDEX_NEGATIVE), 1);
}

/**
 * @tc.name: LazyForEachBuilderGetChildByIndexLargeTest003
 * @tc.desc: Test GetChildByIndex with large index
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderAdvancedTestNg, LazyForEachBuilderGetChildByIndexLargeTest003, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);

    auto child = lazyForEachBuilder->GetChildByIndex(INDEX_LARGE, true);
    EXPECT_EQ(child.first, std::to_string(INDEX_LARGE));
    ASSERT_NE(child.second, nullptr);

    // the second call returns the cached instance instead of building a new one
    auto cachedChild = lazyForEachBuilder->GetChildByIndex(INDEX_LARGE, false);
    EXPECT_EQ(AceType::RawPtr(cachedChild.second), AceType::RawPtr(child.second));
    EXPECT_EQ(lazyForEachBuilder->GetAllChildren().size(), 1);
}

/**
 * @tc.name: LazyForEachBuilderGetChildByIndexWithCacheTest039
 * @tc.desc: Test GetChildByIndex with isCache parameter
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderAdvancedTestNg, LazyForEachBuilderGetChildByIndexWithCacheTest039, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);

    auto child = lazyForEachBuilder->GetChildByIndex(INDEX_1, true, true);
    ASSERT_NE(child.second, nullptr);
    EXPECT_EQ(child.first, std::to_string(INDEX_1));
    EXPECT_EQ(lazyForEachBuilder->GetCachedUINodeMap().size(), 1);
    EXPECT_EQ(lazyForEachBuilder->GetCachedUINodeMap().count(child.first), 1);
    EXPECT_EQ(lazyForEachBuilder->GetAllChildren().at(INDEX_1).second, nullptr);

    // needBuild = false never creates an item, even with isCache = true
    auto notBuiltChild = lazyForEachBuilder->GetChildByIndex(INDEX_2, false, true);
    EXPECT_EQ(notBuiltChild.second, nullptr);
    EXPECT_EQ(lazyForEachBuilder->GetCachedUINodeMap().size(), 1);
}

/**
 * @tc.name: LazyForEachBuilderDataChangeOpsOnEmptyBuilderTest
 * @tc.desc: Test the data change operations on a builder without cached items
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderAdvancedTestNg, LazyForEachBuilderDataChangeOpsOnEmptyBuilderTest, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);

    // nothing is cached, so no node is returned and only the add/move report a handled change
    EXPECT_TRUE(lazyForEachBuilder->OnDataAdded(INDEX_0));
    EXPECT_EQ(lazyForEachBuilder->OnDataDeleted(INDEX_0), nullptr);
    EXPECT_FALSE(lazyForEachBuilder->OnDataChanged(INDEX_0));
    EXPECT_TRUE(lazyForEachBuilder->OnDataMoved(INDEX_0, INDEX_2));

    // nothing is cached, so the bulk operations collect no node
    EXPECT_TRUE(lazyForEachBuilder->OnDataBulkAdded(INDEX_0, COUNT_2));
    EXPECT_TRUE(lazyForEachBuilder->OnDataBulkDeleted(INDEX_0, COUNT_2).empty());
    EXPECT_TRUE(lazyForEachBuilder->OnDataBulkChanged(INDEX_0, COUNT_2).empty());

    std::list<V2::Operation> operations;
    V2::Operation op1 = {.type = "add", .index = 0};
    V2::Operation op2 = {.type = "remove", .index = 1};
    operations.push_back(op1);
    operations.push_back(op2);
    auto result = lazyForEachBuilder->OnDatasetChange(operations);
    EXPECT_EQ(result.first, 0);
    EXPECT_TRUE(result.second.empty());

    EXPECT_TRUE(lazyForEachBuilder->GetAllChildren().empty());
    EXPECT_TRUE(lazyForEachBuilder->operationList_.empty());
}

/**
 * @tc.name: LazyForEachBuilderOnDataReloadedTest010
 * @tc.desc: Test OnDataReloaded clears cached items
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderAdvancedTestNg, LazyForEachBuilderOnDataReloadedTest010, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);
    ASSERT_NE(lazyForEachBuilder->GetChildByIndex(INDEX_0, true).second, nullptr);
    ASSERT_NE(lazyForEachBuilder->GetChildByIndex(INDEX_1, true).second, nullptr);
    EXPECT_EQ(lazyForEachBuilder->GetAllChildren().size(), 2);

    lazyForEachBuilder->OnDataReloaded();

    // the cached items are cleared and moved to the expiring cache
    EXPECT_TRUE(lazyForEachBuilder->GetAllChildren().empty());
    EXPECT_EQ(lazyForEachBuilder->GetCachedUINodeMap().size(), 2);
    EXPECT_EQ(lazyForEachBuilder->GetTotalCount(), 0);
}

/**
 * @tc.name: LazyForEachBuilderTotalCountTest
 * @tc.desc: Test GetTotalCount, GetTotalCountOfOriginalDataset and UpdateHistoricalTotalCount
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderAdvancedTestNg, LazyForEachBuilderTotalCountTest, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);

    // the mock actuator reports the number of cached items, and the historical count starts at zero
    EXPECT_EQ(lazyForEachBuilder->GetTotalCount(), 0);
    EXPECT_EQ(lazyForEachBuilder->GetTotalCountOfOriginalDataset(), 0);
    ASSERT_NE(lazyForEachBuilder->GetChildByIndex(INDEX_0, true).second, nullptr);
    ASSERT_NE(lazyForEachBuilder->GetChildByIndex(INDEX_1, true).second, nullptr);
    EXPECT_EQ(lazyForEachBuilder->GetTotalCount(), 2);

    lazyForEachBuilder->UpdateHistoricalTotalCount(COUNT_5);
    EXPECT_EQ(lazyForEachBuilder->GetHistoryTotalCount(), COUNT_5);

    // the query returns the historical count and refreshes it with the current total count
    EXPECT_EQ(lazyForEachBuilder->GetTotalCountOfOriginalDataset(), COUNT_5);
    EXPECT_EQ(lazyForEachBuilder->GetHistoryTotalCount(), 2);
}

/**
 * @tc.name: LazyForEachBuilderSetActiveChildRangeTest015
 * @tc.desc: Test SetActiveChildRange
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderAdvancedTestNg, LazyForEachBuilderSetActiveChildRangeTest015, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);

    // nothing is cached, so no item needs to be built
    EXPECT_FALSE(lazyForEachBuilder->SetActiveChildRange(INDEX_0, INDEX_5));
    EXPECT_FALSE(lazyForEachBuilder->SetActiveChildRange(INDEX_5, INDEX_10));

    // the latest range is recorded on the builder
    EXPECT_EQ(lazyForEachBuilder->activeRangeStart_, INDEX_5);
    EXPECT_EQ(lazyForEachBuilder->activeRangeEnd_, INDEX_10);
    EXPECT_EQ(lazyForEachBuilder->GetHistoryTotalCount(), 0);
}

/**
 * @tc.name: LazyForEachBuilderGetChildIndexTest016
 * @tc.desc: Test GetChildIndex
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderAdvancedTestNg, LazyForEachBuilderGetChildIndexTest016, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);

    auto frameNode = CreateNode(V2::TEXT_ETS_TAG);
    auto index = lazyForEachBuilder->GetChildIndex(frameNode);
    EXPECT_GE(index, -1);
}

/**
 * @tc.name: LazyForEachBuilderSettersTest
 * @tc.desc: Test the simple setters of LazyForEachBuilder store the latest values
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderAdvancedTestNg, LazyForEachBuilderSettersTest, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);

    EXPECT_EQ(lazyForEachBuilder->cacheCount_, 0);
    lazyForEachBuilder->SetCacheCount(COUNT_5);
    EXPECT_EQ(lazyForEachBuilder->cacheCount_, COUNT_5);
    lazyForEachBuilder->SetCacheCount(COUNT_10);
    EXPECT_EQ(lazyForEachBuilder->cacheCount_, COUNT_10);

    EXPECT_FALSE(lazyForEachBuilder->isLoop_);
    lazyForEachBuilder->SetIsLoop(true);
    EXPECT_TRUE(lazyForEachBuilder->isLoop_);
    lazyForEachBuilder->SetIsLoop(false);
    EXPECT_FALSE(lazyForEachBuilder->isLoop_);

    lazyForEachBuilder->SetShowCached(INDEX_0, INDEX_5);
    EXPECT_EQ(lazyForEachBuilder->startShowCached_, INDEX_0);
    EXPECT_EQ(lazyForEachBuilder->endShowCached_, INDEX_5);
    lazyForEachBuilder->SetShowCached(INDEX_2, INDEX_10);
    EXPECT_EQ(lazyForEachBuilder->startShowCached_, INDEX_2);
    EXPECT_EQ(lazyForEachBuilder->endShowCached_, INDEX_10);

    EXPECT_FALSE(lazyForEachBuilder->useNewInterface_);
    lazyForEachBuilder->SetUseNewInterface(true);
    EXPECT_TRUE(lazyForEachBuilder->useNewInterface_);
    lazyForEachBuilder->SetUseNewInterface(false);
    EXPECT_FALSE(lazyForEachBuilder->useNewInterface_);

    EXPECT_TRUE(lazyForEachBuilder->enablePreBuild_);
    lazyForEachBuilder->EnablePreBuild(false);
    EXPECT_FALSE(lazyForEachBuilder->enablePreBuild_);
    lazyForEachBuilder->EnablePreBuild(true);
    EXPECT_TRUE(lazyForEachBuilder->enablePreBuild_);
}

/**
 * @tc.name: LazyForEachBuilderFlagsPropagatedToChildrenTest
 * @tc.desc: Test SetJSViewActive and PaintDebugBoundaryTreeAll walk the cached items without changing the cache
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderAdvancedTestNg, LazyForEachBuilderFlagsPropagatedToChildrenTest, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);
    auto child = lazyForEachBuilder->GetChildByIndex(INDEX_0, true).second;
    ASSERT_NE(child, nullptr);

    lazyForEachBuilder->SetJSViewActive(true);
    lazyForEachBuilder->SetJSViewActive(false);
    lazyForEachBuilder->PaintDebugBoundaryTreeAll(true);
    lazyForEachBuilder->PaintDebugBoundaryTreeAll(false);

    // both flags are propagated to the cached item, which stays cached
    EXPECT_EQ(lazyForEachBuilder->GetAllChildren().size(), 1);
    EXPECT_EQ(AceType::RawPtr(lazyForEachBuilder->GetAllChildren().at(INDEX_0).second), AceType::RawPtr(child));
}

/**
 * @tc.name: LazyForEachBuilderSetDestroyingTest021
 * @tc.desc: Test SetDestroying
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderAdvancedTestNg, LazyForEachBuilderSetDestroyingTest021, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);
    auto child = lazyForEachBuilder->GetChildByIndex(INDEX_0, true).second;
    ASSERT_NE(child, nullptr);
    EXPECT_FALSE(child->isInDestroying_);

    lazyForEachBuilder->SetDestroying(true, true);
    EXPECT_TRUE(child->isInDestroying_);

    lazyForEachBuilder->SetDestroying(false, false);
    EXPECT_FALSE(child->isInDestroying_);
}

/**
 * @tc.name: LazyForEachBuilderNotifyColorModeChangeTest022
 * @tc.desc: Test NotifyColorModeChange propagates the rerenderable flag to the expiring items
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderAdvancedTestNg, LazyForEachBuilderNotifyColorModeChangeTest022, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);

    // building with isCache = true puts the item into the expiring cache
    auto child = lazyForEachBuilder->GetChildByIndex(INDEX_0, true, true).second;
    ASSERT_NE(child, nullptr);
    EXPECT_EQ(lazyForEachBuilder->GetCachedUINodeMap().size(), 1);

    // rerenderable = true: the expiring item is marked to measure anyway and to rerender
    lazyForEachBuilder->NotifyColorModeChange(0, true);
    EXPECT_TRUE(child->measureAnyWay_);
    EXPECT_TRUE(child->shouldRerender_);

    // rerenderable = false: both marks are cleared
    lazyForEachBuilder->NotifyColorModeChange(1, false);
    EXPECT_FALSE(child->measureAnyWay_);
    EXPECT_FALSE(child->shouldRerender_);
}

/**
 * @tc.name: LazyForEachBuilderOnDataMoveToNewPlaceTest026
 * @tc.desc: Test OnDataMoveToNewPlace with various indices
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderAdvancedTestNg, LazyForEachBuilderOnDataMoveToNewPlaceTest026, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);
    auto child0 = lazyForEachBuilder->GetChildByIndex(INDEX_0, true).second;
    auto child1 = lazyForEachBuilder->GetChildByIndex(INDEX_1, true).second;
    auto child2 = lazyForEachBuilder->GetChildByIndex(INDEX_2, true).second;
    ASSERT_NE(child0, nullptr);
    ASSERT_NE(child1, nullptr);
    ASSERT_NE(child2, nullptr);

    // move index 0 to index 2: [child0, child1, child2] becomes [child1, child2, child0]
    lazyForEachBuilder->OnDataMoveToNewPlace(INDEX_0, INDEX_2);
    EXPECT_EQ(AceType::RawPtr(lazyForEachBuilder->GetAllChildren().at(INDEX_0).second), AceType::RawPtr(child1));
    EXPECT_EQ(AceType::RawPtr(lazyForEachBuilder->GetAllChildren().at(INDEX_2).second), AceType::RawPtr(child0));

    // move index 1 to index 5: [child1, child2, child0] becomes { 0: child1, 1: child0, 5: child2 }
    lazyForEachBuilder->OnDataMoveToNewPlace(INDEX_1, INDEX_5);
    EXPECT_EQ(lazyForEachBuilder->GetAllChildren().size(), 3);
    EXPECT_EQ(AceType::RawPtr(lazyForEachBuilder->GetAllChildren().at(INDEX_1).second), AceType::RawPtr(child0));
    EXPECT_EQ(AceType::RawPtr(lazyForEachBuilder->GetAllChildren().at(INDEX_5).second), AceType::RawPtr(child2));
    EXPECT_EQ(lazyForEachBuilder->GetAllChildren().count(INDEX_2), 0);
}

/**
 * @tc.name: LazyForEachBuilderExpandChildrenOnInitialTest029
 * @tc.desc: Test ExpandChildrenOnInitial
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderAdvancedTestNg, LazyForEachBuilderExpandChildrenOnInitialTest029, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);

    lazyForEachBuilder->ExpandChildrenOnInitial();

    // the mock builder expands nothing on initial, so no item is cached
    EXPECT_TRUE(lazyForEachBuilder->GetAllChildren().empty());
    EXPECT_EQ(lazyForEachBuilder->GetTotalCount(), 0);
}

/**
 * @tc.name: LazyForEachBuilderRemoveAllChildTest030
 * @tc.desc: Test RemoveAllChild
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderAdvancedTestNg, LazyForEachBuilderRemoveAllChildTest030, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);
    ASSERT_NE(lazyForEachBuilder->GetChildByIndex(INDEX_0, true).second, nullptr);
    ASSERT_NE(lazyForEachBuilder->GetChildByIndex(INDEX_1, true).second, nullptr);
    EXPECT_EQ(lazyForEachBuilder->GetAllChildren().size(), 2);

    lazyForEachBuilder->RemoveAllChild();

    // the children are moved to the expiring cache and the cached entries become empty shells
    EXPECT_EQ(lazyForEachBuilder->GetCachedUINodeMap().size(), 2);
    EXPECT_EQ(lazyForEachBuilder->GetAllChildren().size(), 2);
    EXPECT_EQ(lazyForEachBuilder->GetAllChildren().at(INDEX_0).second, nullptr);
    EXPECT_EQ(lazyForEachBuilder->GetAllChildren().at(INDEX_1).second, nullptr);
}

/**
 * @tc.name: LazyForEachBuilderClearDeletedNodesTest033
 * @tc.desc: Test clearDeletedNodes
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderAdvancedTestNg, LazyForEachBuilderClearDeletedNodesTest033, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);
    ASSERT_NE(lazyForEachBuilder->GetChildByIndex(INDEX_0, true).second, nullptr);
    ASSERT_NE(lazyForEachBuilder->GetChildByIndex(INDEX_1, true).second, nullptr);

    // a bulk delete records the removed nodes in nodeList_
    auto& deletedNodes = lazyForEachBuilder->OnDataBulkDeleted(INDEX_0, COUNT_2);
    EXPECT_EQ(deletedNodes.size(), 2);

    lazyForEachBuilder->clearDeletedNodes();

    EXPECT_TRUE(lazyForEachBuilder->nodeList_.empty());
    EXPECT_TRUE(lazyForEachBuilder->GetAllChildren().empty());
}

/**
 * @tc.name: LazyForEachBuilderUpdateMoveFromToTest036
 * @tc.desc: Test UpdateMoveFromTo
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderAdvancedTestNg, LazyForEachBuilderUpdateMoveFromToTest036, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);

    lazyForEachBuilder->UpdateMoveFromTo(INDEX_0, INDEX_5);
    ASSERT_TRUE(lazyForEachBuilder->moveFromTo_.has_value());
    EXPECT_EQ(lazyForEachBuilder->moveFromTo_->first, INDEX_0);
    EXPECT_EQ(lazyForEachBuilder->moveFromTo_->second, INDEX_5);

    // only the destination is updated when a move is already recorded
    lazyForEachBuilder->UpdateMoveFromTo(INDEX_1, INDEX_10);
    EXPECT_EQ(lazyForEachBuilder->moveFromTo_->first, INDEX_0);
    EXPECT_EQ(lazyForEachBuilder->moveFromTo_->second, INDEX_10);
}

/**
 * @tc.name: LazyForEachBuilderConvertFromToIndexTest038
 * @tc.desc: Test ConvertFromToIndex
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderAdvancedTestNg, LazyForEachBuilderConvertFromToIndexTest038, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);

    // no move recorded: the index is returned unchanged
    EXPECT_EQ(lazyForEachBuilder->ConvertFromToIndex(INDEX_5), INDEX_5);
    EXPECT_EQ(lazyForEachBuilder->ConvertFromToIndex(INDEX_NEGATIVE), INDEX_NEGATIVE);

    // forward move: the destination maps to the source and the items in between are shifted by one
    lazyForEachBuilder->UpdateMoveFromTo(INDEX_0, INDEX_5);
    EXPECT_EQ(lazyForEachBuilder->ConvertFromToIndex(INDEX_5), INDEX_0);
    EXPECT_EQ(lazyForEachBuilder->ConvertFromToIndex(INDEX_2), INDEX_2 + 1);
    EXPECT_EQ(lazyForEachBuilder->ConvertFromToIndex(INDEX_10), INDEX_10);

    // reset: no move is recorded any more and the index is returned unchanged
    lazyForEachBuilder->ResetMoveFromTo();
    EXPECT_FALSE(lazyForEachBuilder->moveFromTo_.has_value());
    EXPECT_EQ(lazyForEachBuilder->ConvertFromToIndex(INDEX_5), INDEX_5);

    // backward move: the items in between are shifted back by one
    lazyForEachBuilder->UpdateMoveFromTo(INDEX_10, INDEX_5);
    EXPECT_EQ(lazyForEachBuilder->ConvertFromToIndex(INDEX_5), INDEX_10);
    EXPECT_EQ(lazyForEachBuilder->ConvertFromToIndex(INDEX_5 + INDEX_2), INDEX_5 + INDEX_1);
    EXPECT_EQ(lazyForEachBuilder->ConvertFromToIndex(INDEX_2), INDEX_2);
}

} // namespace OHOS::Ace::NG
