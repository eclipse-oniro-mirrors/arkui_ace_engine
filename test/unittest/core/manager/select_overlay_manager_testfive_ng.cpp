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

#include "base/geometry/ng/offset_t.h"
#include "base/geometry/ng/size_t.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/geometry_node.h"
#include "core/components_ng/manager/post_event/post_event_manager.h"
#include "core/components_ng/manager/select_content_overlay/select_overlay_callback.h"
#include "core/components_ng/manager/select_content_overlay/select_overlay_holder.h"
#include "core/components_ng/manager/select_content_overlay/select_content_overlay_manager.h"
#include "core/components_ng/manager/select_content_overlay/selection_container.h"
#include "core/components_ng/manager/select_content_overlay/selection_container_child.h"
#include "core/components_ng/manager/select_content_overlay/selection_container_manager.h"
#include "core/components_ng/manager/select_overlay/select_overlay_manager.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"
#include "core/components_ng/pattern/text/text_base.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/pattern/text_field/text_field_pattern.h"
#include "core/components_ng/property/property.h"
#include "core/components_ng/pattern/menu/wrapper/menu_wrapper_pattern.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string ROOT_TAG("root");
constexpr int32_t NODE_ID = 143;
} // namespace

class SelectOverlayManagerTestFiveNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    RefPtr<SelectOverlayManager> selectOverlayManager_;
    RefPtr<SelectOverlayProxy> proxy_;
    RefPtr<FrameNode> root_;
    void Init();
};

void SelectOverlayManagerTestFiveNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
}

void SelectOverlayManagerTestFiveNg::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void SelectOverlayManagerTestFiveNg::Init()
{
    SelectOverlayInfo selectOverlayInfo;
    selectOverlayInfo.singleLineHeight = NODE_ID;
    root_ = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    selectOverlayManager_ = AceType::MakeRefPtr<SelectOverlayManager>(root_);
    ASSERT_NE(selectOverlayManager_, nullptr);
    proxy_ = selectOverlayManager_->CreateAndShowSelectOverlay(selectOverlayInfo, nullptr);
    ASSERT_NE(proxy_, nullptr);
}

// SelectionContainer / SelectionContainerChild / SelectOverlayHolder are abstract (SelectionEntity
// subclasses). Concrete stubs override the pure virtuals so base methods in the target .cpp files
// can be exercised directly. Independent naming (StubContainerFive / StubChildFive / StubHolderFive)
// avoids ODR clashes with the testtwo / testthree / testfour stubs linked into the same suite.
// Counters on the stub container prove the parent-delegation arms were reached; stub children feed
// the iteration methods with controlled data. #define protected public (top) exposes protected
// members and protected helpers for assertion / precondition setup.
namespace {
class StubContainerFive : public SelectionContainer {
    DECLARE_ACE_TYPE(StubContainerFive, SelectionContainer);
public:
    StubContainerFive() = default;
    ~StubContainerFive() override = default;

