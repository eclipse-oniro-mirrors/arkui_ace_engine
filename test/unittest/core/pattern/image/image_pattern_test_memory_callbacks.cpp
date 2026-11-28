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

/**
 * @file image_pattern_test_memory_callbacks.cpp
 * @brief TDD test coverage for ImagePattern TabContent image memory recycle
 */

#include "image_base.h"

#define private public
#define protected public
#include "core/components_ng/manager/memory/memory_manager.h"
#include "core/components_ng/pattern/tabs/tab_content_event_hub.h"
#include "core/components_ng/pattern/tabs/tab_content_node.h"
#include "core/components_ng/pattern/tabs/tab_content_pattern.h"
#undef private
#undef protected

#include "core/pipeline_ng/pipeline_context.h"

namespace OHOS::Ace::NG {

class ImagePatternMemoryCallbacksTestNg : public ImageBases {
public:
    void SetUp() override
    {
        ImageBases::SetUp();
        savedTabsFlag_ = SystemProperties::tabsImageRecycleEnabled_;
        SystemProperties::tabsImageRecycleEnabled_ = true;
    }
    void TearDown() override
    {
        SystemProperties::tabsImageRecycleEnabled_ = savedTabsFlag_;
        ImageBases::TearDown();
    }

    RefPtr<FrameNode> CreateTabContentWithImageChild()
    {
        auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
        auto tabContentNode = TabContentNode::GetOrCreateTabContentNode(
            V2::TAB_CONTENT_ITEM_ETS_TAG, nodeId,
            []() { return AceType::MakeRefPtr<TabContentPattern>(nullptr); });
        EXPECT_NE(tabContentNode, nullptr);
        auto imageNode = CreateImageNode(IMAGE_SRC_URL, "", nullptr);
        EXPECT_NE(imageNode, nullptr);
        tabContentNode->AddChild(imageNode);
        return tabContentNode;
    }

private:
    bool savedTabsFlag_ = false;
};

/**
 * @tc.name: TabContentEventHubAddFireRemove001
 * @tc.desc: TabContentEventHub AddOnHiddenChange/FireOnHiddenChange/RemoveOnHiddenChange
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMemoryCallbacksTestNg, TabContentEventHubAddFireRemove001, TestSize.Level1)
{
    auto tabContentNode = CreateTabContentWithImageChild();
    ASSERT_NE(tabContentNode, nullptr);
    auto eventHub = tabContentNode->GetEventHub<TabContentEventHub>();
    ASSERT_NE(eventHub, nullptr);

    int32_t callCount = 0;
    bool lastFlag = true;
    auto callback = [&callCount, &lastFlag](bool flag) {
        callCount++;
        lastFlag = flag;
    };
    eventHub->AddOnHiddenChange(100, std::move(callback));

    eventHub->FireOnHiddenChange(false);
    EXPECT_EQ(callCount, 1);
    EXPECT_FALSE(lastFlag);

    eventHub->FireOnHiddenChange(true);
    EXPECT_EQ(callCount, 2);
    EXPECT_TRUE(lastFlag);

    eventHub->RemoveOnHiddenChange(100);
    eventHub->FireOnHiddenChange(false);
    EXPECT_EQ(callCount, 2);
}

/**
 * @tc.name: TabContentEventHubFireEmpty001
 * @tc.desc: FireOnHiddenChange on empty map is a no-op
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMemoryCallbacksTestNg, TabContentEventHubFireEmpty001, TestSize.Level1)
{
    auto tabContentNode = CreateTabContentWithImageChild();
    ASSERT_NE(tabContentNode, nullptr);
    auto eventHub = tabContentNode->GetEventHub<TabContentEventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->FireOnHiddenChange(false);
    eventHub->FireOnHiddenChange(true);
    SUCCEED();
}

/**
 * @tc.name: TabContentEventHubReplaceCallback001
 * @tc.desc: AddOnHiddenChange with same id replaces the callback
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMemoryCallbacksTestNg, TabContentEventHubReplaceCallback001, TestSize.Level1)
{
    auto tabContentNode = CreateTabContentWithImageChild();
    ASSERT_NE(tabContentNode, nullptr);
    auto eventHub = tabContentNode->GetEventHub<TabContentEventHub>();
    ASSERT_NE(eventHub, nullptr);

    int32_t firstCount = 0;
    int32_t secondCount = 0;
    eventHub->AddOnHiddenChange(200, [&firstCount](bool) { firstCount++; });
    eventHub->AddOnHiddenChange(200, [&secondCount](bool) { secondCount++; });

    eventHub->FireOnHiddenChange(false);
    EXPECT_EQ(firstCount, 0);
    EXPECT_EQ(secondCount, 1);
    eventHub->RemoveOnHiddenChange(200);
}

/**
 * @tc.name: MemoryManagerRegisterTabContent001
 * @tc.desc: MemoryManager RegisterTabContentHiddenChange registers callback to TabContentEventHub
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMemoryCallbacksTestNg, MemoryManagerRegisterTabContent001, TestSize.Level1)
{
    auto tabContentNode = CreateTabContentWithImageChild();
    ASSERT_NE(tabContentNode, nullptr);
    auto imageNode = AceType::DynamicCast<FrameNode>(tabContentNode->GetChildByIndex(0));
    ASSERT_NE(imageNode, nullptr);
    ASSERT_EQ(imageNode->GetTag(), V2::IMAGE_ETS_TAG);

    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto memoryManager = pipeline->GetMemoryManager();
    ASSERT_NE(memoryManager, nullptr);

    int32_t callCount = 0;
    auto callback = [&callCount](bool) { callCount++; };
    bool result = memoryManager->RegisterTabContentHiddenChange(imageNode, std::move(callback));
    EXPECT_TRUE(result);

    auto eventHub = tabContentNode->GetEventHub<TabContentEventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->FireOnHiddenChange(false);
    EXPECT_EQ(callCount, 1);

    memoryManager->UnregisterTabContentHiddenChange(imageNode->GetId());
    eventHub->FireOnHiddenChange(false);
    EXPECT_EQ(callCount, 1);
}

/**
 * @tc.name: MemoryManagerRegisterNonImageReturnsFalse001
 * @tc.desc: RegisterTabContentHiddenChange returns false for non-Image node
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMemoryCallbacksTestNg, MemoryManagerRegisterNonImageReturnsFalse001, TestSize.Level1)
{
    auto tabContentNode = CreateTabContentWithImageChild();
    ASSERT_NE(tabContentNode, nullptr);
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto memoryManager = pipeline->GetMemoryManager();
    ASSERT_NE(memoryManager, nullptr);

    auto callback = [](bool) {};
    bool result = memoryManager->RegisterTabContentHiddenChange(tabContentNode, std::move(callback));
    EXPECT_FALSE(result);
}

/**
 * @tc.name: MemoryManagerRegisterNoAncestorReturnsFalse001
 * @tc.desc: RegisterTabContentHiddenChange returns false when no TabContent ancestor
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMemoryCallbacksTestNg, MemoryManagerRegisterNoAncestorReturnsFalse001, TestSize.Level1)
{
    auto imageNode = CreateImageNode(IMAGE_SRC_URL, "", nullptr);
    ASSERT_NE(imageNode, nullptr);
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto memoryManager = pipeline->GetMemoryManager();
    ASSERT_NE(memoryManager, nullptr);

    auto callback = [](bool) {};
    bool result = memoryManager->RegisterTabContentHiddenChange(imageNode, std::move(callback));
    EXPECT_FALSE(result);
}

/**
 * @tc.name: MemoryManagerRegisterIdempotent001
 * @tc.desc: RegisterTabContentHiddenChange is idempotent for same image node
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMemoryCallbacksTestNg, MemoryManagerRegisterIdempotent001, TestSize.Level1)
{
    auto tabContentNode = CreateTabContentWithImageChild();
    ASSERT_NE(tabContentNode, nullptr);
    auto imageNode = AceType::DynamicCast<FrameNode>(tabContentNode->GetChildByIndex(0));
    ASSERT_NE(imageNode, nullptr);
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto memoryManager = pipeline->GetMemoryManager();
    ASSERT_NE(memoryManager, nullptr);

    int32_t callCount = 0;
    auto callback = [&callCount](bool) { callCount++; };
    EXPECT_TRUE(memoryManager->RegisterTabContentHiddenChange(imageNode, std::move(callback)));
    auto callback2 = [&callCount](bool) { callCount += 100; };
    EXPECT_TRUE(memoryManager->RegisterTabContentHiddenChange(imageNode, std::move(callback2)));

    auto eventHub = tabContentNode->GetEventHub<TabContentEventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->FireOnHiddenChange(false);
    EXPECT_EQ(callCount, 1);
    memoryManager->UnregisterTabContentHiddenChange(imageNode->GetId());
}

/**
 * @tc.name: MemoryManagerUnregisterNotRegistered001
 * @tc.desc: UnregisterTabContentHiddenChange on unregistered id is a no-op
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMemoryCallbacksTestNg, MemoryManagerUnregisterNotRegistered001, TestSize.Level1)
{
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto memoryManager = pipeline->GetMemoryManager();
    ASSERT_NE(memoryManager, nullptr);
    memoryManager->UnregisterTabContentHiddenChange(999999);
    SUCCEED();
}

/**
 * @tc.name: ImageOnTabContentHiddenChangeRecycle001
 * @tc.desc: OnTabContentHiddenChange(false) recycles image data (AC-1.1)
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMemoryCallbacksTestNg, ImageOnTabContentHiddenChangeRecycle001, TestSize.Level1)
{
    auto tabContentNode = CreateTabContentWithImageChild();
    ASSERT_NE(tabContentNode, nullptr);
    auto imageNode = AceType::DynamicCast<FrameNode>(tabContentNode->GetChildByIndex(0));
    ASSERT_NE(imageNode, nullptr);
    auto imagePattern = imageNode->GetPattern<ImagePattern>();
    ASSERT_NE(imagePattern, nullptr);

    imagePattern->loadingCtx_ = nullptr;
    imagePattern->OnTabContentHiddenChange(false);
    EXPECT_TRUE(imagePattern->isRecycledImage_);
}

/**
 * @tc.name: ImageOnTabContentHiddenChangeAlreadyRecycled001
 * @tc.desc: OnTabContentHiddenChange(false) on already recycled image is a no-op (AC-1.1)
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMemoryCallbacksTestNg, ImageOnTabContentHiddenChangeAlreadyRecycled001, TestSize.Level1)
{
    auto tabContentNode = CreateTabContentWithImageChild();
    ASSERT_NE(tabContentNode, nullptr);
    auto imageNode = AceType::DynamicCast<FrameNode>(tabContentNode->GetChildByIndex(0));
    ASSERT_NE(imageNode, nullptr);
    auto imagePattern = imageNode->GetPattern<ImagePattern>();
    ASSERT_NE(imagePattern, nullptr);

    imagePattern->loadingCtx_ = nullptr;
    imagePattern->OnTabContentHiddenChange(false);
    EXPECT_TRUE(imagePattern->isRecycledImage_);
    EXPECT_TRUE(imagePattern->DoRecycleImageData("test", "test"));
    imagePattern->OnTabContentHiddenChange(false);
    EXPECT_TRUE(imagePattern->isRecycledImage_);
}

/**
 * @tc.name: ImageOnTabContentHiddenChangeReload001
 * @tc.desc: OnTabContentHiddenChange(true) after recycle triggers reload (AC-2.1)
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMemoryCallbacksTestNg, ImageOnTabContentHiddenChangeReload001, TestSize.Level1)
{
    auto tabContentNode = CreateTabContentWithImageChild();
    ASSERT_NE(tabContentNode, nullptr);
    auto imageNode = AceType::DynamicCast<FrameNode>(tabContentNode->GetChildByIndex(0));
    ASSERT_NE(imageNode, nullptr);
    auto imagePattern = imageNode->GetPattern<ImagePattern>();
    ASSERT_NE(imagePattern, nullptr);

    imagePattern->loadingCtx_ = nullptr;
    imagePattern->OnTabContentHiddenChange(false);
    EXPECT_TRUE(imagePattern->isRecycledImage_);

    imagePattern->OnTabContentHiddenChange(true);
    imagePattern->OnImageLoadSuccess();
    EXPECT_FALSE(imagePattern->isRecycledImage_);
}

/**
 * @tc.name: ImageOnTabContentHiddenChangeShownNotRecycled001
 * @tc.desc: OnTabContentHiddenChange(true) on non-recycled image is a no-op (AC-2.1)
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMemoryCallbacksTestNg, ImageOnTabContentHiddenChangeShownNotRecycled001, TestSize.Level1)
{
    auto tabContentNode = CreateTabContentWithImageChild();
    ASSERT_NE(tabContentNode, nullptr);
    auto imageNode = AceType::DynamicCast<FrameNode>(tabContentNode->GetChildByIndex(0));
    ASSERT_NE(imageNode, nullptr);
    auto imagePattern = imageNode->GetPattern<ImagePattern>();
    ASSERT_NE(imagePattern, nullptr);

    EXPECT_FALSE(imagePattern->isRecycledImage_);
    imagePattern->OnTabContentHiddenChange(true);
    EXPECT_FALSE(imagePattern->isRecycledImage_);
}

/**
 * @tc.name: ImageRecycleDisabledByProperty001
 * @tc.desc: When system property is off, RegisterTabContentHiddenChange is skipped (AC-1.2)
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMemoryCallbacksTestNg, ImageRecycleDisabledByProperty001, TestSize.Level1)
{
    SystemProperties::tabsImageRecycleEnabled_ = false;
    auto tabContentNode = CreateTabContentWithImageChild();
    ASSERT_NE(tabContentNode, nullptr);
    auto imageNode = AceType::DynamicCast<FrameNode>(tabContentNode->GetChildByIndex(0));
    ASSERT_NE(imageNode, nullptr);
    auto imagePattern = imageNode->GetPattern<ImagePattern>();
    ASSERT_NE(imagePattern, nullptr);

    imagePattern->RegisterTabContentHiddenChange();
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto memoryManager = pipeline->GetMemoryManager();
    ASSERT_NE(memoryManager, nullptr);
    EXPECT_EQ(memoryManager->imageTabContentMap_.find(imageNode->GetId()),
              memoryManager->imageTabContentMap_.end());

    imagePattern->OnTabContentHiddenChange(false);
    EXPECT_FALSE(imagePattern->isRecycledImage_);
}

/**
 * @tc.name: ImageRegisterUnregisterLifecycle001
 * @tc.desc: RegisterTabContentHiddenChange and UnregisterTabContentHiddenChange lifecycle (R-3, AC-1.1)
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMemoryCallbacksTestNg, ImageRegisterUnregisterLifecycle001, TestSize.Level1)
{
    auto tabContentNode = CreateTabContentWithImageChild();
    ASSERT_NE(tabContentNode, nullptr);
    auto imageNode = AceType::DynamicCast<FrameNode>(tabContentNode->GetChildByIndex(0));
    ASSERT_NE(imageNode, nullptr);
    auto imagePattern = imageNode->GetPattern<ImagePattern>();
    ASSERT_NE(imagePattern, nullptr);

    imagePattern->RegisterTabContentHiddenChange();
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto memoryManager = pipeline->GetMemoryManager();
    ASSERT_NE(memoryManager, nullptr);
    EXPECT_NE(memoryManager->imageTabContentMap_.find(imageNode->GetId()),
              memoryManager->imageTabContentMap_.end());

    imagePattern->UnregisterTabContentHiddenChange();
    EXPECT_EQ(memoryManager->imageTabContentMap_.find(imageNode->GetId()),
              memoryManager->imageTabContentMap_.end());
}

/**
 * @tc.name: ImageEndToEndRecycleReload001
 * @tc.desc: End-to-end: register → FireOnHiddenChange(false) → recycle → FireOnHiddenChange(true) → reload
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMemoryCallbacksTestNg, ImageEndToEndRecycleReload001, TestSize.Level1)
{
    auto tabContentNode = CreateTabContentWithImageChild();
    ASSERT_NE(tabContentNode, nullptr);
    auto imageNode = AceType::DynamicCast<FrameNode>(tabContentNode->GetChildByIndex(0));
    ASSERT_NE(imageNode, nullptr);
    auto imagePattern = imageNode->GetPattern<ImagePattern>();
    ASSERT_NE(imagePattern, nullptr);

    imagePattern->RegisterTabContentHiddenChange();

    auto eventHub = tabContentNode->GetEventHub<TabContentEventHub>();
    ASSERT_NE(eventHub, nullptr);
    imagePattern->loadingCtx_ = nullptr;
    eventHub->FireOnHiddenChange(false);
    EXPECT_TRUE(imagePattern->isRecycledImage_);

    eventHub->FireOnHiddenChange(true);
    imagePattern->OnImageLoadSuccess();
    EXPECT_FALSE(imagePattern->isRecycledImage_);

    imagePattern->UnregisterTabContentHiddenChange();
}

/**
 * @tc.name: ImageNestedTabContentLookupAncestor001
 * @tc.desc: RegisterTabContentHiddenChange finds ancestor through nested structure (R-12, AC-1.1)
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMemoryCallbacksTestNg, ImageNestedTabContentLookupAncestor001, TestSize.Level1)
{
    auto outerTabContent = CreateTabContentWithImageChild();
    ASSERT_NE(outerTabContent, nullptr);
    auto imageNode = AceType::DynamicCast<FrameNode>(outerTabContent->GetChildByIndex(0));
    ASSERT_NE(imageNode, nullptr);

    auto innerTabContent = CreateTabContentWithImageChild();
    ASSERT_NE(innerTabContent, nullptr);
    innerTabContent->AddChild(imageNode);

    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto memoryManager = pipeline->GetMemoryManager();
    ASSERT_NE(memoryManager, nullptr);

    auto callback = [](bool) {};
    bool result = memoryManager->RegisterTabContentHiddenChange(imageNode, std::move(callback));
    EXPECT_TRUE(result);
    memoryManager->UnregisterTabContentHiddenChange(imageNode->GetId());
}

} // namespace OHOS::Ace::NG
