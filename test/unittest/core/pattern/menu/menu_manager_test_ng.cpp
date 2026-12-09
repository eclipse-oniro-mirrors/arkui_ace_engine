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
#include <type_traits>
#include <utility>
#include <vector>

#include "gtest/gtest.h"

#define private public
#define protected public

#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/components_ng/render/mock_render_context.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"
#include "test/mock/frameworks/core/rosen/testing_canvas.h"

#include "base/geometry/ng/offset_t.h"
#include "core/common/ace_engine.h"
#include "core/components/select/select_theme.h"
#include "core/components/theme/shadow_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/overlay/overlay_manager.h"
#include "core/components_ng/pattern/flex/flex_layout_pattern.h"
#include "core/components_ng/pattern/image/image_pattern.h"
#include "core/components_ng/pattern/menu/menu_item/menu_item_model_ng.h"
#include "core/components_ng/pattern/menu/menu_item/menu_item_pattern.h"
#include "core/components_ng/pattern/menu/menu_item_group/menu_item_group_view.h"
#include "core/components_ng/pattern/menu/menu_manager.h"
#include "core/components_ng/pattern/menu/menu_model_ng.h"
#include "core/components_ng/pattern/menu/menu_pattern.h"
#include "core/components_ng/pattern/menu/menu_tag_constants.h"
#include "core/components_ng/pattern/menu/menu_theme.h"
#include "core/components_ng/pattern/menu/menu_view.h"
#include "core/components_ng/pattern/menu/preview/menu_preview_pattern.h"
#include "core/components_ng/pattern/menu/wrapper/menu_wrapper_pattern.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/root/root_pattern.h"
#include "core/components_ng/pattern/stack/stack_pattern.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/property/menu_property.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::Ace::Framework;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t TARGET_ID = 3;
constexpr int32_t TARGET_ID_SECOND = 5;
constexpr int32_t TARGET_ID_THIRD = 7;
const std::string TEXT_TAG = "text";
constexpr float OFFSET_X = 10.0f;
constexpr float OFFSET_Y = 20.0f;
constexpr float MENU_SCALE_DEFAULT = 1.0f;
constexpr float MENU_SCALE_CUSTOM = 0.5f;
} // namespace

class MenuManagerTestNg : public testing::Test {
public:
    static void SetUpTestCase() {}
    static void TearDownTestCase() {}
    void SetUp() override;
    void TearDown() override;
    RefPtr<FrameNode> CreateMenuWrapperNode(int32_t targetId = TARGET_ID, bool withMenuChild = true);
    int32_t GetNodeId();
};

void MenuManagerTestNg::SetUp()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    RefPtr<MenuTheme> menuTheme = AceType::MakeRefPtr<MenuTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly([menuTheme](ThemeType type, int32_t) -> RefPtr<Theme> {
        if (type == MenuTheme::TypeId()) {
            return menuTheme;
        }
        return AceType::MakeRefPtr<SelectTheme>();
    });
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([menuTheme](ThemeType type) -> RefPtr<Theme> {
        if (type == MenuTheme::TypeId()) {
            return menuTheme;
        }
        return AceType::MakeRefPtr<SelectTheme>();
    });
}

void MenuManagerTestNg::TearDown()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
    SystemProperties::SetDeviceType(DeviceType::PHONE);
    ScreenSystemManager::GetInstance().dipScale_ = 1.0;
    SystemProperties::orientation_ = DeviceOrientation::PORTRAIT;
}

RefPtr<FrameNode> MenuManagerTestNg::CreateMenuWrapperNode(int32_t targetId, bool withMenuChild)
{
    auto wrapperNode = FrameNode::CreateFrameNode(
        V2::MENU_WRAPPER_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuWrapperPattern>(targetId));
    if (withMenuChild) {
        auto menuNode = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(),
            AceType::MakeRefPtr<MenuPattern>(targetId, TEXT_TAG, MenuType::MENU));
        menuNode->MountToParent(wrapperNode);
    }
    return wrapperNode;
}

int32_t MenuManagerTestNg::GetNodeId()
{
    return ElementRegister::GetInstance()->MakeUniqueId();
}

// ===================== Construction & Lifecycle =====================

