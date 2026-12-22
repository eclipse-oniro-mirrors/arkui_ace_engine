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
#include <set>
#include <utility>

#include "gtest/gtest.h"

#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"

#define private public
#define protected public
#include "mock_lazy_for_each_actuator.h"
#include "mock_lazy_for_each_builder.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/utils/system_properties.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/syntax/lazy_for_each_model_ng.h"
#include "core/components_ng/syntax/lazy_for_each_node.h"
#include "core/components_ng/syntax/lazy_for_each_utils.h"
#include "core/components_ng/syntax/lazy_layout_wrapper_builder.h"
#include "core/components_ng/base/inspector.h"

#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/custom/custom_node.h"
#include "core/components_ng/pattern/recycle_view/recycle_dummy_node.h"
#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::list<std::optional<int32_t>> LAZY_FOR_EACH_NODE_IDS_INT = { 0, 1, 2, 3, 4, 5, 6 };
const std::list<int32_t> LAZY_FOR_EACH_ITEMS = { 0, 1, 2, 3, 4, 5 };
constexpr int32_t INDEX_0 = 0;
constexpr int32_t INDEX_1 = 1;
constexpr int32_t INDEX_3 = 3;
constexpr int32_t INDEX_8 = 8;
constexpr int32_t INDEX_GREATER_THAN_END_INDEX = 20;
constexpr int32_t INDEX_EQUAL_WITH_START_INDEX = 1;
constexpr int32_t MEMORY_LEVEL_LOW = 1;
constexpr int32_t MEMORY_LEVEL_CRITICAL = 2;
constexpr int32_t MEMORY_LEVEL_NORMAL = 0;

class MockUINode : public UINode {
public:
    explicit MockUINode(const std::string& tag = V2::TEXT_ETS_TAG, int32_t nodeId = -1, bool isRoot = false)
        : UINode(tag, nodeId, isRoot) {}
    ~MockUINode() override = default;

    bool IsAtomicNode() const override
    {
        return false;
    }

    RefPtr<UINode> GetFrameChildByIndex(uint32_t index, bool needBuild, bool isCache = false,
        bool addToRenderTree = false) override
    {
        return nullptr;
    }
};

// UINode whose GetFrameChildByIndex runs a one-shot hook before returning child_, simulating
// frontend callbacks re-entering LazyForEachBuilder and mutating cachedItems_ mid-iteration.
class ReentrantMockUINode : public UINode {
public:
    explicit ReentrantMockUINode(const std::string& tag = V2::TEXT_ETS_TAG, int32_t nodeId = -1)
        : UINode(tag, nodeId) {}
    ~ReentrantMockUINode() override = default;

    bool IsAtomicNode() const override
    {
        return false;
    }

    RefPtr<UINode> GetFrameChildByIndex(uint32_t index, bool needBuild, bool isCache = false,
        bool addToRenderTree = false) override
    {
        if (onGetFrameChildByIndex_) {
            // One-shot: clear the hook before running it so re-entry cannot fire it recursively.
            auto hook = onGetFrameChildByIndex_;
            onGetFrameChildByIndex_ = nullptr;
            hook();
        }
        return child_;
    }

    std::function<void()> onGetFrameChildByIndex_;
    RefPtr<UINode> child_;
};

// Builder whose OnItemDeleted callback re-enters and drops the other pending expiring entry,
// simulating data-change callbacks mutating expiringItem_ during ProcessCachedIndex.
class ReentrantOnItemDeletedBuilder : public OHOS::Ace::Framework::MockLazyForEachBuilder {
public:
    explicit ReentrantOnItemDeletedBuilder(bool deleteExpiringItemImmediately = false)
        : OHOS::Ace::Framework::MockLazyForEachBuilder(deleteExpiringItemImmediately) {}

    void OnItemDeleted(UINode* node, const std::string& key) override
    {
        if (key == "kA") {
            expiringItem_.erase("kB");
        } else if (key == "kB") {
            expiringItem_.erase("kA");
        }
    }
};

} // namespace

// Unified fixture for the LazyForEachBuilder/LazyForEachNode syntax unit tests. All creation
// and state-manipulation helpers previously duplicated across the three source files are
// collected here so every test shares them.
class LazyForEachBuilderTestNg : public testing::Test {
public:
    void SetUp() override;
    void TearDown() override;

    RefPtr<FrameNode> CreateNode(const std::string& tag);

    // Creates a plain text FrameNode without touching the view stack.
    static RefPtr<FrameNode> CreateTextNode(int32_t nodeId);
    // Creates a text FrameNode holding one child text FrameNode (ids parentId / parentId + 1).
    static RefPtr<FrameNode> CreateTextNodeWithChild(int32_t parentId);
    // Creates a MockUINode whose GetFrameChildByIndex returns nullptr.
    static RefPtr<MockUINode> CreateMockNode(int32_t nodeId = -1);
    // Creates a ReentrantMockUINode (id 1001) with a child text node (id 1002) and a one-shot hook.
    static RefPtr<ReentrantMockUINode> CreateReentrantNodeWithChild(std::function<void()> hook);
    // Creates a ReentrantMockUINode without a child, carrying only the reentry hook.
    static RefPtr<ReentrantMockUINode> CreateReentrantNode(std::function<void()> hook);

    // Packs the given operations into the list consumed by OnDatasetChange.
    static std::list<V2::Operation> MakeOperations(std::initializer_list<V2::Operation> operations);

    // Builds the default children 0..6 into the builder cache.
    static void BuildDefaultItems(const RefPtr<LazyForEachBuilder>& builder);
    // Moves every cached item into the expiring cache, leaving null shells behind.
    static void MoveCachedItemsToExpiring(const RefPtr<LazyForEachBuilder>& builder);
    // Mirrors the cached entries into nodeList_.
    static void FillNodeListFromCachedItems(const RefPtr<LazyForEachBuilder>& builder);
    // Clears cachedItems_ and expiringItem_.
    static void ClearBuilderItems(const RefPtr<LazyForEachBuilder>& builder);
    // Records count recyclable nodes under one reuseId and mirrors them in expiringItem_;
    // node keys are key, key+sep+2, ..., key+sep+count with node ids 1001, 1002, ...
    static void FillRecyclableNodes(const RefPtr<LazyForEachBuilder>& builder, const std::string& reuseId,
        const std::string& key, int32_t count, const std::string& separator = "_");
    // Fills the mixed null-node cache/expiring state shared by the flag propagation tests.
    static void FillMixedCacheEntries(const RefPtr<LazyForEachBuilder>& builder);
    // Puts key1/key2 entries backed by live text nodes (ids 1001/1002) into cachedItems_.
    static void FillCachedItemsWithTextNodes(const RefPtr<LazyForEachBuilder>& builder);

    // Creates a LazyForEachNode with its builder and the default children 0..6.
    static RefPtr<LazyForEachNode> CreateLazyForEachNode();
    // Same setup as CreateLazyForEachNode but returns the builder, forwarding the
    // deleteExpiringItemImmediately flag to the underlying MockLazyForEachBuilder.
    static RefPtr<LazyForEachBuilder> CreateLazyForEachBuilder(bool deleteExpiringItemImmediately = false);
    // Pushes a parent, creates and finishes the node, but does not preload any item.
    static RefPtr<LazyForEachBuilder> CreateEmptyLazyForEachBuilder(bool deleteExpiringItemImmediately = false);
    // Creates the builder through LazyForEachModelNG without pushing any parent onto the stack.
    static RefPtr<LazyForEachBuilder> CreateBareLazyForEachBuilder();
    // Creates a plain MockLazyForEachBuilder with neither a view stack nor a LazyForEachNode.
    static RefPtr<LazyForEachBuilder> CreatePlainLazyForEachBuilder();
};

void LazyForEachBuilderTestNg::SetUp()
{
    MockPipelineContext::SetUp();
}

void LazyForEachBuilderTestNg::TearDown()
{
    MockPipelineContext::TearDown();
}

RefPtr<FrameNode> LazyForEachBuilderTestNg::CreateNode(const std::string& tag)
{
    auto pattern = AceType::MakeRefPtr<Pattern>();
    auto frameNode = AceType::MakeRefPtr<FrameNode>(tag, -1, pattern);
    pattern->AttachToFrameNode(frameNode);
    ViewStackProcessor::GetInstance()->Push(frameNode);
    return frameNode;
}

RefPtr<FrameNode> LazyForEachBuilderTestNg::CreateTextNode(int32_t nodeId)
{
    return AceType::MakeRefPtr<FrameNode>(V2::TEXT_ETS_TAG, nodeId, AceType::MakeRefPtr<Pattern>());
}

RefPtr<FrameNode> LazyForEachBuilderTestNg::CreateTextNodeWithChild(int32_t parentId)
{
    auto node = CreateTextNode(parentId);
    node->children_.push_back(CreateTextNode(parentId + 1));
    return node;
}

