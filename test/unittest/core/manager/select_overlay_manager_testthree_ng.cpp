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

class SelectOverlayManagerTestThreeNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    RefPtr<SelectOverlayManager> selectOverlayManager_;
    RefPtr<SelectOverlayProxy> proxy_;
    RefPtr<FrameNode> root_;
    void Init();
};

void SelectOverlayManagerTestThreeNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
}

void SelectOverlayManagerTestThreeNg::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void SelectOverlayManagerTestThreeNg::Init()
{
    SelectOverlayInfo selectOverlayInfo;
    selectOverlayInfo.singleLineHeight = NODE_ID;
    root_ = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    selectOverlayManager_ = AceType::MakeRefPtr<SelectOverlayManager>(root_);
    ASSERT_NE(selectOverlayManager_, nullptr);
    proxy_ = selectOverlayManager_->CreateAndShowSelectOverlay(selectOverlayInfo, nullptr);
    ASSERT_NE(proxy_, nullptr);
}

// SelectionContainer and SelectionContainerChild are abstract (SelectionEntity subclasses).
// Concrete stubs override the pure virtuals so the base methods defined in the target
// .cpp files can be exercised directly. Counters on the stub container prove the child
// delegation arm (if parentContainer) reached the parent, and stub children feed the
// container iteration methods with controlled data. #define protected public (file top)
// exposes protected members and protected iteration helpers for assertion/precondition.
namespace {
class StubContainerThree : public SelectionContainer {
    DECLARE_ACE_TYPE(StubContainerThree, SelectionContainer);
public:
    StubContainerThree() = default;
    ~StubContainerThree() override = default;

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
        ++isSelectedBindSelectionMenuCount_;
        return isSelectedBindSelectionMenuRet_;
    }
    void OnSelectionRangeChanged(const std::vector<std::u16string>& selectedTexts,
        const std::vector<ChildSelectionInfo>&) override
    {
        ++onSelectionRangeChangedCount_;
        lastRangeTextCount_ = static_cast<int>(selectedTexts.size());
    }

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
    RefPtr<SelectionContainerChild> lastAiChild_;
    OffsetF lastMouseMenuOffset_;
    TextResponseType lastResponseType_ = TextResponseType::RIGHT_CLICK;
    int lastRangeTextCount_ = 0;
    bool hideNoAnim_ = false;
    bool hideShowSub_ = false;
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
};

class StubChildThree : public SelectionContainerChild {
    DECLARE_ACE_TYPE(StubChildThree, SelectionContainerChild);
public:
    StubChildThree() = default;
    ~StubChildThree() override = default;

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
} // namespace

// ===== Round 3: selection_container_child.cpp delegation arms (if parentContainer) =====