    std::u16string GetSelectionText() override { return selectionText_; }
    RefPtr<FrameNode> GetHostNode() const override { return hostNode_; }
    void CloseSelectOverlay(bool, CloseReason) override {}
    void ProcessOverlay(const OverlayRequest&) override { ++processOverlayCount_; }
    void SwitchToOverlayMode() override {}
    void ToggleMenu() override {}
    void HideMenu(bool noAnimation, bool showSubMenu) override
    {
        ++hideMenuCount_;
        hideNoAnim_ = noAnimation;
        hideShowSub_ = showSubMenu;
    }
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
    bool GetIsHandleDragging() override
    {
        ++getIsHandleDraggingCount_;
        return getIsHandleDraggingRet_;
    }
    void UpdateAllHandlesOffset() override { ++updateAllHandlesOffsetCount_; }
    void UpdateViewPort() override { ++updateViewPortCount_; }
    void MarkOverlayDirty() override { ++markOverlayDirtyCount_; }
    bool IsShowMouseMenu() override
    {
        ++isShowMouseMenuCount_;
        return isShowMouseMenuRet_;
    }
    void UpdateMenuOnWindowSizeChanged(WindowSizeChangeReason type) override
    {
        ++updateMenuOnSizeChangedCount_;
        lastSizeChangeReason_ = type;
    }
    void HandleOnCopyFromAI(const RefPtr<SelectionContainerChild>& child) override
    {
        ++handleOnCopyFromAiCount_;
        lastAiChild_ = child;
    }
    void OnChildResponseTypeChanged(TextResponseType responseType) override
    {
        ++onChildResponseTypeChangedCount_;
        lastResponseType_ = responseType;
    }
    void SetMouseMenuOffset(const OffsetF& offset) override
    {
        ++setMouseMenuOffsetCount_;
        lastMouseMenuOffset_ = offset;
    }
    bool IsSelectedBindSelectionMenu() const override
    {
        ++isSelectedBindSelectionMenuCount_; // mutable: counting calls in a const getter
        return isSelectedBindSelectionMenuRet_;
    }
    void OnSelectionRangeChanged(const std::vector<std::u16string>& selectedTexts,
        const std::vector<ChildSelectionInfo>&) override
    {
        ++onSelectionRangeChangedCount_;
        lastRangeTextCount_ = static_cast<int>(selectedTexts.size());
    }
    void TriggerScrollableParentToScroll(const OffsetF& globalPoint, bool isStopAutoScroll) override
    {
        ++triggerScrollCount_;
        lastScrollPoint_ = globalPoint;
        lastStopAutoScroll_ = isStopAutoScroll;
    }
    void EnableMouseLeftSelectionTracking(const OffsetF& globalPoint) override
    {
        ++enableMouseTrackingCount_;
        lastTrackingPoint_ = globalPoint;
    }
    void StopMouseLeftSelectionTracking() override { ++stopMouseTrackingCount_; }

    RefPtr<FrameNode> hostNode_;
    std::u16string selectionText_;
    CopyOptions copyOption_ = CopyOptions::None;
    std::optional<Color> selectedBgColor_ = std::nullopt;
    bool enableHapticRet_ = false;
    bool isCurrentMenuVisibleRet_ = true;
    bool isUsingMouseRet_ = false;
    bool selectOverlayIsOnRet_ = false;
    bool getIsHandleDraggingRet_ = true;
    bool isShowMouseMenuRet_ = true;
    bool isSelectedBindSelectionMenuRet_ = true;
    WindowSizeChangeReason lastSizeChangeReason_;
    TextResponseType lastResponseType_;
    RefPtr<SelectionContainerChild> lastAiChild_;
    OffsetF lastMouseMenuOffset_;
    OffsetF lastScrollPoint_;
    OffsetF lastTrackingPoint_;
    int lastRangeTextCount_ = 0;
    bool hideNoAnim_ = false;
    bool hideShowSub_ = false;
    bool lastStopAutoScroll_ = false;
    int processOverlayCount_ = 0;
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
    int getIsHandleDraggingCount_ = 0;
    int updateAllHandlesOffsetCount_ = 0;
    int updateViewPortCount_ = 0;
    int markOverlayDirtyCount_ = 0;
    int isShowMouseMenuCount_ = 0;
    int updateMenuOnSizeChangedCount_ = 0;
    int handleOnCopyFromAiCount_ = 0;
    int onChildResponseTypeChangedCount_ = 0;
    int setMouseMenuOffsetCount_ = 0;
    mutable int isSelectedBindSelectionMenuCount_ = 0;
    int onSelectionRangeChangedCount_ = 0;
    int triggerScrollCount_ = 0;
    int enableMouseTrackingCount_ = 0;
    int stopMouseTrackingCount_ = 0;
};

class StubChildFive : public SelectionContainerChild {
    DECLARE_ACE_TYPE(StubChildFive, SelectionContainerChild);
public:
    StubChildFive() = default;
    ~StubChildFive() override = default;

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
    std::u16string GetSelectAllText() override { return selectAllText_; }
    SelectionIndexRange GetSelectionIndexes() const override { return { startIndex_, endIndex_ }; }
    bool HasSelectableText() const override { return hasSelectableText_; }
    bool IsSelectAll() const override { return isSelectAll_; }
    bool BetweenSelectedPosition(const Offset&) override
    {
        ++betweenSelectedCallCount_;
        return betweenSelectedRet_;
    }
    void SelectTextByIndex(int32_t start, int32_t endIndex) override
    {
        startIndex_ = start;
        endIndex_ = endIndex;
        ++selectTextCount_;
    }
    void OnContainerPropertyUpdate(uint32_t flags) override
    {
        ++onContainerPropertyUpdateCount_;
        lastFlags_ = flags;
    }
    void ReportSelectionText() override { ++reportCount_; }