RefPtr<MockUINode> LazyForEachBuilderTestNg::CreateMockNode(int32_t nodeId)
{
    return AceType::MakeRefPtr<MockUINode>(V2::TEXT_ETS_TAG, nodeId);
}

RefPtr<ReentrantMockUINode> LazyForEachBuilderTestNg::CreateReentrantNodeWithChild(std::function<void()> hook)
{
    auto node = AceType::MakeRefPtr<ReentrantMockUINode>(V2::TEXT_ETS_TAG, 1001);
    node->child_ = CreateTextNode(1002);
    node->onGetFrameChildByIndex_ = std::move(hook);
    return node;
}

RefPtr<ReentrantMockUINode> LazyForEachBuilderTestNg::CreateReentrantNode(std::function<void()> hook)
{
    auto node = AceType::MakeRefPtr<ReentrantMockUINode>();
    node->onGetFrameChildByIndex_ = std::move(hook);
    return node;
}

std::list<V2::Operation> LazyForEachBuilderTestNg::MakeOperations(std::initializer_list<V2::Operation> operations)
{
    return std::list<V2::Operation>(operations);
}

void LazyForEachBuilderTestNg::BuildDefaultItems(const RefPtr<LazyForEachBuilder>& builder)
{
    for (auto iter : LAZY_FOR_EACH_NODE_IDS_INT) {
        builder->GetChildByIndex(iter.value_or(0), true);
    }
}

void LazyForEachBuilderTestNg::MoveCachedItemsToExpiring(const RefPtr<LazyForEachBuilder>& builder)
{
    for (auto& [index, node] : builder->cachedItems_) {
        builder->expiringItem_.try_emplace(node.first, LazyForEachCacheChild(-1, std::move(node.second)));
    }
}

void LazyForEachBuilderTestNg::FillNodeListFromCachedItems(const RefPtr<LazyForEachBuilder>& builder)
{
    for (auto& [index, node] : builder->cachedItems_) {
        builder->nodeList_.emplace_back(node.first, node.second);
    }
}

void LazyForEachBuilderTestNg::ClearBuilderItems(const RefPtr<LazyForEachBuilder>& builder)
{
    builder->cachedItems_.clear();
    builder->expiringItem_.clear();
}

void LazyForEachBuilderTestNg::FillRecyclableNodes(const RefPtr<LazyForEachBuilder>& builder,
    const std::string& reuseId, const std::string& key, int32_t count, const std::string& separator)
{
    for (int32_t i = 0; i < count; ++i) {
        const std::string nodeKey = (i == 0) ? key : key + separator + std::to_string(i);
        auto node = CreateTextNode(1000 + i + 1);
        builder->RecordRecyclableNode(reuseId, nodeKey, AceType::WeakClaim(AceType::RawPtr(node)));
        builder->expiringItem_[nodeKey] = LazyForEachCacheChild(i, node);
    }
}

void LazyForEachBuilderTestNg::FillMixedCacheEntries(const RefPtr<LazyForEachBuilder>& builder)
{
    auto node = AceType::MakeRefPtr<NG::FrameNode>(V2::TEXT_ETS_TAG, 666, AceType::MakeRefPtr<NG::Pattern>());
    builder->cachedItems_[0] = LazyForEachChild("0", nullptr);
    builder->cachedItems_[1] = LazyForEachChild("1", nullptr);
    builder->cachedItems_[2] = LazyForEachChild("2", nullptr);
    builder->expiringItem_["1"] = LazyForEachCacheChild(-1, nullptr);
    builder->expiringItem_["2"] = LazyForEachCacheChild(5, nullptr);
    builder->expiringItem_["3"] = LazyForEachCacheChild(7, node);
}

void LazyForEachBuilderTestNg::FillCachedItemsWithTextNodes(const RefPtr<LazyForEachBuilder>& builder)
{
    builder->cachedItems_[0] = LazyForEachChild("key1", CreateTextNode(1001));
    builder->cachedItems_[1] = LazyForEachChild("key2", CreateTextNode(1002));
}

RefPtr<LazyForEachNode> LazyForEachBuilderTestNg::CreateLazyForEachNode()
{
    /**
     * @tc.steps: step1. Create Text and push it to view stack processor.
     * @tc.expected: Make Text as LazyForEach parent.
     */
    auto pattern = AceType::MakeRefPtr<Pattern>();
    auto frameNode = AceType::MakeRefPtr<FrameNode>(V2::TEXT_ETS_TAG, -1, pattern);
    pattern->AttachToFrameNode(frameNode);
    ViewStackProcessor::GetInstance()->Push(frameNode);

    /**
     * @tc.steps: step2. Invoke lazyForEach Create function.
     * @tc.expected: Create LazyForEachNode and can be pop from ViewStackProcessor.
     */
    LazyForEachModelNG lazyForEach;
    const RefPtr<LazyForEachActuator> mockLazyForEachActuator =
        AceType::MakeRefPtr<OHOS::Ace::Framework::MockLazyForEachBuilder>();
    lazyForEach.Create(mockLazyForEachActuator);
    auto lazyForEachNode = AceType::DynamicCast<LazyForEachNode>(ViewStackProcessor::GetInstance()->Finish());
    /**
     * @tc.steps: step3. Add children items to lazyForEachNode.
     */
    BuildDefaultItems(AceType::DynamicCast<LazyForEachBuilder>(mockLazyForEachActuator));
    return lazyForEachNode;
}

RefPtr<LazyForEachBuilder> LazyForEachBuilderTestNg::CreateLazyForEachBuilder(bool deleteExpiringItemImmediately)
{
    /**
     * @tc.steps: step1. Create Text and push it to view stack processor.
     * @tc.expected: Make Text as LazyForEach parent.
     */
    auto pattern = AceType::MakeRefPtr<Pattern>();
    auto frameNode = AceType::MakeRefPtr<FrameNode>(V2::TEXT_ETS_TAG, -1, pattern);
    pattern->AttachToFrameNode(frameNode);
    ViewStackProcessor::GetInstance()->Push(frameNode);

    /**
     * @tc.steps: step2. Invoke lazyForEach Create function.
     * @tc.expected: Create lazyForEachBuilder and can be pop from ViewStackProcessor.
     */
    LazyForEachModelNG lazyForEach;
    const RefPtr<LazyForEachActuator> mockLazyForEachActuator =
        AceType::MakeRefPtr<OHOS::Ace::Framework::MockLazyForEachBuilder>(deleteExpiringItemImmediately);
    lazyForEach.Create(mockLazyForEachActuator);
    auto lazyForEachNode = AceType::DynamicCast<LazyForEachNode>(ViewStackProcessor::GetInstance()->Finish());
    auto lazyForEachBuilder = AceType::DynamicCast<LazyForEachBuilder>(mockLazyForEachActuator);
    /**
     * @tc.steps: step3. Add children items to lazyForEachNode.
     */
    BuildDefaultItems(lazyForEachBuilder);
    return lazyForEachBuilder;
}

RefPtr<LazyForEachBuilder> LazyForEachBuilderTestNg::CreateEmptyLazyForEachBuilder(bool deleteExpiringItemImmediately)
{
    auto pattern = AceType::MakeRefPtr<Pattern>();
    auto frameNode = AceType::MakeRefPtr<FrameNode>(V2::TEXT_ETS_TAG, -1, pattern);
    pattern->AttachToFrameNode(frameNode);
    ViewStackProcessor::GetInstance()->Push(frameNode);

    LazyForEachModelNG lazyForEach;
    const RefPtr<LazyForEachActuator> mockLazyForEachActuator =
        AceType::MakeRefPtr<OHOS::Ace::Framework::MockLazyForEachBuilder>(deleteExpiringItemImmediately);
    lazyForEach.Create(mockLazyForEachActuator);
    auto lazyForEachNode = AceType::DynamicCast<LazyForEachNode>(ViewStackProcessor::GetInstance()->Finish());
    auto lazyForEachBuilder = AceType::DynamicCast<LazyForEachBuilder>(mockLazyForEachActuator);
    return lazyForEachBuilder;
}

RefPtr<LazyForEachBuilder> LazyForEachBuilderTestNg::CreateBareLazyForEachBuilder()
{
    LazyForEachModelNG lazyForEach;
    const RefPtr<LazyForEachActuator> mockLazyForEachActuator =
        AceType::MakeRefPtr<OHOS::Ace::Framework::MockLazyForEachBuilder>();
    lazyForEach.Create(mockLazyForEachActuator);
    return AceType::DynamicCast<LazyForEachBuilder>(mockLazyForEachActuator);
}

RefPtr<LazyForEachBuilder> LazyForEachBuilderTestNg::CreatePlainLazyForEachBuilder()
{
    return AceType::MakeRefPtr<OHOS::Ace::Framework::MockLazyForEachBuilder>();
}

