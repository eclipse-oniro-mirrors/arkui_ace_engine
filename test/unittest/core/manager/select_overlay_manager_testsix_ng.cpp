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
#include "core/components_ng/manager/select_content_overlay/selection_container.h"
#include "core/components_ng/manager/select_content_overlay/selection_container_child.h"
#include "core/components_ng/manager/select_content_overlay/selection_container_manager.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/scrollable/scrollable_pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string ROOT_TAG("root");
constexpr int32_t CONTAINER_ID = 7;

// MinStubContainerSix: overrides ONLY the pure virtuals of SelectionContainer so that every
// non-pure virtual (RegisterChild, HandleSelectionStart, HandleSelectionUpdate,
// ProcessGestureSelectionEnd, MarkChildSortDirty, RefreshChildSortResult, GetChildList,
// ResetAllSelection, IsSelectionSessionOwner, BetweenSelectedPosition, etc.) runs the REAL
// SelectionContainer base body and counts toward selection_container.cpp coverage.
// Counters on the pure-virtual overrides are observable state for child-delegation tests
// (they prove the child delegated); they never replace a real .cpp method under test.
class MinStubContainerSix : public SelectionContainer {
    DECLARE_ACE_TYPE(MinStubContainerSix, SelectionContainer);
public:
    MinStubContainerSix() = default;
    ~MinStubContainerSix() override = default;

    std::u16string GetSelectionText() override { return selectionText_; }
    RefPtr<FrameNode> GetHostNode() const override { return hostNode_; }
    void CloseSelectOverlay(bool, CloseReason) override { ++closeOverlayCount_; }
    void ProcessOverlay(const OverlayRequest&) override { ++processOverlayCount_; }
    void SwitchToOverlayMode() override { ++switchToOverlayModeCount_; }
    void ToggleMenu() override { ++toggleMenuCount_; }
    void HideMenu(bool, bool) override { ++hideMenuCount_; }
    void DisableMenu() override { ++disableMenuCount_; }
    void UpdateAISelectMenu() override { ++updateAiMenuCount_; }
    bool IsCurrentMenuVisibile() override
    {
        ++isCurrentMenuVisibleCount_;
        return isCurrentMenuVisibleRet_;
    }
    bool IsUsingMouse() override
    {
        ++isUsingMouseCount_;
        return isUsingMouseRet_;
    }
    void UpdateHandleColor() override { ++updateHandleColorCount_; }
    bool SelectOverlayIsOn() override
    {
        ++selectOverlayIsOnCount_;
        return selectOverlayIsOnRet_;
    }
    void HandleOnCopy() override { ++handleOnCopyCount_; }
    void HandleOnSelectAll() override { ++handleOnSelectAllCount_; }
    bool GetEnableHapticFeedback() const override { return enableHapticRet_; }
    CopyOptions GetCopyOption() const override { return copyOption_; }
    std::optional<Color> GetSelectedBackgroundColor() const override { return selectedBgColor_; }
    void SaveOldSelectedType() override { ++saveOldSelectedTypeCount_; }

    RefPtr<FrameNode> hostNode_;
    std::u16string selectionText_;
    CopyOptions copyOption_ = CopyOptions::None;
    std::optional<Color> selectedBgColor_ = std::nullopt;
    bool enableHapticRet_ = false;
    bool isCurrentMenuVisibleRet_ = true;
    bool isUsingMouseRet_ = false;
    bool selectOverlayIsOnRet_ = false;
    int closeOverlayCount_ = 0;
    int processOverlayCount_ = 0;
    int switchToOverlayModeCount_ = 0;
    int toggleMenuCount_ = 0;
    int hideMenuCount_ = 0;
    int disableMenuCount_ = 0;
    int updateAiMenuCount_ = 0;
    int isCurrentMenuVisibleCount_ = 0;
    int isUsingMouseCount_ = 0;
    int updateHandleColorCount_ = 0;
    int selectOverlayIsOnCount_ = 0;
    int handleOnCopyCount_ = 0;
    int handleOnSelectAllCount_ = 0;
    int saveOldSelectedTypeCount_ = 0;
};

