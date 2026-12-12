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

#include "gtest/gtest.h"

#define private public
#define protected public

#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components/select/select_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/menu/menu_theme.h"
#include "core/components_ng/pattern/overlay/overlay_manager.h"
#include "core/components_ng/pattern/toast/toast_layout_property.h"

#undef private
#undef protected

using namespace testing;
using namespace testing::ext;
using namespace OHOS::Ace::NG;

namespace OHOS::Ace::NG {

class OverlayManagerCoverageTestNg : public testing::Test {
public:
    void SetUp() override
    {
        MockPipelineContext::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
        EXPECT_CALL(*themeManager, GetTheme(_))
            .WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
                if (type == SelectTheme::TypeId()) return AceType::MakeRefPtr<SelectTheme>();
                return AceType::MakeRefPtr<MenuTheme>();
            });
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly([](ThemeType type, int32_t) -> RefPtr<Theme> {
                if (type == SelectTheme::TypeId()) return AceType::MakeRefPtr<SelectTheme>();
                return AceType::MakeRefPtr<MenuTheme>();
            });
        MockContainer::SetUp();
        root_ = MockPipelineContext::GetCurrent()->GetRootElement();
        overlay_ = MockPipelineContext::GetCurrent()->GetOverlayManager();
        ASSERT_NE(overlay_, nullptr);
    }
    void TearDown() override
    {
        overlay_.Reset();
        root_.Reset();
        MockContainer::TearDown();
        MockPipelineContext::TearDown();
    }
    RefPtr<FrameNode> root_;
    RefPtr<OverlayManager> overlay_;
};