/**
 * @tc.name: LazyForEachOnDataBulkChangedTest001
 * @tc.desc: Create LazyForEach.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachOnDataBulkChangedTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachNode with default children.
     * @tc.expected: Create LazyForEachNode success.
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    auto lazyForEachBuilder = lazyForEachNode->builder_;
    ASSERT_NE(lazyForEachBuilder, nullptr);

    lazyForEachNode->builder_ = nullptr;
    lazyForEachNode->children_.push_back(CreateNode(V2::TEXT_ETS_TAG));
    lazyForEachNode->OnDataAdded(INDEX_EQUAL_WITH_START_INDEX);
    lazyForEachNode->OnDataBulkChanged(INDEX_EQUAL_WITH_START_INDEX, INDEX_GREATER_THAN_END_INDEX);
    EXPECT_EQ(lazyForEachNode->children_.size(), 0);
    EXPECT_EQ(lazyForEachNode->tempChildren_.size(), 1);
}

/**
 * @tc.name: LazyForEachOnDataMoveToNewPlaceTest001
 * @tc.desc: Create LazyForEach.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachOnDataMoveToNewPlaceTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachNode with default children.
     * @tc.expected: Create LazyForEachNode success.
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    auto lazyForEachBuilder = lazyForEachNode->builder_;
    ASSERT_NE(lazyForEachBuilder, nullptr);

    lazyForEachNode->OnDataAdded(INDEX_GREATER_THAN_END_INDEX);
    lazyForEachNode->OnDataMoveToNewPlace(INDEX_EQUAL_WITH_START_INDEX, INDEX_GREATER_THAN_END_INDEX);
    lazyForEachNode->OnDataMoveToNewPlace(INDEX_EQUAL_WITH_START_INDEX, INDEX_EQUAL_WITH_START_INDEX);
    lazyForEachNode->OnDataMoveToNewPlace(INDEX_GREATER_THAN_END_INDEX, INDEX_EQUAL_WITH_START_INDEX);
    lazyForEachNode->OnDataMoveToNewPlace(INDEX_GREATER_THAN_END_INDEX, INDEX_GREATER_THAN_END_INDEX);

    lazyForEachNode->builder_ = nullptr;
    lazyForEachNode->children_.push_back(CreateNode(V2::TEXT_ETS_TAG));
    lazyForEachNode->OnDataAdded(INDEX_EQUAL_WITH_START_INDEX);
    lazyForEachNode->OnDataMoveToNewPlace(INDEX_EQUAL_WITH_START_INDEX, INDEX_GREATER_THAN_END_INDEX);
    lazyForEachNode->OnDataMoveToNewPlace(INDEX_EQUAL_WITH_START_INDEX, INDEX_EQUAL_WITH_START_INDEX);
    EXPECT_EQ(lazyForEachNode->children_.size(), 0);
    EXPECT_EQ(lazyForEachNode->tempChildren_.size(), 1);
}

/**
 * @tc.name: LazyForEachOnDatasetChangeTest001
 * @tc.desc: Create LazyForEach.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachOnDatasetChangeTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachNode with default children.
     * @tc.expected: Create LazyForEachNode success.
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    auto lazyForEachBuilder = lazyForEachNode->builder_;
    ASSERT_NE(lazyForEachBuilder, nullptr);

    lazyForEachBuilder->OnDataAdded(INDEX_0);
    auto DataOperations = MakeOperations({ V2::Operation { .type = "text" } });
    BuildDefaultItems(lazyForEachBuilder);
    lazyForEachNode->OnDataAdded(INDEX_GREATER_THAN_END_INDEX);
    lazyForEachNode->OnDatasetChange(DataOperations);
    lazyForEachNode->builder_ = nullptr;
    lazyForEachNode->children_.push_back(CreateNode(V2::TEXT_ETS_TAG));
    lazyForEachNode->OnDatasetChange(DataOperations);
    EXPECT_EQ(lazyForEachNode->children_.size(), 0);
    EXPECT_EQ(lazyForEachNode->tempChildren_.size(), 1);
    lazyForEachNode->OnDatasetChange(DataOperations);
    EXPECT_EQ(lazyForEachNode->children_.size(), 0);
    EXPECT_EQ(lazyForEachNode->tempChildren_.size(), 1);
}

/**
 * @tc.name: LazyForEachOnDatasetChangeTest002
 * @tc.desc: Test OnDatasetChange.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachOnDatasetChangeTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachNode
     * @tc.expected: Create LazyForEachNode success.
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    auto lazyForEachBuilder = lazyForEachNode->builder_;
    ASSERT_NE(lazyForEachBuilder, nullptr);
    /**
     * @tc.steps: step2. Invoke OnDatasetChange function.
     * @tc.expected: Create delete operation and Invoke OnDatasetChange function.
     */
    lazyForEachBuilder->UpdateHistoricalTotalCount(lazyForEachBuilder->GetTotalCount());
    auto DataOperations = MakeOperations({ V2::Operation { .type = "delete", .index = INDEX_0, .count = 1 } });
    lazyForEachNode->OnDatasetChange(DataOperations);
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    pipeline->FlushBuild();
    EXPECT_EQ(lazyForEachNode->builder_->cachedItems_.size(), 6);
    EXPECT_EQ(lazyForEachNode->builder_->operationList_.size(), 0);
}

