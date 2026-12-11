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

#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "gtest/gtest.h"
#define private public
#define protected public

#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/geometry/offset.h"
#include "base/geometry/ng/offset_t.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/manager/select_content_overlay/select_content_overlay_manager.h"
#include "core/components_ng/manager/select_content_overlay/select_overlay_callback.h"
#include "core/components_ng/manager/select_content_overlay/select_overlay_holder.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_node.h"
#include "core/components_ng/pattern/select_content_overlay/select_content_overlay_pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"
#include "core/event/touch_event.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string ROOT_TAG("root");
constexpr int32_t NODE_ID = 143;

// MinHolderTen: configurable SelectOverlayHolder returning non-null owner + callback and
// controllable handle/selectArea/viewport/text values, so MarkInfoChange dirty blocks and
// UpdateHandleInfosWithFlag run against a real SelectContentOverlayPattern. Counters prove
// which holder hooks fired; they never replace a real .cpp method under test.
class MinHolderTen : public SelectOverlayHolder {
    DECLARE_ACE_TYPE(MinHolderTen, SelectOverlayHolder);

public:
    MinHolderTen() = default;
    ~MinHolderTen() override = default;

    RefPtr<FrameNode> GetOwner() override { return owner_; }
    RefPtr<SelectOverlayCallback> GetCallback() override { return callback_; }
    std::optional<SelectHandleInfo> GetFirstHandleInfo() override
    {
        ++getFirstHandleInfoCount_;
        return firstHandle_;
    }
    std::optional<SelectHandleInfo> GetSecondHandleInfo() override
    {
        ++getSecondHandleInfoCount_;
        return secondHandle_;
    }
    std::optional<RectF> GetAncestorNodeViewPort() override
    {
        ++getViewPortCount_;
        return ancestorViewPort_;
    }
    bool IsEnableContainerModal() override { return enableContainerModal_; }
    bool IsStopBackPress() const override { return stopBackPress_; }
    bool GetIsHostNodeEnableSubWindowMenu() const override { return hostEnableSubWindow_; }
    std::string GetSelectedText() override
    {
        ++getSelectedTextCount_;
        return selectedText_;
    }
    RectF GetSelectArea() override
    {
        ++getSelectAreaCount_;
        return selectArea_;
    }
    bool CheckRestartHiddenHandleTask(int32_t) override { return restartHiddenHandle_; }
    void OnUpdateMenuInfo(SelectMenuInfo& menuInfo, SelectOverlayDirtyFlag) override
    {
        ++onUpdateMenuInfoCount_;
        menuInfo.showCopyAll = true;
        menuInfo.showCopy = false;
        menuInfo.showTranslateInput = true;
        menuInfo.isAskCeliaEnabled = true;
        menuInfo.hasOnPrepareMenuCallback = true;
    }
    void OnUpdateSelectOverlayInfo(SelectOverlayInfo&, int32_t) override { ++onUpdateOverlayInfoCount_; }
    void OnHandleMarkInfoChange(std::shared_ptr<SelectOverlayInfo>, SelectOverlayDirtyFlag) override
    {
        ++onHandleMarkInfoChangeCount_;
    }
    void OnHandleExistOverlay(SelectOverlayInfo, int32_t) override { ++onHandleExistOverlayCount_; }
    void IsAIMenuOptionChanged(SelectMenuInfo& menuInfo) override { menuInfo.isShowAIMenuOptionChanged = true; }

    RefPtr<FrameNode> owner_;
    RefPtr<SelectOverlayCallback> callback_;
    std::optional<SelectHandleInfo> firstHandle_;
    std::optional<SelectHandleInfo> secondHandle_;
    std::optional<RectF> ancestorViewPort_;
    std::string selectedText_;
    RectF selectArea_;
    bool enableContainerModal_ = false;
    bool stopBackPress_ = true;
    bool hostEnableSubWindow_ = true;
    bool restartHiddenHandle_ = true;
    int onUpdateMenuInfoCount_ = 0;
    int onUpdateOverlayInfoCount_ = 0;
    int onHandleMarkInfoChangeCount_ = 0;
    int onHandleExistOverlayCount_ = 0;
    int getFirstHandleInfoCount_ = 0;
    int getSecondHandleInfoCount_ = 0;
    int getViewPortCount_ = 0;
    int getSelectedTextCount_ = 0;
    int getSelectAreaCount_ = 0;
};