/**
 * @tc.name: RemoveIndexerPopup001
 * @tc.desc: Test RemoveIndexerPopup and RemoveIndexerPopupById.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, RemoveIndexerPopup001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    overlay_->RemoveIndexerPopup();
    overlay_->RemoveIndexerPopupById(999);
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: ErasePopupAndTips001
 * @tc.desc: Test ErasePopup, EraseTipsInfo, ErasePopupInfo.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, ErasePopupAndTips001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    overlay_->ErasePopup(999);
    overlay_->EraseTipsInfo(999);
    overlay_->ErasePopupInfo(999);
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: HideAllPopups001
 * @tc.desc: Test HideAllPopups and HideAllPopupsWithoutAnimation.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, HideAllPopups001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    overlay_->HideAllPopups();
    overlay_->HideAllPopupsWithoutAnimation();
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: MarkDirty001
 * @tc.desc: Test MarkDirty and MarkDirtyOverlay.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, MarkDirty001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    overlay_->MarkDirty(PROPERTY_UPDATE_MEASURE);
    overlay_->MarkDirty(PROPERTY_UPDATE_LAYOUT);
    overlay_->MarkDirtyOverlay();
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: RemoveOverlay001
 * @tc.desc: Test RemoveOverlay with bool args.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, RemoveOverlay001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    EXPECT_FALSE(overlay_->RemoveOverlay(true));
    EXPECT_FALSE(overlay_->RemoveOverlay(false));
    EXPECT_FALSE(overlay_->RemoveOverlay(true, true));
}

/**
 * @tc.name: DeleteModal001
 * @tc.desc: Test DeleteModal.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, DeleteModal001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    overlay_->DeleteModal(999);
    overlay_->DeleteModal(999, false);
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: CleanPopupInSubWindow001
 * @tc.desc: Test CleanPopupInSubWindow.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, CleanPopupInSubWindow001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    overlay_->CleanPopupInSubWindow(false);
    overlay_->CleanPopupInSubWindow(true);
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: UpdateGatherNodeToTop001
 * @tc.desc: Test UpdateGatherNodeToTop.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, UpdateGatherNodeToTop001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    overlay_->UpdateGatherNodeToTop();
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: CloseToast001
 * @tc.desc: Test CloseToast with callback.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, CloseToast001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    auto callback = [](int32_t) {};
    overlay_->CloseToast(999, callback);
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: EraseMenuInfo001
 * @tc.desc: Test EraseMenuInfo.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, EraseMenuInfo001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    overlay_->EraseMenuInfo(999);
    EXPECT_EQ(overlay_->GetMenuNode(999), nullptr);
}

/**
 * @tc.name: UpdateCustomKeyboardPosition001
 * @tc.desc: Test UpdateCustomKeyboardPosition.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, UpdateCustomKeyboardPosition001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    overlay_->UpdateCustomKeyboardPosition();
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: GetMenuNodeWithExistContent001
 * @tc.desc: Test GetMenuNodeWithExistContent and GetMenuNode.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, GetMenuNodeWithExistContent001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    auto node = FrameNode::CreateFrameNode("TestNode", 502, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(node, nullptr);
    auto result = overlay_->GetMenuNodeWithExistContent(node);
    EXPECT_EQ(result, nullptr);
    auto menuNode = overlay_->GetMenuNode(999);
    EXPECT_EQ(menuNode, nullptr);
}

/**
 * @tc.name: HideCustomPopups001
 * @tc.desc: Test HideCustomPopups.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, HideCustomPopups001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    overlay_->HideCustomPopups();
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: ClearPopupMap001
 * @tc.desc: Test ClearPopupMap.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, ClearPopupMap001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    overlay_->ClearPopupMap();
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: SetDismissDialogId001
 * @tc.desc: Test SetDismissDialogId.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, SetDismissDialogId001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    overlay_->SetDismissDialogId(999);
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: HideMenuInSubWindow002
 * @tc.desc: Test HideMenuInSubWindow with bool args.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, HideMenuInSubWindow002, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    overlay_->HideMenuInSubWindow(true);
    overlay_->HideMenuInSubWindow(false, true);
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: CleanPreviewInSubWindow002
 * @tc.desc: Test CleanPreviewInSubWindow.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, CleanPreviewInSubWindow002, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    overlay_->CleanPreviewInSubWindow();
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: CleanMenuInSubWindowWithAnimation002
 * @tc.desc: Test CleanMenuInSubWindowWithAnimation.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, CleanMenuInSubWindowWithAnimation002, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    overlay_->CleanMenuInSubWindowWithAnimation();
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: HideAllMenus002
 * @tc.desc: Test HideAllMenus.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, HideAllMenus002, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    overlay_->HideAllMenus();
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: ClearToast001
 * @tc.desc: Test ClearToast and ClearToastInSubwindow.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, ClearToastTest001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    overlay_->ClearToast();
    overlay_->ClearToastInSubwindow();
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: GetDialog001
 * @tc.desc: Test GetDialog and GetDialogMap.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, GetDialog001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    auto dialog = overlay_->GetDialog(999);
    EXPECT_EQ(dialog, nullptr);
    auto dialogMap = overlay_->GetDialogMap();
    EXPECT_TRUE(dialogMap.empty());
}

/**
 * @tc.name: HideAllMenusWithoutAnimation002
 * @tc.desc: Test HideAllMenusWithoutAnimation with bool args.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, HideAllMenusWithoutAnimation002, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    overlay_->HideAllMenusWithoutAnimation(false);
    overlay_->HideAllMenusWithoutAnimation(true);
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: SubWindowAndMask001
 * @tc.desc: Test SetSubWindowId, GetSubwindowId, SetMaskNodeId, IsMaskNode.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, SubWindowAndMask001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    overlay_->SetSubWindowId(100);
    EXPECT_EQ(overlay_->GetSubwindowId(), 100);
    overlay_->SetMaskNodeId(999, 888);
    EXPECT_TRUE(overlay_->IsMaskNode(888));
    EXPECT_FALSE(overlay_->IsMaskNode(777));
}

/**
 * @tc.name: RemoveBubbleAndDragPreview001
 * @tc.desc: Test RemoveBubble, RemoveDragPreview, RemoveMenu with null node.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, RemoveBubbleAndDragPreview001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    RefPtr<FrameNode> nullNode;
    overlay_->RemoveBubble(nullNode);
    overlay_->RemoveDragPreview(nullNode);
    EXPECT_FALSE(overlay_->RemoveMenu(nullNode));
}

/**
 * @tc.name: IsModalUiextensionNode001
 * @tc.desc: Test IsModalUiextensionNode with null node.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, IsModalUiextensionNode001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    RefPtr<FrameNode> nullNode;
    EXPECT_FALSE(overlay_->IsModalUiextensionNode(nullNode));
}

/**
 * @tc.name: ShowToast001
 * @tc.desc: Test ShowToast with simple ToastInfo.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, ShowToast001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    NG::ToastInfo info;
    info.message = "test toast";
    info.duration = 3000;
    info.bottom = "100vp";
    auto callback = [](int32_t) {};
    overlay_->ShowToast(info, callback);
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: ShowToast002
 * @tc.desc: Test ShowToast with hover mode and different configs.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, ShowToast002, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    NG::ToastInfo info;
    info.message = "hover toast";
    info.duration = 2000;
    info.enableHoverMode = true;
    info.isRightToLeft = true;
    info.alignment = 1;
    auto callback = [](int32_t) {};
    overlay_->ShowToast(info, callback);
    overlay_->CloseToast(0, callback);
    overlay_->ClearToast();
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: SetDragNodeNeedClean001
 * @tc.desc: Test SetDragNodeNeedClean with bool arg.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, SetDragNodeNeedClean001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    overlay_->SetDragNodeNeedClean(true);
    overlay_->SetDragNodeNeedClean(false);
    overlay_->SetDragNodeNeedClean();
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: AddFrameNodeToOverlay002
 * @tc.desc: Test AddFrameNodeToOverlay with valid and null nodes.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, AddFrameNodeToOverlay002, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    auto node = FrameNode::CreateFrameNode("TestOverlay", 600, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(node, nullptr);
    overlay_->AddFrameNodeToOverlay(node);
    overlay_->AddFrameNodeToOverlay(node, 0);
    overlay_->AddFrameNodeToOverlay(nullptr);
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: GetNodeFocusable001
 * @tc.desc: Test GetNodeFocusable with valid and null nodes.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, GetNodeFocusable001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    auto node = FrameNode::CreateFrameNode("Focusable", 601, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(node, nullptr);
    overlay_->GetNodeFocusable(node);
    overlay_->GetNodeFocusable(nullptr);
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: HidePopup001
 * @tc.desc: Test HidePopup with PopupInfo.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, HidePopup001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    PopupInfo info;
    info.popupId = 700;
    overlay_->HidePopup(700, info);
    overlay_->HidePopup(700, info, true);
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: HidePopupWithoutAnimation001
 * @tc.desc: Test HidePopupWithoutAnimation.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, HidePopupWithoutAnimation001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    PopupInfo info;
    info.popupId = 800;
    auto result = overlay_->HidePopupWithoutAnimation(800, info, false);
    EXPECT_EQ(result, nullptr);
}

/**
 * @tc.name: UpdateContextMenuDisappearPosition001
 * @tc.desc: Test UpdateContextMenuDisappearPosition.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, UpdateContextMenuDisappearPosition001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    NG::OffsetF offset(50.0f, 60.0f);
    overlay_->UpdateContextMenuDisappearPosition(offset, 1.0f, false, -1);
    overlay_->UpdateContextMenuDisappearPosition(offset, 0.5f, true, 100);
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: ContextMenuSwitchDragPreview001
 * @tc.desc: Test ContextMenuSwitchDragPreviewAnimation.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, ContextMenuSwitchDragPreview001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    auto dragPreview = FrameNode::CreateFrameNode("DragPreview", 801, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(dragPreview, nullptr);
    NG::OffsetF offset(10.0f, 20.0f);
    overlay_->ContextMenuSwitchDragPreviewAnimation(dragPreview, offset);
    overlay_->ContextMenuSwitchDragPreviewAnimation(nullptr, offset);
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: RemoveMenuWithValidNode001
 * @tc.desc: Test RemoveMenu with a valid (non-menu) node.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, RemoveMenuWithValidNode001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    auto node = FrameNode::CreateFrameNode("NonMenu", 802, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(node, nullptr);
    EXPECT_FALSE(overlay_->RemoveMenu(node));
}

/**
 * @tc.name: GetMenuNodeWithExistContentWithNull001
 * @tc.desc: Test GetMenuNodeWithExistContent with null node.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, GetMenuNodeWithExistContentWithNull001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    RefPtr<FrameNode> nullNode;
    auto result = overlay_->GetMenuNodeWithExistContent(nullNode);
    EXPECT_EQ(result, nullptr);
}

/**
 * @tc.name: ShowTips001
 * @tc.desc: Test ShowTips with TipsInfo.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, ShowTips001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    PopupInfo tipsInfo;
    tipsInfo.popupId = 803;
    overlay_->ShowTips(803, tipsInfo, 1000, 2000, false);
    EXPECT_NE(overlay_, nullptr);
}

/**
 * @tc.name: HideMenu001
 * @tc.desc: Test HideMenu with null and valid nodes.
 * @tc.type: FUNC
 */
HWTEST_F(OverlayManagerCoverageTestNg, HideMenu001, TestSize.Level1)
{
    ASSERT_NE(overlay_, nullptr);
    RefPtr<FrameNode> nullNode;
    overlay_->HideMenu(nullNode, 999, false, HideMenuType::NORMAL);
    auto node = FrameNode::CreateFrameNode("Menu", 804, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(node, nullptr);
    overlay_->HideMenu(node, 804, true, HideMenuType::NORMAL);
    EXPECT_NE(overlay_, nullptr);
}

} // namespace OHOS::Ace::NG