/**
 * @tc.name: LazyForEachGetFrameChildByIndexTest001
 * @tc.desc: Create LazyForEach, update its Items and invoke :GetFrameChildByIndex function.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachGetFrameChildByIndexTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachNode with default children.
     * @tc.expected: Create LazyForEachNode success.
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    EXPECT_TRUE(lazyForEachNode->GetTag() == V2::JS_LAZY_FOR_EACH_ETS_TAG);

    lazyForEachNode->GetFrameChildByIndex(0, true, true);
    EXPECT_TRUE(lazyForEachNode->ids_.empty());
}

/**
 * @tc.name: LazyForEachOnDataBulkChangedTest002
 * @tc.desc: Create LazyForEach, update its Items and invoke :GetFrameChildByIndex function.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachOnDataBulkChangedTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachNode with default children.
     * @tc.expected: Create LazyForEachNode success.
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    auto lazyForEachBuilder = lazyForEachNode->builder_;
    ASSERT_NE(lazyForEachBuilder, nullptr);

    EXPECT_EQ(lazyForEachBuilder->OnGetTotalCount(), 7);
    lazyForEachBuilder->OnDataBulkChanged(0, 5);
    EXPECT_EQ(lazyForEachBuilder->OnGetTotalCount(), 2);
    lazyForEachBuilder->OnDataBulkChanged(10, 20);
    EXPECT_EQ(lazyForEachBuilder->OnGetTotalCount(), 2);
}

/**
 * @tc.name: LazyForEachCollectIndexChangedCountTest001
 * @tc.desc: Create LazyForEach, update its Items and invoke :GetFrameChildByIndex function.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachCollectIndexChangedCountTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachNode with default children.
     * @tc.expected: Create LazyForEachNode success.
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    auto lazyForEachBuilder = lazyForEachNode->builder_;
    ASSERT_NE(lazyForEachBuilder, nullptr);

    std::map<int32_t, OperationInfo> operationList;
    OperationInfo itemInfo;
    operationList[7] = itemInfo;
    operationList[8] = itemInfo;

    std::map<int32_t, int32_t> indexChangedMap;
    indexChangedMap[1] = 1;
    indexChangedMap[2] = 2;
    indexChangedMap[3] = 3;
    indexChangedMap[4] = 4;
    indexChangedMap[5] = 5;
    indexChangedMap[6] = 6;

    lazyForEachBuilder->operationList_ = operationList;
    EXPECT_EQ(indexChangedMap.size(), 6);
    lazyForEachBuilder->CollectIndexChangedCount(indexChangedMap);
    EXPECT_EQ(indexChangedMap.size(), 8);
}

/**
 * @tc.name: LazyForEachOperateDeleteTest001
 * @tc.desc: Create LazyForEach, update its Items and invoke :GetFrameChildByIndex function.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachOperateDeleteTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachNode with default children.
     * @tc.expected: Create LazyForEachNode success.
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    auto lazyForEachBuilder = lazyForEachNode->builder_;
    ASSERT_NE(lazyForEachBuilder, nullptr);

    V2::Operation operation1 = {.type = "delete", .index = INDEX_0, .count = INDEX_8};
    int32_t num;
    num = 1;
    lazyForEachBuilder->OperateDelete(operation1, num);

    V2::Operation operation2 = {.type = "delete", .index = INDEX_8, .count = INDEX_8};
    lazyForEachBuilder->OperateDelete(operation2, num);
}

/**
 * @tc.name: LazyForEachOperateChangeTest001
 * @tc.desc: Create LazyForEach, update its Items and invoke :GetFrameChildByIndex function.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachOperateChangeTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachNode with default children.
     * @tc.expected: Create LazyForEachNode success.
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    auto lazyForEachBuilder = lazyForEachNode->builder_;
    ASSERT_NE(lazyForEachBuilder, nullptr);

    lazyForEachBuilder->OnDatasetChange(
        MakeOperations({ V2::Operation { .type = "change", .index = INDEX_0, .count = INDEX_8 } }));
}

/**
 * @tc.name: LazyForEachOperateMoveTest001
 * @tc.desc: Create LazyForEach, update its Items and invoke :GetFrameChildByIndex function.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachOperateMoveTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachNode with default children.
     * @tc.expected: Create LazyForEachNode success.
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    auto lazyForEachBuilder = lazyForEachNode->builder_;
    ASSERT_NE(lazyForEachBuilder, nullptr);

    lazyForEachBuilder->OnDatasetChange(MakeOperations({
        V2::Operation { .type = "move", .index = INDEX_0, .count = INDEX_8, .coupleIndex = std::pair(8, 8) },
        V2::Operation { .type = "move", .index = INDEX_0, .count = INDEX_8, .coupleIndex = std::pair(0, 8) },
        V2::Operation { .type = "move", .index = INDEX_3, .key = "", .coupleIndex = std::pair(0, 1) },
    }));
}

/**
 * @tc.name: LazyForEachOperateExchangeTest001
 * @tc.desc: Create LazyForEach, update its Items and invoke :GetFrameChildByIndex function.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachOperateExchangeTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachNode with default children.
     * @tc.expected: Create LazyForEachNode success.
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    auto lazyForEachBuilder = lazyForEachNode->builder_;
    ASSERT_NE(lazyForEachBuilder, nullptr);

    lazyForEachBuilder->OnDatasetChange(MakeOperations({
        V2::Operation { .type = "exchange", .index = INDEX_0, .count = INDEX_8, .coupleIndex = std::pair(1, 3) },
        V2::Operation { .type = "exchange", .index = INDEX_0, .count = INDEX_8, .coupleIndex = std::pair(20, 3) },
        V2::Operation { .type = "exchange", .index = INDEX_3, .coupleKey = std::pair("", ""),
            .coupleIndex = std::pair(0, 20) },
        V2::Operation { .type = "exchange", .index = INDEX_3, .coupleKey = std::pair("1", "1"),
            .coupleIndex = std::pair(0, 20) },
    }));
}

/**
 * @tc.name: LazyForEachOperateReloadTest001
 * @tc.desc: Create LazyForEach, update its Items and invoke :GetFrameChildByIndex function.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachOperateReloadTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachNode with default children.
     * @tc.expected: Create LazyForEachNode success.
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    auto lazyForEachBuilder = lazyForEachNode->builder_;
    ASSERT_NE(lazyForEachBuilder, nullptr);

    EXPECT_EQ(lazyForEachBuilder->OnGetTotalCount(), 7);
    lazyForEachBuilder->OnDatasetChange(MakeOperations(
        { V2::Operation { .type = "reload", .index = INDEX_0, .count = INDEX_8, .coupleIndex = std::pair(1, 3) } }));
    EXPECT_EQ(lazyForEachBuilder->OnGetTotalCount(), 0);
}

/**
 * @tc.name: LazyForEachThrowRepeatOperationErrorTest001
 * @tc.desc: Create LazyForEach, update its Items and invoke :GetFrameChildByIndex function.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachThrowRepeatOperationErrorTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachNode with default children.
     * @tc.expected: Create LazyForEachNode success.
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    auto lazyForEachBuilder = lazyForEachNode->builder_;
    ASSERT_NE(lazyForEachBuilder, nullptr);

    lazyForEachBuilder->ThrowRepeatOperationError(INDEX_0);
}

/**
 * @tc.name: LazyForEachRecycleChildByIndexTest001
 * @tc.desc: Create LazyForEach, update its Items and invoke :GetFrameChildByIndex function.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachRecycleChildByIndexTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachNode with default children.
     * @tc.expected: Create LazyForEachNode success.
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    auto lazyForEachBuilder = lazyForEachNode->builder_;
    ASSERT_NE(lazyForEachBuilder, nullptr);

    lazyForEachBuilder->OnDatasetChange(MakeOperations(
        { V2::Operation { .type = "add", .index = INDEX_0, .count = INDEX_8, .coupleIndex = std::pair(1, 3) } }));
    lazyForEachBuilder->OnDataAdded(INDEX_GREATER_THAN_END_INDEX);

    lazyForEachBuilder->RecycleChildByIndex(INDEX_1);

    lazyForEachBuilder->RecycleChildByIndex(8);
}

/**
 * @tc.name: LazyForEachRecordOutOfBoundaryNodesTest001
 * @tc.desc: Create LazyForEach, update its Items and invoke :GetFrameChildByIndex function.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachRecordOutOfBoundaryNodesTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachNode with default children.
     * @tc.expected: Create LazyForEachNode success.
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    auto lazyForEachBuilder = lazyForEachNode->builder_;
    ASSERT_NE(lazyForEachBuilder, nullptr);

    EXPECT_EQ(lazyForEachBuilder->outOfBoundaryNodes_.size(), 0);
    lazyForEachBuilder->RecordOutOfBoundaryNodes(INDEX_0);
    EXPECT_EQ(lazyForEachBuilder->outOfBoundaryNodes_.size(), 1);
}

/**
 * @tc.name: LazyForEachRecycleItemsOutOfBoundaryTest001
 * @tc.desc: Create LazyForEach, update its Items and invoke :GetFrameChildByIndex function.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachRecycleItemsOutOfBoundaryTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachNode with default children.
     * @tc.expected: Create LazyForEachNode success.
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    auto lazyForEachBuilder = lazyForEachNode->builder_;
    ASSERT_NE(lazyForEachBuilder, nullptr);

    lazyForEachBuilder->outOfBoundaryNodes_ = LAZY_FOR_EACH_ITEMS;
    EXPECT_EQ(lazyForEachBuilder->outOfBoundaryNodes_.size(), LAZY_FOR_EACH_ITEMS.size());
    lazyForEachBuilder->RecycleItemsOutOfBoundary();
    EXPECT_EQ(lazyForEachBuilder->outOfBoundaryNodes_.size(), 0);
}

/**
 * @tc.name: LazyForEachOnDataDeletedTest001
 * @tc.desc: Test OnDataDeleted.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachOnDataDeletedTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachNode
     * @tc.expected: Create LazyForEachNode success.
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    auto lazyForEachBuilder = lazyForEachNode->builder_;
    ASSERT_NE(lazyForEachBuilder, nullptr);
    /**
     * @tc.steps: step2. Invoke OnDataDeleted function.
     * @tc.expected: Create delete operation and Invoke OnDataDeleted function.
     */
    lazyForEachBuilder->UpdateHistoricalTotalCount(lazyForEachBuilder->GetTotalCount());
    lazyForEachNode->OnDataDeleted(INDEX_0);
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    pipeline->FlushBuild();
    EXPECT_EQ(lazyForEachNode->builder_->cachedItems_.size(), 6);
    EXPECT_EQ(lazyForEachNode->builder_->operationList_.size(), 0);
}

/**
 * @tc.name: LazyForEachBuilder01
 * @tc.desc: LazyForEachBuilder::GetChildByIndex
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachBuilder01, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateBareLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);

    /**
     * @tc.steps: step1. iter->second.second == nullptr;
     */
    std::string str0 = "0";
    lazyForEachBuilder->cachedItems_[0] = LazyForEachChild(str0, nullptr);
    auto step1 = lazyForEachBuilder->GetChildByIndex(0, true);
    EXPECT_EQ(step1.first.size(), 1);

    /**
     * @tc.steps: step2. keyIter != expiringItem_.end(), keyIter->second.second == nullptr;
     */
    std::string str1 = "1";
    lazyForEachBuilder->cachedItems_[1] = LazyForEachChild(str1, nullptr);
    lazyForEachBuilder->expiringItem_[str1] = LazyForEachCacheChild(1, nullptr);
    auto step2 = lazyForEachBuilder->GetChildByIndex(1, true);
    EXPECT_EQ(step2.first.size(), 1);

    /**
     * @tc.steps: step3. keyIter != expiringItem_.end(), keyIter->second.second != nullptr;
     */
    auto iter02 = lazyForEachBuilder->cachedItems_.find(0);
    std::string str2 = "2";
    lazyForEachBuilder->cachedItems_[2] = LazyForEachChild(str2, nullptr);
    lazyForEachBuilder->expiringItem_[str2] = LazyForEachCacheChild(2, iter02->second.second);
    auto step3 = lazyForEachBuilder->GetChildByIndex(2, true);
    EXPECT_EQ(step3.first.size(), 1);

    /**
     * @tc.steps: step4. isCache == true;
     */
    auto iter03 = lazyForEachBuilder->cachedItems_.find(0);
    std::string str3 = "3";
    lazyForEachBuilder->cachedItems_[3] = LazyForEachChild(str3, nullptr);
    lazyForEachBuilder->expiringItem_[str3] = LazyForEachCacheChild(3, iter03->second.second);
    auto step4 = lazyForEachBuilder->GetChildByIndex(3, true, true);
    EXPECT_EQ(step4.first.size(), 1);

    /**
     * @tc.steps: step5. needBuild == false;
     */
    std::string str4 = "4";
    lazyForEachBuilder->cachedItems_[4] = LazyForEachChild(str4, nullptr);
    auto step5 = lazyForEachBuilder->GetChildByIndex(4, false);
    EXPECT_EQ(step5.first.size(), 0);

    /**
     * @tc.steps: step6. useNewInterface_ == true, isCache == true;
     */
    std::string str5 = "5";
    lazyForEachBuilder->cachedItems_[5] = LazyForEachChild(str5, nullptr);
    lazyForEachBuilder->useNewInterface_ = true;
    auto step6 = lazyForEachBuilder->GetChildByIndex(5, true, true);
    EXPECT_EQ(step6.first.size(), 1);
}

