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
#include <vector>

#include "gtest/gtest.h"
#include "gtest/internal/gtest-internal.h"
#define private public
#define protected public
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "base/geometry/ng/offset_t.h"
#include "base/geometry/ng/rect_t.h"
#include "base/memory/referenced.h"
#include "core/components/select/select_theme.h"
#include "core/components/text_overlay/text_overlay_theme.h"
#include "core/components/theme/icon_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/menu/menu_pattern.h"
#include "core/components_ng/pattern/menu/menu_theme.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_node.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"
#include "core/components_ng/pattern/text/span_node.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const RectF THIRTEEN_FIRST_HANDLE(0, 0, 10, 10);
const RectF THIRTEEN_SECOND_HANDLE(10, 10, 10, 10);

class ThirteenPlainUiNode : public UINode {
public:
    ThirteenPlainUiNode() : UINode("ThirteenPlainUiNode", -1) {}
    bool IsAtomicNode() const override
    {
        return false;
    }
};

RefPtr<MockThemeManager> PrepareThirteenThemeManager(const RefPtr<TextOverlayTheme>& textOverlayTheme)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto getTheme = [textOverlayTheme](ThemeType type) -> RefPtr<Theme> {
        if (type == NG::MenuTheme::TypeId()) {
            return AceType::MakeRefPtr<NG::MenuTheme>();
        }
        if (type == IconTheme::TypeId()) {
            return AceType::MakeRefPtr<IconTheme>();
        }
        return textOverlayTheme;
    };
    EXPECT_CALL(*themeManager, GetTheme(_))
        .WillRepeatedly([getTheme](ThemeType type) -> RefPtr<Theme> { return getTheme(type); });
    EXPECT_CALL(*themeManager, GetTheme(_, _))
        .WillRepeatedly([getTheme](ThemeType type, int32_t) -> RefPtr<Theme> { return getTheme(type); });
    return themeManager;
}

std::shared_ptr<SelectOverlayInfo> CreateThirteenInfo()
{
    auto info = std::make_shared<SelectOverlayInfo>();
    info->firstHandle.paintRect = THIRTEEN_FIRST_HANDLE;
    info->firstHandle.isShow = true;
    info->secondHandle.paintRect = THIRTEEN_SECOND_HANDLE;
    info->secondHandle.isShow = true;
    info->isSingleHandle = false;
    info->menuInfo.menuIsShow = true;
    info->menuInfo.showCut = true;
    info->menuInfo.showCopy = true;
    info->menuInfo.showPaste = true;
    info->menuInfo.showCopyAll = true;
    return info;
}

RefPtr<FrameNode> CreateThirteenCaller()
{
    auto caller = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));
    caller->apiVersion_ = static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN);
    caller->themeScopeId_ = 100;
    return caller;
}

RefPtr<FrameNode> CreateThirteenButton(const std::string& tag, bool withTextChild)
{
    auto button = FrameNode::CreateFrameNode(tag, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<LinearLayoutPattern>(false));
    if (withTextChild) {
        auto text = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));
        text->MountToParent(button);
    }
    return button;
}

RefPtr<FrameNode> CreateThirteenExtensionMenu()
{
    auto extensionMenu = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuPattern>(0, "SelectOverlayExtensionMenu", MenuType::SELECT_OVERLAY_EXTENSION_MENU));
    auto scrollNode = FrameNode::CreateFrameNode("ScrollNode",
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    auto innerMenu = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuPattern>(0, "InnerMenu", MenuType::MENU));
    auto menuItem = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    auto row = CreateThirteenButton(V2::ROW_ETS_TAG, false);
    auto symbol = FrameNode::CreateFrameNode(V2::SYMBOL_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));
    auto text = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));
    symbol->MountToParent(row);
    text->MountToParent(row);
    row->MountToParent(menuItem);
    menuItem->MountToParent(innerMenu);
    innerMenu->MountToParent(scrollNode);
    scrollNode->MountToParent(extensionMenu);
    return extensionMenu;
}
} // namespace

class SelectOverlayThirteenTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();

protected:
    RefPtr<SelectOverlayNode> CreateNode(const std::shared_ptr<SelectOverlayInfo>& info);
};