// MinStubChildSix: overrides ONLY the pure virtuals of SelectionContainerChild (plus a few
// header-inline collaborator getters such as CanSelect / HasSelectableText / IsSelectAll /
// GetSelectionIndexes) to steer the real container iteration branches. The .cpp methods under
// test (HandleSelectionStart, HandleSelectionUpdate, ProcessGestureSelectionEnd,
// ExtendSelectionFromFixedAnchor, IsSelectionSessionOwner, MarkChildSortDirty, ResetAllSelection,
// FindNearestScrollable, GetSelectionCopyPayload) are NEVER overridden, so their real bodies run.
class MinStubChildSix : public SelectionContainerChild {
    DECLARE_ACE_TYPE(MinStubChildSix, SelectionContainerChild);
public:
    MinStubChildSix() = default;
    ~MinStubChildSix() override = default;

    std::u16string GetSelectionText() override { return selectionText_; }
    RefPtr<FrameNode> GetHostNode() const override { return hostNode_; }
    std::optional<RectF> GetFirstHandleRect() override { return std::nullopt; }
    std::optional<RectF> GetSecondHandleRect() override { return std::nullopt; }
    HandleVisibleContentResult GetHandleVisibleContentRect(const RectF&, RectF&, HandleLevelMode) override
    {
        return HandleVisibleContentResult::INVISIBLE;
    }
    std::optional<RectF> GetAncestorNodeViewPortForChild() override { return std::nullopt; }
    SelectionIndexRange GetSelectionIndexesByPoints(const OffsetF&, const OffsetF&) override
    {
        return { startIndex_, endIndex_ };
    }
    void SelectTextByIndex(int32_t start, int32_t endIndex) override
    {
        lastSelectStart_ = start;
        lastSelectEnd_ = endIndex;
        ++selectTextCount_;
    }
    std::u16string GetSelectAllText() override { return selectAllText_; }
    SelectionIndexRange GetSelectionIndexes() const override { return { startIndex_, endIndex_ }; }
    bool HasSelectableText() const override { return hasSelectableText_; }
    bool IsSelectAll() const override { return isSelectAll_; }
    bool CanSelect() const override { return canSelect_; }

    RefPtr<FrameNode> hostNode_;
    std::u16string selectionText_;
    std::u16string selectAllText_;
    int32_t startIndex_ = 0;
    int32_t endIndex_ = 0;
    bool hasSelectableText_ = false;
    bool isSelectAll_ = false;
    bool canSelect_ = true;
    int32_t lastSelectStart_ = -999;
    int32_t lastSelectEnd_ = -999;
    int selectTextCount_ = 0;
};
} // namespace

class SelectOverlayManagerTestSixNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
};

void SelectOverlayManagerTestSixNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
}

void SelectOverlayManagerTestSixNg::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

// ===== selection_container_manager.cpp: drive every method via the real
// SelectionContainerManager + MinStubContainerSix so the real manager bodies (and the real
// SelectionContainer bodies they delegate to) are exercised. =====