/**
 * @tc.name: DisableMenuParentDelegate001
 * @tc.desc: Test SelectionContainerChild DisableMenu delegates to parent when container is set.
 * @tc.target: selection_container_child.cpp:326:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThreeNg, DisableMenuParentDelegate001, TestSize.Level1)
{
    Init();
    auto child = AceType::MakeRefPtr<StubChildThree>();
    auto container = AceType::MakeRefPtr<StubContainerThree>();
    RefPtr<SelectionContainer> containerBase = container;
    child->SetSelectionContainer(containerBase);
    EXPECT_EQ(container->disableMenuCount_, 0);
    child->DisableMenu();
    EXPECT_EQ(container->disableMenuCount_, 1);
}

/**
 * @tc.name: UpdateAISelectMenuParentDelegate001
 * @tc.desc: Test SelectionContainerChild UpdateAISelectMenu delegates to parent when set.
 * @tc.target: selection_container_child.cpp:340:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThreeNg, UpdateAISelectMenuParentDelegate001, TestSize.Level1)
{
    Init();
    auto child = AceType::MakeRefPtr<StubChildThree>();
    auto container = AceType::MakeRefPtr<StubContainerThree>();
    RefPtr<SelectionContainer> containerBase = container;
    child->SetSelectionContainer(containerBase);
    EXPECT_EQ(container->updateAiMenuCount_, 0);
    child->UpdateAISelectMenu();
    EXPECT_EQ(container->updateAiMenuCount_, 1);
}

/**
 * @tc.name: IsCurrentMenuVisibileParentDelegate001
 * @tc.desc: Test SelectionContainerChild IsCurrentMenuVisibile returns parent value when set.
 * @tc.target: selection_container_child.cpp:353:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThreeNg, IsCurrentMenuVisibileParentDelegate001, TestSize.Level1)
{
    Init();
    auto child = AceType::MakeRefPtr<StubChildThree>();
    auto container = AceType::MakeRefPtr<StubContainerThree>();
    container->isCurrentMenuVisibleRet_ = true;
    RefPtr<SelectionContainer> containerBase = container;
    child->SetSelectionContainer(containerBase);
    EXPECT_EQ(container->isCurrentMenuVisibleCount_, 0);
    EXPECT_TRUE(child->IsCurrentMenuVisibile());
    EXPECT_EQ(container->isCurrentMenuVisibleCount_, 1);
}

/**
 * @tc.name: GetIsHandleDraggingParentDelegate001
 * @tc.desc: Test SelectionContainerChild GetIsHandleDragging returns parent value when set.
 * @tc.target: selection_container_child.cpp:365:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThreeNg, GetIsHandleDraggingParentDelegate001, TestSize.Level1)
{
    Init();
    auto child = AceType::MakeRefPtr<StubChildThree>();
    auto container = AceType::MakeRefPtr<StubContainerThree>();
    container->getIsHandleDraggingRet_ = true;
    RefPtr<SelectionContainer> containerBase = container;
    child->SetSelectionContainer(containerBase);
    EXPECT_TRUE(child->GetIsHandleDragging());
    EXPECT_EQ(container->getIsHandleDraggingCount_, 1);
}

/**
 * @tc.name: IsShowMouseMenuParentDelegate001
 * @tc.desc: Test SelectionContainerChild IsShowMouseMenu returns parent value when set.
 * @tc.target: selection_container_child.cpp:440:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThreeNg, IsShowMouseMenuParentDelegate001, TestSize.Level1)
{
    Init();
    auto child = AceType::MakeRefPtr<StubChildThree>();
    auto container = AceType::MakeRefPtr<StubContainerThree>();
    container->isShowMouseMenuRet_ = true;
    RefPtr<SelectionContainer> containerBase = container;
    child->SetSelectionContainer(containerBase);
    EXPECT_TRUE(child->IsShowMouseMenu());
    EXPECT_EQ(container->isShowMouseMenuCount_, 1);
}

/**
 * @tc.name: UpdateMenuOnWindowSizeChangedParentDelegate001
 * @tc.desc: Test SelectionContainerChild UpdateMenuOnWindowSizeChanged forwards type to parent.
 * @tc.target: selection_container_child.cpp:452:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThreeNg, UpdateMenuOnWindowSizeChangedParentDelegate001, TestSize.Level1)
{
    Init();
    auto child = AceType::MakeRefPtr<StubChildThree>();
    auto container = AceType::MakeRefPtr<StubContainerThree>();
    RefPtr<SelectionContainer> containerBase = container;
    child->SetSelectionContainer(containerBase);
    auto reason = static_cast<WindowSizeChangeReason>(0);
    child->UpdateMenuOnWindowSizeChanged(reason);
    EXPECT_EQ(container->updateMenuOnSizeChangedCount_, 1);
}

/**
 * @tc.name: HideMenuParentDelegate001
 * @tc.desc: Test SelectionContainerChild HideMenu forwards both flags to parent when set.
 * @tc.target: selection_container_child.cpp:509:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThreeNg, HideMenuParentDelegate001, TestSize.Level1)
{
    Init();
    auto child = AceType::MakeRefPtr<StubChildThree>();
    auto container = AceType::MakeRefPtr<StubContainerThree>();
    RefPtr<SelectionContainer> containerBase = container;
    child->SetSelectionContainer(containerBase);
    child->HideMenu(true, false);
    EXPECT_EQ(container->hideMenuCount_, 1);
    EXPECT_TRUE(container->hideNoAnim_);
    EXPECT_FALSE(container->hideShowSub_);
}

/**
 * @tc.name: HandleOnCopyFromAIParentDelegate001
 * @tc.desc: Test SelectionContainerChild HandleOnCopyFromAI forwards child to parent when set.
 * @tc.target: selection_container_child.cpp:724:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThreeNg, HandleOnCopyFromAIParentDelegate001, TestSize.Level1)
{
    Init();
    auto child = AceType::MakeRefPtr<StubChildThree>();
    auto container = AceType::MakeRefPtr<StubContainerThree>();
    RefPtr<SelectionContainer> containerBase = container;
    child->SetSelectionContainer(containerBase);
    child->HandleOnCopyFromAI();
    EXPECT_EQ(container->handleOnCopyFromAiCount_, 1);
    EXPECT_EQ(container->lastAiChild_, RefPtr<SelectionContainerChild>(child));
}

/**
 * @tc.name: NotifyResponseTypeChangedParentDelegate001
 * @tc.desc: Test SelectionContainerChild NotifyResponseTypeChanged forwards type to parent.
 * @tc.target: selection_container_child.cpp:835:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThreeNg, NotifyResponseTypeChangedParentDelegate001, TestSize.Level1)
{
    Init();
    auto child = AceType::MakeRefPtr<StubChildThree>();
    auto container = AceType::MakeRefPtr<StubContainerThree>();
    RefPtr<SelectionContainer> containerBase = container;
    child->SetSelectionContainer(containerBase);
    child->NotifyResponseTypeChanged(TextResponseType::RIGHT_CLICK);
    EXPECT_EQ(container->onChildResponseTypeChangedCount_, 1);
    EXPECT_EQ(container->lastResponseType_, TextResponseType::RIGHT_CLICK);
}

/**
 * @tc.name: SetMouseMenuOffsetParentDelegate001
 * @tc.desc: Test SelectionContainerChild SetMouseMenuOffset forwards offset to parent when set.
 * @tc.target: selection_container_child.cpp:865:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThreeNg, SetMouseMenuOffsetParentDelegate001, TestSize.Level1)
{
    Init();
    auto child = AceType::MakeRefPtr<StubChildThree>();
    auto container = AceType::MakeRefPtr<StubContainerThree>();
    RefPtr<SelectionContainer> containerBase = container;
    child->SetSelectionContainer(containerBase);
    OffsetF offset(12.0f, 34.0f);
    child->SetMouseMenuOffset(offset);
    EXPECT_EQ(container->setMouseMenuOffsetCount_, 1);
    EXPECT_EQ(container->lastMouseMenuOffset_, offset);
}

/**
 * @tc.name: IsSelectedBindSelectionMenuParentDelegate001
 * @tc.desc: Test SelectionContainerChild IsSelectedBindSelectionMenu returns parent value when set.
 * @tc.target: selection_container_child.cpp:276:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThreeNg, IsSelectedBindSelectionMenuParentDelegate001, TestSize.Level1)
{
    Init();
    auto child = AceType::MakeRefPtr<StubChildThree>();
    auto container = AceType::MakeRefPtr<StubContainerThree>();
    container->isSelectedBindSelectionMenuRet_ = true;
    RefPtr<SelectionContainer> containerBase = container;
    child->SetSelectionContainer(containerBase);
    EXPECT_TRUE(child->IsSelectedBindSelectionMenu());
    EXPECT_EQ(container->isSelectedBindSelectionMenuCount_, 1);
}

/**
 * @tc.name: RecordSelectedChildParentDelegate001
 * @tc.desc: Test SelectionContainerChild RecordSelectedChild delegates to parent concrete recorder.
 * @tc.target: selection_container_child.cpp:820:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThreeNg, RecordSelectedChildParentDelegate001, TestSize.Level1)
{
    Init();
    auto child = AceType::MakeRefPtr<StubChildThree>();
    auto container = AceType::MakeRefPtr<StubContainerThree>();
    RefPtr<SelectionContainer> containerBase = container;
    child->SetSelectionContainer(containerBase);
    EXPECT_TRUE(container->selectedChildren_.empty());
    child->RecordSelectedChild();
    EXPECT_EQ(static_cast<int>(container->selectedChildren_.size()), 1);
    EXPECT_TRUE(container->selectionStartChild_.Upgrade());
}

// ===== Round 3: selection_container.cpp own iteration methods =====

/**
 * @tc.name: IsSelectAllNoSelectableChildReturnsFalse001
 * @tc.desc: Test SelectionContainer IsSelectAll returns false when no child has selectable text.
 * @tc.target: selection_container.cpp:575:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThreeNg, IsSelectAllNoSelectableChildReturnsFalse001, TestSize.Level1)
{
    Init();
    auto container = AceType::MakeRefPtr<StubContainerThree>();
    EXPECT_FALSE(container->IsSelectAll());
}

/**
 * @tc.name: IsSelectAllAllChildrenSelectedReturnsTrue001
 * @tc.desc: Test SelectionContainer IsSelectAll returns true when all selectable children are select-all.
 * @tc.target: selection_container.cpp:587:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThreeNg, IsSelectAllAllChildrenSelectedReturnsTrue001, TestSize.Level1)
{
    Init();
    auto container = AceType::MakeRefPtr<StubContainerThree>();
    auto child = AceType::MakeRefPtr<StubChildThree>();
    child->hasSelectableText_ = true;
    child->isSelectAll_ = true;
    RefPtr<SelectionContainerChild> childBase = child;
    child->hostNode_ = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    container->RegisterChild(childBase);
    container->sortDirty_ = false;
    EXPECT_TRUE(container->IsSelectAll());
}

/**
 * @tc.name: HasSelectableTextChildHasTextReturnsTrue001
 * @tc.desc: Test SelectionContainer HasSelectableText returns true when a child has selectable text.
 * @tc.target: selection_container.cpp:593:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThreeNg, HasSelectableTextChildHasTextReturnsTrue001, TestSize.Level1)
{
    Init();
    auto container = AceType::MakeRefPtr<StubContainerThree>();
    auto child = AceType::MakeRefPtr<StubChildThree>();
    child->hasSelectableText_ = true;
    RefPtr<SelectionContainerChild> childBase = child;
    child->hostNode_ = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    container->RegisterChild(childBase);
    container->sortDirty_ = false;
    EXPECT_TRUE(container->HasSelectableText());
}

/**
 * @tc.name: NotifyRegisteredChildrenPropertyUpdate001
 * @tc.desc: Test SelectionContainer NotifyRegisteredChildrenPropertyUpdate fans out flags to children.
 * @tc.target: selection_container.cpp:566:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThreeNg, NotifyRegisteredChildrenPropertyUpdate001, TestSize.Level1)
{
    Init();
    auto container = AceType::MakeRefPtr<StubContainerThree>();
    auto child = AceType::MakeRefPtr<StubChildThree>();
    RefPtr<SelectionContainerChild> childBase = child;
    child->hostNode_ = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    container->RegisterChild(childBase);
    container->sortDirty_ = false;
    constexpr uint32_t flags = 0x2;
    container->NotifyRegisteredChildrenPropertyUpdate(flags);
    EXPECT_EQ(child->onContainerPropertyUpdateCount_, 1);
    EXPECT_EQ(child->lastFlags_, flags);
}

/**
 * @tc.name: CollectAndNotifySelectionChangeOneChild001
 * @tc.desc: Test SelectionContainer CollectAndNotifySelectionChange builds state and notifies parent.
 * @tc.target: selection_container.cpp:521:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThreeNg, CollectAndNotifySelectionChangeOneChild001, TestSize.Level1)
{
    Init();
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    auto container = AceType::MakeRefPtr<StubContainerThree>();
    auto child = AceType::MakeRefPtr<StubChildThree>();
    child->hostNode_ = host;
    child->selectionText_ = u"hello";
    child->startIndex_ = 2;
    child->endIndex_ = 7;
    RefPtr<SelectionContainerChild> childBase = child;
    container->RegisterChild(childBase);
    container->sortDirty_ = false;
    container->CollectAndNotifySelectionChange();
    EXPECT_EQ(container->onSelectionRangeChangedCount_, 1);
    EXPECT_EQ(container->lastRangeTextCount_, 1);
}

/**
 * @tc.name: BetweenSelectedPositionChildHitReturnsTrue001
 * @tc.desc: Test SelectionContainer BetweenSelectedPosition returns true when a child reports a hit.
 * @tc.target: selection_container.cpp:466:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThreeNg, BetweenSelectedPositionChildHitReturnsTrue001, TestSize.Level1)
{
    Init();
    auto container = AceType::MakeRefPtr<StubContainerThree>();
    auto child = AceType::MakeRefPtr<StubChildThree>();
    child->betweenSelectedRet_ = true;
    RefPtr<SelectionContainerChild> childBase = child;
    child->hostNode_ = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    container->RegisterChild(childBase);
    EXPECT_TRUE(container->BetweenSelectedPosition(Offset(10.0f, 10.0f)));
    EXPECT_EQ(child->betweenSelectedCallCount_, 1);
}

// ===== Round 3: select_content_overlay_manager.cpp state getter =====

/**
 * @tc.name: IsEnableHandleLevelBothArms001
 * @tc.desc: Test SelectContentOverlayManager IsEnableHandleLevel reflects shareOverlayInfo flag both arms.
 * @tc.target: select_content_overlay_manager.cpp:1220:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThreeNg, IsEnableHandleLevelBothArms001, TestSize.Level1)
{
    Init();
    auto content = SelectContentOverlayManager(root_);
    EXPECT_FALSE(content.IsEnableHandleLevel());
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->enableHandleLevel = true;
    EXPECT_TRUE(content.IsEnableHandleLevel());
    content.shareOverlayInfo_->enableHandleLevel = false;
    EXPECT_FALSE(content.IsEnableHandleLevel());
}
} // namespace OHOS::Ace::NG