    RefPtr<FrameNode> hostNode_;
    std::u16string selectionText_;
    std::u16string selectAllText_;
    int32_t startIndex_ = 5;
    int32_t endIndex_ = 9;
    bool hasSelectableText_ = false;
    bool isSelectAll_ = false;
    bool betweenSelectedRet_ = false;
    uint32_t lastFlags_ = 0;
    int betweenSelectedCallCount_ = 0;
    int onContainerPropertyUpdateCount_ = 0;
    int selectTextCount_ = 0;
    int reportCount_ = 0;
};

// Minimal SelectOverlayHolder subclass: defaults mirror the base (GetOwner -> nullptr,
// GetOwnerId -> -1, IsEnableContainerModal -> false). Configurable flags let individual
// cases drive the manager arms that consult the holder without spinning up a real owner.
class StubHolderFive : public SelectOverlayHolder {
    DECLARE_ACE_TYPE(StubHolderFive, SelectOverlayHolder);
public:
    StubHolderFive() = default;
    ~StubHolderFive() override = default;

    RefPtr<FrameNode> GetOwner() override { return owner_; }
    bool IsEnableContainerModal() override { return enableContainerModal_; }
    bool IsStopBackPress() const override { return stopBackPress_; }

    RefPtr<FrameNode> owner_;
    bool enableContainerModal_ = false;
    bool stopBackPress_ = true;
};
} // namespace

// ===== Round 5: select_content_overlay_manager.cpp holder / sub-window-menu / modal arms =====