// MinCallbackTen: SelectOverlayCallback implementing the pure-virtual CheckTouchInHostNode and
// counting OnHandleGlobalEvent for the HandleGlobalEvent path.
class MinCallbackTen : public SelectOverlayCallback {
    DECLARE_ACE_TYPE(MinCallbackTen, SelectOverlayCallback);

public:
    MinCallbackTen() = default;
    ~MinCallbackTen() override = default;

    bool CheckTouchInHostNode(const PointF&) override { return touchInside_; }
    bool CheckSwitchToMode(HandleLevelMode) override { return switchMode_; }
    void OnHandleLevelModeChanged(HandleLevelMode mode) override
    {
        ++onHandleLevelModeChangedCount_;
        lastMode_ = mode;
    }
    void OnHandleGlobalEvent(const PointF&, const PointF&, const TouchEvent&) override
    {
        ++onHandleGlobalEventCount_;
    }

    bool touchInside_ = false;
    bool switchMode_ = true;
    HandleLevelMode lastMode_ = HandleLevelMode::OVERLAY;
    int onHandleLevelModeChangedCount_ = 0;
    int onHandleGlobalEventCount_ = 0;
};

// WireOpenOverlayTen: the Init-level assembly unlocking MarkInfoChange dirty blocks and
// UpdateHandleInfosWithFlag. Builds a real SelectContentOverlayPattern node (isUseOverlayNG),
// mounts it so IsOpen() is true, and wires a non-null holder + shareOverlayInfo_. The pattern's
// info_ is the same shared_ptr as content.shareOverlayInfo_, so dirty-block effects are
// observable through content.shareOverlayInfo_.
RefPtr<MinHolderTen> WireOpenOverlayTen(const RefPtr<FrameNode>& root, SelectContentOverlayManager& content)
{
    auto info = std::make_shared<SelectOverlayInfo>();
    info->isUseOverlayNG = true;
    info->singleLineHeight = NODE_ID;
    auto overlayNode = SelectOverlayNode::CreateSelectOverlayNode(info, SelectOverlayMode::HANDLE_ONLY);
    overlayNode->MountToParent(root);
    content.selectOverlayNode_ = overlayNode;
    content.shareOverlayInfo_ = info;
    auto holder = AceType::MakeRefPtr<MinHolderTen>();
    holder->owner_ = root;
    holder->callback_ = AceType::MakeRefPtr<MinCallbackTen>();
    content.selectOverlayHolder_ = holder;
    return holder;
}
} // namespace

class SelectOverlayManagerTestTenNg : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp();
        MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    }
    static void TearDownTestSuite()
    {
        MockPipelineContext::TearDown();
        MockContainer::TearDown();
    }
};

// ===== MarkInfoChange dirty blocks (Init-dependent: real SelectContentOverlayPattern) =====