/**
 * @tc.name: LazyForEachBuilder02
 * @tc.desc: LazyForEachBuilder::ConvertFromToIndex
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachBuilder02, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateBareLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);

    /**
     * @tc.steps: step1. !moveFromTo_;
     */
    auto step1 = lazyForEachBuilder->ConvertFromToIndex(0);
    EXPECT_EQ(step1, 0);

    /**
     * @tc.steps: step2. (1, 1);
     */
    lazyForEachBuilder->moveFromTo_.emplace(1, 1);
    auto step2 = lazyForEachBuilder->ConvertFromToIndex(0);
    EXPECT_EQ(step2, 0);

    /**
     * @tc.steps: step3. moveFromTo_.value().second == index;
     */
    lazyForEachBuilder->moveFromTo_.value().second = 0;
    auto step3 = lazyForEachBuilder->ConvertFromToIndex(0);
    EXPECT_EQ(step3, 1);

    /**
     * @tc.steps: step4. (0, 0);
     */
    lazyForEachBuilder->moveFromTo_.value().first = 0;
    lazyForEachBuilder->moveFromTo_.value().second = 0;
    auto step4 = lazyForEachBuilder->ConvertFromToIndex(1);
    EXPECT_EQ(step4, 1);

    /**
     * @tc.steps: step5. (0, 2);
     */
    lazyForEachBuilder->moveFromTo_.value().first = 0;
    lazyForEachBuilder->moveFromTo_.value().second = 2;
    auto step5 = lazyForEachBuilder->ConvertFromToIndex(1);
    EXPECT_EQ(step5, 2);

    /**
     * @tc.steps: step6. (2, 0);
     */
    lazyForEachBuilder->moveFromTo_.value().first = 2;
    lazyForEachBuilder->moveFromTo_.value().second = 0;
    auto step6 = lazyForEachBuilder->ConvertFromToIndex(1);
    EXPECT_EQ(step6, 0);
}

/**
 * @tc.name: LazyForEachBuilder03
 * @tc.desc: LazyForEachBuilder::PreBuild
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachBuilder03, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateBareLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);
    auto lazyForEachNode = AceType::DynamicCast<LazyForEachNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(lazyForEachNode != nullptr && lazyForEachNode->GetTag() == V2::JS_LAZY_FOR_EACH_ETS_TAG);
    BuildDefaultItems(lazyForEachBuilder);
    MoveCachedItemsToExpiring(lazyForEachBuilder);
    LayoutConstraintF layoutConstraint;

    /**
     * @tc.steps: step1. all == false;
     */
    auto step1 = lazyForEachBuilder->PreBuild(10, layoutConstraint, true);
    EXPECT_TRUE(step1);

    /**
     * @tc.steps: step2. itemConstraint, startIndex_ != -1;
     */
    layoutConstraint.parentIdealSize = OptionalSizeF(768, 1024);
    layoutConstraint.selfIdealSize = OptionalSizeF(480, 960);
    lazyForEachBuilder->startIndex_ = 3;
    lazyForEachBuilder->activeRangeStart_ = 3;
    auto step2 = lazyForEachBuilder->PreBuild(10, layoutConstraint, true);
    EXPECT_TRUE(step2);

    /**
     * @tc.steps: step3. startIndex_ != -1 && endIndex_ != -1;
     */
    lazyForEachBuilder->endIndex_ = 1;
    lazyForEachBuilder->activeRangeEnd_ = 1;
    auto step3 = lazyForEachBuilder->PreBuild(10, layoutConstraint, true);
    EXPECT_TRUE(step3);

    /**
     * @tc.steps: step4. !canRunLongPredictTask;
     */
    auto step4 = lazyForEachBuilder->PreBuild(10, layoutConstraint, false);
    EXPECT_FALSE(step4);

    /**
     * @tc.steps: step5. Set cacheCount_ is 7 and check PreBuild fuction;
     */
    lazyForEachBuilder->SetCacheCount(7);
    lazyForEachBuilder->cachedCountStart_ = 7;
    lazyForEachBuilder->cachedCountEnd_ = 7;
    auto step5 = lazyForEachBuilder->PreBuild(10, layoutConstraint, true);
    EXPECT_FALSE(step5);

    /**
     * @tc.steps: step6. Set cacheCount_ is 7 and check PreBuild fuction;
     */
    lazyForEachBuilder->preBuildingIndex_ = 0;
    auto step6 = lazyForEachBuilder->PreBuild(10, layoutConstraint, true);
    EXPECT_FALSE(step6);
}

/**
 * @tc.name: LazyForEachBuilder04
 * @tc.desc: LazyForEachBuilder::OnDataBulkChanged
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachBuilder04, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateBareLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);

    /**
     * @tc.steps: step1. cachedItems_.empty();
     */
    auto step1 = lazyForEachBuilder->OnDataBulkChanged(0, 0);
    EXPECT_EQ(step1.size(), 0);

    /**
     * @tc.steps: step1. node.first;
     */
    std::string str0 = "0";
    lazyForEachBuilder->cachedItems_[0] = LazyForEachChild(str0, nullptr);
    lazyForEachBuilder->expiringItem_[str0] = LazyForEachCacheChild(2, nullptr);
    std::string str1 = "1";
    lazyForEachBuilder->cachedItems_[1] = LazyForEachChild(str1, nullptr);
    lazyForEachBuilder->expiringItem_[str1] = LazyForEachCacheChild(7, nullptr);
    std::string str2 = "2";
    lazyForEachBuilder->cachedItems_[2] = LazyForEachChild(str2, nullptr);
    lazyForEachBuilder->expiringItem_[str2] = LazyForEachCacheChild(0, nullptr);
    lazyForEachBuilder->OnDataBulkChanged(1, 5);
    EXPECT_EQ(lazyForEachBuilder->expiringItem_[str0].first, -1);
    EXPECT_EQ(lazyForEachBuilder->expiringItem_[str1].first, 7);
    EXPECT_EQ(lazyForEachBuilder->expiringItem_[str2].first, 0);
}

/**
 * @tc.name: LazyForEachBuilder05
 * @tc.desc: LazyForEachBuilder::RecycleChildByIndex
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachBuilder05, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateBareLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);

    /**
     * @tc.steps: step1. !iter->second.second;
     */
    std::string str0 = "0";
    lazyForEachBuilder->cachedItems_[0] = LazyForEachChild(str0, nullptr);
    lazyForEachBuilder->RecycleChildByIndex(0);
    EXPECT_EQ(lazyForEachBuilder->cachedItems_.size(), 1);

    /**
     * @tc.steps: step2. !dummyNode;
     */
    std::string str1 = "1";
    lazyForEachBuilder->cachedItems_[1] = LazyForEachChild(str1, nullptr);
    lazyForEachBuilder->GetChildByIndex(1, true);
    lazyForEachBuilder->RecycleChildByIndex(1);
    EXPECT_EQ(lazyForEachBuilder->cachedItems_.size(), 2);

    /**
     * @tc.steps: step3. dummyNode;
     */
    std::string str2 = "2";
    lazyForEachBuilder->cachedItems_[2] = LazyForEachChild(str2, nullptr);
    lazyForEachBuilder->GetChildByIndex(2, true);
    auto iter = lazyForEachBuilder->cachedItems_.find(2);
    iter->second.second->SetNeedCallChildrenUpdate(true);
    iter->second.second->debugLine_ = str2;
    lazyForEachBuilder->RecycleChildByIndex(2);
    EXPECT_EQ(lazyForEachBuilder->cachedItems_.size(), 3);
}