void SelectOverlayThirteenTestNg::SetUpTestCase()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    PrepareThirteenThemeManager(AceType::MakeRefPtr<TextOverlayTheme>());
}

void SelectOverlayThirteenTestNg::TearDownTestCase()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

RefPtr<SelectOverlayNode> SelectOverlayThirteenTestNg::CreateNode(
    const std::shared_ptr<SelectOverlayInfo>& info)
{
    return AceType::DynamicCast<SelectOverlayNode>(SelectOverlayNode::CreateSelectOverlayNode(info));
}

/**
 * @tc.name: ProcessSubMenuOnHideStatusArms001
 * @tc.desc: Test process sub menu on hide with expanded and need expand toolbar status.
 * @tc.target: select_overlay_node.cpp:2785:1
 * @tc.target: select_overlay_node.cpp:2791:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayThirteenTestNg, ProcessSubMenuOnHideStatusArms001, TestSize.Level1)
{
    auto info = CreateThirteenInfo();
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    node->SetSubToolbarStatus(SubToolbarStatus::EXPANDED);
    node->ProcessSubMenuOnHide();
    EXPECT_EQ(node->GetSubToolbarStatus(), SubToolbarStatus::UNEXPANDED);
    node->SetSubToolbarStatus(SubToolbarStatus::NEEDEXPAND);
    node->ProcessSubMenuOnHide();
    EXPECT_EQ(node->GetSubToolbarStatus(), SubToolbarStatus::EXPANDED);
}

/**
 * @tc.name: DispatchVisibleStateArms001
 * @tc.desc: Test dispatch visible state with show, hide, shown and hidden triggers.
 * @tc.target: none (regression case; 2819:1/2853:1 are compiler default edges, dequeued as dead arms)
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayThirteenTestNg, DispatchVisibleStateArms001, TestSize.Level1)
{
    auto info = CreateThirteenInfo();
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    node->DispatchVisibleState(FrameNodeType::SELECTMENU, FrameNodeTrigger::HIDE);
    EXPECT_EQ(node->selectMenuStatus_, FrameNodeStatus::GONE);
    node->DispatchVisibleState(FrameNodeType::SELECTMENU, FrameNodeTrigger::SHOW);
    EXPECT_EQ(node->selectMenuStatus_, FrameNodeStatus::GONE);
    node->DispatchVisibleToGoneState(FrameNodeType::SELECTMENU, FrameNodeTrigger::SHOW);
    EXPECT_EQ(node->selectMenuStatus_, FrameNodeStatus::VISIBLE);
    node->DispatchVisibleToGoneState(FrameNodeType::SELECTMENU, FrameNodeTrigger::SHOWN);
    EXPECT_EQ(node->selectMenuStatus_, FrameNodeStatus::VISIBLE);
    node->DispatchVisibleToGoneState(FrameNodeType::SELECTMENU, FrameNodeTrigger::HIDE);
    EXPECT_EQ(node->selectMenuStatus_, FrameNodeStatus::VISIBLE);
    node->DispatchVisibleToGoneState(FrameNodeType::SELECTMENU, FrameNodeTrigger::HIDDEN);
    EXPECT_EQ(node->selectMenuStatus_, FrameNodeStatus::GONE);
}

/**
 * @tc.name: CreateSelectOverlayNodeMouseMenuArms001
 * @tc.desc: Test create select overlay node with mouse and handle only mode matrix.
 * @tc.target: select_overlay_node.cpp:2970:0
 * @tc.target: select_overlay_node.cpp:2970:2
 * @tc.target: select_overlay_node.cpp:2970:3
 * @tc.target: select_overlay_node.cpp:2970:4
 * @tc.target: select_overlay_node.cpp:2970:5
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayThirteenTestNg, CreateSelectOverlayNodeMouseMenuArms001, TestSize.Level1)
{
    auto info = CreateThirteenInfo();
    info->isUsingMouse = true;
    auto mouseNode = AceType::DynamicCast<SelectOverlayNode>(SelectOverlayNode::CreateSelectOverlayNode(info));
    EXPECT_EQ(mouseNode, nullptr);
    info->menuInfo.menuBuilder = []() {};
    auto builderNode = AceType::DynamicCast<SelectOverlayNode>(SelectOverlayNode::CreateSelectOverlayNode(info));
    EXPECT_NE(builderNode, nullptr);
    info->menuInfo.menuBuilder = nullptr;
    auto handleOnlyNode = AceType::DynamicCast<SelectOverlayNode>(
        SelectOverlayNode::CreateSelectOverlayNode(info, SelectOverlayMode::HANDLE_ONLY));
    EXPECT_NE(handleOnlyNode, nullptr);
    info->isUsingMouse = false;
    auto touchNode = AceType::DynamicCast<SelectOverlayNode>(SelectOverlayNode::CreateSelectOverlayNode(info));
    EXPECT_NE(touchNode, nullptr);
    EXPECT_NE(touchNode->GetPattern<SelectOverlayPattern>(), nullptr);
}

/**
 * @tc.name: UpdateMoreOrBackSymbolArms001
 * @tc.desc: Test update more or back symbol options with attach button matrix.
 * @tc.target: select_overlay_node.cpp:3672:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayThirteenTestNg, UpdateMoreOrBackSymbolArms001, TestSize.Level1)
{
    auto info = CreateThirteenInfo();
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    node->isMoreOrBackSymbolIcon_ = true;
    node->moreButton_ = FrameNode::GetOrCreateFrameNode("SelectMoreOrBackButton",
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    node->UpdateMoreOrBackSymbolOptions(true, false);
    EXPECT_NE(node->moreOrBackSymbol_, nullptr);
    node->backButton_ = FrameNode::GetOrCreateFrameNode("SelectMoreOrBackButton",
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    node->UpdateMoreOrBackSymbolOptions(false, true);
    EXPECT_NE(node->moreOrBackSymbol_, nullptr);
    node->backButton_.Reset();
    node->UpdateMoreOrBackSymbolOptions(true, false);
    EXPECT_NE(node->moreOrBackSymbol_, nullptr);
    EXPECT_EQ(node->backButton_, nullptr);
}

/**
 * @tc.name: MenuOnlyStatusChangeArms001
 * @tc.desc: Test menu only status change with sub window and extension menu.
 * @tc.target: select_overlay_node.cpp:4919:3
 * @tc.target: select_overlay_node.cpp:4919:4
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayThirteenTestNg, MenuOnlyStatusChangeArms001, TestSize.Level1)
{
    auto info = CreateThirteenInfo();
    auto node = AceType::DynamicCast<SelectOverlayNode>(
        SelectOverlayNode::CreateSelectOverlayNode(info, SelectOverlayMode::MENU_ONLY));
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->isMenuShowInSubWindow_ = true;
    node->extensionMenu_ = CreateThirteenExtensionMenu();
    node->isExtensionMenu_ = true;
    node->UpdateToolBar(false, false);
    EXPECT_NE(node->selectMenuInner_, nullptr);
    info->menuInfo.menuIsShow = false;
    node->MenuOnlyStatusChange(info, false);
    EXPECT_EQ(node->menuOnlyStatus_, FrameNodeStatus::GONE);
    node->extensionMenu_.Reset();
    info->menuInfo.menuIsShow = false;
    node->MenuOnlyStatusChange(info, false);
    EXPECT_EQ(node->menuOnlyStatus_, FrameNodeStatus::GONE);
    node->isExtensionMenu_ = false;
    info->menuInfo.menuIsShow = true;
    node->MenuOnlyStatusChange(info, false);
    EXPECT_EQ(node->menuOnlyStatus_, FrameNodeStatus::VISIBLE);
}

/**
 * @tc.name: ShowSelectOverlayAnimationArms001
 * @tc.desc: Test show select overlay with animation for menu only and all modes.
 * @tc.target: select_overlay_node.cpp:5259:0
 * @tc.target: select_overlay_node.cpp:5260:0
 * @tc.target: select_overlay_node.cpp:5260:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayThirteenTestNg, ShowSelectOverlayAnimationArms001, TestSize.Level1)
{
    auto info = CreateThirteenInfo();
    auto menuOnlyNode = AceType::DynamicCast<SelectOverlayNode>(
        SelectOverlayNode::CreateSelectOverlayNode(info, SelectOverlayMode::MENU_ONLY));
    ASSERT_NE(menuOnlyNode, nullptr);
    menuOnlyNode->ShowSelectOverlay(true);
    menuOnlyNode->ShowSelectOverlay(false);
    EXPECT_NE(menuOnlyNode->GetPattern<SelectOverlayPattern>(), nullptr);
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    node->ShowSelectOverlay(true);
    node->ShowSelectOverlay(false);
    EXPECT_NE(node->selectMenu_, nullptr);
}

/**
 * @tc.name: UpdateToolBarFromMainWindowArms001
 * @tc.desc: Test update toolbar from main window with sub window container matrix.
 * @tc.target: select_overlay_node.cpp:5784:1
 * @tc.target: select_overlay_node.cpp:5786:0
 * @tc.target: select_overlay_node.cpp:5786:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayThirteenTestNg, UpdateToolBarFromMainWindowArms001, TestSize.Level1)
{
    auto info = CreateThirteenInfo();
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->isMenuShowInSubWindow_ = true;
    pattern->SetContainerId(1);
    node->UpdateToolBarFromMainWindow(false, true);
    EXPECT_NE(node->selectMenuInner_, nullptr);
    pattern->SetContainerId(-1);
    node->UpdateToolBarFromMainWindow(false, true);
    EXPECT_NE(node->selectMenuInner_, nullptr);
    pattern->isMenuShowInSubWindow_ = false;
    node->UpdateToolBarFromMainWindow(false, true);
    EXPECT_NE(node->selectMenuInner_, nullptr);
}

/**
 * @tc.name: UpdateMenuItemsColorsArms001
 * @tc.desc: Test update menu items colors with paste, normal and extension menu children.
 * @tc.target: select_overlay_node.cpp:5524:0
 * @tc.target: select_overlay_node.cpp:5612:1
 * @tc.target: select_overlay_node.cpp:5699:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayThirteenTestNg, UpdateMenuItemsColorsArms001, TestSize.Level1)
{
    auto info = CreateThirteenInfo();
    auto caller = CreateThirteenCaller();
    info->callerFrameNode = AceType::WeakClaim(AceType::RawPtr(caller));
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    node->UpdateMenuColors();
    EXPECT_NE(node->selectMenuInner_, nullptr);
    auto normalButton = CreateThirteenButton("SelectMenuButton", true);
    normalButton->MountToParent(node->selectMenuInner_);
    auto plainButton = CreateThirteenButton("SelectMenuButton", false);
    plainButton->MountToParent(node->selectMenuInner_);
    auto pasteButton = CreateThirteenButton(V2::PASTE_BUTTON_ETS_TAG, false);
    pasteButton->MountToParent(node->selectMenuInner_);
    node->moreButton_ = CreateThirteenButton("SelectMoreOrBackButton", false);
    node->backButton_ = CreateThirteenButton("SelectMoreOrBackButton", false);
    node->moreOrBackSymbol_ = FrameNode::CreateFrameNode(V2::SYMBOL_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));
    node->extensionMenu_ = CreateThirteenExtensionMenu();
    node->UpdateMenuColors();
    EXPECT_GE(node->selectMenuInner_->GetTotalChildCount(), 3);
    node->selectMenu_ = FrameNode::GetOrCreateFrameNode("SelectMenu",
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    node->UpdateSelectMenuBg(info->callerFrameNode.Upgrade());
    EXPECT_NE(node->selectMenu_, nullptr);
    node->selectMenu_ = FrameNode::CreateFrameNode("SelectMenu", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuPattern>(0, "SelectMenu", MenuType::MENU));
    node->UpdateSelectMenuBg(info->callerFrameNode.Upgrade());
    EXPECT_NE(node->selectMenu_, nullptr);
    auto spanChild = SpanNode::CreateSpanNode(ElementRegister::GetInstance()->MakeUniqueId());
    spanChild->MountToParent(node->selectMenuInner_);
    node->UpdateMenuColors();
    EXPECT_GE(node->selectMenuInner_->GetTotalChildCount(), 4);
    node->extensionMenu_ = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuPattern>(0, "EmptyMenu", MenuType::MENU));
    node->UpdateMenuColors();
    EXPECT_NE(node->extensionMenu_, nullptr);
}

/**
 * @tc.name: UpdateMenuItemsColorsRowless001
 * @tc.desc: Test update menu items text colors with rowless and empty row menu items.
 * @tc.target: select_overlay_node.cpp:5630:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayThirteenTestNg, UpdateMenuItemsColorsRowless001, TestSize.Level1)
{
    auto info = CreateThirteenInfo();
    auto caller = CreateThirteenCaller();
    info->callerFrameNode = AceType::WeakClaim(AceType::RawPtr(caller));
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    auto scrollNode = FrameNode::CreateFrameNode("ScrollNode",
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    auto innerNoChild = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuPattern>(0, "InnerNoChild", MenuType::MENU));
    auto rowlessItem = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    rowlessItem->MountToParent(innerNoChild);
    auto itemWithEmptyRow = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    auto rowOnly = CreateThirteenButton(V2::ROW_ETS_TAG, false);
    rowOnly->MountToParent(itemWithEmptyRow);
    itemWithEmptyRow->MountToParent(innerNoChild);
    innerNoChild->MountToParent(scrollNode);
    node->extensionMenu_ = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuPattern>(0, "RowlessMenu", MenuType::MENU));
    scrollNode->MountToParent(node->extensionMenu_);
    node->UpdateMenuColors();
    EXPECT_NE(node->extensionMenu_, nullptr);
    {
        auto plainOuterChild = AceType::MakeRefPtr<ThirteenPlainUiNode>();
        plainOuterChild->MountToParent(innerNoChild);
        node->UpdateMenuColors();
        EXPECT_NE(node->extensionMenu_, nullptr);
    }
}

/**
 * @tc.name: UpdateMenuItemsColorsRowless002
 * @tc.desc: Test update menu items text colors with plain ui node in item row.
 * @tc.target: select_overlay_node.cpp:5644:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayThirteenTestNg, UpdateMenuItemsColorsRowless002, TestSize.Level1)
{
    auto info = CreateThirteenInfo();
    auto caller = CreateThirteenCaller();
    info->callerFrameNode = AceType::WeakClaim(AceType::RawPtr(caller));
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    auto scrollNode = FrameNode::CreateFrameNode("ScrollNode",
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    auto innerRowPlain = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuPattern>(0, "InnerRowPlain", MenuType::MENU));
    auto itemWithPlainRow = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    auto rowWithPlain = CreateThirteenButton(V2::ROW_ETS_TAG, false);
    auto plainRowChild = AceType::MakeRefPtr<ThirteenPlainUiNode>();
    plainRowChild->MountToParent(rowWithPlain);
    rowWithPlain->MountToParent(itemWithPlainRow);
    itemWithPlainRow->MountToParent(innerRowPlain);
    innerRowPlain->MountToParent(scrollNode);
    node->extensionMenu_ = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuPattern>(0, "RowPlainMenu", MenuType::MENU));
    scrollNode->MountToParent(node->extensionMenu_);
    node->UpdateMenuColors();
    EXPECT_NE(node->extensionMenu_, nullptr);
}

/**
 * @tc.name: ContinueDistortAnimationPlainMenu001
 * @tc.desc: Test continue distort animation with plain extension menu pattern.
 * @tc.target: select_overlay_node.cpp:3349:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayThirteenTestNg, ContinueDistortAnimationPlainMenu001, TestSize.Level1)
{
    auto info = CreateThirteenInfo();
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    auto extensionMenu = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuPattern>(0, "PlainMenu", MenuType::MENU));
    auto scrollNode = FrameNode::CreateFrameNode("ScrollNode",
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    scrollNode->MountToParent(extensionMenu);
    ASSERT_NE(extensionMenu, nullptr);
    RectF selectMenuTargetRect(OffsetF(10.0f, 40.0f), SizeF(160.0f, 50.0f));
    node->ContinuePlayExtensionMenuDistortAnimation(
        extensionMenu, OffsetF(10.0f, 20.0f), Placement::BOTTOM, selectMenuTargetRect);
    EXPECT_NE(extensionMenu->GetRenderContext(), nullptr);
}
} // namespace OHOS::Ace::NG