/**
 * @tc.name: ManagerRegisterSelectionContainerStoresAndGet001
 * @tc.desc: Test RegisterSelectionContainer stores the container and GetSelectionContainer returns it.
 * @tc.target: selection_container_manager.cpp:24:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ManagerRegisterSelectionContainerStoresAndGet001, TestSize.Level1)
{
    auto mgr = AceType::MakeRefPtr<SelectionContainerManager>();
    auto container = AceType::MakeRefPtr<MinStubContainerSix>();
    ASSERT_NE(container, nullptr);
    mgr->RegisterSelectionContainer(CONTAINER_ID, container);
    auto got = mgr->GetSelectionContainer(CONTAINER_ID);
    EXPECT_EQ(AceType::RawPtr(got), AceType::RawPtr(container));
    EXPECT_FALSE(mgr->selectionContainerMap_.empty());
}

/**
 * @tc.name: ManagerGetSelectionContainerNotFoundReturnsNull001
 * @tc.desc: Test GetSelectionContainer returns null when the id is not registered.
 * @tc.target: selection_container_manager.cpp:46:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ManagerGetSelectionContainerNotFoundReturnsNull001, TestSize.Level1)
{
    auto mgr = AceType::MakeRefPtr<SelectionContainerManager>();
    auto got = mgr->GetSelectionContainer(CONTAINER_ID);
    EXPECT_EQ(got, nullptr);
    EXPECT_TRUE(mgr->selectionContainerMap_.find(CONTAINER_ID) == mgr->selectionContainerMap_.end());
}

/**
 * @tc.name: ManagerGetSelectionContainerExpiredErasesEntry001
 * @tc.desc: Test GetSelectionContainer erases and returns null when the held weak ref has expired.
 * @tc.target: selection_container_manager.cpp:50:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ManagerGetSelectionContainerExpiredErasesEntry001, TestSize.Level1)
{
    auto mgr = AceType::MakeRefPtr<SelectionContainerManager>();
    {
        auto container = AceType::MakeRefPtr<MinStubContainerSix>();
        mgr->RegisterSelectionContainer(CONTAINER_ID, container);
    }
    auto got = mgr->GetSelectionContainer(CONTAINER_ID);
    EXPECT_EQ(got, nullptr);
    EXPECT_TRUE(mgr->selectionContainerMap_.find(CONTAINER_ID) == mgr->selectionContainerMap_.end());
}

/**
 * @tc.name: ManagerRegisterChildWiresContainerAndChild001
 * @tc.desc: Test RegisterChild registers the child into the container and wires the back pointer.
 * @tc.target: selection_container_manager.cpp:61:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ManagerRegisterChildWiresContainerAndChild001, TestSize.Level1)
{
    auto mgr = AceType::MakeRefPtr<SelectionContainerManager>();
    auto container = AceType::MakeRefPtr<MinStubContainerSix>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    mgr->RegisterSelectionContainer(CONTAINER_ID, container);
    auto child = AceType::MakeRefPtr<MinStubChildSix>();
    auto childHost = AceType::MakeRefPtr<FrameNode>("child", 99, AceType::MakeRefPtr<Pattern>(), true);
    child->hostNode_ = childHost;
    mgr->RegisterChild(CONTAINER_ID, child);
    EXPECT_NE(child->GetSelectionContainer(), nullptr);
    auto list = mgr->GetChildList(CONTAINER_ID);
    EXPECT_EQ(list.size(), 1);
}

/**
 * @tc.name: ManagerUnregisterSelectionContainerClearsChildren001
 * @tc.desc: Test UnregisterSelectionContainer clears each child back pointer before erasing the map entry.
 * @tc.target: selection_container_manager.cpp:31:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ManagerUnregisterSelectionContainerClearsChildren001, TestSize.Level1)
{
    auto mgr = AceType::MakeRefPtr<SelectionContainerManager>();
    auto container = AceType::MakeRefPtr<MinStubContainerSix>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    mgr->RegisterSelectionContainer(CONTAINER_ID, container);
    auto child = AceType::MakeRefPtr<MinStubChildSix>();
    auto childHost = AceType::MakeRefPtr<FrameNode>("child", 99, AceType::MakeRefPtr<Pattern>(), true);
    child->hostNode_ = childHost;
    mgr->RegisterChild(CONTAINER_ID, child);
    EXPECT_NE(child->GetSelectionContainer(), nullptr);
    mgr->UnregisterSelectionContainer(CONTAINER_ID);
    EXPECT_EQ(child->GetSelectionContainer(), nullptr);
    EXPECT_EQ(mgr->GetSelectionContainer(CONTAINER_ID), nullptr);
}

/**
 * @tc.name: ManagerUnregisterChildClearsAndRemoves001
 * @tc.desc: Test UnregisterChild clears the matching child and removes it from the container list.
 * @tc.target: selection_container_manager.cpp:75:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ManagerUnregisterChildClearsAndRemoves001, TestSize.Level1)
{
    auto mgr = AceType::MakeRefPtr<SelectionContainerManager>();
    auto container = AceType::MakeRefPtr<MinStubContainerSix>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    mgr->RegisterSelectionContainer(CONTAINER_ID, container);
    auto child = AceType::MakeRefPtr<MinStubChildSix>();
    auto childHost = AceType::MakeRefPtr<FrameNode>("child", 99, AceType::MakeRefPtr<Pattern>(), true);
    child->hostNode_ = childHost;
    mgr->RegisterChild(CONTAINER_ID, child);
    int32_t childId = childHost->GetId();
    mgr->UnregisterChild(CONTAINER_ID, childId);
    EXPECT_EQ(child->GetSelectionContainer(), nullptr);
    auto list = mgr->GetChildList(CONTAINER_ID);
    EXPECT_TRUE(list.empty());
}

/**
 * @tc.name: ManagerHandleSelectionStartDelegatesToContainer001
 * @tc.desc: Test HandleSelectionStart delegates to the real container body and sets the fixed child.
 * @tc.target: selection_container_manager.cpp:87:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ManagerHandleSelectionStartDelegatesToContainer001, TestSize.Level1)
{
    auto mgr = AceType::MakeRefPtr<SelectionContainerManager>();
    auto container = AceType::MakeRefPtr<MinStubContainerSix>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    mgr->RegisterSelectionContainer(CONTAINER_ID, container);
    auto child = AceType::MakeRefPtr<MinStubChildSix>();
    child->hostNode_ = host;
    SelectionStartEventInfo info;
    info.child = child;
    info.localPoint = OffsetF(0.0f, 0.0f);
    info.startIndex = 0;
    info.endIndex = 5;
    bool ret = mgr->HandleSelectionStart(CONTAINER_ID, info);
    EXPECT_TRUE(ret);
    auto fixed = container->selectionFixedChild_.Upgrade();
    EXPECT_EQ(AceType::RawPtr(fixed), AceType::RawPtr(child));
}

/**
 * @tc.name: ManagerHandleSelectionUpdateDelegatesToContainer001
 * @tc.desc: Test HandleSelectionUpdate delegates to the real container body after a start primed the session.
 * @tc.target: selection_container_manager.cpp:95:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ManagerHandleSelectionUpdateDelegatesToContainer001, TestSize.Level1)
{
    auto mgr = AceType::MakeRefPtr<SelectionContainerManager>();
    auto container = AceType::MakeRefPtr<MinStubContainerSix>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    mgr->RegisterSelectionContainer(CONTAINER_ID, container);
    auto child = AceType::MakeRefPtr<MinStubChildSix>();
    child->hostNode_ = host;
    SelectionStartEventInfo startInfo;
    startInfo.child = child;
    startInfo.localPoint = OffsetF(0.0f, 0.0f);
    startInfo.startIndex = 0;
    startInfo.endIndex = 5;
    mgr->HandleSelectionStart(CONTAINER_ID, startInfo);
    SelectionEndEventInfo endInfo;
    endInfo.child = child;
    endInfo.localPoint = OffsetF(1.0f, 1.0f);
    bool ret = mgr->HandleSelectionUpdate(CONTAINER_ID, endInfo);
    EXPECT_FALSE(ret);
}

/**
 * @tc.name: ManagerProcessGestureSelectionEndDelegates001
 * @tc.desc: Test ProcessGestureSelectionEnd delegates to the real container body.
 * @tc.target: selection_container_manager.cpp:103:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ManagerProcessGestureSelectionEndDelegates001, TestSize.Level1)
{
    auto mgr = AceType::MakeRefPtr<SelectionContainerManager>();
    auto container = AceType::MakeRefPtr<MinStubContainerSix>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    mgr->RegisterSelectionContainer(CONTAINER_ID, container);
    auto child = AceType::MakeRefPtr<MinStubChildSix>();
    child->hostNode_ = host;
    SelectionEndEventInfo endInfo;
    endInfo.child = child;
    endInfo.localPoint = OffsetF(1.0f, 1.0f);
    bool ret = mgr->ProcessGestureSelectionEnd(CONTAINER_ID, endInfo);
    EXPECT_FALSE(ret);
}

/**
 * @tc.name: ManagerProcessMouseLeftReleaseDelegates001
 * @tc.desc: Test ProcessMouseLeftRelease delegates to the real container body.
 * @tc.target: selection_container_manager.cpp:111:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ManagerProcessMouseLeftReleaseDelegates001, TestSize.Level1)
{
    auto mgr = AceType::MakeRefPtr<SelectionContainerManager>();
    auto container = AceType::MakeRefPtr<MinStubContainerSix>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    mgr->RegisterSelectionContainer(CONTAINER_ID, container);
    auto child = AceType::MakeRefPtr<MinStubChildSix>();
    child->hostNode_ = host;
    SelectionEndEventInfo endInfo;
    endInfo.child = child;
    endInfo.localPoint = OffsetF(1.0f, 1.0f);
    bool ret = mgr->ProcessMouseLeftRelease(CONTAINER_ID, endInfo);
    EXPECT_FALSE(ret);
}

/**
 * @tc.name: ManagerMarkChildSortDirtyDelegates001
 * @tc.desc: Test MarkChildSortDirty delegates and flips the container sortDirty flag.
 * @tc.target: selection_container_manager.cpp:118:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ManagerMarkChildSortDirtyDelegates001, TestSize.Level1)
{
    auto mgr = AceType::MakeRefPtr<SelectionContainerManager>();
    auto container = AceType::MakeRefPtr<MinStubContainerSix>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    mgr->RegisterSelectionContainer(CONTAINER_ID, container);
    container->sortDirty_ = false;
    mgr->MarkChildSortDirty(CONTAINER_ID);
    EXPECT_TRUE(container->sortDirty_);
}

/**
 * @tc.name: ManagerRefreshChildSortResultNotFoundNoop001
 * @tc.desc: Test RefreshChildSortResult returns early when the container id is not registered.
 * @tc.target: selection_container_manager.cpp:125:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ManagerRefreshChildSortResultNotFoundNoop001, TestSize.Level1)
{
    auto mgr = AceType::MakeRefPtr<SelectionContainerManager>();
    mgr->RefreshChildSortResult(CONTAINER_ID);
    EXPECT_TRUE(mgr->selectionContainerMap_.empty());
}

/**
 * @tc.name: ManagerRefreshChildSortResultDelegatesAndClearsDirty001
 * @tc.desc: Test RefreshChildSortResult delegates and clears the container sortDirty flag after sorting.
 * @tc.target: selection_container_manager.cpp:129:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ManagerRefreshChildSortResultDelegatesAndClearsDirty001, TestSize.Level1)
{
    auto mgr = AceType::MakeRefPtr<SelectionContainerManager>();
    auto container = AceType::MakeRefPtr<MinStubContainerSix>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    mgr->RegisterSelectionContainer(CONTAINER_ID, container);
    auto child = AceType::MakeRefPtr<MinStubChildSix>();
    auto childHost = AceType::MakeRefPtr<FrameNode>("child", 99, AceType::MakeRefPtr<Pattern>(), true);
    child->hostNode_ = childHost;
    mgr->RegisterChild(CONTAINER_ID, child);
    EXPECT_TRUE(container->sortDirty_);
    mgr->RefreshChildSortResult(CONTAINER_ID);
    EXPECT_FALSE(container->sortDirty_);
}

/**
 * @tc.name: ManagerGetChildListNotFoundReturnsEmpty001
 * @tc.desc: Test GetChildList returns an empty vector when the container id is not registered.
 * @tc.target: selection_container_manager.cpp:135:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ManagerGetChildListNotFoundReturnsEmpty001, TestSize.Level1)
{
    auto mgr = AceType::MakeRefPtr<SelectionContainerManager>();
    auto list = mgr->GetChildList(CONTAINER_ID);
    EXPECT_TRUE(list.empty());
}

/**
 * @tc.name: ManagerGetChildListDelegatesReturnsChildren001
 * @tc.desc: Test GetChildList delegates and returns the registered children.
 * @tc.target: selection_container_manager.cpp:138:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ManagerGetChildListDelegatesReturnsChildren001, TestSize.Level1)
{
    auto mgr = AceType::MakeRefPtr<SelectionContainerManager>();
    auto container = AceType::MakeRefPtr<MinStubContainerSix>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    mgr->RegisterSelectionContainer(CONTAINER_ID, container);
    auto child = AceType::MakeRefPtr<MinStubChildSix>();
    auto childHost = AceType::MakeRefPtr<FrameNode>("child", 99, AceType::MakeRefPtr<Pattern>(), true);
    child->hostNode_ = childHost;
    mgr->RegisterChild(CONTAINER_ID, child);
    auto list = mgr->GetChildList(CONTAINER_ID);
    EXPECT_EQ(list.size(), 1);
}

// ===== selection_container_child.cpp: drive the real child bodies through the parent-delegation
// arm (selectionContainer_ wired to a MinStubContainerSix) so the real child method lines and the
// real SelectionContainer bodies they delegate to are both exercised. =====

/**
 * @tc.name: ChildHandleSelectionStartDelegatesToParent001
 * @tc.desc: Test child HandleSelectionStart delegates to the real container body and primes the fixed child.
 * @tc.target: selection_container_child.cpp:139:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ChildHandleSelectionStartDelegatesToParent001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerSix>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    host->SetSelectionContainerId(CONTAINER_ID);
    container->hostNode_ = host;
    auto child = AceType::MakeRefPtr<MinStubChildSix>();
    child->hostNode_ = host;
    child->SetSelectionContainer(container);
    bool ret = child->HandleSelectionStart(Offset(0.0f, 0.0f), 0, 5);
    EXPECT_TRUE(ret);
    auto fixed = container->selectionFixedChild_.Upgrade();
    EXPECT_EQ(AceType::RawPtr(fixed), AceType::RawPtr(child));
}

/**
 * @tc.name: ChildHandleSelectionUpdateDelegatesToParent001
 * @tc.desc: Test child HandleSelectionUpdate delegates to the real container body after a start primed the session.
 * @tc.target: selection_container_child.cpp:161:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ChildHandleSelectionUpdateDelegatesToParent001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerSix>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    host->SetSelectionContainerId(CONTAINER_ID);
    container->hostNode_ = host;
    auto child = AceType::MakeRefPtr<MinStubChildSix>();
    child->hostNode_ = host;
    child->SetSelectionContainer(container);
    child->HandleSelectionStart(Offset(0.0f, 0.0f), 0, 5);
    bool ret = child->HandleSelectionUpdate(Offset(1.0f, 1.0f));
    EXPECT_FALSE(ret);
}

/**
 * @tc.name: ChildProcessGestureSelectionEndDelegatesToParent001
 * @tc.desc: Test child ProcessGestureSelectionEnd delegates to the real container body.
 * @tc.target: selection_container_child.cpp:209:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ChildProcessGestureSelectionEndDelegatesToParent001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerSix>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    host->SetSelectionContainerId(CONTAINER_ID);
    container->hostNode_ = host;
    auto child = AceType::MakeRefPtr<MinStubChildSix>();
    child->hostNode_ = host;
    child->SetSelectionContainer(container);
    bool ret = child->ProcessGestureSelectionEnd(Offset(1.0f, 1.0f), OffsetF(1.0f, 1.0f));
    EXPECT_FALSE(ret);
}

/**
 * @tc.name: ChildExtendSelectionFromFixedAnchorDelegatesToParent001
 * @tc.desc: Test child ExtendSelectionFromFixedAnchor delegates to container body after priming fixed anchor.
 * @tc.target: selection_container_child.cpp:300:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ChildExtendSelectionFromFixedAnchorDelegatesToParent001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerSix>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    host->SetSelectionContainerId(CONTAINER_ID);
    container->hostNode_ = host;
    auto child = AceType::MakeRefPtr<MinStubChildSix>();
    child->hostNode_ = host;
    child->SetSelectionContainer(container);
    child->HandleSelectionStart(Offset(0.0f, 0.0f), 3, 9);
    EXPECT_GE(container->selectionFixedIndex_, 0);
    bool ret = child->ExtendSelectionFromFixedAnchor(Offset(2.0f, 2.0f));
    EXPECT_FALSE(ret);
}

/**
 * @tc.name: ChildIsSelectionSessionOwnerDelegatesToParent001
 * @tc.desc: Test child IsSelectionSessionOwner delegates to container body, returns true for fixed child.
 * @tc.target: selection_container_child.cpp:248:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ChildIsSelectionSessionOwnerDelegatesToParent001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerSix>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    host->SetSelectionContainerId(CONTAINER_ID);
    container->hostNode_ = host;
    auto child = AceType::MakeRefPtr<MinStubChildSix>();
    child->hostNode_ = host;
    child->SetSelectionContainer(container);
    child->HandleSelectionStart(Offset(0.0f, 0.0f), 0, 5);
    EXPECT_TRUE(child->IsSelectionSessionOwner());
}

/**
 * @tc.name: ChildMarkChildSortDirtyDelegatesToParent001
 * @tc.desc: Test child MarkChildSortDirty delegates to the real container body and flips sortDirty.
 * @tc.target: selection_container_child.cpp:751:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ChildMarkChildSortDirtyDelegatesToParent001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerSix>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    auto child = AceType::MakeRefPtr<MinStubChildSix>();
    child->hostNode_ = host;
    child->SetSelectionContainer(container);
    container->sortDirty_ = false;
    child->MarkChildSortDirty();
    EXPECT_TRUE(container->sortDirty_);
}

/**
 * @tc.name: ChildResetAllSelectionDelegatesToParent001
 * @tc.desc: Test child ResetAllSelection delegates to container body, clears children and resets.
 * @tc.target: selection_container_child.cpp:693:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ChildResetAllSelectionDelegatesToParent001, TestSize.Level1)
{
    auto mgr = AceType::MakeRefPtr<SelectionContainerManager>();
    auto container = AceType::MakeRefPtr<MinStubContainerSix>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    mgr->RegisterSelectionContainer(CONTAINER_ID, container);
    auto child = AceType::MakeRefPtr<MinStubChildSix>();
    auto childHost = AceType::MakeRefPtr<FrameNode>("child", 99, AceType::MakeRefPtr<Pattern>(), true);
    child->hostNode_ = childHost;
    child->selectionText_ = u"hello";
    mgr->RegisterChild(CONTAINER_ID, child);
    container->selectedChildren_.emplace_back(child);
    child->ResetAllSelection();
    EXPECT_GT(child->selectTextCount_, 0);
    EXPECT_TRUE(container->selectedChildren_.empty());
}

/**
 * @tc.name: ChildFindNearestScrollableNoScrollableReturnsEmpty001
 * @tc.desc: Test FindNearestScrollable returns an empty result when no scrollable ancestor exists.
 * @tc.target: selection_container_child.cpp:68:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ChildFindNearestScrollableNoScrollableReturnsEmpty001, TestSize.Level1)
{
    auto child = AceType::MakeRefPtr<MinStubChildSix>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    child->hostNode_ = host;
    auto container = AceType::MakeRefPtr<MinStubContainerSix>();
    container->hostNode_ = host;
    child->SetSelectionContainer(container);
    auto result = child->FindNearestScrollable();
    EXPECT_EQ(result.scrollable.Upgrade(), nullptr);
    child->ClearSelectionContainer();
    auto result2 = child->FindNearestScrollable();
    EXPECT_EQ(result2.scrollable.Upgrade(), nullptr);
}

/**
 * @tc.name: ChildGetSelectionCopyPayloadReturnsText001
 * @tc.desc: Test GetSelectionCopyPayload populates plainText from GetSelectionText.
 * @tc.target: selection_container_child.cpp:60:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSixNg, ChildGetSelectionCopyPayloadReturnsText001, TestSize.Level1)
{
    auto child = AceType::MakeRefPtr<MinStubChildSix>();
    child->selectionText_ = u"payload";
    auto payload = child->GetSelectionCopyPayload();
    EXPECT_EQ(payload.plainText, u"payload");
}
} // namespace OHOS::Ace::NG
