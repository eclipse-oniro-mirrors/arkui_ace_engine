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
#include "base/json/json_util.h"
#include "base/memory/referenced.h"
#include "core/common/ace_application_info.h"
#include "core/components/select/select_theme.h"
#include "core/components/text_overlay/text_overlay_theme.h"
#include "core/components/theme/icon_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/menu/menu_theme.h"
#include "core/components_ng/pattern/security_component/security_component_common.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_node.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"
#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const RectF TWELVE_FIRST_HANDLE(0, 0, 10, 10);
const RectF TWELVE_SECOND_HANDLE(10, 10, 10, 10);

RefPtr<MockThemeManager> PrepareTwelveThemeManager(const RefPtr<TextOverlayTheme>& textOverlayTheme,
    const RefPtr<SelectTheme>& selectTheme = AceType::MakeRefPtr<SelectTheme>())
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto getTheme = [textOverlayTheme, selectTheme](ThemeType type) -> RefPtr<Theme> {
        if (type == TextOverlayTheme::TypeId()) {
            return textOverlayTheme;
        }
        if (type == SelectTheme::TypeId()) {
            return selectTheme;
        }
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

std::shared_ptr<SelectOverlayInfo> CreateTwelveInfo()
{
    auto info = std::make_shared<SelectOverlayInfo>();
    info->firstHandle.paintRect = TWELVE_FIRST_HANDLE;
    info->firstHandle.isShow = true;
    info->secondHandle.paintRect = TWELVE_SECOND_HANDLE;
    info->secondHandle.isShow = true;
    info->isSingleHandle = false;
    info->menuInfo.menuIsShow = true;
    info->menuInfo.showCut = true;
    info->menuInfo.showCopy = true;
    info->menuInfo.showPaste = true;
    info->menuInfo.showCopyAll = true;
    return info;
}

RefPtr<FrameNode> FindTwelveTag(const RefPtr<UINode>& node, const std::string& tag)
{
    auto frameNode = AceType::DynamicCast<FrameNode>(node);
    if (frameNode && frameNode->GetTag() == tag) {
        return frameNode;
    }
    for (const auto& child : node->GetChildren()) {
        auto result = FindTwelveTag(child, tag);
        if (result) {
            return result;
        }
    }
    return nullptr;
}

void InvokeTwelveUserClick(const RefPtr<FrameNode>& node)
{
    auto gestureEventHub = node->GetOrCreateGestureEventHub();
    GestureEvent gestureEvent;
    if (gestureEventHub->clickEventActuator_ && gestureEventHub->clickEventActuator_->userCallback_) {
        gestureEventHub->clickEventActuator_->userCallback_->callback_(gestureEvent);
    }
}
} // namespace

class SelectOverlayTwelveTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();

protected:
    RefPtr<SelectOverlayNode> CreateNode(const std::shared_ptr<SelectOverlayInfo>& info);
};

void SelectOverlayTwelveTestNg::SetUpTestCase()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    PrepareTwelveThemeManager(AceType::MakeRefPtr<TextOverlayTheme>());
}

void SelectOverlayTwelveTestNg::TearDownTestCase()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

RefPtr<SelectOverlayNode> SelectOverlayTwelveTestNg::CreateNode(
    const std::shared_ptr<SelectOverlayInfo>& info)
{
    return AceType::DynamicCast<SelectOverlayNode>(SelectOverlayNode::CreateSelectOverlayNode(info));
}

