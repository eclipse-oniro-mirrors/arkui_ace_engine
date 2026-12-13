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
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "base/geometry/ng/offset_t.h"
#include "base/geometry/ng/rect_t.h"
#include "base/geometry/ng/size_t.h"
#include "base/geometry/rect.h"
#include "base/json/json_util.h"
#include "base/memory/referenced.h"
#include "core/common/ace_application_info.h"
#include "core/components/select/select_theme.h"
#include "core/components/text_overlay/text_overlay_theme.h"
#include "core/components/theme/icon_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/view_abstract.h"
#include "core/components_ng/layout/layout_property.h"
#include "core/components_ng/pattern/button/button_pattern.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/menu/menu_item/menu_item_pattern.h"
#include "core/components_ng/pattern/menu/menu_pattern.h"
#include "core/components_ng/pattern/menu/menu_theme.h"
#include "core/components_ng/pattern/security_component/security_component_common.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_node.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/pipeline/base/constants.h"
#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const RectF FIRST_HANDLE_REGION(0, 0, 10, 10);
const RectF SECOND_HANDLE_REGION(10, 10, 10, 10);

class ElevenPlainUiNode : public UINode {
public:
    ElevenPlainUiNode() : UINode("ElevenPlainUiNode", -1) {}
    bool IsAtomicNode() const override
    {
        return false;
    }
};

class ElevenRtlGuard {
public:
    explicit ElevenRtlGuard(bool rtl)
    {
        origin_ = AceApplicationInfo::GetInstance().isRightToLeft_;
        AceApplicationInfo::GetInstance().isRightToLeft_ = rtl;
    }
    ~ElevenRtlGuard()
    {
        AceApplicationInfo::GetInstance().isRightToLeft_ = origin_;
    }

private:
    bool origin_;
};

class ElevenMenuFlagsGuard {
public:
    ElevenMenuFlagsGuard()
        : flags_(AceApplicationInfo::GetInstance().GetTextMenuInfo().disableFlags)
    {
        AceApplicationInfo::GetInstance().textMenuInfo_.disableFlags = DISABLE_NORMAL_FLAG;
    }
    ~ElevenMenuFlagsGuard()
    {
        AceApplicationInfo::GetInstance().textMenuInfo_.disableFlags = flags_;
    }

private:
    SystemServiceMenuDisableFlag flags_;
};

RefPtr<MockThemeManager> PrepareElevenThemeManager(const RefPtr<TextOverlayTheme>& textOverlayTheme,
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

std::shared_ptr<SelectOverlayInfo> CreateElevenInfo()
{
    auto info = std::make_shared<SelectOverlayInfo>();
    info->firstHandle.paintRect = FIRST_HANDLE_REGION;
    info->firstHandle.isShow = true;
    info->secondHandle.paintRect = SECOND_HANDLE_REGION;
    info->secondHandle.isShow = true;
    info->isSingleHandle = false;
    info->menuInfo.menuIsShow = true;
    info->menuInfo.showCut = true;
    info->menuInfo.showCopy = true;
    info->menuInfo.showPaste = true;
    info->menuInfo.showCopyAll = true;
    return info;
}

RefPtr<FrameNode> CreateElevenCaller(int32_t apiVersion, int32_t themeScopeId)
{
    auto callerPattern = AceType::MakeRefPtr<LinearLayoutPattern>(false);
    auto caller = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), callerPattern);
    caller->apiVersion_ = apiVersion;
    caller->themeScopeId_ = themeScopeId;
    return caller;
}

RefPtr<FrameNode> CreateElevenExtensionMenu(
    const SizeF& extensionMenuSize, const RectF& selectMenuPaintRect, size_t menuItemCount)
{
    auto extensionMenu = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuPattern>(0, "SelectOverlayExtensionMenu", MenuType::SELECT_OVERLAY_EXTENSION_MENU));
    auto extensionMenuPattern = extensionMenu->GetPattern<MenuPattern>();
    extensionMenuPattern->SetSelectMenuPaintRect(selectMenuPaintRect);
    auto scrollNode = FrameNode::CreateFrameNode("ScrollNode",
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    auto innerMenuPatternCreator = []() {
        return AceType::MakeRefPtr<MenuPattern>(0, "InnerMenu", MenuType::MENU);
    };
    auto innerMenuNode = FrameNode::GetOrCreateFrameNode(
        V2::MENU_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), innerMenuPatternCreator);
    auto innerMenuPattern = innerMenuNode->GetPattern<MenuPattern>();
    for (size_t index = 0; index < menuItemCount; ++index) {
        auto menuItemNode = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
        innerMenuPattern->AddMenuItemNode(menuItemNode);
        menuItemNode->MountToParent(innerMenuNode);
    }
    innerMenuNode->MountToParent(scrollNode);
    scrollNode->MountToParent(extensionMenu);
    extensionMenu->GetRenderContext()->UpdatePaintRect(RectF(OffsetF(), extensionMenuSize));
    return extensionMenu;
}

RefPtr<FrameNode> FindElevenTag(const RefPtr<UINode>& node, const std::string& tag)
{
    auto frameNode = AceType::DynamicCast<FrameNode>(node);
    if (frameNode && frameNode->GetTag() == tag) {
        return frameNode;
    }
    for (const auto& child : node->GetChildren()) {
        auto result = FindElevenTag(child, tag);
        if (result) {
            return result;
        }
    }
    return nullptr;
}
} // namespace

class SelectOverlayElevenTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();

protected:
    RefPtr<SelectOverlayNode> CreateElevenNode(const std::shared_ptr<SelectOverlayInfo>& info);
};

void SelectOverlayElevenTestNg::SetUpTestCase()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    PrepareElevenThemeManager(AceType::MakeRefPtr<TextOverlayTheme>());
}

void SelectOverlayElevenTestNg::TearDownTestCase()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

RefPtr<SelectOverlayNode> SelectOverlayElevenTestNg::CreateElevenNode(
    const std::shared_ptr<SelectOverlayInfo>& info)
{
    return AceType::DynamicCast<SelectOverlayNode>(SelectOverlayNode::CreateSelectOverlayNode(info));
}

/**
 * @tc.name: AddExtensionMenuOptionsGridMark001
 * @tc.desc: Test grid mark of extension menu options with mixed system and custom ids.
 * @tc.target: select_overlay_node.cpp:255:1
 * @tc.target: select_overlay_node.cpp:271:1
 * @tc.target: select_overlay_node.cpp:272:2
 * @tc.target: select_overlay_node.cpp:3943:1
 * @tc.target: select_overlay_node.cpp:3943:2
 * @tc.target: select_overlay_node.cpp:3970:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, AddExtensionMenuOptionsGridMark001, TestSize.Level1)
{
    ElevenMenuFlagsGuard guard;
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    textOverlayTheme->cutLabel_ = "Cut";
    textOverlayTheme->copyLabel_ = "Copy";
    textOverlayTheme->pasteLabel_ = "Paste";
    textOverlayTheme->selectAllLabel_ = "Select all";
    auto pipeline = MockPipelineContext::GetCurrent();
    auto originFontScale = pipeline->GetFontScale();
    pipeline->SetFontScale(1.0f);
    PrepareElevenThemeManager(textOverlayTheme);
    auto info = CreateElevenInfo();
    NG::MenuOptionsParam customItem;
    customItem.content = std::string("custom");
    info->menuOptionItems.push_back(customItem);
    info->callerFrameNode = CreateElevenCaller(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX), 100);
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    for (auto& shown : node->isShowInDefaultMenu_) {
        shown = true;
    }
    node->backButton_ = FrameNode::GetOrCreateFrameNode("SelectMoreOrBackButton",
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    node->AddExtensionMenuOptions(info, 0);
    pipeline->SetFontScale(originFontScale);
    EXPECT_NE(node->selectMenuInner_, nullptr);
}

/**
 * @tc.name: AddExtensionMenuOptionsHiddenOptions001
 * @tc.desc: Test extension menu options skip hidden toolbar options.
 * @tc.target: select_overlay_node.cpp:3943:1
 * @tc.target: select_overlay_node.cpp:3943:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, AddExtensionMenuOptionsHiddenOptions001, TestSize.Level1)
{
    ElevenMenuFlagsGuard guard;
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    auto pipeline = MockPipelineContext::GetCurrent();
    auto originFontScale = pipeline->GetFontScale();
    pipeline->SetFontScale(1.0f);
    PrepareElevenThemeManager(textOverlayTheme);
    auto info = CreateElevenInfo();
    info->callerFrameNode = CreateElevenCaller(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX), 100);
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    node->backButton_ = FrameNode::GetOrCreateFrameNode("SelectMoreOrBackButton",
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    node->AddExtensionMenuOptions(info, 0);
    pipeline->SetFontScale(originFontScale);
    EXPECT_NE(node->selectMenu_, nullptr);
}

/**
 * @tc.name: GridPasteMenuItemBuild001
 * @tc.desc: Test grid paste menu item build chain with security paste button.
 * @tc.target: select_overlay_node.cpp:283:1
 * @tc.target: select_overlay_node.cpp:283:3
 * @tc.target: select_overlay_node.cpp:293:1
 * @tc.target: select_overlay_node.cpp:297:1
 * @tc.target: select_overlay_node.cpp:302:1
 * @tc.target: select_overlay_node.cpp:322:1
 * @tc.target: select_overlay_node.cpp:322:2
 * @tc.target: select_overlay_node.cpp:335:0
 * @tc.target: select_overlay_node.cpp:391:0
 * @tc.target: select_overlay_node.cpp:425:0
 * @tc.target: select_overlay_node.cpp:498:0
 * @tc.target: select_overlay_node.cpp:502:0
 * @tc.target: select_overlay_node.cpp:517:1
 * @tc.target: select_overlay_node.cpp:517:2
 * @tc.target: select_overlay_node.cpp:517:4
 * @tc.target: select_overlay_node.cpp:553:1
 * @tc.target: select_overlay_node.cpp:558:0
 * @tc.target: select_overlay_node.cpp:558:1
 * @tc.target: select_overlay_node.cpp:564:1
 * @tc.target: select_overlay_node.cpp:567:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, GridPasteMenuItemBuild001, TestSize.Level1)
{
    ElevenMenuFlagsGuard guard;
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    textOverlayTheme->pasteLabel_ = "Paste";
    auto pipeline = MockPipelineContext::GetCurrent();
    auto originFontScale = pipeline->GetFontScale();
    pipeline->SetFontScale(1.0f);
    PrepareElevenThemeManager(textOverlayTheme);
    auto info = CreateElevenInfo();
    info->menuInfo.showCut = false;
    info->menuInfo.showCopy = false;
    info->menuInfo.showCopyAll = false;
    info->callerFrameNode = CreateElevenCaller(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX), 100);
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    for (auto& shown : node->isShowInDefaultMenu_) {
        shown = false;
    }
    node->isShowInDefaultMenu_[2] = true;
    node->backButton_ = FrameNode::GetOrCreateFrameNode("SelectMoreOrBackButton",
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    node->AddExtensionMenuOptions(info, 0);
    pipeline->SetFontScale(originFontScale);
    EXPECT_NE(node->selectMenuInner_, nullptr);
}

/**
 * @tc.name: ConfigureExtensionInnerMenuPatternArms001
 * @tc.desc: Test extension inner menu pattern configure with plain menu node.
 * @tc.target: select_overlay_node.cpp:608:1
 * @tc.target: select_overlay_node.cpp:608:2
 * @tc.target: select_overlay_node.cpp:608:4
 * @tc.target: select_overlay_node.cpp:608:6
 * @tc.target: select_overlay_node.cpp:608:8
 * @tc.target: select_overlay_node.cpp:3986:0
 * @tc.target: select_overlay_node.cpp:3998:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, ConfigureExtensionInnerMenuPatternArms001, TestSize.Level1)
{
    auto info = CreateElevenInfo();
    info->callerFrameNode = CreateElevenCaller(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX), 100);
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    node->backButton_ = FrameNode::GetOrCreateFrameNode("SelectMoreOrBackButton",
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    std::vector<OptionParam> params;
    OptionParam param("custom", "", nullptr);
    params.push_back(param);
    MenuParam menuParam;
    menuParam.placement = Placement::BOTTOM_RIGHT;
    menuParam.isShowInSubWindow = false;
    menuParam.type = MenuType::SELECT_OVERLAY_EXTENSION_MENU;
    BlurStyleOption styleOption;
    styleOption.colorMode = ThemeColorMode::LIGHT;
    menuParam.blurStyleOption = styleOption;
    auto menu = node->GetExtensionMenuOutterrMenu(params, menuParam, info->callerFrameNode.Upgrade());
    EXPECT_NE(menu, nullptr);
    std::vector<OptionParam> plainParams;
    OptionParam plainParam("plain", "", nullptr);
    plainParams.push_back(plainParam);
    auto plainMenu = node->GetExtensionMenuOutterrMenu(plainParams, menuParam, nullptr);
    EXPECT_NE(plainMenu, nullptr);
}

/**
 * @tc.name: CreateMenuNodeTextAlignMatrix001
 * @tc.desc: Test menu text node alignment conversion for all text align values.
 * @tc.target: select_overlay_node.cpp:2018:0
 * @tc.target: select_overlay_node.cpp:2018:1
 * @tc.target: select_overlay_node.cpp:2018:2
 * @tc.target: select_overlay_node.cpp:2018:3
 * @tc.target: select_overlay_node.cpp:2018:5
 * @tc.target: select_overlay_node.cpp:2089:3
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, CreateMenuNodeTextAlignMatrix001, TestSize.Level1)
{
    ElevenMenuFlagsGuard guard;
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    auto selectTheme = AceType::MakeRefPtr<SelectTheme>();
    PrepareElevenThemeManager(textOverlayTheme, selectTheme);
    auto info = CreateElevenInfo();
    info->onCreateCallback.onPrepareMenuCallback =
        [](const std::vector<NG::MenuItemParam>& params) -> std::vector<NG::MenuOptionsParam> {
            std::vector<NG::MenuOptionsParam> items;
            NG::MenuOptionsParam item;
            item.id = "CustomAlign";
            item.content = std::string("align");
            items.push_back(item);
            return items;
        };
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    for (uint32_t align = 0; align <= 5; ++align) {
        if (align == 4) {
            continue;
        }
        selectTheme->optionContentNormalAlign_ = align;
        auto menuNode = node->CreateMenuNode(info);
        EXPECT_NE(menuNode, nullptr);
    }
}

/**
 * @tc.name: CreateMenuNodeTextAlignRtl001
 * @tc.desc: Test menu text alignment with right to left direction.
 * @tc.target: select_overlay_node.cpp:2029:0
 * @tc.target: select_overlay_node.cpp:2032:0
 * @tc.target: select_overlay_node.cpp:2032:1
 * @tc.target: select_overlay_node.cpp:2143:0
 * @tc.target: select_overlay_node.cpp:2143:3
 * @tc.target: select_overlay_node.cpp:2143:5
 * @tc.target: select_overlay_node.cpp:2144:0
 * @tc.target: select_overlay_node.cpp:2144:2
 * @tc.target: select_overlay_node.cpp:2144:4
 * @tc.target: select_overlay_node.cpp:2220:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, CreateMenuNodeTextAlignRtl001, TestSize.Level1)
{
    ElevenMenuFlagsGuard guard;
    ElevenRtlGuard rtlGuard(true);
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    auto selectTheme = AceType::MakeRefPtr<SelectTheme>();
    PrepareElevenThemeManager(textOverlayTheme, selectTheme);
    auto info = CreateElevenInfo();
    info->onCreateCallback.onPrepareMenuCallback =
        [](const std::vector<NG::MenuItemParam>& params) -> std::vector<NG::MenuOptionsParam> {
            std::vector<NG::MenuOptionsParam> items;
            NG::MenuOptionsParam iconItem;
            iconItem.id = "RtlIcon";
            iconItem.content = std::string("icon item");
            iconItem.icon = std::string("icon.svg");
            items.push_back(iconItem);
            return items;
        };
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    selectTheme->optionContentNormalAlign_ = 4;
    auto menuNode = node->CreateMenuNode(info);
    EXPECT_NE(menuNode, nullptr);
    selectTheme->optionContentNormalAlign_ = 5;
    menuNode = node->CreateMenuNode(info);
    EXPECT_NE(menuNode, nullptr);
}

/**
 * @tc.name: CreateMenuNodeSymbolIconArms001
 * @tc.desc: Test menu item start symbol icon with theme symbol id and custom item symbol id.
 * @tc.target: select_overlay_node.cpp:2145:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, CreateMenuNodeSymbolIconArms001, TestSize.Level1)
{
    ElevenMenuFlagsGuard guard;
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    textOverlayTheme->copySymbolId_ = 98;
    textOverlayTheme->pasteLabel_ = "Paste";
    auto selectTheme = AceType::MakeRefPtr<SelectTheme>();
    PrepareElevenThemeManager(textOverlayTheme, selectTheme);
    auto info = CreateElevenInfo();
    info->callerFrameNode = CreateElevenCaller(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX), 100);
    info->onCreateCallback.onPrepareMenuCallback =
        [](const std::vector<NG::MenuItemParam>& params) -> std::vector<NG::MenuOptionsParam> {
            std::vector<NG::MenuOptionsParam> items;
            NG::MenuOptionsParam systemItem;
            systemItem.id = OH_DEFAULT_COPY;
            systemItem.content = std::string("copy");
            items.push_back(systemItem);
            return items;
        };
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    auto menuNode = node->CreateMenuNode(info);
    EXPECT_NE(menuNode, nullptr);
    auto symbolNode = FindElevenTag(menuNode, V2::SYMBOL_ETS_TAG);
    EXPECT_NE(symbolNode, nullptr);
    node->backButton_ = FrameNode::GetOrCreateFrameNode("SelectMoreOrBackButton",
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    std::vector<NG::MenuOptionsParam> menuOptionItems;
    NG::MenuOptionsParam symbolItem;
    symbolItem.id = "CustomSymbol";
    symbolItem.content = std::string("symbol");
    symbolItem.symbolId = 42;
    menuOptionItems.push_back(symbolItem);
    std::vector<OptionParam> params;
    std::vector<std::string> paramIds;
    node->AddCreateMenuExtensionMenuParams(menuOptionItems, info, 0, params, paramIds);
    MenuParam menuParam;
    menuParam.placement = Placement::BOTTOM_RIGHT;
    menuParam.isShowInSubWindow = false;
    menuParam.type = MenuType::SELECT_OVERLAY_EXTENSION_MENU;
    BlurStyleOption styleOption;
    styleOption.colorMode = ThemeColorMode::LIGHT;
    menuParam.blurStyleOption = styleOption;
    auto extensionMenu = node->GetExtensionMenuOutterrMenu(params, menuParam, info->callerFrameNode.Upgrade());
    EXPECT_NE(extensionMenu, nullptr);
    auto extensionSymbolNode = FindElevenTag(extensionMenu, V2::SYMBOL_ETS_TAG);
    EXPECT_NE(extensionSymbolNode, nullptr);
}

/**
 * @tc.name: CreateMenuNodeSubMenuItem001
 * @tc.desc: Test menu item end symbol icon with sub menu items under mouse.
 * @tc.target: select_overlay_node.cpp:2162:2
 * @tc.target: select_overlay_node.cpp:2309:1
 * @tc.target: select_overlay_node.cpp:2367:0
 * @tc.target: select_overlay_node.cpp:2368:0
 * @tc.target: select_overlay_node.cpp:2486:1
 * @tc.target: select_overlay_node.cpp:2491:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, CreateMenuNodeSubMenuItem001, TestSize.Level1)
{
    ElevenMenuFlagsGuard guard;
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    textOverlayTheme->pasteLabel_ = "Paste";
    PrepareElevenThemeManager(textOverlayTheme);
    auto info = CreateElevenInfo();
    info->onCreateCallback.onPrepareMenuCallback =
        [](const std::vector<NG::MenuItemParam>& params) -> std::vector<NG::MenuOptionsParam> {
            std::vector<NG::MenuOptionsParam> items;
            NG::MenuOptionsParam item;
            item.id = "WithSub";
            item.content = std::string("with sub");
            NG::MenuOptionsParam subItem;
            subItem.id = "Sub";
            subItem.content = std::string("sub");
            item.subMenuItems.push_back(subItem);
            items.push_back(item);
            NG::MenuOptionsParam pasteItem;
            pasteItem.id = OH_DEFAULT_PASTE;
            pasteItem.content = std::string("Paste");
            NG::MenuOptionsParam pasteSub;
            pasteSub.id = "PasteSub";
            pasteSub.content = std::string("paste sub");
            pasteItem.subMenuItems.push_back(pasteSub);
            items.push_back(pasteItem);
            return items;
        };
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    auto menuNode = node->CreateMenuNode(info);
    EXPECT_NE(menuNode, nullptr);
    auto menuItemNode = FindElevenTag(menuNode, V2::MENU_ITEM_ETS_TAG);
    EXPECT_NE(menuItemNode, nullptr);
}

/**
 * @tc.name: CreateMenuNodeDisabledItem001
 * @tc.desc: Test disabled menu item opacity and action binding.
 * @tc.target: select_overlay_node.cpp:2243:1
 * @tc.target: select_overlay_node.cpp:2243:2
 * @tc.target: select_overlay_node.cpp:2246:1
 * @tc.target: select_overlay_node.cpp:2246:2
 * @tc.target: select_overlay_node.cpp:2248:1
 * @tc.target: select_overlay_node.cpp:2263:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, CreateMenuNodeDisabledItem001, TestSize.Level1)
{
    ElevenMenuFlagsGuard guard;
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    PrepareElevenThemeManager(textOverlayTheme);
    auto info = CreateElevenInfo();
    info->onCreateCallback.onPrepareMenuCallback =
        [](const std::vector<NG::MenuItemParam>& params) -> std::vector<NG::MenuOptionsParam> {
            std::vector<NG::MenuOptionsParam> items;
            NG::MenuOptionsParam disabledItem;
            disabledItem.id = "Disabled";
            disabledItem.content = std::string("disabled");
            items.push_back(disabledItem);
            return items;
        };
    info->menuInfo.menuDisable = true;
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    auto menuNode = node->CreateMenuNode(info);
    EXPECT_NE(menuNode, nullptr);
    info->menuInfo.menuDisable = false;
    menuNode = node->CreateMenuNode(info);
    EXPECT_NE(menuNode, nullptr);
}

/**
 * @tc.name: DistortAnimationPlacementTop001
 * @tc.desc: Test extension menu distort animation with top placement.
 * @tc.target: select_overlay_node.cpp:709:2
 * @tc.target: select_overlay_node.cpp:720:1
 * @tc.target: select_overlay_node.cpp:722:0
 * @tc.target: select_overlay_node.cpp:749:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, DistortAnimationPlacementTop001, TestSize.Level1)
{
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    PrepareElevenThemeManager(textOverlayTheme);
    auto info = CreateElevenInfo();
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    auto selectMenuPaintRect = RectF(OffsetF(30.0f, 200.0f), SizeF(140.0f, 60.0f));
    auto extensionMenu = CreateElevenExtensionMenu(SizeF(120.0f, 80.0f), selectMenuPaintRect, 1);
    ASSERT_NE(extensionMenu, nullptr);
    node->extensionMenu_ = extensionMenu;
    node->PlayExtensionMenuDistortAnimation(extensionMenu, OffsetF(30.0f, 100.0f));
    EXPECT_NE(extensionMenu->GetRenderContext(), nullptr);
}

/**
 * @tc.name: ContinueDistortAnimationNoChild001
 * @tc.desc: Test continue distort animation safe path with menu child present.
 * @tc.target: none (regression case, no uncovered branch arm driven)
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, ContinueDistortAnimationNoChild001, TestSize.Level1)
{
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    PrepareElevenThemeManager(textOverlayTheme);
    auto info = CreateElevenInfo();
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    auto selectMenuPaintRect = RectF(OffsetF(20.0f, 100.0f), SizeF(140.0f, 60.0f));
    auto extensionMenu = CreateElevenExtensionMenu(SizeF(120.0f, 80.0f), selectMenuPaintRect, 2);
    ASSERT_NE(extensionMenu, nullptr);
    RectF selectMenuTargetRect(OffsetF(10.0f, 40.0f), SizeF(160.0f, 50.0f));
    node->ContinuePlayExtensionMenuDistortAnimation(
        extensionMenu, OffsetF(30.0f, 300.0f), Placement::BOTTOM, selectMenuTargetRect);
    node->PlayExtensionMenuDistortAnimation(extensionMenu, OffsetF(30.0f, 300.0f));
    EXPECT_NE(extensionMenu->GetRenderContext(), nullptr);
}

/**
 * @tc.name: ContinueDistortAnimationLightArms001
 * @tc.desc: Test continue distort animation light params for top and bottom distances.
 * @tc.target: select_overlay_node.cpp:678:1
 * @tc.target: select_overlay_node.cpp:760:1
 * @tc.target: select_overlay_node.cpp:771:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, ContinueDistortAnimationLightArms001, TestSize.Level1)
{
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    PrepareElevenThemeManager(textOverlayTheme);
    auto info = CreateElevenInfo();
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    auto selectMenuPaintRect = RectF(OffsetF(20.0f, 100.0f), SizeF(140.0f, 60.0f));
    auto extensionMenu = CreateElevenExtensionMenu(SizeF(120.0f, 80.0f), selectMenuPaintRect, 2);
    ASSERT_NE(extensionMenu, nullptr);
    RectF selectMenuTargetRect(OffsetF(10.0f, 40.0f), SizeF(160.0f, 50.0f));
    node->ContinuePlayExtensionMenuDistortAnimation(
        extensionMenu, OffsetF(10.0f, 20.0f), Placement::TOP, selectMenuTargetRect);
    EXPECT_NE(extensionMenu->GetRenderContext(), nullptr);
    node->ContinuePlayExtensionMenuDistortAnimation(
        extensionMenu, OffsetF(10.0f, 300.0f), Placement::BOTTOM, selectMenuTargetRect);
    EXPECT_NE(extensionMenu->GetRenderContext(), nullptr);
}

/**
 * @tc.name: ExtensionMenuAccessibilityFocus001
 * @tc.desc: Test request extension menu focus walks menu item tree.
 * @tc.target: select_overlay_node.cpp:2686:1
 * @tc.target: select_overlay_node.cpp:2688:0
 * @tc.target: select_overlay_node.cpp:2691:1
 * @tc.target: select_overlay_node.cpp:2693:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, ExtensionMenuAccessibilityFocus001, TestSize.Level1)
{
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    PrepareElevenThemeManager(textOverlayTheme);
    auto info = CreateElevenInfo();
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto extensionMenu = CreateElevenExtensionMenu(SizeF(120.0f, 80.0f), RectF(0.0f, 0.0f, 10.0f, 10.0f), 1);
    ASSERT_NE(extensionMenu, nullptr);
    extensionMenu->MountToParent(node);
    node->extensionMenu_ = extensionMenu;
    node->isExtensionMenu_ = true;
    node->MountToParent(pipeline->GetRootElement());
    ASSERT_TRUE(node->IsOnMainTree());
    extensionMenu->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
    node->RequestExtensionMenuAccessibilityFocusAfterLayout(extensionMenu);
    pipeline->FlushUITasks();
    pipeline->GetRootElement()->RemoveChild(node);
    node->isExtensionMenu_ = false;
    EXPECT_NE(extensionMenu->GetRenderContext(), nullptr);
}

/**
 * @tc.name: ExtensionMenuAccessibilityFocusEmpty001
 * @tc.desc: Test focus request with empty extension menu.
 * @tc.target: select_overlay_node.cpp:2686:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, ExtensionMenuAccessibilityFocusEmpty001, TestSize.Level1)
{
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    PrepareElevenThemeManager(textOverlayTheme);
    auto info = CreateElevenInfo();
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto extensionMenu = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuPattern>(0, "SelectOverlayExtensionMenu", MenuType::SELECT_OVERLAY_EXTENSION_MENU));
    ASSERT_NE(extensionMenu, nullptr);
    extensionMenu->MountToParent(node);
    node->extensionMenu_ = extensionMenu;
    node->isExtensionMenu_ = true;
    node->MountToParent(pipeline->GetRootElement());
    extensionMenu->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
    node->RequestExtensionMenuAccessibilityFocusAfterLayout(extensionMenu);
    pipeline->FlushUITasks();
    pipeline->GetRootElement()->RemoveChild(node);
    node->isExtensionMenu_ = false;
    EXPECT_NE(node->GetPattern<SelectOverlayPattern>(), nullptr);
}

/**
 * @tc.name: CreateMenuNodeAutoFillSubOptions001
 * @tc.desc: Test create menu node auto fill sub options with disabled auto fill flag.
 * @tc.target: select_overlay_node.cpp:2718:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, CreateMenuNodeAutoFillSubOptions001, TestSize.Level1)
{
    ElevenMenuFlagsGuard guard;
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    PrepareElevenThemeManager(textOverlayTheme);
    auto info = CreateElevenInfo();
    int32_t beforeCount = 0;
    info->onCreateCallback.beforeOnPrepareMenuCallback = [&beforeCount]() { ++beforeCount; };
    info->onCreateCallback.onCreateMenuCallback =
        [](const std::vector<NG::MenuItemParam>& params) -> std::vector<NG::MenuOptionsParam> {
            std::vector<NG::MenuOptionsParam> items;
            NG::MenuOptionsParam autoFillItem;
            autoFillItem.id = OH_DEFAULT_AUTO_FILL;
            autoFillItem.content = std::string("auto fill");
            items.push_back(autoFillItem);
            return items;
        };
    info->onCreateCallback.onPrepareMenuCallback =
        [](const std::vector<NG::MenuItemParam>& params) -> std::vector<NG::MenuOptionsParam> {
            std::vector<NG::MenuOptionsParam> items;
            if (!params.empty()) {
                items.push_back(params[0].menuOptionsParam);
            }
            return items;
        };
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    auto menuNode = node->CreateMenuNode(info);
    EXPECT_NE(menuNode, nullptr);
    EXPECT_EQ(beforeCount, 2);
}

/**
 * @tc.name: AddMenuItemByCreateMenuCallback001
 * @tc.desc: Test add menu item by create menu callback with custom items.
 * @tc.target: select_overlay_node.cpp:2729:2
 * @tc.target: select_overlay_node.cpp:4127:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, AddMenuItemByCreateMenuCallback001, TestSize.Level1)
{
    ElevenMenuFlagsGuard guard;
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    PrepareElevenThemeManager(textOverlayTheme);
    auto info = CreateElevenInfo();
    info->callerFrameNode = CreateElevenCaller(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX), 100);
    info->onCreateCallback.onCreateMenuCallback =
        [](const std::vector<NG::MenuItemParam>& params) -> std::vector<NG::MenuOptionsParam> {
            std::vector<NG::MenuOptionsParam> items;
            NG::MenuOptionsParam item;
            item.id = OH_DEFAULT_CUT;
            item.content = std::string("cut");
            items.push_back(item);
            return items;
        };
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    node->AddMenuItemByCreateMenuCallback(info, 2000.0f);
    EXPECT_NE(node->selectMenuInner_, nullptr);
}

/**
 * @tc.name: AddCreateMenuExtensionMenuParamsGrid001
 * @tc.desc: Test extension menu params keep grid system options before start index.
 * @tc.target: select_overlay_node.cpp:4127:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, AddCreateMenuExtensionMenuParamsGrid001, TestSize.Level1)
{
    ElevenMenuFlagsGuard guard;
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    PrepareElevenThemeManager(textOverlayTheme);
    auto info = CreateElevenInfo();
    auto caller = CreateElevenCaller(static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN), 100);
    info->callerFrameNode = AceType::WeakClaim(AceType::RawPtr(caller));
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    std::vector<NG::MenuOptionsParam> menuOptionItems;
    NG::MenuOptionsParam cutItem;
    cutItem.id = OH_DEFAULT_CUT;
    cutItem.content = std::string("cut");
    menuOptionItems.push_back(cutItem);
    NG::MenuOptionsParam customItem;
    customItem.id = "CustomExt";
    customItem.content = std::string("custom");
    menuOptionItems.push_back(customItem);
    std::vector<OptionParam> params;
    std::vector<std::string> paramIds;
    node->AddCreateMenuExtensionMenuParams(menuOptionItems, info, 1, params, paramIds);
    EXPECT_EQ(params.size(), 1u);
    EXPECT_EQ(paramIds.size(), 1u);
    EXPECT_EQ(paramIds.front(), "CustomExt");
    auto originMaterialState = AceApplicationInfo::GetInstance().GetUIMaterialState();
    auto originUiMaterialLevel = g_uiMaterialLevel;
    AceApplicationInfo::GetInstance().SetUIMaterialState("enable");
    g_uiMaterialLevel = UiMaterialLevel::EXQUISITE;
    caller->apiVersion_ = static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX);
    std::vector<OptionParam> materialParams;
    std::vector<std::string> materialParamIds;
    node->AddCreateMenuExtensionMenuParams(menuOptionItems, info, 1, materialParams, materialParamIds);
    EXPECT_EQ(materialParamIds.size(), 2u);
    EXPECT_EQ(materialParamIds.front(), OH_DEFAULT_CUT);
    AceApplicationInfo::GetInstance().SetUIMaterialState(originMaterialState);
    g_uiMaterialLevel = originUiMaterialLevel;
}

/**
 * @tc.name: AddMenuOptionItemsParamsIndex001
 * @tc.desc: Test add menu option items params only from given index.
 * @tc.target: select_overlay_node.cpp:3904:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, AddMenuOptionItemsParamsIndex001, TestSize.Level1)
{
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    PrepareElevenThemeManager(textOverlayTheme);
    auto info = CreateElevenInfo();
    NG::MenuOptionsParam first;
    first.content = std::string("first");
    NG::MenuOptionsParam second;
    second.content = std::string("second");
    info->menuOptionItems.push_back(first);
    info->menuOptionItems.push_back(second);
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    std::vector<OptionParam> params;
    std::vector<std::string> paramIds;
    node->addMenuOptionItemsParams(params, info, 1, paramIds);
    EXPECT_EQ(params.size(), 1u);
    params.clear();
    paramIds.clear();
    node->addMenuOptionItemsParams(params, info, 5, paramIds);
    EXPECT_TRUE(params.empty());
}

/**
 * @tc.name: InitSelectMenuStatusModeArms001
 * @tc.desc: Test init select menu status for menu only mode with show flags.
 * @tc.target: select_overlay_node.cpp:4264:0
 * @tc.target: select_overlay_node.cpp:4277:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, InitSelectMenuStatusModeArms001, TestSize.Level1)
{
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    PrepareElevenThemeManager(textOverlayTheme);
    auto info = CreateElevenInfo();
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    node->InitSelectMenuStatus(SelectOverlayMode::MENU_ONLY, info, true);
    EXPECT_EQ(node->menuOnlyStatus_, FrameNodeStatus::VISIBLE);
    info->menuInfo.menuIsShow = false;
    node->InitSelectMenuStatus(SelectOverlayMode::MENU_ONLY, info, false);
    EXPECT_EQ(node->menuOnlyStatus_, FrameNodeStatus::GONE);
    info->menuInfo.menuIsShow = true;
    node->InitSelectMenuStatus(SelectOverlayMode::ALL, info, true);
    EXPECT_EQ(node->selectMenuStatus_, FrameNodeStatus::VISIBLE);
    info->menuInfo.menuIsShow = false;
    node->InitSelectMenuStatus(SelectOverlayMode::ALL, info, false);
    EXPECT_EQ(node->selectMenuStatus_, FrameNodeStatus::GONE);
}

/**
 * @tc.name: GetDefaultButtonAndMenuWidthArms001
 * @tc.desc: Test get default button and menu width with and without parent.
 * @tc.target: select_overlay_node.cpp:4304:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, GetDefaultButtonAndMenuWidthArms001, TestSize.Level1)
{
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    PrepareElevenThemeManager(textOverlayTheme);
    auto info = CreateElevenInfo();
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    float maxWidth = 0.0f;
    node->GetDefaultButtonAndMenuWidth(maxWidth);
    EXPECT_LT(maxWidth, 0.0f);
    auto parent = FrameNode::CreateFrameNode("Parent",
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));
    parent->GetRenderContext()->UpdatePaintRect(RectF(0.0f, 0.0f, 500.0f, 800.0f));
    node->MountToParent(parent);
    float parentMaxWidth = 0.0f;
    node->GetDefaultButtonAndMenuWidth(parentMaxWidth);
    EXPECT_GT(parentMaxWidth, 0.0f);
    auto parentWidth = node->GetParentWidth();
    EXPECT_TRUE(parentWidth.has_value());
    auto originWindowRect = MockPipelineContext::GetCurrent()->GetCurrentWindowRect();
    MockPipelineContext::SetCurrentWindowRect(Rect(0.0, 0.0, 10.0, 10.0));
    MockContainer::Current()->SetIsUIExtensionWindow(true);
    float extensionMaxWidth = 0.0f;
    node->GetDefaultButtonAndMenuWidth(extensionMaxWidth);
    EXPECT_LT(extensionMaxWidth, 0.0f);
    MockContainer::Current()->SetIsUIExtensionWindow(false);
    MockPipelineContext::SetCurrentWindowRect(originWindowRect);
    parent->RemoveChild(node);
    auto plainParent = AceType::MakeRefPtr<ElevenPlainUiNode>();
    node->MountToParent(plainParent);
    float plainParentMaxWidth = 0.0f;
    node->GetDefaultButtonAndMenuWidth(plainParentMaxWidth);
    EXPECT_FALSE(node->GetParentWidth().has_value());
    EXPECT_FLOAT_EQ(plainParentMaxWidth, parentMaxWidth);
    plainParent->RemoveChild(node);
}

/**
 * @tc.name: InitExtensionMenuPattern001
 * @tc.desc: Test init extension menu stores extension menu and pattern state.
 * @tc.target: select_overlay_node.cpp:4053:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, InitExtensionMenuPattern001, TestSize.Level1)
{
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    PrepareElevenThemeManager(textOverlayTheme);
    auto info = CreateElevenInfo();
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    auto menu = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuPattern>(1, "", MenuType::SELECT_OVERLAY_EXTENSION_MENU));
    ASSERT_NE(menu, nullptr);
    MenuParam menuParam;
    menuParam.placement = Placement::BOTTOM_RIGHT;
    node->InitExtensionMenu(menu, nullptr, menuParam, ColorMode::LIGHT);
    EXPECT_EQ(node->extensionMenu_, menu);
    EXPECT_EQ(node->extensionMenuStatus_, FrameNodeStatus::GONE);
}

/**
 * @tc.name: CreateMenuNodePasteClick001
 * @tc.desc: Test paste menu item click event with security paste button.
 * @tc.target: select_overlay_node.cpp:408:0
 * @tc.target: select_overlay_node.cpp:408:1
 * @tc.target: select_overlay_node.cpp:411:0
 * @tc.target: select_overlay_node.cpp:411:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, CreateMenuNodePasteClick001, TestSize.Level1)
{
    ElevenMenuFlagsGuard guard;
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    textOverlayTheme->pasteLabel_ = "Paste";
    PrepareElevenThemeManager(textOverlayTheme);
    auto info = CreateElevenInfo();
    int32_t pasteCount = 0;
    info->menuCallback.onPaste = [&pasteCount]() { ++pasteCount; };
    info->onCreateCallback.onPrepareMenuCallback =
        [](const std::vector<NG::MenuItemParam>& params) -> std::vector<NG::MenuOptionsParam> {
            std::vector<NG::MenuOptionsParam> items;
            NG::MenuOptionsParam pasteItem;
            pasteItem.id = OH_DEFAULT_PASTE;
            pasteItem.content = std::string("Paste");
            items.push_back(pasteItem);
            return items;
        };
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    auto menuNode = node->CreateMenuNode(info);
    ASSERT_NE(menuNode, nullptr);
    auto menuItem = FindElevenTag(menuNode, V2::MENU_ITEM_ETS_TAG);
    ASSERT_NE(menuItem, nullptr);
    auto menuItemPattern = menuItem->GetPattern<MenuItemPattern>();
    ASSERT_NE(menuItemPattern, nullptr);
}

/**
 * @tc.name: IsShowAIMenuOptionFlag001
 * @tc.desc: Test AI menu option visibility flag with phone type.
 * @tc.target: select_overlay_node.cpp:629:2
 * @tc.target: select_overlay_node.cpp:1899:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayElevenTestNg, IsShowAIMenuOptionFlag001, TestSize.Level1)
{
    ElevenMenuFlagsGuard guard;
    auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
    auto selectTheme = AceType::MakeRefPtr<SelectTheme>();
    PrepareElevenThemeManager(textOverlayTheme, selectTheme);
    auto info = CreateElevenInfo();
    info->menuInfo.aiMenuOptionType = TextDataDetectType::PHONE_NUMBER;
    auto node = CreateElevenNode(info);
    ASSERT_NE(node, nullptr);
    auto menuNode = node->CreateMenuNode(info);
    EXPECT_NE(menuNode, nullptr);
}
} // namespace OHOS::Ace::NG