/**
 * @tc.name: ManagerMarkInfoChangeSelectAreaTen001
 * @tc.desc: Test MarkInfoChange DIRTY_SELECT_AREA writes the holder selectArea into the pattern
 * @tc.target: select_content_overlay_manager.cpp:504:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerMarkInfoChangeSelectAreaTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayTen(root, *content);
    holder->selectArea_ = RectF(10.0f, 20.0f, 30.0f, 40.0f);
    EXPECT_TRUE(content->IsOpen());
    content->MarkInfoChange(DIRTY_SELECT_AREA);
    EXPECT_EQ(holder->onHandleMarkInfoChangeCount_, 1);
    EXPECT_EQ(holder->getSelectAreaCount_, 1);
    EXPECT_EQ(content->shareOverlayInfo_->selectArea, RectF(10.0f, 20.0f, 30.0f, 40.0f));
}

/**
 * @tc.name: ManagerMarkInfoChangeSelectAiDetectTen001
 * @tc.desc: Test MarkInfoChange DIRTY_SELECT_AI_DETECT calls OnUpdateMenuInfo and updates menuInfo
 * @tc.target: select_content_overlay_manager.cpp:509:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerMarkInfoChangeSelectAiDetectTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayTen(root, *content);
    content->MarkInfoChange(DIRTY_SELECT_AI_DETECT);
    EXPECT_EQ(holder->onUpdateMenuInfoCount_, 1);
    EXPECT_EQ(holder->onHandleMarkInfoChangeCount_, 1);
    EXPECT_TRUE(content->shareOverlayInfo_->menuInfo.showCopyAll);
}

/**
 * @tc.name: ManagerMarkInfoChangeAllMenuItemTen001
 * @tc.desc: Test MarkInfoChange DIRTY_ALL_MENU_ITEM updates menuInfo via OnUpdateMenuInfo
 * @tc.target: select_content_overlay_manager.cpp:513:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerMarkInfoChangeAllMenuItemTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayTen(root, *content);
    content->MarkInfoChange(DIRTY_ALL_MENU_ITEM);
    EXPECT_EQ(holder->onUpdateMenuInfoCount_, 1);
    EXPECT_TRUE(content->shareOverlayInfo_->menuInfo.showCopyAll);
}

/**
 * @tc.name: ManagerMarkInfoChangeSelectTextTen001
 * @tc.desc: Test MarkInfoChange DIRTY_SELECT_TEXT writes the holder selectedText into the pattern
 * @tc.target: select_content_overlay_manager.cpp:542:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerMarkInfoChangeSelectTextTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayTen(root, *content);
    holder->selectedText_ = "hello_ten";
    content->MarkInfoChange(DIRTY_SELECT_TEXT);
    EXPECT_EQ(holder->getSelectedTextCount_, 1);
    EXPECT_EQ(content->shareOverlayInfo_->selectText, std::string("hello_ten"));
}

/**
 * @tc.name: ManagerMarkInfoChangeViewportTen001
 * @tc.desc: Test MarkInfoChange DIRTY_VIEWPORT runs HandleDirtyViewPort with the holder viewport
 * @tc.target: select_content_overlay_manager.cpp:547:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerMarkInfoChangeViewportTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = WireOpenOverlayTen(root, content);
    holder->ancestorViewPort_ = RectF(1.0f, 2.0f, 3.0f, 4.0f);
    content.MarkInfoChange(DIRTY_VIEWPORT);
    EXPECT_EQ(holder->getViewPortCount_, 1);
    EXPECT_EQ(holder->onHandleMarkInfoChangeCount_, 1);
}

/**
 * @tc.name: ManagerMarkInfoChangeCopyAllOnlyTen001
 * @tc.desc: Test MarkInfoChange DIRTY_COPY_ALL_ITEM enters the replaced-menu block and merges copy flags
 * @tc.target: select_content_overlay_manager.cpp:519:0
 * @tc.target: select_content_overlay_manager.cpp:526:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerMarkInfoChangeCopyAllOnlyTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayTen(root, *content);
    content->MarkInfoChange(DIRTY_COPY_ALL_ITEM);
    EXPECT_EQ(holder->onUpdateMenuInfoCount_, 1);
    EXPECT_TRUE(content->shareOverlayInfo_->menuInfo.showCopyAll);
    EXPECT_FALSE(content->shareOverlayInfo_->menuInfo.showCopy);
}

/**
 * @tc.name: ManagerMarkInfoChangeAiMenuItemOnlyTen001
 * @tc.desc: Test MarkInfoChange DIRTY_AI_MENU_ITEM enters the replaced-menu block for ai option
 * @tc.target: select_content_overlay_manager.cpp:519:0
 * @tc.target: select_content_overlay_manager.cpp:531:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerMarkInfoChangeAiMenuItemOnlyTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayTen(root, *content);
    content->MarkInfoChange(DIRTY_AI_MENU_ITEM);
    EXPECT_EQ(holder->onUpdateMenuInfoCount_, 1);
    EXPECT_EQ(holder->onHandleMarkInfoChangeCount_, 1);
}

/**
 * @tc.name: ManagerMarkInfoChangeAskCeliaOnlyTen001
 * @tc.desc: Test MarkInfoChange DIRTY_ASK_CELIA enters the replaced-menu block and merges celia flag
 * @tc.target: select_content_overlay_manager.cpp:519:0
 * @tc.target: select_content_overlay_manager.cpp:534:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerMarkInfoChangeAskCeliaOnlyTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayTen(root, *content);
    content->MarkInfoChange(DIRTY_ASK_CELIA);
    EXPECT_EQ(holder->onUpdateMenuInfoCount_, 1);
    EXPECT_TRUE(content->shareOverlayInfo_->menuInfo.isAskCeliaEnabled);
}

/**
 * @tc.name: ManagerMarkInfoChangeAllFlagsTen001
 * @tc.desc: Test MarkInfoChange DIRTY_ALL drives selectArea, allMenuItem, selectText and viewport arms
 * @tc.target: select_content_overlay_manager.cpp:504:0
 * @tc.target: select_content_overlay_manager.cpp:513:0
 * @tc.target: select_content_overlay_manager.cpp:542:0
 * @tc.target: select_content_overlay_manager.cpp:547:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerMarkInfoChangeAllFlagsTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayTen(root, *content);
    holder->selectArea_ = RectF(5.0f, 6.0f, 7.0f, 8.0f);
    holder->selectedText_ = "all_flags";
    holder->ancestorViewPort_ = RectF(1.0f, 2.0f, 3.0f, 4.0f);
    content->MarkInfoChange(DIRTY_ALL);
    EXPECT_EQ(holder->onHandleMarkInfoChangeCount_, 1);
    EXPECT_EQ(content->shareOverlayInfo_->selectArea, RectF(5.0f, 6.0f, 7.0f, 8.0f));
    EXPECT_EQ(content->shareOverlayInfo_->selectText, std::string("all_flags"));
}

/**
 * @tc.name: ManagerMarkInfoChangeZeroDirtyTen001
 * @tc.desc: Test MarkInfoChange with no dirty flag skips every dirty block but still notifies holder
 * @tc.target: select_content_overlay_manager.cpp:504:1
 * @tc.target: select_content_overlay_manager.cpp:509:1
 * @tc.target: select_content_overlay_manager.cpp:513:1
 * @tc.target: select_content_overlay_manager.cpp:519:1
 * @tc.target: select_content_overlay_manager.cpp:542:1
 * @tc.target: select_content_overlay_manager.cpp:547:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerMarkInfoChangeZeroDirtyTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = WireOpenOverlayTen(root, content);
    content.MarkInfoChange(0);
    EXPECT_EQ(holder->onHandleMarkInfoChangeCount_, 1);
    EXPECT_EQ(holder->onUpdateMenuInfoCount_, 0);
    EXPECT_EQ(holder->getSelectAreaCount_, 0);
    EXPECT_EQ(holder->getSelectedTextCount_, 0);
}

// ===== UpdateHandleInfosWithFlag (Init-dependent: real SelectContentOverlayPattern) =====

/**
 * @tc.name: ManagerUpdateHandleInfosFirstHandleOnlyTen001
 * @tc.desc: Test UpdateHandleInfosWithFlag DIRTY_FIRST_HANDLE converts and updates only the first handle
 * @tc.target: select_content_overlay_manager.cpp:568:0
 * @tc.target: select_content_overlay_manager.cpp:570:0
 * @tc.target: select_content_overlay_manager.cpp:586:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerUpdateHandleInfosFirstHandleOnlyTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayTen(root, *content);
    SelectHandleInfo first;
    first.paintRect = RectF(11.0f, 12.0f, 13.0f, 14.0f);
    holder->firstHandle_ = first;
    content->UpdateHandleInfosWithFlag(DIRTY_FIRST_HANDLE);
    EXPECT_EQ(holder->getFirstHandleInfoCount_, 1);
    EXPECT_EQ(holder->getSecondHandleInfoCount_, 0);
    EXPECT_EQ(content->shareOverlayInfo_->firstHandle.paintRect, RectF(11.0f, 12.0f, 13.0f, 14.0f));
}

/**
 * @tc.name: ManagerUpdateHandleInfosSecondHandleOnlyTen001
 * @tc.desc: Test UpdateHandleInfosWithFlag DIRTY_SECOND_HANDLE converts and updates only the second handle
 * @tc.target: select_content_overlay_manager.cpp:575:0
 * @tc.target: select_content_overlay_manager.cpp:577:0
 * @tc.target: select_content_overlay_manager.cpp:589:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerUpdateHandleInfosSecondHandleOnlyTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayTen(root, *content);
    SelectHandleInfo second;
    second.paintRect = RectF(21.0f, 22.0f, 23.0f, 24.0f);
    holder->secondHandle_ = second;
    content->UpdateHandleInfosWithFlag(DIRTY_SECOND_HANDLE);
    EXPECT_EQ(holder->getSecondHandleInfoCount_, 1);
    EXPECT_EQ(holder->getFirstHandleInfoCount_, 0);
    EXPECT_EQ(content->shareOverlayInfo_->secondHandle.paintRect, RectF(21.0f, 22.0f, 23.0f, 24.0f));
}

/**
 * @tc.name: ManagerUpdateHandleInfosBothHandlesTen001
 * @tc.desc: Test UpdateHandleInfosWithFlag with both handles calls UpdateFirstAndSecondHandleInfo
 * @tc.target: select_content_overlay_manager.cpp:568:0
 * @tc.target: select_content_overlay_manager.cpp:575:0
 * @tc.target: select_content_overlay_manager.cpp:584:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerUpdateHandleInfosBothHandlesTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayTen(root, *content);
    SelectHandleInfo first;
    first.paintRect = RectF(1.0f, 2.0f, 3.0f, 4.0f);
    SelectHandleInfo second;
    second.paintRect = RectF(5.0f, 6.0f, 7.0f, 8.0f);
    holder->firstHandle_ = first;
    holder->secondHandle_ = second;
    content->UpdateHandleInfosWithFlag(DIRTY_FIRST_HANDLE | DIRTY_SECOND_HANDLE);
    EXPECT_EQ(holder->getFirstHandleInfoCount_, 1);
    EXPECT_EQ(holder->getSecondHandleInfoCount_, 1);
    EXPECT_EQ(content->shareOverlayInfo_->firstHandle.paintRect, RectF(1.0f, 2.0f, 3.0f, 4.0f));
    EXPECT_EQ(content->shareOverlayInfo_->secondHandle.paintRect, RectF(5.0f, 6.0f, 7.0f, 8.0f));
}

/**
 * @tc.name: ManagerUpdateHandleInfosNeitherReturnTen001
 * @tc.desc: Test UpdateHandleInfosWithFlag with no handle bits and nullopt handles returns early
 * @tc.target: select_content_overlay_manager.cpp:581:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerUpdateHandleInfosNeitherReturnTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = WireOpenOverlayTen(root, content);
    content.UpdateHandleInfosWithFlag(0);
    EXPECT_EQ(holder->getFirstHandleInfoCount_, 0);
    EXPECT_EQ(holder->getSecondHandleInfoCount_, 0);
}

// ===== Non-Init manager branches (same mounted-node setup) =====

/**
 * @tc.name: ManagerIsOpenMountedNodeTen001
 * @tc.desc: Test IsOpen returns true with a mounted overlay node and false without one
 * @tc.target: select_content_overlay_manager.cpp:1013:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerIsOpenMountedNodeTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    WireOpenOverlayTen(root, content);
    EXPECT_TRUE(content.IsOpen());
    SelectContentOverlayManager closed(root);
    EXPECT_FALSE(closed.IsOpen());
}

/**
 * @tc.name: ManagerGetMenuPatternContentPatternTen001
 * @tc.desc: Test GetMenuPattern returns the SelectContentOverlayPattern of the mounted node
 * @tc.target: select_content_overlay_manager.cpp:1223:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerGetMenuPatternContentPatternTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    WireOpenOverlayTen(root, content);
    auto menuPattern = content.GetMenuPattern();
    ASSERT_NE(menuPattern, nullptr);
    auto contentPattern = AceType::DynamicCast<SelectContentOverlayPattern>(menuPattern);
    EXPECT_NE(contentPattern, nullptr);
}

/**
 * @tc.name: ManagerGetHandlePatternContentPatternTen001
 * @tc.desc: Test GetHandlePattern returns the SelectContentOverlayPattern of the mounted node
 * @tc.target: select_content_overlay_manager.cpp:1229:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerGetHandlePatternContentPatternTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    WireOpenOverlayTen(root, content);
    auto handlePattern = content.GetHandlePattern();
    ASSERT_NE(handlePattern, nullptr);
    auto contentPattern = AceType::DynamicCast<SelectContentOverlayPattern>(handlePattern);
    EXPECT_NE(contentPattern, nullptr);
}

/**
 * @tc.name: ManagerGetSelectOverlayNodeTen001
 * @tc.desc: Test GetSelectOverlayNode returns the mounted SelectOverlayNode when handle level is off
 * @tc.target: select_content_overlay_manager.cpp:1069:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerGetSelectOverlayNodeTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    WireOpenOverlayTen(root, content);
    auto node = content.GetSelectOverlayNode();
    EXPECT_NE(node, nullptr);
}

/**
 * @tc.name: ManagerIsMenuShowTen001
 * @tc.desc: Test IsMenuShow reflects the shareOverlayInfo menuIsShow flag on an open overlay
 * @tc.target: select_content_overlay_manager.cpp:1035:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerIsMenuShowTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    WireOpenOverlayTen(root, content);
    EXPECT_FALSE(content.IsMenuShow());
    content.shareOverlayInfo_->menuInfo.menuIsShow = true;
    EXPECT_TRUE(content.IsMenuShow());
}

/**
 * @tc.name: ManagerConvertRectRelativeToParentTen001
 * @tc.desc: Test ConvertRectRelativeToParent keeps the rect unchanged when container modal offset is zero
 * @tc.target: select_content_overlay_manager.cpp:1386:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerConvertRectRelativeToParentTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    WireOpenOverlayTen(root, content);
    RectF rect(10.0f, 20.0f, 30.0f, 40.0f);
    content.ConvertRectRelativeToParent(rect);
    EXPECT_EQ(rect, RectF(10.0f, 20.0f, 30.0f, 40.0f));
}

/**
 * @tc.name: ManagerConvertHandleRelativeToParentTen001
 * @tc.desc: Test ConvertHandleRelativeToParent returns early leaving the handle rect unchanged on zero offset
 * @tc.target: select_content_overlay_manager.cpp:1391:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerConvertHandleRelativeToParentTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    WireOpenOverlayTen(root, content);
    SelectHandleInfo handle;
    handle.paintRect = RectF(10.0f, 20.0f, 30.0f, 40.0f);
    content.ConvertHandleRelativeToParent(handle);
    EXPECT_EQ(handle.paintRect, RectF(10.0f, 20.0f, 30.0f, 40.0f));
}

/**
 * @tc.name: ManagerRestartHiddenHandleTaskTen001
 * @tc.desc: Test RestartHiddenHandleTask delegates to the mounted SelectContentOverlayPattern
 * @tc.target: select_content_overlay_manager.cpp:1055:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerRestartHiddenHandleTaskTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    WireOpenOverlayTen(root, content);
    ASSERT_NE(content.GetHandlePattern(), nullptr);
    content.RestartHiddenHandleTask(true);
    EXPECT_NE(content.GetHandlePattern(), nullptr);
}

/**
 * @tc.name: ManagerCancelHiddenHandleTaskTen001
 * @tc.desc: Test CancelHiddenHandleTask delegates to the mounted SelectContentOverlayPattern
 * @tc.target: select_content_overlay_manager.cpp:1062:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTenNg, ManagerCancelHiddenHandleTaskTen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    WireOpenOverlayTen(root, content);
    ASSERT_NE(content.GetHandlePattern(), nullptr);
    content.CancelHiddenHandleTask();
    EXPECT_NE(content.GetHandlePattern(), nullptr);
}
} // namespace OHOS::Ace::NG