/**
 * @tc.name: LazyForEachBuilder06
 * @tc.desc: LazyForEachBuilder::OnDataBulkDeleted
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachBuilder06, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateBareLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);

    /**
     * @tc.steps: step1. Override the branch of the judgment expiringItem_;
     */
    std::string str1 = "1";
    std::string str2 = "3";
    lazyForEachBuilder->cachedItems_[1] = LazyForEachChild(str1, nullptr);
    lazyForEachBuilder->expiringItem_[str1] = LazyForEachCacheChild(1, nullptr);
    lazyForEachBuilder->expiringItem_[str2] = LazyForEachCacheChild(3, nullptr);
    lazyForEachBuilder->OnDataBulkDeleted(2, 5);
    EXPECT_EQ(lazyForEachBuilder->nodeList_.size(), 0);

    /**
     * @tc.steps: step1. Override the branch of the judgment cachedItems_;
     */
    lazyForEachBuilder->cachedItems_[3] = LazyForEachChild(str2, nullptr);
    lazyForEachBuilder->OnDataBulkDeleted(2, 5);
    EXPECT_NE(lazyForEachBuilder->nodeList_.size(), 0);
}

/**
 * @tc.name: LazyForEachBuilder07
 * @tc.desc: LazyForEachBuilder::OnDataBulkDeleted
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachBuilder07, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateBareLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);

    /**
     * @tc.steps: step1. operation.index >= totalCountOfOriginalDataset_;
     */
    V2::Operation operation;
    operation.index = 0;
    int32_t initialIndex = 0;
    std::map<int32_t, LazyForEachChild> cachedTemp;
    std::map<int32_t, LazyForEachChild> expiringTemp;
    lazyForEachBuilder->OperateChange(operation, initialIndex, cachedTemp, expiringTemp);
    EXPECT_EQ(lazyForEachBuilder->operationList_.size(), 0);

    /**
     * @tc.steps: step2. !indexExist == operationList_.end();
     */
    lazyForEachBuilder->totalCountOfOriginalDataset_ = 1;
    OperationInfo operationinfo;
    lazyForEachBuilder->operationList_[1] = operationinfo;
    lazyForEachBuilder->OperateChange(operation, initialIndex, cachedTemp, expiringTemp);
    EXPECT_EQ(lazyForEachBuilder->operationList_.size(), 1);

    /**
     * @tc.steps: step3. !operation.key.empty();
     */
    std::string str0 = "0";
    expiringTemp[0] = LazyForEachChild(str0, nullptr);
    cachedTemp[0] = LazyForEachChild(str0, nullptr);
    operation.key = "0";
    lazyForEachBuilder->OperateChange(operation, initialIndex, cachedTemp, expiringTemp);
    EXPECT_EQ(lazyForEachBuilder->operationList_.size(), 2);

    /**
     * @tc.steps: step4. !indexExist == operationList_.end();
     */
    lazyForEachBuilder->operationList_[0] = operationinfo;
    lazyForEachBuilder->OperateChange(operation, initialIndex, cachedTemp, expiringTemp);
    EXPECT_EQ(lazyForEachBuilder->operationList_.size(), 2);
}

/**
 * @tc.name: LazyForEachBuilder08
 * @tc.desc: LazyForEachBuilder::GetAllItems
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachBuilder08, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachBuilder
     * @tc.expected: Create LazyForEachBuilder success.
     */
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);
    MoveCachedItemsToExpiring(lazyForEachBuilder);
    FillNodeListFromCachedItems(lazyForEachBuilder);

    /**
     * @tc.steps: step2. LazyForEachBuilder::GetAllItems(std::vector<UINode*>& items)
     */
    std::vector<UINode*> children;
    lazyForEachBuilder->GetAllItems(children);
    EXPECT_EQ(lazyForEachBuilder->cachedItems_.size(), 7);
    EXPECT_EQ(lazyForEachBuilder->expiringItem_.size(), 7);
    EXPECT_EQ(lazyForEachBuilder->nodeList_.size(), 7);

    /**
     * @tc.steps: step3. Mock the UINode of expiringItem_ is nullptr and the other is not nullptr
     */
    std::list<std::pair<std::string, RefPtr<UINode>>> childList;
    lazyForEachBuilder->needTransition = true;
    lazyForEachBuilder->expiringItem_["0"].second = nullptr;
    lazyForEachBuilder->expiringItem_["1"].second->GetFrameChildByIndex(0, true)->onMainTree_ = true;
    lazyForEachBuilder->Transit(childList);
    EXPECT_EQ(childList.size(), 1);

    /**
     * @tc.steps: step4. !node.second
     */
    childList.clear();
    lazyForEachBuilder->cachedItems_[0].second = nullptr;
    lazyForEachBuilder->GetItems(childList);
    EXPECT_EQ(childList.size(), 0);

    /**
     * @tc.steps: step5. iter->first < index
     */
    lazyForEachBuilder->expiringItem_["2"].first = 2;
    lazyForEachBuilder->OnDatasetChange(
        MakeOperations({ V2::Operation { .type = "change", .index = INDEX_0, .count = INDEX_3 } }));
    EXPECT_EQ(lazyForEachBuilder->operationList_.size(), 0);

    /**
     * @tc.steps: step6. info.moveIn || info.isExchange
     */
    lazyForEachBuilder->OnDatasetChange(MakeOperations({ V2::Operation { .type = "move", .index = INDEX_0,
        .count = INDEX_8, .coupleIndex = std::pair(8, 8) } }));
    EXPECT_EQ(lazyForEachBuilder->operationList_.size(), 0);
}

/**
 * @tc.name: LazyForEachBuilder09
 * @tc.desc: LazyForEachBuilder::OnDatasetChange
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachBuilder09, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachBuilder
     * @tc.expected: Create LazyForEachBuilder success.
     */
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);
    MoveCachedItemsToExpiring(lazyForEachBuilder);
    FillNodeListFromCachedItems(lazyForEachBuilder);

    /**
     * @tc.steps: step2. cacheChild.first > -1
     */
    lazyForEachBuilder->expiringItem_["0"].first = 0;
    lazyForEachBuilder->OnDatasetChange(
        MakeOperations({ V2::Operation { .type = "change", .index = INDEX_0, .count = INDEX_8 } }));
    EXPECT_EQ(lazyForEachBuilder->operationList_.size(), 0);

    /**
     * @tc.steps: step3. indexChangedMap can not find the node
     */
    lazyForEachBuilder->OnDatasetChange(MakeOperations({ V2::Operation { .type = "add", .index = INDEX_8,
        .count = INDEX_8, .coupleIndex = std::pair(1, 3) } }));
    EXPECT_EQ(lazyForEachBuilder->operationList_.size(), 0);

    /**
     * @tc.steps: step4. !operation.key.empty()
     */
    lazyForEachBuilder->OnDatasetChange(MakeOperations({ V2::Operation { .type = "add", .index = INDEX_0,
        .count = INDEX_8, .coupleIndex = std::pair(1, 3), .key = "0" } }));
    EXPECT_EQ(lazyForEachBuilder->operationList_.size(), 0);

    /**
     * @tc.steps: step5. operation.keyList.size() >= static_cast<size_t>(1)
     */
    lazyForEachBuilder->OnDatasetChange(MakeOperations({ V2::Operation { .type = "add", .index = INDEX_0,
        .count = INDEX_8, .coupleIndex = std::pair(1, 3), .keyList = { "0" } } }));
    EXPECT_EQ(lazyForEachBuilder->operationList_.size(), 0);
}

/**
 * @tc.name: LazyForEachBuilder10
 * @tc.desc: LazyForEachBuilder::OperateMove
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachBuilder10, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachBuilder
     * @tc.expected: Create LazyForEachBuilder success.
     */
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);

    /**
     * @tc.steps: step2. !ValidateIndex(operation.coupleIndex.first, operation.type)
     */
    V2::Operation operation;
    operation.index = 0;
    operation.type = "move";
    operation.count = 8;
    operation.coupleIndex = std::pair(8, 8);
    int32_t initialIndex = 0;
    lazyForEachBuilder->totalCountOfOriginalDataset_ = 9;
    std::map<int32_t, LazyForEachChild> cachedTemp;
    std::map<int32_t, LazyForEachChild> expiringTemp;
    lazyForEachBuilder->OperateMove(operation, initialIndex, cachedTemp, expiringTemp);
    EXPECT_EQ(lazyForEachBuilder->operationList_.size(), 1);

    /**
     * @tc.steps: step3. fromIndexExist == operationList_.end()
     */
    std::string str0 = "0";
    expiringTemp[0] = LazyForEachChild(str0, nullptr);
    cachedTemp[0] = LazyForEachChild(str0, nullptr);
    OperationInfo operationinfo;
    lazyForEachBuilder->operationList_[0] = operationinfo;
    lazyForEachBuilder->OperateMove(operation, initialIndex, cachedTemp, expiringTemp);
    EXPECT_EQ(lazyForEachBuilder->operationList_.size(), 2);
}