/**
 * @tc.name: ManagerSetHolderFirstRunSetsHolder001
 * @tc.desc: Test SelectContentOverlayManager SetHolder binds holder on first run when none exists.
 * @tc.target: select_content_overlay_manager.cpp:120:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFiveNg, ManagerSetHolderFirstRunSetsHolder001, TestSize.Level1)
{
    Init();
    SelectContentOverlayManager content(root_);
    EXPECT_FALSE(content.selectOverlayHolder_);
    auto holder = AceType::MakeRefPtr<StubHolderFive>();
    content.SetHolder(holder);
    EXPECT_TRUE(content.selectOverlayHolder_);
    EXPECT_EQ(AceType::RawPtr(content.selectOverlayHolder_), AceType::RawPtr(holder));
}

/**
 * @tc.name: ManagerSetHolderEqualOwnerIdSkip001
 * @tc.desc: Test SetHolder skips replacement when previous and new owner ids are equal.
 * @tc.target: select_content_overlay_manager.cpp:132:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFiveNg, ManagerSetHolderEqualOwnerIdSkip001, TestSize.Level1)
{
    Init();
    SelectContentOverlayManager content(root_);
    auto holderA = AceType::MakeRefPtr<StubHolderFive>();
    content.SetHolder(holderA); // first run binds A (GetOwnerId defaults to -1)
    EXPECT_EQ(content.selectOverlayHolder_->GetOwnerId(), -1);
    auto holderB = AceType::MakeRefPtr<StubHolderFive>();
    content.SetHolder(holderB); // same owner id -1 -> equal-skip, holder stays A
    EXPECT_EQ(AceType::RawPtr(content.selectOverlayHolder_), AceType::RawPtr(holderA));
}

/**
 * @tc.name: ManagerIsSelectOverlaySubWindowMenuMouseNoBuilder001
 * @tc.desc: Test IsSelectOverlaySubWindowMenu returns false when mouse and no menu builder.
 * @tc.target: select_content_overlay_manager.cpp:1576:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFiveNg, ManagerIsSelectOverlaySubWindowMenuMouseNoBuilder001, TestSize.Level1)
{
    Init();
    SelectContentOverlayManager content(root_);
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->isUsingMouse = true;
    EXPECT_FALSE(content.shareOverlayInfo_->menuInfo.menuBuilder);
    EXPECT_FALSE(content.IsSelectOverlaySubWindowMenu());
}

/**
 * @tc.name: ManagerIsSelectOverlaySubWindowMenuMouseWithBuilder001
 * @tc.desc: Test IsSelectOverlaySubWindowMenu takes the mouse branch when a menu builder is set.
 * @tc.target: select_content_overlay_manager.cpp:1580:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFiveNg, ManagerIsSelectOverlaySubWindowMenuMouseWithBuilder001, TestSize.Level1)
{
    Init();
    SelectContentOverlayManager content(root_);
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->isUsingMouse = true;
    content.shareOverlayInfo_->menuInfo.menuBuilder = []() {};
    EXPECT_TRUE(content.shareOverlayInfo_->menuInfo.menuBuilder);
    EXPECT_FALSE(content.IsSelectOverlaySubWindowMenu());
}

/**
 * @tc.name: ManagerUpdateSelectOverlayInfoInternalNoHolderReturn001
 * @tc.desc: Test UpdateSelectOverlayInfoInternal returns early when no holder is bound.
 * @tc.target: select_content_overlay_manager.cpp:1359:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFiveNg, ManagerUpdateSelectOverlayInfoInternalNoHolderReturn001, TestSize.Level1)
{
    Init();
    SelectContentOverlayManager content(root_);
    EXPECT_FALSE(content.selectOverlayHolder_);
    SelectOverlayInfo overlayInfo;
    overlayInfo.selectArea = RectF(10.0f, 20.0f, 100.0f, 50.0f);
    auto before = overlayInfo.selectArea;
    content.UpdateSelectOverlayInfoInternal(overlayInfo);
    // no holder -> early return leaves the select area untouched
    EXPECT_EQ(overlayInfo.selectArea, before);
}

/**
 * @tc.name: ManagerGetContainerModalOffsetNotEnabledReturnsZero001
 * @tc.desc: Test GetContainerModalOffset returns zero when container modal is not enabled.
 * @tc.target: select_content_overlay_manager.cpp:1378:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFiveNg, ManagerGetContainerModalOffsetNotEnabledReturnsZero001, TestSize.Level1)
{
    Init();
    SelectContentOverlayManager content(root_);
    content.selectOverlayHolder_ = AceType::MakeRefPtr<StubHolderFive>();
    EXPECT_FALSE(content.selectOverlayHolder_->IsEnableContainerModal());
    auto offset = content.GetContainerModalOffset();
    EXPECT_TRUE(offset.NonOffset());
}

/**
 * @tc.name: ManagerGetSecurityPasteButtonNodeNonRelativeTag001
 * @tc.desc: Test GetSecurityPasteButtonNode returns nullptr when node tag is not RelativeContainer.
 * @tc.target: select_content_overlay_manager.cpp:1596:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFiveNg, ManagerGetSecurityPasteButtonNodeNonRelativeTag001, TestSize.Level1)
{
    Init();
    auto node = FrameNode::CreateFrameNode("Button", -1, AceType::MakeRefPtr<Pattern>());
    EXPECT_NE(node->GetTag(), "RelativeContainer");
    auto result = SelectContentOverlayManager::GetSecurityPasteButtonNode(node);
    EXPECT_EQ(result, nullptr);
}

/**
 * @tc.name: ManagerGetSecurityPasteButtonNodeRelativeNoRowChild001
 * @tc.desc: Test GetSecurityPasteButtonNode returns nullptr when last child tag is not Row.
 * @tc.target: select_content_overlay_manager.cpp:1602:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFiveNg, ManagerGetSecurityPasteButtonNodeRelativeNoRowChild001, TestSize.Level1)
{
    Init();
    auto rel = FrameNode::CreateFrameNode("RelativeContainer", -1, AceType::MakeRefPtr<Pattern>());
    auto badChild = FrameNode::CreateFrameNode("Button", -1, AceType::MakeRefPtr<Pattern>());
    badChild->MountToParent(rel);
    EXPECT_EQ(rel->GetLastChild()->GetTag(), "Button");
    auto result = SelectContentOverlayManager::GetSecurityPasteButtonNode(rel);
    EXPECT_EQ(result, nullptr);
}

/**
 * @tc.name: ManagerGetSecurityPasteButtonNodeNoPasteButtonGrandChild001
 * @tc.desc: Test GetSecurityPasteButtonNode returns nullptr when grand child is not PasteButton.
 * @tc.target: select_content_overlay_manager.cpp:1606:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFiveNg, ManagerGetSecurityPasteButtonNodeNoPasteButtonGrandChild001, TestSize.Level1)
{
    Init();
    auto rel = FrameNode::CreateFrameNode("RelativeContainer", -1, AceType::MakeRefPtr<Pattern>());
    auto row = FrameNode::CreateFrameNode("Row", -1, AceType::MakeRefPtr<Pattern>());
    row->MountToParent(rel);
    auto grand = FrameNode::CreateFrameNode("Button", -1, AceType::MakeRefPtr<Pattern>());
    grand->MountToParent(row);
    EXPECT_EQ(rel->GetLastChild()->GetTag(), "Row");
    EXPECT_NE(row->GetFirstChild()->GetTag(), "PasteButton");
    auto result = SelectContentOverlayManager::GetSecurityPasteButtonNode(rel);
    EXPECT_EQ(result, nullptr);
}

// ===== Round 5: selection_container_child.cpp guard and parent-delegation arms =====

/**
 * @tc.name: ChildRegisterChildNoContainerIdBails001
 * @tc.desc: Test SelectionContainerChild RegisterChild bails when host has no container id.
 * @tc.target: selection_container_child.cpp:99:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFiveNg, ChildRegisterChildNoContainerIdBails001, TestSize.Level1)
{
    Init();
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    auto child = AceType::MakeRefPtr<StubChildFive>();
    child->hostNode_ = host;
    EXPECT_EQ(host->GetSelectionContainerId(), 0);
    child->RegisterChild(); // id <= 0 -> early return, no manager lookup
    EXPECT_EQ(host->GetSelectionContainerId(), 0);
}

/**
 * @tc.name: ChildExtendSelectionFromFixedAnchorNoContainerId001
 * @tc.desc: Test SelectionContainerChild ExtendSelectionFromFixedAnchor bails with no container id.
 * @tc.target: selection_container_child.cpp:291:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFiveNg, ChildExtendSelectionFromFixedAnchorNoContainerId001, TestSize.Level1)
{
    Init();
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    auto child = AceType::MakeRefPtr<StubChildFive>();
    child->hostNode_ = host;
    EXPECT_EQ(host->GetSelectionContainerId(), 0);
    auto handled = child->ExtendSelectionFromFixedAnchor(Offset(1.0f, 2.0f));
    EXPECT_FALSE(handled);
}

/**
 * @tc.name: ChildMarkChildSortDirtyNoContainerIdBails001
 * @tc.desc: Test SelectionContainerChild MarkChildSortDirty bails when host has no container id.
 * @tc.target: selection_container_child.cpp:760:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFiveNg, ChildMarkChildSortDirtyNoContainerIdBails001, TestSize.Level1)
{
    Init();
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    auto child = AceType::MakeRefPtr<StubChildFive>();
    child->hostNode_ = host;
    EXPECT_EQ(host->GetSelectionContainerId(), 0);
    child->MarkChildSortDirty(); // id <= 0 -> early return, no manager lookup
    EXPECT_EQ(host->GetSelectionContainerId(), 0);
}

/**
 * @tc.name: ChildNotifyContainerSelectionSpanTypeChangedSetsReported001
 * @tc.desc: Test NotifyContainerSelectionSpanTypeChanged records summary when it contributes.
 * @tc.target: selection_container_child.cpp:923:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFiveNg, ChildNotifyContainerSelectionSpanTypeChangedSetsReported001, TestSize.Level1)
{
    Init();
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    auto child = AceType::MakeRefPtr<StubChildFive>();
    child->hostNode_ = host;
    EXPECT_FALSE(child->lastReportedSelectionSummary_.has_value());
    ChildSelectionSummary summary;
    summary.contributes = true;
    child->NotifyContainerSelectionSpanTypeChanged(summary);
    EXPECT_TRUE(child->lastReportedSelectionSummary_.has_value());
    EXPECT_TRUE(child->lastReportedSelectionSummary_->contributes);
}

/**
 * @tc.name: ChildResetAllSelectionNoParentNoContainerNoop001
 * @tc.desc: Test SelectionContainerChild ResetAllSelection is a no-op with no parent and no container.
 * @tc.target: selection_container_child.cpp:701:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFiveNg, ChildResetAllSelectionNoParentNoContainerNoop001, TestSize.Level1)
{
    Init();
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    auto child = AceType::MakeRefPtr<StubChildFive>();
    child->hostNode_ = host;
    EXPECT_FALSE(child->GetSelectionContainer());
    child->ResetAllSelection(); // no parent, node id 0 -> container null -> no-op
    EXPECT_FALSE(child->GetSelectionContainer());
}

/**
 * @tc.name: ChildNotifySelectedTypeSaveNoParentNoContainerNoop001
 * @tc.desc: Test SelectionContainerChild NotifySelectedTypeSave is a no-op with no parent or container.
 * @tc.target: selection_container_child.cpp:900:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFiveNg, ChildNotifySelectedTypeSaveNoParentNoContainerNoop001, TestSize.Level1)
{
    Init();
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    auto child = AceType::MakeRefPtr<StubChildFive>();
    child->hostNode_ = host;
    EXPECT_FALSE(child->GetSelectionContainer());
    child->NotifySelectedTypeSave(); // no parent, node id 0 -> container null -> no-op
    EXPECT_FALSE(child->GetSelectionContainer());
}

/**
 * @tc.name: ChildHandleOnSelectAllParentDelegate001
 * @tc.desc: Test SelectionContainerChild HandleOnSelectAll delegates to parent and returns true.
 * @tc.target: selection_container_child.cpp:737:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFiveNg, ChildHandleOnSelectAllParentDelegate001, TestSize.Level1)
{
    Init();
    auto container = AceType::MakeRefPtr<StubContainerFive>();
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    auto child = AceType::MakeRefPtr<StubChildFive>();
    child->hostNode_ = host;
    WeakPtr<SelectionContainer> weakContainer = container;
    child->SetSelectionContainer(weakContainer);
    EXPECT_TRUE(child->GetSelectionContainer());
    EXPECT_EQ(container->handleOnSelectAllCount_, 0);
    auto handled = child->HandleOnSelectAll();
    EXPECT_EQ(container->handleOnSelectAllCount_, 1);
    EXPECT_TRUE(handled);
}

/**
 * @tc.name: ChildSelectOverlayIsOnParentDelegate001
 * @tc.desc: Test SelectionContainerChild SelectOverlayIsOn delegates to the parent container.
 * @tc.target: selection_container_child.cpp:668:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFiveNg, ChildSelectOverlayIsOnParentDelegate001, TestSize.Level1)
{
    Init();
    auto container = AceType::MakeRefPtr<StubContainerFive>();
    container->selectOverlayIsOnRet_ = true;
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    auto child = AceType::MakeRefPtr<StubChildFive>();
    child->hostNode_ = host;
    WeakPtr<SelectionContainer> weakContainer = container;
    child->SetSelectionContainer(weakContainer);
    EXPECT_EQ(container->selectOverlayIsOnCount_, 0);
    auto isOn = child->SelectOverlayIsOn();
    EXPECT_EQ(container->selectOverlayIsOnCount_, 1);
    EXPECT_TRUE(isOn);
}

/**
 * @tc.name: ChildHandleOnCopyParentDelegate001
 * @tc.desc: Test SelectionContainerChild HandleOnCopy delegates to parent and returns true.
 * @tc.target: selection_container_child.cpp:709:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFiveNg, ChildHandleOnCopyParentDelegate001, TestSize.Level1)
{
    Init();
    auto container = AceType::MakeRefPtr<StubContainerFive>();
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    auto child = AceType::MakeRefPtr<StubChildFive>();
    child->hostNode_ = host;
    WeakPtr<SelectionContainer> weakContainer = container;
    child->SetSelectionContainer(weakContainer);
    EXPECT_EQ(container->handleOnCopyCount_, 0);
    auto handled = child->HandleOnCopy();
    EXPECT_EQ(container->handleOnCopyCount_, 1);
    EXPECT_TRUE(handled);
}
} // namespace OHOS::Ace::NG