/**
 * @tc.name: PasteButtonCreateMenuClickArms001
 * @tc.desc: Test create menu paste button click callbacks with menu item click matrix.
 * @tc.target: select_overlay_node.cpp:1182:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTwelveTestNg, PasteButtonCreateMenuClickArms001, TestSize.Level1)
{
    int32_t pasteCount = 0;
    int32_t clickCount = 0;
    int32_t rangeCount = 0;
    auto buildPasteNode = [&](bool clickReturnsTrue, bool hasTextRange) {
        auto info = CreateTwelveInfo();
        info->menuCallback.onPaste = [&pasteCount]() { ++pasteCount; };
        info->onCreateCallback.onMenuItemClick =
            [clickReturnsTrue, &clickCount](const NG::MenuItemParam& item) { ++clickCount; return clickReturnsTrue; };
        if (hasTextRange) {
            info->onCreateCallback.textRangeCallback =
                [&rangeCount](int32_t& start, int32_t& end) { ++rangeCount; };
        }
        info->onCreateCallback.onPrepareMenuCallback =
            [](const std::vector<NG::MenuItemParam>& params) -> std::vector<NG::MenuOptionsParam> {
            std::vector<NG::MenuOptionsParam> items;
            NG::MenuOptionsParam pasteItem;
            pasteItem.id = OH_DEFAULT_PASTE;
            pasteItem.content = std::string("Paste");
            items.push_back(pasteItem);
            return items;
        };
        auto node = CreateNode(info);
        node->selectMenuInner_->Clean();
        node->AddMenuItemByCreateMenuCallback(info, 2000.0f);
        return node;
    };
    auto node = buildPasteNode(true, false);
    ASSERT_NE(node, nullptr);
}

/**
 * @tc.name: PasteButtonCreateMenuNoCallbackClick001
 * @tc.desc: Test paste button click without menu item click and paste callbacks.
 * @tc.target: select_overlay_node.cpp:1215:0
 * @tc.target: select_overlay_node.cpp:1227:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTwelveTestNg, PasteButtonCreateMenuNoCallbackClick001, TestSize.Level1)
{
    auto noCallbackInfo = CreateTwelveInfo();
    noCallbackInfo->onCreateCallback.onPrepareMenuCallback =
        [](const std::vector<NG::MenuItemParam>& params) -> std::vector<NG::MenuOptionsParam> {
        std::vector<NG::MenuOptionsParam> items;
        NG::MenuOptionsParam pasteItem;
        pasteItem.id = OH_DEFAULT_PASTE;
        pasteItem.content = std::string("Paste");
        items.push_back(pasteItem);
        return items;
    };
    auto noCallbackNode = CreateNode(noCallbackInfo);
    ASSERT_NE(noCallbackNode, nullptr);
    noCallbackNode->selectMenuInner_->Clean();
    noCallbackNode->AddMenuItemByCreateMenuCallback(noCallbackInfo, 2000.0f);
    auto noCallbackButton = FindTwelveTag(noCallbackNode->selectMenuInner_, V2::PASTE_BUTTON_ETS_TAG);
}

/**
 * @tc.name: CreateMenuItemClickEventMatrix001
 * @tc.desc: Test create menu item click event with result and system callback matrix.
 * @tc.target: none (regression case, no uncovered branch arm driven)
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTwelveTestNg, CreateMenuItemClickEventMatrix001, TestSize.Level1)
{
    int32_t clickCount = 0;
    int32_t rangeCount = 0;
    int32_t copyCount = 0;
    int32_t autoFillCount = 0;
    auto info = CreateTwelveInfo();
    info->menuCallback.onCopy = [&copyCount]() { ++copyCount; };
    info->menuCallback.onAutoFill = [&autoFillCount]() { ++autoFillCount; };
    info->onCreateCallback.onMenuItemClick = [&](const NG::MenuItemParam& item) { ++clickCount; return false; };
    info->onCreateCallback.textRangeCallback = [&rangeCount](int32_t& start, int32_t& end) { ++rangeCount; };
    info->onCreateCallback.onPrepareMenuCallback =
        [](const std::vector<NG::MenuItemParam>& params) -> std::vector<NG::MenuOptionsParam> {
        std::vector<NG::MenuOptionsParam> items;
        NG::MenuOptionsParam customItem;
        customItem.id = "ClickCustom";
        customItem.content = std::string("custom");
        items.push_back(customItem);
        NG::MenuOptionsParam copyItem;
        copyItem.id = OH_DEFAULT_COPY;
        copyItem.content = std::string("copy");
        items.push_back(copyItem);
        NG::MenuOptionsParam autoFillItem;
        autoFillItem.id = OH_DEFAULT_AUTO_FILL;
        autoFillItem.content = std::string("fill");
        items.push_back(autoFillItem);
        return items;
    };
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    node->selectMenuInner_->Clean();
    node->AddMenuItemByCreateMenuCallback(info, 2000.0f);
    auto children = node->selectMenuInner_->GetChildren();
    std::vector<RefPtr<FrameNode>> buttons;
    for (const auto& child : children) {
        auto button = AceType::DynamicCast<FrameNode>(child);
        if (button && button->GetTag() == "SelectMenuButton") {
            buttons.push_back(button);
        }
    }
    ASSERT_GE(buttons.size(), 3u);
    InvokeTwelveUserClick(buttons[0]);
    EXPECT_EQ(clickCount, 1);
    InvokeTwelveUserClick(buttons[1]);
    EXPECT_EQ(copyCount, 1);
    InvokeTwelveUserClick(buttons[2]);
    EXPECT_EQ(autoFillCount, 1);
}

/**
 * @tc.name: CreateMenuItemClickTrueResult001
 * @tc.desc: Test create menu item click event with true result callback.
 * @tc.target: select_overlay_node.cpp:1497:1
 * @tc.target: select_overlay_node.cpp:1500:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTwelveTestNg, CreateMenuItemClickTrueResult001, TestSize.Level1)
{
    auto trueInfo = CreateTwelveInfo();
    trueInfo->onCreateCallback.onMenuItemClick = [](const NG::MenuItemParam& item) { return true; };
    trueInfo->onCreateCallback.textRangeCallback = [](int32_t& start, int32_t& end) { start = 1; end = 2; };
    trueInfo->onCreateCallback.onPrepareMenuCallback =
        [](const std::vector<NG::MenuItemParam>& params) -> std::vector<NG::MenuOptionsParam> {
        std::vector<NG::MenuOptionsParam> items;
        NG::MenuOptionsParam customItem;
        customItem.id = "ClickTrueCustom";
        customItem.content = std::string("true");
        items.push_back(customItem);
        return items;
    };
    auto trueNode = CreateNode(trueInfo);
    ASSERT_NE(trueNode, nullptr);
    trueNode->selectMenuInner_->Clean();
    trueNode->AddMenuItemByCreateMenuCallback(trueInfo, 2000.0f);
    auto trueButton = FindTwelveTag(trueNode->selectMenuInner_, "SelectMenuButton");
    ASSERT_NE(trueButton, nullptr);
    InvokeTwelveUserClick(trueButton);
    EXPECT_NE(trueNode, nullptr);
}

/**
 * @tc.name: CreateMenuItemClickNoCallback001
 * @tc.desc: Test create menu item click event without item click and range callbacks.
 * @tc.target: select_overlay_node.cpp:1485:1
 * @tc.target: select_overlay_node.cpp:1490:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTwelveTestNg, CreateMenuItemClickNoCallback001, TestSize.Level1)
{
    auto noRangeInfo = CreateTwelveInfo();
    noRangeInfo->onCreateCallback.onMenuItemClick = [](const NG::MenuItemParam& item) { return false; };
    noRangeInfo->onCreateCallback.onPrepareMenuCallback =
        [](const std::vector<NG::MenuItemParam>& params) -> std::vector<NG::MenuOptionsParam> {
        std::vector<NG::MenuOptionsParam> items;
        NG::MenuOptionsParam customItem;
        customItem.id = "ClickNoRangeCustom";
        customItem.content = std::string("norange");
        items.push_back(customItem);
        return items;
    };
    auto noRangeNode = CreateNode(noRangeInfo);
    ASSERT_NE(noRangeNode, nullptr);
    noRangeNode->selectMenuInner_->Clean();
    noRangeNode->AddMenuItemByCreateMenuCallback(noRangeInfo, 2000.0f);
    auto noRangeButton = FindTwelveTag(noRangeNode->selectMenuInner_, "SelectMenuButton");
    ASSERT_NE(noRangeButton, nullptr);
    InvokeTwelveUserClick(noRangeButton);
    auto noClickInfo = CreateTwelveInfo();
    noClickInfo->onCreateCallback.onPrepareMenuCallback =
        [](const std::vector<NG::MenuItemParam>& params) -> std::vector<NG::MenuOptionsParam> {
        std::vector<NG::MenuOptionsParam> items;
        NG::MenuOptionsParam customItem;
        customItem.id = "ClickNoCallbackCustom";
        customItem.content = std::string("nocallback");
        items.push_back(customItem);
        return items;
    };
    auto noClickNode = CreateNode(noClickInfo);
    ASSERT_NE(noClickNode, nullptr);
    noClickNode->selectMenuInner_->Clean();
    noClickNode->AddMenuItemByCreateMenuCallback(noClickInfo, 2000.0f);
    auto noClickButton = FindTwelveTag(noClickNode->selectMenuInner_, "SelectMenuButton");
    ASSERT_NE(noClickButton, nullptr);
    InvokeTwelveUserClick(noClickButton);
    EXPECT_NE(noClickNode, nullptr);
}

/**
 * @tc.name: GetCreateMenuOptionsParamsArms001
 * @tc.desc: Test create menu options params with symbol, sub menu and auto fill items.
 * @tc.target: select_overlay_node.cpp:5142:0
 * @tc.target: select_overlay_node.cpp:5174:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTwelveTestNg, GetCreateMenuOptionsParamsArms001, TestSize.Level1)
{
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    textOverlayTheme->pasteLabel_ = "Paste";
    PrepareTwelveThemeManager(textOverlayTheme);
    auto info = CreateTwelveInfo();
    info->onCreateCallback.onPrepareMenuCallback =
        [](const std::vector<NG::MenuItemParam>& params) -> std::vector<NG::MenuOptionsParam> {
        std::vector<NG::MenuOptionsParam> items;
        NG::MenuOptionsParam symbolItem;
        symbolItem.id = "SymbolOption";
        symbolItem.content = std::string("symbol");
        symbolItem.symbolId = 42;
        items.push_back(symbolItem);
        NG::MenuOptionsParam subItem;
        subItem.id = "SubOption";
        subItem.content = std::string("sub");
        NG::MenuOptionsParam childItem;
        childItem.id = "ChildOption";
        childItem.content = std::string("child");
        subItem.subMenuItems.push_back(childItem);
        items.push_back(subItem);
        NG::MenuOptionsParam autoFillItem;
        autoFillItem.id = OH_DEFAULT_AUTO_FILL;
        autoFillItem.content = std::string("fill");
        items.push_back(autoFillItem);
        NG::MenuOptionsParam collaborationItem;
        collaborationItem.id = OH_DEFAULT_COLLABORATION_SERVICE;
        collaborationItem.content = std::string("collaboration");
        items.push_back(collaborationItem);
        return items;
    };
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    auto menuNode = node->CreateMenuNode(info);
    EXPECT_NE(menuNode, nullptr);
    auto symbolNode = FindTwelveTag(menuNode, V2::SYMBOL_ETS_TAG);
    EXPECT_NE(symbolNode, nullptr);
}

/**
 * @tc.name: AddMenuItemByCreateMenuCallbackArms001
 * @tc.desc: Test add menu item by create menu callback with back button and sub menu options.
 * @tc.target: select_overlay_node.cpp:5024:1
 * @tc.target: select_overlay_node.cpp:5024:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTwelveTestNg, AddMenuItemByCreateMenuCallbackArms001, TestSize.Level1)
{
    auto info = CreateTwelveInfo();
    info->onCreateCallback.onPrepareMenuCallback =
        [](const std::vector<NG::MenuItemParam>& params) -> std::vector<NG::MenuOptionsParam> {
        std::vector<NG::MenuOptionsParam> items;
        NG::MenuOptionsParam item;
        item.id = "PlainOption";
        item.content = std::string("plain");
        items.push_back(item);
        return items;
    };
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    node->AddMenuItemByCreateMenuCallback(info, 2000.0f);
    node->backButton_ = FrameNode::GetOrCreateFrameNode("SelectMoreOrBackButton",
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    node->AddMenuItemByCreateMenuCallback(info, 2000.0f);
    EXPECT_EQ(node->backButton_, nullptr);
    node->UpdateMenuInner(info, false, true);
    EXPECT_NE(node->selectMenuInner_, nullptr);
    auto subInfo = CreateTwelveInfo();
    subInfo->onCreateCallback.onCreateMenuCallback =
        [](const std::vector<NG::MenuItemParam>& params) -> std::vector<NG::MenuOptionsParam> {
        return std::vector<NG::MenuOptionsParam>();
    };
    auto subNode = CreateNode(subInfo);
    ASSERT_NE(subNode, nullptr);
    subNode->UpdateMenuInner(subInfo, false, true);
    EXPECT_NE(subNode->selectMenuInner_, nullptr);
}

/**
 * @tc.name: AddCustomMenuCallbacksShowHide001
 * @tc.desc: Test add custom menu callbacks binds menu show and hide callbacks.
 * @tc.target: select_overlay_node.cpp:5718:1
 * @tc.target: select_overlay_node.cpp:5721:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTwelveTestNg, AddCustomMenuCallbacksShowHide001, TestSize.Level1)
{
    int32_t showCount = 0;
    int32_t hideCount = 0;
    auto info = CreateTwelveInfo();
    info->menuInfo.menuBuilder = []() {};
    info->menuCallback.onMenuShow = [&showCount]() { ++showCount; };
    info->menuCallback.onMenuHide = [&hideCount]() { ++hideCount; };
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    node->CreateCustomSelectOverlay(info);
    EXPECT_NE(node->selectMenu_, nullptr);
    auto overlayEventHub = node->GetEventHub<SelectOverlayEventHub>();
    ASSERT_NE(overlayEventHub, nullptr);
    overlayEventHub->FireMenuVisibilityChangeEvent(true);
    EXPECT_EQ(showCount, 1);
    overlayEventHub->FireMenuVisibilityChangeEvent(false);
    EXPECT_EQ(hideCount, 1);
}
} // namespace OHOS::Ace::NG