/**
 * @tc.name: MenuManagerConstructor001
 * @tc.desc: Verify MenuManager constructor with a valid rootNode.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerConstructor001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    ASSERT_NE(rootNode, nullptr);
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    EXPECT_FALSE(menuManager->IsMenuShow());
    EXPECT_FALSE(menuManager->IsGatherWithMenu());
    EXPECT_NE(menuManager->GetPipelineContext(), nullptr);
}

/**
 * @tc.name: MenuManagerConstructor002
 * @tc.desc: Verify MenuManager constructor with a null rootNode.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerConstructor002, TestSize.Level1)
{
    RefPtr<UINode> nullRoot;
    auto menuManager = AceType::MakeRefPtr<MenuManager>(nullRoot);
    ASSERT_NE(menuManager, nullptr);
    EXPECT_FALSE(menuManager->IsMenuShow());
}

/**
 * @tc.name: MenuManagerDestructor001
 * @tc.desc: Verify MenuManager destructor clears a populated menuMap_.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerDestructor001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    menuManager->menuMap_[TARGET_ID] = CreateMenuWrapperNode(TARGET_ID);
    menuManager->menuMap_[TARGET_ID_SECOND] = CreateMenuWrapperNode(TARGET_ID_SECOND);
    EXPECT_EQ(menuManager->menuMap_.size(), 2u);
    menuManager = nullptr; // destructor runs menuMap_.clear()
    SUCCEED();
}

// ===================== Simple state getter/setter =====================

/**
 * @tc.name: MenuManagerIsMenuShow001
 * @tc.desc: Verify IsMenuShow/SetIsMenuShow toggle.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerIsMenuShow001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    EXPECT_FALSE(menuManager->IsMenuShow());
    menuManager->SetIsMenuShow(true, nullptr);
    EXPECT_TRUE(menuManager->IsMenuShow());
    menuManager->SetIsMenuShow(false, nullptr);
    EXPECT_FALSE(menuManager->IsMenuShow());
}

/**
 * @tc.name: MenuManagerIsGatherWithMenu001
 * @tc.desc: Verify IsGatherWithMenu/SetIsGatherWithMenu toggle.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerIsGatherWithMenu001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    EXPECT_FALSE(menuManager->IsGatherWithMenu());
    menuManager->SetIsGatherWithMenu(true);
    EXPECT_TRUE(menuManager->IsGatherWithMenu());
    menuManager->SetIsGatherWithMenu(false);
    EXPECT_FALSE(menuManager->IsGatherWithMenu());
}

// ===================== EraseMenuInfo =====================

/**
 * @tc.name: MenuManagerEraseMenuInfo001
 * @tc.desc: Verify EraseMenuInfo removes an existing target id.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerEraseMenuInfo001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    menuManager->menuMap_[TARGET_ID] = CreateMenuWrapperNode(TARGET_ID);
    menuManager->menuMap_[TARGET_ID_SECOND] = CreateMenuWrapperNode(TARGET_ID_SECOND);
    menuManager->EraseMenuInfo(TARGET_ID);
    EXPECT_EQ(menuManager->menuMap_.size(), 1u);
    EXPECT_NE(menuManager->GetMenuNode(TARGET_ID_SECOND), nullptr);
}

/**
 * @tc.name: MenuManagerEraseMenuInfo002
 * @tc.desc: Verify EraseMenuInfo does nothing when target id is absent or map empty.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerEraseMenuInfo002, TestSize.Level2)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    menuManager->menuMap_[TARGET_ID] = CreateMenuWrapperNode(TARGET_ID);
    menuManager->EraseMenuInfo(TARGET_ID_SECOND); // absent
    EXPECT_EQ(menuManager->menuMap_.size(), 1u);
    menuManager->EraseMenuInfo(TARGET_ID);
    menuManager->EraseMenuInfo(TARGET_ID); // now empty
    EXPECT_EQ(menuManager->menuMap_.size(), 0u);
}

// ===================== MenuLifeCycleCallback =====================

/**
 * @tc.name: MenuManagerLifeCycleCallback001
 * @tc.desc: Verify Register/Get/UnRegister menu lifecycle callback.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerLifeCycleCallback001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    int32_t counterA = 0;
    int32_t counterB = 0;
    menuManager->RegisterMenuLifeCycleCallback(
        TARGET_ID, [&counterA](const MenuLifeCycleEvent&) { counterA += 10; });
    menuManager->RegisterMenuLifeCycleCallback(
        TARGET_ID, [&counterA](const MenuLifeCycleEvent&) { counterA += 1; }); // overwrite
    menuManager->RegisterMenuLifeCycleCallback(
        TARGET_ID_SECOND, [&counterB](const MenuLifeCycleEvent&) { counterB++; });
    EXPECT_EQ(menuManager->menuLifeCycleCallbackMap_.size(), 2u);
    auto& cbA = menuManager->GetMenuLifeCycleCallback(TARGET_ID);
    auto& cbB = menuManager->GetMenuLifeCycleCallback(TARGET_ID_SECOND);
    ASSERT_TRUE(cbA);
    ASSERT_TRUE(cbB);
    cbA(MenuLifeCycleEvent::ON_APPEAR);
    cbA(MenuLifeCycleEvent::ON_DID_DISAPPEAR);
    cbB(MenuLifeCycleEvent::ABOUT_TO_DISAPPEAR);
    EXPECT_EQ(counterA, 2); // overwritten callback invoked twice
    EXPECT_EQ(counterB, 1);
    menuManager->UnRegisterMenuLifeCycleCallback(TARGET_ID);
    EXPECT_EQ(menuManager->menuLifeCycleCallbackMap_.size(), 1u);
}

// ===================== SkipMenuShow / ResumeMenuShow / CheckSkipMenuShow =====================

/**
 * @tc.name: MenuManagerSkipResumeCheck001
 * @tc.desc: Verify skip/resume/check flow across multiple target ids.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerSkipResumeCheck001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    EXPECT_FALSE(menuManager->CheckSkipMenuShow(TARGET_ID));
    menuManager->SkipMenuShow(TARGET_ID);
    menuManager->SkipMenuShow(TARGET_ID); // duplicate not added
    menuManager->SkipMenuShow(TARGET_ID_SECOND);
    EXPECT_EQ(menuManager->skipTargetIds_.size(), 2u);
    EXPECT_TRUE(menuManager->CheckSkipMenuShow(TARGET_ID));
    EXPECT_FALSE(menuManager->CheckSkipMenuShow(TARGET_ID_THIRD));
    menuManager->ResumeMenuShow(TARGET_ID);
    EXPECT_FALSE(menuManager->CheckSkipMenuShow(TARGET_ID));
    menuManager->ResumeMenuShow(TARGET_ID_THIRD); // non-existing, no crash
    EXPECT_EQ(menuManager->skipTargetIds_.size(), 1u);
}

// ===================== GetMenuNode =====================

/**
 * @tc.name: MenuManagerGetMenuNode001
 * @tc.desc: Verify GetMenuNode returns node when present and nullptr when absent.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerGetMenuNode001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    EXPECT_EQ(menuManager->GetMenuNode(TARGET_ID), nullptr);
    auto wrapper = CreateMenuWrapperNode(TARGET_ID);
    menuManager->menuMap_[TARGET_ID] = wrapper;
    EXPECT_EQ(menuManager->GetMenuNode(TARGET_ID), wrapper);
    EXPECT_EQ(menuManager->GetMenuNode(TARGET_ID_SECOND), nullptr);
}

// ===================== GetPipelineContext =====================

/**
 * @tc.name: MenuManagerGetPipelineContext001
 * @tc.desc: Verify GetPipelineContext returns cached context from rootNode.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerGetPipelineContext001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    EXPECT_NE(menuManager->GetPipelineContext(), nullptr);
}

// ===================== UpdateMenuVisibility =====================

/**
 * @tc.name: MenuManagerUpdateMenuVisibility001
 * @tc.desc: Verify UpdateMenuVisibility returns early when null and sets VISIBLE when valid.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerUpdateMenuVisibility001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    RefPtr<FrameNode> nullMenu;
    menuManager->UpdateMenuVisibility(nullMenu); // no crash
    auto menu = CreateMenuWrapperNode(TARGET_ID);
    ASSERT_NE(menu, nullptr);
    auto layoutProperty = menu->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateVisibility(VisibleType::INVISIBLE, true);
    menuManager->UpdateMenuVisibility(menu);
    EXPECT_EQ(layoutProperty->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::VISIBLE);
}

// ===================== ResetMenuWrapperVisibility =====================

/**
 * @tc.name: MenuManagerResetMenuWrapperVisibility001
 * @tc.desc: Verify ResetMenuWrapperVisibility null branch and fold-mode reset.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerResetMenuWrapperVisibility001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    RefPtr<FrameNode> nullMenu;
    menuManager->ResetMenuWrapperVisibility(nullMenu); // no crash
    auto wrapper = CreateMenuWrapperNode(TARGET_ID);
    ASSERT_NE(wrapper, nullptr);
    auto wrapperPattern = wrapper->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);
    wrapperPattern->SetHasFoldModeChangedTransition(true);
    menuManager->ResetMenuWrapperVisibility(wrapper);
    EXPECT_FALSE(wrapperPattern->HasFoldModeChangedTransition());
    EXPECT_EQ(wrapper->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::VISIBLE);
}

// ===================== SetPatternFirstShow =====================

/**
 * @tc.name: MenuManagerSetPatternFirstShow001
 * @tc.desc: Verify SetPatternFirstShow null branch and first show flag setting.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerSetPatternFirstShow001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    RefPtr<FrameNode> nullMenu;
    menuManager->SetPatternFirstShow(nullMenu); // no crash
    auto wrapper = CreateMenuWrapperNode(TARGET_ID);
    ASSERT_NE(wrapper, nullptr);
    menuManager->SetPatternFirstShow(wrapper);
    auto wrapperPattern = wrapper->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);
    EXPECT_TRUE(wrapperPattern->GetIsFirstShow());
    auto menuPattern = wrapperPattern->GetMenu()->GetPattern<MenuPattern>();
    ASSERT_NE(menuPattern, nullptr);
    EXPECT_TRUE(menuPattern->GetIsFirstShow());
}

// ===================== HandleMenuDisappearCallback =====================

/**
 * @tc.name: MenuManagerHandleMenuDisappearCallback001
 * @tc.desc: Verify HandleMenuDisappearCallback null branch and HIDE status.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerHandleMenuDisappearCallback001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    RefPtr<FrameNode> nullMenu;
    menuManager->HandleMenuDisappearCallback(nullMenu); // no crash
    auto wrapper = CreateMenuWrapperNode(TARGET_ID);
    ASSERT_NE(wrapper, nullptr);
    auto wrapperPattern = wrapper->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);
    wrapperPattern->SetOnMenuDisappear(true);
    menuManager->HandleMenuDisappearCallback(wrapper);
    EXPECT_FALSE(wrapperPattern->GetOnMenuDisappear());
    EXPECT_EQ(wrapperPattern->GetMenuStatus(), MenuStatus::HIDE);
}

// ===================== CallMenuDisappear* =====================

/**
 * @tc.name: MenuManagerCallMenuDisappear001
 * @tc.desc: Verify CallMenuDisappearOnlyNewLifeCycle and WithStatus null + valid paths.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerCallMenuDisappear001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    RefPtr<FrameNode> nullMenu;
    menuManager->CallMenuDisappearOnlyNewLifeCycle(nullMenu); // no crash
    menuManager->CallMenuDisappearWithStatus(nullMenu); // no crash
    auto wrapper = CreateMenuWrapperNode(TARGET_ID);
    ASSERT_NE(wrapper, nullptr);
    menuManager->CallMenuDisappearOnlyNewLifeCycle(wrapper);
    EXPECT_EQ(wrapper->GetPattern<MenuWrapperPattern>()->GetMenuStatus(), MenuStatus::HIDE);
    menuManager->CallMenuDisappearWithStatus(wrapper);
    EXPECT_EQ(wrapper->GetPattern<MenuWrapperPattern>()->GetMenuStatus(), MenuStatus::HIDE);
}

// ===================== RemoveMenuBadgeNode =====================

/**
 * @tc.name: MenuManagerRemoveMenuBadgeNode001
 * @tc.desc: Verify RemoveMenuBadgeNode null/no-badge/remove-badge paths.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerRemoveMenuBadgeNode001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    RefPtr<FrameNode> nullMenu;
    menuManager->RemoveMenuBadgeNode(nullMenu); // no crash
    auto wrapperNoBadge = CreateMenuWrapperNode(TARGET_ID, false);
    ASSERT_NE(wrapperNoBadge, nullptr);
    menuManager->RemoveMenuBadgeNode(wrapperNoBadge); // no badge -> early return
    // Now add a TEXT_ETS_TAG child which GetBadgeNode() will find.
    auto badge = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(badge, nullptr);
    badge->MountToParent(wrapperNoBadge);
    EXPECT_NE(wrapperNoBadge->GetPattern<MenuWrapperPattern>()->GetBadgeNode(), nullptr);
    menuManager->RemoveMenuBadgeNode(wrapperNoBadge);
    EXPECT_EQ(wrapperNoBadge->GetPattern<MenuWrapperPattern>()->GetBadgeNode(), nullptr);
}

// ===================== RemoveMenu =====================

/**
 * @tc.name: MenuManagerRemoveMenu001
 * @tc.desc: Verify RemoveMenu null/no-pattern/valid paths.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerRemoveMenu001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    RefPtr<FrameNode> nullOverlay;
    EXPECT_FALSE(menuManager->RemoveMenu(nullOverlay));
    auto plainNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(plainNode, nullptr);
    EXPECT_FALSE(menuManager->RemoveMenu(plainNode));
    auto wrapper = CreateMenuWrapperNode(TARGET_ID);
    ASSERT_NE(wrapper, nullptr);
    EXPECT_TRUE(menuManager->RemoveMenu(wrapper));
}

// ===================== CalculateMenuPosition =====================

/**
 * @tc.name: MenuManagerCalculateMenuPosition001
 * @tc.desc: Verify CalculateMenuPosition returns zero for null wrapper/overlay/empty map.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerCalculateMenuPosition001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);
    OffsetF offset(OFFSET_X, OFFSET_Y);
    RefPtr<FrameNode> nullWrapper;
    auto r1 = menuManager->CalculateMenuPosition(nullWrapper, overlayManager, offset);
    EXPECT_FLOAT_EQ(r1.GetX(), 0.0f);
    auto wrapper = CreateMenuWrapperNode(TARGET_ID);
    RefPtr<OverlayManager> nullOverlay;
    auto r2 = menuManager->CalculateMenuPosition(wrapper, nullOverlay, offset);
    EXPECT_FLOAT_EQ(r2.GetX(), 0.0f);
    // menuMap_ empty
    auto r3 = menuManager->CalculateMenuPosition(wrapper, overlayManager, offset);
    EXPECT_FLOAT_EQ(r3.GetX(), 0.0f);
}

// ===================== GetMenuPreviewCenter =====================

/**
 * @tc.name: MenuManagerGetMenuPreviewCenter001
 * @tc.desc: Verify GetMenuPreviewCenter returns false for empty root / no menu wrapper.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerGetMenuPreviewCenter001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    OffsetF offset(OFFSET_X, OFFSET_Y);
    EXPECT_FALSE(menuManager->GetMenuPreviewCenter(offset));
    auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<TextPattern>());
    textNode->MountToParent(rootNode);
    EXPECT_FALSE(menuManager->GetMenuPreviewCenter(offset));
}

// ===================== ContextMenuSwitchDragPreviewAnimation =====================

/**
 * @tc.name: MenuManagerContextMenuSwitchDragPreviewAnimation001
 * @tc.desc: Verify ContextMenuSwitchDragPreviewAnimation null drag / empty map early return.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerContextMenuSwitchDragPreviewAnimation001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    RefPtr<FrameNode> nullDrag;
    OffsetF offset(OFFSET_X, OFFSET_Y);
    menuManager->ContextMenuSwitchDragPreviewAnimation(nullDrag, offset); // no crash
    auto dragPreview = FrameNode::CreateFrameNode(V2::IMAGE_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<ImagePattern>());
    ASSERT_NE(dragPreview, nullptr);
    menuManager->ContextMenuSwitchDragPreviewAnimation(dragPreview, offset); // empty map -> early return
    SUCCEED();
}

// ===================== UpdateContextMenuDisappearPosition =====================

/**
 * @tc.name: MenuManagerUpdateContextMenuDisappearPosition001
 * @tc.desc: Verify UpdateContextMenuDisappearPosition empty map early return.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerUpdateContextMenuDisappearPosition001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    OffsetF offset(OFFSET_X, OFFSET_Y);
    menuManager->UpdateContextMenuDisappearPosition(offset, MENU_SCALE_DEFAULT, false, TARGET_ID);
    menuManager->UpdateContextMenuDisappearPosition(offset, MENU_SCALE_CUSTOM, true, TARGET_ID);
    SUCCEED();
}

// ===================== HideAllMenus / HideMenu / DeleteMenu =====================

/**
 * @tc.name: MenuManagerHideAllMenus001
 * @tc.desc: Verify HideAllMenus null overlay / no-menu-wrapper paths.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerHideAllMenus001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    RefPtr<OverlayManager> nullOverlay;
    menuManager->HideAllMenus(nullOverlay); // no crash
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);
    auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<TextPattern>());
    textNode->MountToParent(rootNode);
    menuManager->HideAllMenus(overlayManager); // no menu wrapper child
    SUCCEED();
}

/**
 * @tc.name: MenuManagerHideMenu001
 * @tc.desc: Verify HideMenu null menu / no pattern / null overlay early returns.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerHideMenu001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);
    RefPtr<FrameNode> nullMenu;
    menuManager->HideMenu(nullMenu, overlayManager, TARGET_ID, false, HideMenuType::NORMAL);
    auto plainNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<TextPattern>());
    menuManager->HideMenu(plainNode, overlayManager, TARGET_ID, false, HideMenuType::NORMAL);
    auto wrapper = CreateMenuWrapperNode(TARGET_ID);
    RefPtr<OverlayManager> nullOverlay;
    menuManager->HideMenu(wrapper, nullOverlay, TARGET_ID, false, HideMenuType::NORMAL);
    SUCCEED();
}

/**
 * @tc.name: MenuManagerDeleteMenu001
 * @tc.desc: Verify DeleteMenu returns early when target id is not in menuMap_.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerDeleteMenu001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);
    menuManager->DeleteMenu(TARGET_ID, overlayManager); // not in map -> early return
    EXPECT_EQ(menuManager->menuMap_.size(), 0u);
}

// ===================== CleanPreviewInSubWindow / CleanMenuInSubWindow =====================

/**
 * @tc.name: MenuManagerCleanPreviewInSubWindow001
 * @tc.desc: Verify CleanPreviewInSubWindow empty root / no-preview paths.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerCleanPreviewInSubWindow001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    menuManager->CleanPreviewInSubWindow(); // no children
    auto wrapper = CreateMenuWrapperNode(TARGET_ID);
    wrapper->MountToParent(rootNode);
    menuManager->CleanPreviewInSubWindow(); // wrapper without preview child
    SUCCEED();
}

/**
 * @tc.name: MenuManagerCleanMenuInSubWindow001
 * @tc.desc: Verify CleanMenuInSubWindow empty root / non-matching target paths.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerCleanMenuInSubWindow001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    menuManager->CleanMenuInSubWindow(TARGET_ID); // no children
    auto wrapper = CreateMenuWrapperNode(TARGET_ID);
    wrapper->MountToParent(rootNode);
    menuManager->CleanMenuInSubWindow(TARGET_ID_SECOND); // target mismatch
    SUCCEED();
}

// ===================== CleanHoverImagePreviewInSubWindow =====================

/**
 * @tc.name: MenuManagerCleanHoverImagePreviewInSubWindow001
 * @tc.desc: Verify CleanHoverImagePreviewInSubWindow null / wrong-tag / flex-with-text paths.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerCleanHoverImagePreviewInSubWindow001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    RefPtr<FrameNode> nullFlex;
    menuManager->CleanHoverImagePreviewInSubWindow(nullFlex); // no crash
    auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<TextPattern>());
    menuManager->CleanHoverImagePreviewInSubWindow(textNode); // tag != FLEX
    auto flexNode = FrameNode::CreateFrameNode(
        V2::FLEX_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<FlexLayoutPattern>(false));
    ASSERT_NE(flexNode, nullptr);
    auto textChild = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<TextPattern>());
    textChild->MountToParent(flexNode); // child is not STACK -> CHECK_NULL fails
    menuManager->CleanHoverImagePreviewInSubWindow(flexNode);
    SUCCEED();
}

// ===================== CleanMenuInSubWindowWithAnimation =====================

/**
 * @tc.name: MenuManagerCleanMenuInSubWindowWithAnimation001
 * @tc.desc: Verify CleanMenuInSubWindowWithAnimation null root / no-wrapper paths.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerCleanMenuInSubWindowWithAnimation001, TestSize.Level1)
{
    RefPtr<UINode> nullRoot;
    auto menuManager = AceType::MakeRefPtr<MenuManager>(nullRoot);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(nullptr);
    ASSERT_NE(overlayManager, nullptr);
    menuManager->CleanMenuInSubWindowWithAnimation(overlayManager); // null root
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager2 = AceType::MakeRefPtr<MenuManager>(rootNode);
    auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<TextPattern>());
    textNode->MountToParent(rootNode);
    auto overlay2 = AceType::MakeRefPtr<OverlayManager>(rootNode);
    menuManager2->CleanMenuInSubWindowWithAnimation(overlay2); // no menu wrapper child
    SUCCEED();
}

// ===================== RemoveMenuFilter =====================

/**
 * @tc.name: MenuManagerRemoveMenuFilter001
 * @tc.desc: Verify RemoveMenuFilter null / no-pattern / no-filter paths.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerRemoveMenuFilter001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    RefPtr<FrameNode> nullMenu;
    menuManager->RemoveMenuFilter(nullMenu, true);
    auto plainNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<TextPattern>());
    menuManager->RemoveMenuFilter(plainNode, true);
    auto wrapper = CreateMenuWrapperNode(TARGET_ID);
    menuManager->RemoveMenuFilter(wrapper, true);  // no filter node
    menuManager->RemoveMenuFilter(wrapper, false); // no filter node, hasAnimation=false
    SUCCEED();
}

// ===================== RemoveMenuInSubWindow =====================

/**
 * @tc.name: MenuManagerRemoveMenuInSubWindow001
 * @tc.desc: Verify RemoveMenuInSubWindow null/no-pattern/null-overlay/hover-disappear/success paths.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerRemoveMenuInSubWindow001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);
    RefPtr<FrameNode> nullMenu;
    EXPECT_FALSE(menuManager->RemoveMenuInSubWindow(nullMenu, overlayManager));
    auto plainNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<TextPattern>());
    EXPECT_FALSE(menuManager->RemoveMenuInSubWindow(plainNode, overlayManager));
    auto wrapper = CreateMenuWrapperNode(TARGET_ID);
    RefPtr<OverlayManager> nullOverlay;
    EXPECT_FALSE(menuManager->RemoveMenuInSubWindow(wrapper, nullOverlay));
    // hover image disappearing -> false
    auto hoverWrapper = CreateMenuWrapperNode(TARGET_ID);
    auto hoverPattern = hoverWrapper->GetPattern<MenuWrapperPattern>();
    hoverPattern->SetIsShowHoverImage(true);
    hoverPattern->SetOnMenuDisappear(true);
    EXPECT_FALSE(menuManager->RemoveMenuInSubWindow(hoverWrapper, overlayManager));
    // success path
    EXPECT_TRUE(menuManager->RemoveMenuInSubWindow(wrapper, overlayManager));
}

// ===================== RemoveMenuNotInSubWindow / RemoveMenuWrapperNode =====================

/**
 * @tc.name: MenuManagerRemoveMenuNotInSubWindow001
 * @tc.desc: Verify RemoveMenuNotInSubWindow null menu early return.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerRemoveMenuNotInSubWindow001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    menuManager->RemoveMenuNotInSubWindow(nullptr, menuManager->rootNodeWeak_, nullptr);
    SUCCEED();
}

/**
 * @tc.name: MenuManagerRemoveMenuWrapperNode001
 * @tc.desc: Verify RemoveMenuWrapperNode null root / null pipeline / no-wrapper paths.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerRemoveMenuWrapperNode001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    RefPtr<UINode> nullRoot;
    menuManager->RemoveMenuWrapperNode(nullRoot, pipeline); // null root
    RefPtr<PipelineContext> nullPipeline;
    menuManager->RemoveMenuWrapperNode(rootNode, nullPipeline); // null pipeline
    auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<TextPattern>());
    textNode->MountToParent(rootNode);
    menuManager->RemoveMenuWrapperNode(rootNode, pipeline); // no menu wrapper child
    SUCCEED();
}

// ===================== PopMenuAnimation / ShowMenuAnimation null branches =====================

/**
 * @tc.name: MenuManagerPopMenuAnimation001
 * @tc.desc: Verify PopMenuAnimation null menu / no-pattern / IsHide early returns.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerPopMenuAnimation001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);
    RefPtr<FrameNode> nullMenu;
    menuManager->PopMenuAnimation(nullMenu, overlayManager);
    auto plainNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<TextPattern>());
    menuManager->PopMenuAnimation(plainNode, overlayManager);
    // IsHide early return
    auto wrapper = CreateMenuWrapperNode(TARGET_ID);
    auto wrapperPattern = wrapper->GetPattern<MenuWrapperPattern>();
    wrapperPattern->ForceSetMenuStatus(MenuStatus::ON_HIDE_ANIMATION);
    menuManager->PopMenuAnimation(wrapper, overlayManager);
    SUCCEED();
}

/**
 * @tc.name: MenuManagerShowMenuAnimation001
 * @tc.desc: Verify ShowMenuAnimation null menu / null overlay / no-pattern early returns.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerShowMenuAnimation001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);
    RefPtr<FrameNode> nullMenu;
    menuManager->ShowMenuAnimation(nullMenu, overlayManager);
    EXPECT_FALSE(menuManager->IsMenuShow());
    auto wrapper = CreateMenuWrapperNode(TARGET_ID);
    RefPtr<OverlayManager> nullOverlay;
    menuManager->ShowMenuAnimation(wrapper, nullOverlay);
    auto plainNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<TextPattern>());
    menuManager->ShowMenuAnimation(plainNode, overlayManager);
    SUCCEED();
}

// ===================== ShowMenuDisappearTransition / ShowMenuClearAnimation =====================

/**
 * @tc.name: MenuManagerShowMenuDisappearTransition001
 * @tc.desc: Verify ShowMenuDisappearTransition null / no-pattern early returns.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerShowMenuDisappearTransition001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);
    RefPtr<FrameNode> nullMenu;
    menuManager->ShowMenuDisappearTransition(nullMenu, overlayManager);
    auto plainNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<TextPattern>());
    menuManager->ShowMenuDisappearTransition(plainNode, overlayManager);
    SUCCEED();
}

/**
 * @tc.name: MenuManagerShowMenuClearAnimation001
 * @tc.desc: Verify ShowMenuClearAnimation null menuWrapper early return.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerShowMenuClearAnimation001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    RefPtr<FrameNode> nullMenu;
    AnimationOption option;
    menuManager->ShowMenuClearAnimation(nullMenu, option, true, false);
    SUCCEED();
}

// ===================== ShowMenu / ShowMenuInSubWindow helper fail =====================

/**
 * @tc.name: MenuManagerShowMenu001
 * @tc.desc: Verify ShowMenu returns early when ShowMenuHelper fails.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerShowMenu001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);
    RefPtr<FrameNode> nullMenu;
    OffsetF offset(OFFSET_X, OFFSET_Y);
    menuManager->ShowMenu(overlayManager, TARGET_ID, offset, nullMenu);
    EXPECT_EQ(menuManager->menuMap_.size(), 0u);
}

/**
 * @tc.name: MenuManagerShowMenuInSubWindow001
 * @tc.desc: Verify ShowMenuInSubWindow returns early when ShowMenuHelper fails.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerShowMenuInSubWindow001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);
    RefPtr<FrameNode> nullMenu;
    OffsetF offset(OFFSET_X, OFFSET_Y);
    menuManager->ShowMenuInSubWindow(overlayManager, TARGET_ID, offset, nullMenu);
    EXPECT_EQ(menuManager->menuMap_.size(), 0u);
}

// ===================== HideMenuInSubWindow =====================

/**
 * @tc.name: MenuManagerHideMenuInSubWindow001
 * @tc.desc: Verify HideMenuInSubWindow null menu / empty map / null root early returns.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerHideMenuInSubWindow001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);
    RefPtr<FrameNode> nullMenu;
    menuManager->HideMenuInSubWindow(nullMenu, overlayManager, TARGET_ID); // null menu
    menuManager->HideMenuInSubWindow(overlayManager, true, false); // empty map
    RefPtr<UINode> nullRoot;
    auto menuManager2 = AceType::MakeRefPtr<MenuManager>(nullRoot);
    menuManager2->menuMap_[TARGET_ID] = CreateMenuWrapperNode(TARGET_ID);
    auto overlay2 = AceType::MakeRefPtr<OverlayManager>(nullptr);
    menuManager2->HideMenuInSubWindow(overlay2, true, false); // null root
    SUCCEED();
}

// ===================== PublishMenuStatus / SetIsMenuShow =====================

/**
 * @tc.name: MenuManagerPublishMenuStatus001
 * @tc.desc: Verify PublishMenuStatus null node / no-pattern paths.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerPublishMenuStatus001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    menuManager->PublishMenuStatus(false, nullptr); // null node path
    auto plainNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<TextPattern>());
    menuManager->PublishMenuStatus(true, plainNode); // no wrapper pattern
    SUCCEED();
}

// ===================== SetPreviewFirstShow =====================

/**
 * @tc.name: MenuManagerSetPreviewFirstShow001
 * @tc.desc: Verify SetPreviewFirstShow null / no-pattern early returns.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerSetPreviewFirstShow001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);
    RefPtr<FrameNode> nullMenu;
    menuManager->SetPreviewFirstShow(nullMenu, overlayManager);
    auto plainNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<TextPattern>());
    menuManager->SetPreviewFirstShow(plainNode, overlayManager);
    SUCCEED();
}

// ===================== OnShowMenuAnimationFinished / OnPopMenuAnimationFinished =====================

/**
 * @tc.name: MenuManagerOnShowMenuAnimationFinished001
 * @tc.desc: Verify OnShowMenuAnimationFinished null menu early return.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerOnShowMenuAnimationFinished001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);
    menuManager->OnShowMenuAnimationFinished(nullptr, AceType::WeakClaim(AceType::RawPtr(overlayManager)), 0);
    SUCCEED();
}

/**
 * @tc.name: MenuManagerOnPopMenuAnimationFinished001
 * @tc.desc: Verify OnPopMenuAnimationFinished null menu early return.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerOnPopMenuAnimationFinished001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);
    menuManager->OnPopMenuAnimationFinished(
        nullptr, menuManager->rootNodeWeak_, AceType::WeakClaim(AceType::RawPtr(overlayManager)), 0);
    SUCCEED();
}

// ===================== SendToAccessibility / UpdateMenuAnimationOptions =====================

/**
 * @tc.name: MenuManagerSendToAccessibility001
 * @tc.desc: Verify SendToAccessibility null node early return.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerSendToAccessibility001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);
    menuManager->SendToAccessibility(nullptr, AceType::WeakClaim(AceType::RawPtr(overlayManager)), true);
    SUCCEED();
}

/**
 * @tc.name: MenuManagerUpdateMenuAnimationOptions001
 * @tc.desc: Verify UpdateMenuAnimationOptions null menu early return.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerUpdateMenuAnimationOptions001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);
    RefPtr<FrameNode> nullMenu;
    AnimationOption option;
    menuManager->UpdateMenuAnimationOptions(nullMenu, option, overlayManager);
    SUCCEED();
}

// ===================== CheckSelectSubWindowToClose =====================

/**
 * @tc.name: MenuManagerCheckSelectSubWindowToClose001
 * @tc.desc: Verify CheckSelectSubWindowToClose null menu / null overlay return false.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerCheckSelectSubWindowToClose001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);
    RefPtr<FrameNode> nullMenu;
    EXPECT_FALSE(menuManager->CheckSelectSubWindowToClose(nullMenu, overlayManager, false));
    auto wrapper = CreateMenuWrapperNode(TARGET_ID);
    RefPtr<OverlayManager> nullOverlay;
    EXPECT_FALSE(menuManager->CheckSelectSubWindowToClose(wrapper, nullOverlay, false));
}

// ===================== ShowFilterAnimation / ExecuteFilterAnimation =====================

/**
 * @tc.name: MenuManagerShowFilterAnimation001
 * @tc.desc: Verify ShowFilterAnimation null column / null wrapper early returns.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerShowFilterAnimation001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);
    auto wrapper = CreateMenuWrapperNode(TARGET_ID);
    RefPtr<FrameNode> nullColumn;
    menuManager->ShowFilterAnimation(nullColumn, wrapper, overlayManager);
    auto column = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<Pattern>());
    RefPtr<FrameNode> nullWrapper;
    menuManager->ShowFilterAnimation(column, nullWrapper, overlayManager);
    SUCCEED();
}

/**
 * @tc.name: MenuManagerExecuteFilterAnimation001
 * @tc.desc: Verify ExecuteFilterAnimation null column / null wrapper early returns.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerExecuteFilterAnimation001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);
    auto wrapper = CreateMenuWrapperNode(TARGET_ID);
    RefPtr<FrameNode> nullColumn;
    menuManager->ExecuteFilterAnimation(nullColumn, wrapper, overlayManager);
    auto column = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<Pattern>());
    RefPtr<FrameNode> nullWrapper;
    menuManager->ExecuteFilterAnimation(column, nullWrapper, overlayManager);
    SUCCEED();
}

// ===================== ShowMenuHelper =====================

/**
 * @tc.name: MenuManagerShowMenuHelper001
 * @tc.desc: Verify ShowMenuHelper null-not-in-map / register / retrieve paths.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerShowMenuHelper001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    OffsetF offset(OFFSET_X, OFFSET_Y);
    RefPtr<FrameNode> nullMenu;
    EXPECT_FALSE(menuManager->ShowMenuHelper(nullMenu, TARGET_ID, offset));
    auto wrapper = CreateMenuWrapperNode(TARGET_ID);
    ASSERT_NE(wrapper, nullptr);
    EXPECT_TRUE(menuManager->ShowMenuHelper(wrapper, TARGET_ID, offset));
    EXPECT_EQ(menuManager->menuMap_.size(), 1u);
    EXPECT_EQ(menuManager->menuMap_[TARGET_ID], wrapper);
    // retrieve existing when menu is null
    RefPtr<FrameNode> nullMenu2;
    EXPECT_TRUE(menuManager->ShowMenuHelper(nullMenu2, TARGET_ID, offset));
}

// ===================== GetMenuNodeWithExistContent =====================

/**
 * @tc.name: MenuManagerGetMenuNodeWithExistContent001
 * @tc.desc: Verify GetMenuNodeWithExistContent null / empty / match paths.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerGetMenuNodeWithExistContent001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    RefPtr<UINode> nullNode;
    EXPECT_EQ(menuManager->GetMenuNodeWithExistContent(nullNode), nullptr);
    auto customNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(customNode, nullptr);
    EXPECT_EQ(menuManager->GetMenuNodeWithExistContent(customNode), nullptr); // empty map
    // match path
    auto wrapper = CreateMenuWrapperNode(TARGET_ID);
    ASSERT_NE(wrapper, nullptr);
    auto wrapperPattern = wrapper->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);
    auto menuChild = wrapperPattern->GetMenu();
    ASSERT_NE(menuChild, nullptr);
    auto menuPattern = menuChild->GetPattern<MenuPattern>();
    ASSERT_NE(menuPattern, nullptr);
    menuPattern->SetCustomNode(customNode);
    menuManager->menuMap_[TARGET_ID] = wrapper;
    EXPECT_EQ(menuManager->GetMenuNodeWithExistContent(customNode), wrapper);
}

// ===================== EraseMenuInfoFromWrapper =====================

/**
 * @tc.name: MenuManagerEraseMenuInfoFromWrapper001
 * @tc.desc: Verify EraseMenuInfoFromWrapper null / no-pattern / id-mismatch / id-match paths.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerEraseMenuInfoFromWrapper001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    RefPtr<FrameNode> nullMenu;
    menuManager->EraseMenuInfoFromWrapper(nullMenu); // null
    auto plainNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<TextPattern>());
    menuManager->EraseMenuInfoFromWrapper(plainNode); // no pattern
    auto recorded = CreateMenuWrapperNode(TARGET_ID);
    auto other = CreateMenuWrapperNode(TARGET_ID);
    menuManager->menuMap_[TARGET_ID] = recorded;
    menuManager->EraseMenuInfoFromWrapper(other); // id mismatch
    EXPECT_EQ(menuManager->menuMap_.size(), 1u);
    menuManager->EraseMenuInfoFromWrapper(recorded); // id match
    EXPECT_EQ(menuManager->menuMap_.size(), 0u);
}

// ===================== IsContextMenuBindedOnOrigNode =====================

/**
 * @tc.name: MenuManagerIsContextMenuBindedOnOrigNode001
 * @tc.desc: Verify IsContextMenuBindedOnOrigNode returns false when main pipeline is null.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerIsContextMenuBindedOnOrigNode001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    EXPECT_FALSE(menuManager->IsContextMenuBindedOnOrigNode());
}

// ===================== HideAllMenusWithoutAnimation =====================

/**
 * @tc.name: MenuManagerHideAllMenusWithoutAnimation001
 * @tc.desc: Verify HideAllMenusWithoutAnimation null root / null overlay / empty map paths.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerHideAllMenusWithoutAnimation001, TestSize.Level1)
{
    RefPtr<UINode> nullRoot;
    auto menuManager = AceType::MakeRefPtr<MenuManager>(nullRoot);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(nullptr);
    ASSERT_NE(overlayManager, nullptr);
    menuManager->HideAllMenusWithoutAnimation(overlayManager, false); // null root
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager2 = AceType::MakeRefPtr<MenuManager>(rootNode);
    RefPtr<OverlayManager> nullOverlay;
    menuManager2->HideAllMenusWithoutAnimation(nullOverlay, false); // null overlay
    auto overlay2 = AceType::MakeRefPtr<OverlayManager>(rootNode);
    menuManager2->HideAllMenusWithoutAnimation(overlay2, false); // empty map
    SUCCEED();
}

// ============ BuildAIEntityMenu / CreateAIEntityMenu / ShowAIEntityMenu / CloseAIEntityMenu ============

/**
 * @tc.name: MenuManagerBuildAIEntityMenu001
 * @tc.desc: Verify BuildAIEntityMenu builds a menu node with options.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerBuildAIEntityMenu001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    std::vector<std::pair<std::string, std::function<void()>>> options;
    bool invoked = false;
    options.emplace_back("Option1", [&invoked]() { invoked = true; });
    options.emplace_back("Option2", []() {});
    auto menuNode = menuManager->BuildAIEntityMenu(options);
    ASSERT_NE(menuNode, nullptr);
    EXPECT_EQ(menuNode->GetTag(), MENU_ETS_TAG);
    EXPECT_FALSE(invoked);
}

/**
 * @tc.name: MenuManagerBuildAIEntityMenu002
 * @tc.desc: Verify BuildAIEntityMenu builds a menu node with empty options.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerBuildAIEntityMenu002, TestSize.Level2)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    std::vector<std::pair<std::string, std::function<void()>>> options;
    auto menuNode = menuManager->BuildAIEntityMenu(options);
    EXPECT_NE(menuNode, nullptr);
}

/**
 * @tc.name: MenuManagerCreateAIEntityMenu001
 * @tc.desc: Verify CreateAIEntityMenu returns nullptr when targetNode is null.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerCreateAIEntityMenu001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    std::vector<std::pair<std::string, std::function<void()>>> options;
    options.emplace_back("Option1", []() {});
    RefPtr<FrameNode> nullTarget;
    EXPECT_EQ(menuManager->CreateAIEntityMenu(options, nullTarget), nullptr);
}

/**
 * @tc.name: MenuManagerShowAIEntityMenu001
 * @tc.desc: Verify ShowAIEntityMenu returns false when targetNode / overlayManager is null.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerShowAIEntityMenu001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);
    std::vector<std::pair<std::string, std::function<void()>>> options;
    options.emplace_back("Option1", []() {});
    RectF aiRect(0.0f, 0.0f, 100.0f, 100.0f);
    RefPtr<FrameNode> nullTarget;
    EXPECT_FALSE(menuManager->ShowAIEntityMenu(options, aiRect, nullTarget, overlayManager));
    auto targetNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, GetNodeId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(targetNode, nullptr);
    RefPtr<OverlayManager> nullOverlay;
    EXPECT_FALSE(menuManager->ShowAIEntityMenu(options, aiRect, targetNode, nullOverlay));
}

/**
 * @tc.name: MenuManagerCloseAIEntityMenu001
 * @tc.desc: Verify CloseAIEntityMenu absent target / null-root paths do not crash.
 * @tc.type: FUNC
 */
HWTEST_F(MenuManagerTestNg, MenuManagerCloseAIEntityMenu001, TestSize.Level2)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    auto menuManager = AceType::MakeRefPtr<MenuManager>(rootNode);
    ASSERT_NE(menuManager, nullptr);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);
    menuManager->CloseAIEntityMenu(overlayManager, TARGET_ID); // absent target
    RefPtr<UINode> nullRoot;
    auto menuManager2 = AceType::MakeRefPtr<MenuManager>(nullRoot);
    auto overlay2 = AceType::MakeRefPtr<OverlayManager>(nullptr);
    menuManager2->CloseAIEntityMenu(overlay2, TARGET_ID);
    SUCCEED();
}
} // namespace OHOS::Ace::NG