/**
 * @tc.name: LazyForEachBuilder11
 * @tc.desc: LazyForEachBuilder::OperateExchange
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachBuilder11, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachBuilder
     * @tc.expected: Create LazyForEachBuilder success.
     */
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    ASSERT_NE(lazyForEachBuilder, nullptr);

    /**
     * @tc.steps: step2. !ValidateIndex(operation.coupleIndex.first, operation.type)
     */
    V2::Operation operation;
    operation.index = 0;
    operation.type = "exchange";
    operation.count = 8;
    operation.coupleIndex = std::pair(1, 3);
    int32_t initialIndex = 0;
    lazyForEachBuilder->totalCountOfOriginalDataset_ = 9;
    std::map<int32_t, LazyForEachChild> cachedTemp;
    std::map<int32_t, LazyForEachChild> expiringTemp;
    lazyForEachBuilder->OperateExchange(operation, initialIndex, cachedTemp, expiringTemp);
    EXPECT_EQ(lazyForEachBuilder->operationList_.size(), 2);

    /**
     * @tc.steps: step3. fromIndexExist == operationList_.end()
     */
    std::string str0 = "0";
    expiringTemp[0] = LazyForEachChild(str0, nullptr);
    cachedTemp[0] = LazyForEachChild(str0, nullptr);
    OperationInfo operationinfo;
    lazyForEachBuilder->operationList_[0] = operationinfo;
    lazyForEachBuilder->OperateExchange(operation, initialIndex, cachedTemp, expiringTemp);
    EXPECT_EQ(lazyForEachBuilder->operationList_.size(), 3);

    /**
     * @tc.steps: step4. moveFromTo_ is not null
     */
    lazyForEachBuilder->moveFromTo_ = { 1, 3 };
    lazyForEachBuilder->UpdateMoveFromTo(2, 4);
    EXPECT_EQ(lazyForEachBuilder->moveFromTo_.value().second, 4);
}

/**
 * @tc.name: LazyForEachBuilder12
 * @tc.desc: Create LazyForEach, invoke OnDatasetChange function.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachBuilder12, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachNode
     * @tc.expected: Create LazyForEachNode success.
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);

    auto DataOperations = MakeOperations({ V2::Operation { .type = "add", .index = INDEX_0, .count = 1 } });

    lazyForEachNode->builder_->OnDatasetChange(DataOperations);
    lazyForEachNode->OnDatasetChange(DataOperations);
    EXPECT_EQ(lazyForEachNode->builder_->cachedItems_.size(), 7);
    EXPECT_EQ(lazyForEachNode->builder_->operationList_.size(), 0);

    BuildDefaultItems(lazyForEachNode->builder_);
    EXPECT_EQ(lazyForEachNode->builder_->cachedItems_.size(), 9);
    EXPECT_EQ(lazyForEachNode->builder_->operationList_.size(), 0);
}

/**
 * @tc.name: LazyForEachBuilder13
 * @tc.desc: Create LazyForEach, update its Items and invoke InitDragManager function.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachBuilder13, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachNode
     * @tc.expected: Create LazyForEachNode success.
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);

    /**
     * @tc.steps: step2. parentNode->GetTag() != V2::LIST_ETS_TAG.
     * @tc.expected: LazyForEachNode ids_ will be cleared.
     */
    auto parentNode = CreateNode(V2::TEXT_ETS_TAG);
    lazyForEachNode->SetParent(parentNode);
    auto frameChild = AceType::DynamicCast<FrameNode>(lazyForEachNode->GetFrameChildByIndex(0, true));
    lazyForEachNode->InitDragManager(frameChild);
    EXPECT_TRUE(lazyForEachNode->ids_.empty());

    /**
     * @tc.steps: step3. Invoke NotifyCountChange.
     * @tc.expected: LazyForEachNode ids_ will be cleared.
     */
    parentNode = CreateNode(V2::LIST_ETS_TAG);
    lazyForEachNode->SetParent(parentNode);
    lazyForEachNode->InitDragManager(frameChild);
    EXPECT_TRUE(lazyForEachNode->ids_.empty());
}

/**
 * @tc.name: LazyForEachBuilder14
 * @tc.desc: Create LazyForEach, update its Items and invoke GetFrameChildByIndex function.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachBuilder14, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LazyForEachNode
     * @tc.expected: Create LazyForEachNode success.
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);

    /**
     * @tc.steps: step2. Invoke GetFrameChildByIndex.
     * @tc.expected: LazyForEachNode ids_ will be cleared.
     */
    lazyForEachNode->needPredict_ = false;
    EXPECT_NE(lazyForEachNode->GetFrameChildByIndex(0, true, true), nullptr);

    lazyForEachNode->needPredict_ = false;
    EXPECT_NE(lazyForEachNode->GetFrameChildByIndex(0, true, true, true), nullptr);

    lazyForEachNode->needPredict_ = false;
    EXPECT_NE(lazyForEachNode->GetFrameChildByIndex(0, true, false, true), nullptr);

    /**
     * @tc.steps: step3. Invoke GetFrameChildByIndex.
     * @tc.expected: LazyForEachNode ids_ will be cleared.
     */
    lazyForEachNode->needPredict_ = true;
    EXPECT_NE(lazyForEachNode->GetFrameChildByIndex(0, false, true), nullptr);

    lazyForEachNode->needPredict_ = true;
    EXPECT_NE(lazyForEachNode->GetFrameChildByIndex(0, false, true, true), nullptr);

    lazyForEachNode->needPredict_ = true;
    EXPECT_NE(lazyForEachNode->GetFrameChildByIndex(0, false, false, true), nullptr);

    /**
     * @tc.steps: step4. Invoke GetFrameChildByIndex.
     * @tc.expected: LazyForEachNode ids_ will be cleared.
     */
    lazyForEachNode->onMainTree_ = true;
    std::function<void(int32_t, int32_t)> lambda = [](int32_t a, int32_t b) {};
    lazyForEachNode->onMoveEvent_ = std::move(lambda);
    lazyForEachNode->needPredict_ = true;
    lazyForEachNode->GetFrameChildByIndex(0, false);
    EXPECT_NE(lazyForEachNode->GetFrameChildByIndex(0, false), nullptr);
}

/**
 * @tc.name: ProcessOffscreenNodesNotInExpiring001
 * @tc.desc: Test LazyForEachBuilder.ProcessOffscreenNodesNotInExpiring001
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, ProcessOffscreenNodesNotInExpiring001, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    auto node0 = CreateTextNode(666);
    auto node1 = CreateTextNode(666);
    auto node2 = CreateTextNode(666);
    lazyForEachBuilder->expiringItem_["0"] = LazyForEachCacheChild(0, node0);
    lazyForEachBuilder->expiringItem_["1"] = LazyForEachCacheChild(1, node1);
    std::unordered_map<std::string, LazyForEachCacheChild> cache;
    cache["0"] = LazyForEachCacheChild(0, node0);
    cache["2"] = LazyForEachCacheChild(2, node2);
    auto context = PipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    auto offscreenNodesMgr = context->GetInspectorOffscreenNodesMgr();
    ASSERT_NE(offscreenNodesMgr, nullptr);
    lazyForEachBuilder->ProcessOffscreenNode(node0, false);
    lazyForEachBuilder->ProcessOffscreenNode(node1, false);
    lazyForEachBuilder->ProcessOffscreenNode(node2, false);
    auto count1 = offscreenNodesMgr->GetOffscreenNodesSize();
    lazyForEachBuilder->ProcessOffscreenNodesNotInExpiring(cache);
    auto count2 = offscreenNodesMgr->GetOffscreenNodesSize();
    EXPECT_EQ(count1 - count2, 1);
}

/**
 * @tc.name: ReorganizeOffscreenNode001
 * @tc.desc: Test LazyForEachBuilder.ReorganizeOffscreenNode001
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, ReorganizeOffscreenNode001, TestSize.Level1)
{
    auto lazyForEachBuilder = CreateLazyForEachBuilder();
    auto node1 = CreateTextNode(666);
    auto node2 = CreateTextNode(666);
    auto node3 = CreateTextNode(666);
    lazyForEachBuilder->cachedItems_[0] = LazyForEachChild("0", node1);
    lazyForEachBuilder->cachedItems_[1] = LazyForEachChild("1", nullptr);
    lazyForEachBuilder->expiringItem_["2"] = LazyForEachCacheChild(2, node2);
    lazyForEachBuilder->expiringItem_["3"] = LazyForEachCacheChild(3, node3);
    lazyForEachBuilder->expiringItem_["4"] = LazyForEachCacheChild(4, nullptr);
    auto context = PipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    auto offscreenNodesMgr = context->GetInspectorOffscreenNodesMgr();
    ASSERT_NE(offscreenNodesMgr, nullptr);
    lazyForEachBuilder->ProcessOffscreenNode(node1, false);
    auto count1 = offscreenNodesMgr->GetOffscreenNodesSize();
    lazyForEachBuilder->ReorganizeOffscreenNode();
    auto count2 = offscreenNodesMgr->GetOffscreenNodesSize();
    EXPECT_EQ(count2 - count1, 1);
}

/**
 * @tc.name: LazyForEachNodeOnWindowShow001
 * @tc.desc: Test OnWindowShow schedules restore cache task
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachNodeOnWindowShow001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a LazyForEachNode
     * @tc.expected: LazyForEachNode is created successfully
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    ASSERT_FALSE(lazyForEachNode->pendingRestoreCache_);

    /**
     * @tc.steps: step2. Call OnWindowShow
     * @tc.expected: Should schedule restore cache task
     */
    lazyForEachNode->OnWindowShow();

    EXPECT_TRUE(lazyForEachNode->pendingRestoreCache_);
    EXPECT_FALSE(lazyForEachNode->pendingCleanCache_);
}

/**
 * @tc.name: LazyForEachNodeOnWindowHide001
 * @tc.desc: Test OnWindowHide triggers synchronous cache cleanup
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachNodeOnWindowHide001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a LazyForEachNode with builder
     * @tc.expected: LazyForEachNode is created successfully
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);

    auto builder = lazyForEachNode->builder_;
    ASSERT_NE(builder, nullptr);

    /**
     * @tc.steps: step2. Call OnWindowHide
     * @tc.expected: Should call CleanCache with syncClean=true and reset flags
     */
    lazyForEachNode->OnWindowHide();

    EXPECT_FALSE(lazyForEachNode->pendingCleanCache_);
    EXPECT_FALSE(lazyForEachNode->pendingRestoreCache_);
    EXPECT_FALSE(builder->reduceCache_);
}

/**
 * @tc.name: LazyForEachNodeOnNotifyMemoryLevel001
 * @tc.desc: Test OnNotifyMemoryLevel with MEMORY_LEVEL_LOW
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachNodeOnNotifyMemoryLevel001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a LazyForEachNode
     * @tc.expected: LazyForEachNode is created successfully
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);

    auto builder = lazyForEachNode->builder_;
    ASSERT_NE(builder, nullptr);

    /**
     * @tc.steps: step2. Call OnNotifyMemoryLevel with MEMORY_LEVEL_LOW
     * @tc.expected: Should call CleanCache with syncClean=false and reset flags
     */
    lazyForEachNode->OnNotifyMemoryLevel(MEMORY_LEVEL_LOW);

    EXPECT_FALSE(lazyForEachNode->pendingCleanCache_);
    EXPECT_FALSE(lazyForEachNode->pendingRestoreCache_);
    EXPECT_TRUE(builder->reduceCache_);
}

/**
 * @tc.name: LazyForEachNodeOnNotifyMemoryLevel002
 * @tc.desc: Test OnNotifyMemoryLevel with MEMORY_LEVEL_CRITICAL
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachNodeOnNotifyMemoryLevel002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a LazyForEachNode
     * @tc.expected: LazyForEachNode is created successfully
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);

    auto builder = lazyForEachNode->builder_;
    ASSERT_NE(builder, nullptr);

    /**
     * @tc.steps: step2. Call OnNotifyMemoryLevel with MEMORY_LEVEL_CRITICAL
     * @tc.expected: Should call CleanCache with syncClean=false and reset flags
     */
    lazyForEachNode->OnNotifyMemoryLevel(MEMORY_LEVEL_CRITICAL);

    EXPECT_FALSE(lazyForEachNode->pendingCleanCache_);
    EXPECT_FALSE(lazyForEachNode->pendingRestoreCache_);
    EXPECT_TRUE(builder->reduceCache_);
}

/**
 * @tc.name: LazyForEachNodeOnNotifyMemoryLevel003
 * @tc.desc: Test OnNotifyMemoryLevel with normal level (no action)
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachNodeOnNotifyMemoryLevel003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a LazyForEachNode
     * @tc.expected: LazyForEachNode is created successfully
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);

    auto builder = lazyForEachNode->builder_;
    ASSERT_NE(builder, nullptr);

    /**
     * @tc.steps: step2. Call OnNotifyMemoryLevel with normal level
     * @tc.expected: Should NOT schedule clean cache task
     */
    lazyForEachNode->OnNotifyMemoryLevel(MEMORY_LEVEL_NORMAL);

    EXPECT_FALSE(lazyForEachNode->pendingCleanCache_);
    EXPECT_FALSE(lazyForEachNode->pendingRestoreCache_);
    EXPECT_FALSE(builder->reduceCache_);
}

/**
 * @tc.name: LazyForEachNodeScheduleCleanCacheTask001
 * @tc.desc: Test ScheduleCleanCacheTask when pendingCleanCache_ is false
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachNodeScheduleCleanCacheTask001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a LazyForEachNode with pendingCleanCache_ = false
     * @tc.expected: LazyForEachNode is created successfully
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    lazyForEachNode->pendingCleanCache_ = false;
    lazyForEachNode->pendingRestoreCache_ = true; // Should be cleared

    /**
     * @tc.steps: step2. Call ScheduleCleanCacheTask
     * @tc.expected: pendingCleanCache_ should be set to true, pendingRestoreCache_ cleared, timestamp recorded
     */
    int64_t beforeCall = GetSysTimestamp();
    lazyForEachNode->ScheduleCleanCacheTask();
    int64_t afterCall = GetSysTimestamp();

    EXPECT_TRUE(lazyForEachNode->pendingCleanCache_);
    EXPECT_FALSE(lazyForEachNode->pendingRestoreCache_);
    EXPECT_GE(lazyForEachNode->cacheTaskPostTime_, beforeCall);
    EXPECT_LE(lazyForEachNode->cacheTaskPostTime_, afterCall);
}

/**
 * @tc.name: LazyForEachNodeScheduleCleanCacheTask002
 * @tc.desc: Test ScheduleCleanCacheTask when pendingCleanCache_ is already true
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachNodeScheduleCleanCacheTask002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a LazyForEachNode with pendingCleanCache_ = true
     * @tc.expected: LazyForEachNode is created successfully
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    lazyForEachNode->pendingCleanCache_ = true;
    int64_t originalTimestamp = lazyForEachNode->cacheTaskPostTime_;

    /**
     * @tc.steps: step2. Call ScheduleCleanCacheTask again
     * @tc.expected: Should return early without modifying timestamp (CHECK_EQUAL_VOID)
     */
    lazyForEachNode->ScheduleCleanCacheTask();

    EXPECT_TRUE(lazyForEachNode->pendingCleanCache_);
    EXPECT_EQ(lazyForEachNode->cacheTaskPostTime_, originalTimestamp);
}

/**
 * @tc.name: LazyForEachNodeScheduleRestoreCacheTask001
 * @tc.desc: Test ScheduleRestoreCacheTask when pendingRestoreCache_ is false
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachNodeScheduleRestoreCacheTask001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a LazyForEachNode with pendingRestoreCache_ = false
     * @tc.expected: LazyForEachNode is created successfully
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    lazyForEachNode->pendingRestoreCache_ = false;
    lazyForEachNode->pendingCleanCache_ = true; // Should be cleared

    /**
     * @tc.steps: step2. Call ScheduleRestoreCacheTask
     * @tc.expected: pendingRestoreCache_ should be set to true, pendingCleanCache_ cleared, timestamp recorded
     */
    int64_t beforeCall = GetSysTimestamp();
    lazyForEachNode->ScheduleRestoreCacheTask();
    int64_t afterCall = GetSysTimestamp();

    EXPECT_TRUE(lazyForEachNode->pendingRestoreCache_);
    EXPECT_FALSE(lazyForEachNode->pendingCleanCache_);
    EXPECT_GE(lazyForEachNode->cacheTaskPostTime_, beforeCall);
    EXPECT_LE(lazyForEachNode->cacheTaskPostTime_, afterCall);
}

/**
 * @tc.name: LazyForEachNodeScheduleRestoreCacheTask002
 * @tc.desc: Test ScheduleRestoreCacheTask when pendingRestoreCache_ is already true
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachBuilderTestNg, LazyForEachNodeScheduleRestoreCacheTask002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a LazyForEachNode with pendingRestoreCache_ = true
     * @tc.expected: LazyForEachNode is created successfully
     */
    auto lazyForEachNode = CreateLazyForEachNode();
    ASSERT_NE(lazyForEachNode, nullptr);
    lazyForEachNode->pendingRestoreCache_ = true;
    int64_t originalTimestamp = lazyForEachNode->cacheTaskPostTime_;

    /**
     * @tc.steps: step2. Call ScheduleRestoreCacheTask again
     * @tc.expected: Should return early without modifying timestamp (CHECK_EQUAL_VOID)
     */
    lazyForEachNode->ScheduleRestoreCacheTask();

    EXPECT_TRUE(lazyForEachNode->pendingRestoreCache_);
    EXPECT_EQ(lazyForEachNode->cacheTaskPostTime_, originalTimestamp);
}

} // namespace OHOS::Ace::NG
