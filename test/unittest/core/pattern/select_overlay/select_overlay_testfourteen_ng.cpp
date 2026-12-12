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
#include "base/json/json_util.h"
#include "base/memory/referenced.h"
#include "base/utils/system_properties.h"
#include "core/common/ace_application_info.h"
#include "core/components/select/select_theme.h"
#include "core/components/text_overlay/text_overlay_theme.h"
#include "core/components/theme/icon_theme.h"
#include "core/components/theme/shadow_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/menu/menu_pattern.h"
#include "core/components_ng/pattern/menu/menu_theme.h"
#include "core/components_ng/pattern/security_component/security_component_common.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_animation_utils.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_modifier.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_node.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const RectF FOURTEEN_FIRST_HANDLE(0, 0, 10, 10);
const RectF FOURTEEN_SECOND_HANDLE(10, 10, 10, 10);

RefPtr<MockThemeManager> PrepareFourteenThemeManager(const RefPtr<TextOverlayTheme>& textOverlayTheme)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto getTheme = [textOverlayTheme](ThemeType type) -> RefPtr<Theme> {
        if (type == TextOverlayTheme::TypeId()) {
            return textOverlayTheme;
        }
        if (type == SelectTheme::TypeId()) {
            return AceType::MakeRefPtr<SelectTheme>();
        }
        if (type == ShadowTheme::TypeId()) {
            return AceType::MakeRefPtr<ShadowTheme>();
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

class FourteenMaterialGuard {
public:
    explicit FourteenMaterialGuard(UiMaterialLevel level = UiMaterialLevel::EXQUISITE)
    {
        originMaterialState_ = AceApplicationInfo::GetInstance().GetUIMaterialState();
        originUiMaterialLevel_ = g_uiMaterialLevel;
        originApiVersion_ = MockContainer::Current()->GetApiTargetVersion();
        originMinPlatformVersion_ = MockPipelineContext::GetCurrent()->GetMinPlatformVersion();
        AceApplicationInfo::GetInstance().SetUIMaterialState("enable");
        g_uiMaterialLevel = level;
        MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
        MockPipelineContext::GetCurrent()->SetMinPlatformVersion(
            static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    }

    ~FourteenMaterialGuard()
    {
        AceApplicationInfo::GetInstance().SetUIMaterialState(originMaterialState_);
        g_uiMaterialLevel = originUiMaterialLevel_;
        MockContainer::Current()->SetApiTargetVersion(originApiVersion_);
        MockPipelineContext::GetCurrent()->SetMinPlatformVersion(originMinPlatformVersion_);
    }

private:
    std::string originMaterialState_;
    UiMaterialLevel originUiMaterialLevel_;
    int32_t originApiVersion_;
    int32_t originMinPlatformVersion_;
};

class FourteenFontScaleGuard {
public:
    explicit FourteenFontScaleGuard(float fontScale)
    {
        originFontScale_ = MockPipelineContext::GetCurrent()->GetFontScale();
        originFontScaleMember_ = MockPipelineContext::GetCurrent()->fontScale_;
        ON_CALL(*MockPipelineContext::GetCurrent(), GetFontScale()).WillByDefault(Return(fontScale));
        MockPipelineContext::GetCurrent()->SetFontScale(fontScale);
    }

    ~FourteenFontScaleGuard()
    {
        ON_CALL(*MockPipelineContext::GetCurrent(), GetFontScale()).WillByDefault(Return(originFontScale_));
        MockPipelineContext::GetCurrent()->SetFontScale(originFontScaleMember_);
    }

private:
    float originFontScale_;
    float originFontScaleMember_;
};

std::shared_ptr<SelectOverlayInfo> CreateFourteenInfo()
{
    auto info = std::make_shared<SelectOverlayInfo>();
    info->firstHandle.paintRect = FOURTEEN_FIRST_HANDLE;
    info->firstHandle.isShow = true;
    info->secondHandle.paintRect = FOURTEEN_SECOND_HANDLE;
    info->secondHandle.isShow = true;
    info->isSingleHandle = false;
    info->menuInfo.menuIsShow = true;
    info->menuInfo.showCut = true;
    info->menuInfo.showCopy = true;
    info->menuInfo.showPaste = true;
    info->menuInfo.showCopyAll = true;
    return info;
}

RefPtr<FrameNode> CreateFourteenCaller()
{
    auto caller = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));
    caller->apiVersion_ = static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX);
    caller->themeScopeId_ = 100;
    return caller;
}

RefPtr<FrameNode> CreateFourteenButton(const std::string& tag, bool withTextChild)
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

RefPtr<FrameNode> FindFourteenTag(const RefPtr<UINode>& node, const std::string& tag)
{
    auto frameNode = AceType::DynamicCast<FrameNode>(node);
    if (frameNode && frameNode->GetTag() == tag) {
        return frameNode;
    }
    for (const auto& child : node->GetChildren()) {
        auto result = FindFourteenTag(child, tag);
        if (result) {
            return result;
        }
    }
    return nullptr;
}

RefPtr<MenuPattern> FindFourteenInnerMenuPattern(const RefPtr<UINode>& node)
{
    auto frameNode = AceType::DynamicCast<FrameNode>(node);
    if (frameNode) {
        auto menuPattern = frameNode->GetPattern<MenuPattern>();
        if (menuPattern && menuPattern->gridMenuPasteItemBuilder_.has_value()) {
            return menuPattern;
        }
    }
    for (const auto& child : node->GetChildren()) {
        auto result = FindFourteenInnerMenuPattern(child);
        if (result) {
            return result;
        }
    }
    return nullptr;
}

void InvokeFourteenUserClick(const RefPtr<FrameNode>& node)
{
    auto gestureEventHub = node->GetOrCreateGestureEventHub();
    GestureEvent gestureEvent;
    if (gestureEventHub->clickEventActuator_ && gestureEventHub->clickEventActuator_->userCallback_) {
        gestureEventHub->clickEventActuator_->userCallback_->callback_(gestureEvent);
    }
}

void InvokeFourteenDropClick(const RefPtr<FrameNode>& node)
{
    auto gestureEventHub = node->GetOrCreateGestureEventHub();
    GestureEvent gestureEvent;
    auto secEvent = JsonUtil::CreateSharedPtrJson(true);
    secEvent->Put("handleRes", static_cast<int32_t>(SecurityComponentHandleResult::DROP_CLICK));
    gestureEvent.SetSecCompHandleEvent(secEvent);
    if (gestureEventHub->clickEventActuator_ && gestureEventHub->clickEventActuator_->userCallback_) {
        gestureEventHub->clickEventActuator_->userCallback_->callback_(gestureEvent);
    }
}

void PrepareFourteenAnimationNode(const RefPtr<SelectOverlayNode>& node)
{
    node->extensionMenu_ = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuPattern>(0, "FourteenExtensionMenu", MenuType::SELECT_OVERLAY_EXTENSION_MENU));
    node->backButton_ = FrameNode::GetOrCreateFrameNode("SelectMoreOrBackButton",
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    pattern->selectOverlayModifier_ = AceType::MakeRefPtr<SelectOverlayModifier>(
        pattern->defaultMenuEndOffset_, false, AceType::WeakClaim(AceType::RawPtr(pattern)));
}
} // namespace

class SelectOverlayFourteenTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();

protected:
    RefPtr<SelectOverlayNode> CreateNode(const std::shared_ptr<SelectOverlayInfo>& info);
};

void SelectOverlayFourteenTestNg::SetUpTestCase()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    PrepareFourteenThemeManager(AceType::MakeRefPtr<TextOverlayTheme>());
}

void SelectOverlayFourteenTestNg::TearDownTestCase()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

RefPtr<SelectOverlayNode> SelectOverlayFourteenTestNg::CreateNode(
    const std::shared_ptr<SelectOverlayInfo>& info)
{
    return AceType::DynamicCast<SelectOverlayNode>(SelectOverlayNode::CreateSelectOverlayNode(info));
}

/**
 * @tc.name: GetRightClickMenuWrapperNewMaterial001
 * @tc.desc: Test create menu node with new material enabled and caller attached.
 * @tc.target: select_overlay_node.cpp:2640:1
 * @tc.target: select_overlay_node.cpp:2657:0
 * @tc.target: select_overlay_node.cpp:2657:2
 * @tc.target: select_overlay_node.cpp:2657:4
 * @tc.target: select_overlay_node.cpp:2657:6
 * @tc.target: select_overlay_node.cpp:2657:8
 * @tc.target: select_overlay_node.cpp:2657:10
 * @tc.target: select_overlay_node.cpp:2657:12
 * @tc.target: select_overlay_node.cpp:2657:14
 * @tc.target: select_overlay_node.cpp:2657:16
 * @tc.target: select_overlay_node.cpp:2657:18
 * @tc.target: select_overlay_node.cpp:2657:20
 * @tc.target: select_overlay_node.cpp:2657:22
 * @tc.target: select_overlay_node.cpp:2657:24
 * @tc.target: select_overlay_node.cpp:2657:26
 * @tc.target: select_overlay_node.cpp:2657:28
 * @tc.target: select_overlay_node.cpp:2657:30
 * @tc.target: select_overlay_node.cpp:2657:32
 * @tc.target: select_overlay_node.cpp:2657:34
 * @tc.target: select_overlay_node.cpp:2657:36
 * @tc.target: select_overlay_node.cpp:2657:38
 * @tc.target: select_overlay_node.cpp:2657:40
 * @tc.target: select_overlay_node.cpp:2657:42
 * @tc.target: select_overlay_node.cpp:2657:44
 * @tc.target: select_overlay_node.cpp:2657:46
 * @tc.target: select_overlay_node.cpp:2657:48
 * @tc.target: select_overlay_node.cpp:2657:50
 * @tc.target: select_overlay_node.cpp:2657:52
 * @tc.target: select_overlay_node.cpp:2657:54
 * @tc.target: select_overlay_node.cpp:2657:56
 * @tc.target: select_overlay_node.cpp:2657:58
 * @tc.target: select_overlay_node.cpp:2657:60
 * @tc.target: select_overlay_node.cpp:2657:62
 * @tc.target: select_overlay_node.cpp:2657:64
 * @tc.target: select_overlay_node.cpp:2657:66
 * @tc.target: select_overlay_node.cpp:2657:68
 * @tc.target: select_overlay_node.cpp:2657:70
 * @tc.target: select_overlay_node.cpp:2657:72
 * @tc.target: select_overlay_node.cpp:2657:74
 * @tc.target: select_overlay_node.cpp:2657:76
 * @tc.target: select_overlay_node.cpp:2657:78
 * @tc.target: select_overlay_node.cpp:2657:80
 * @tc.target: select_overlay_node.cpp:2660:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFourteenTestNg, GetRightClickMenuWrapperNewMaterial001, TestSize.Level1)
{
    FourteenMaterialGuard guard;
    auto info = CreateFourteenInfo();
    auto caller = CreateFourteenCaller();
    info->callerFrameNode = AceType::WeakClaim(AceType::RawPtr(caller));
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    auto menuNode = node->CreateMenuNode(info);
    EXPECT_NE(menuNode, nullptr);
}

/**
 * @tc.name: MoreOrBackAnimationDispatchMatrix001
 * @tc.desc: Test more or back animation dispatch with isMore and extension menu matrix.
 * @tc.target: select_overlay_node.cpp:3032:2
 * @tc.target: select_overlay_node.cpp:3038:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFourteenTestNg, MoreOrBackAnimationDispatchMatrix001, TestSize.Level1)
{
    auto info = CreateFourteenInfo();
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    PrepareFourteenAnimationNode(node);
    node->isExtensionMenu_ = true;
    node->MoreOrBackAnimation(true, false);
    EXPECT_TRUE(node->isExtensionMenu_);
    node->isExtensionMenu_ = false;
    node->MoreOrBackAnimation(true, false);
    EXPECT_TRUE(node->isDoingAnimation_);
}

/**
 * @tc.name: MoreOrBackAnimationLegacy001
 * @tc.desc: Test legacy more and back animation with default material state.
 * @tc.target: select_overlay_node.cpp:3092:0
 * @tc.target: select_overlay_node.cpp:3092:1
 * @tc.target: select_overlay_node.cpp:3528:0
 * @tc.target: select_overlay_node.cpp:3544:0
 * @tc.target: select_overlay_node.cpp:3544:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFourteenTestNg, MoreOrBackAnimationLegacy001, TestSize.Level1)
{
    FourteenFontScaleGuard fontGuard(1.0f);
    auto originApiVersion = MockContainer::Current()->GetApiTargetVersion();
    auto info = CreateFourteenInfo();
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    PrepareFourteenAnimationNode(node);
    auto menuButton = CreateFourteenButton("SelectMenuButton", false);
    menuButton->MountToParent(node->selectMenuInner_);
    node->isExtensionMenu_ = false;
    node->MoreOrBackAnimation(true, false);
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    node->isDoingAnimation_ = false;
    node->isExtensionMenu_ = true;
    node->MoreOrBackAnimation(false, false);
    EXPECT_FALSE(node->isExtensionMenu_);
    node->isDoingAnimation_ = false;
    node->isExtensionMenu_ = false;
    node->MoreOrBackAnimation(true, false);
    EXPECT_TRUE(node->isExtensionMenu_);
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN));
    node->isDoingAnimation_ = false;
    node->isExtensionMenu_ = false;
    node->MoreOrBackAnimation(true, false);
    EXPECT_TRUE(node->isExtensionMenu_);
    MockContainer::Current()->SetApiTargetVersion(originApiVersion);
    node->isDoingAnimation_ = false;
    node->isExtensionMenu_ = true;
    node->MoreOrBackAnimation(false, false);
    EXPECT_FALSE(node->isExtensionMenu_);
    node->isDoingAnimation_ = false;
    node->isExtensionMenu_ = true;
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN));
    node->MoreOrBackAnimation(false, false);
    EXPECT_FALSE(node->isExtensionMenu_);
    MockContainer::Current()->SetApiTargetVersion(originApiVersion);
}

/**
 * @tc.name: NewMaterialAnimationCluster001
 * @tc.desc: Test new material more and back animation with material enabled.
 * @tc.target: select_overlay_node.cpp:3033:0
 * @tc.target: select_overlay_node.cpp:3039:0
 * @tc.target: select_overlay_node.cpp:3428:0
 * @tc.target: select_overlay_node.cpp:3428:1
 * @tc.target: select_overlay_node.cpp:3472:0
 * @tc.target: select_overlay_node.cpp:3472:1
 * @tc.target: select_overlay_node.cpp:3473:0
 * @tc.target: select_overlay_node.cpp:3473:1
 * @tc.target: select_overlay_node.cpp:3473:2
 * @tc.target: select_overlay_node.cpp:3473:3
 * @tc.target: select_overlay_node.cpp:3587:0
 * @tc.target: select_overlay_node.cpp:3587:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFourteenTestNg, NewMaterialAnimationCluster001, TestSize.Level1)
{
    FourteenMaterialGuard guard;
    {
        FourteenFontScaleGuard fontGuard(1.0f);
        auto info = CreateFourteenInfo();
        auto node = CreateNode(info);
        ASSERT_NE(node, nullptr);
        PrepareFourteenAnimationNode(node);
        auto menuButton = CreateFourteenButton("SelectMenuButton", false);
        node->AddChild(menuButton, 0);
        node->isExtensionMenu_ = false;
        node->MoreOrBackAnimation(true, false);
        EXPECT_TRUE(node->isExtensionMenu_);
        node->isDoingAnimation_ = false;
        node->isExtensionMenu_ = true;
        node->MoreOrBackAnimation(false, false);
        EXPECT_FALSE(node->isExtensionMenu_);
    }
    {
        FourteenFontScaleGuard fontGuard(3.0f);
        auto info = CreateFourteenInfo();
        auto node = CreateNode(info);
        ASSERT_NE(node, nullptr);
        PrepareFourteenAnimationNode(node);
        auto pasteButton = CreateFourteenButton(V2::PASTE_BUTTON_ETS_TAG, false);
        node->AddChild(pasteButton, 0);
        node->isExtensionMenu_ = false;
        node->MoreOrBackAnimation(true, false);
        EXPECT_TRUE(node->isExtensionMenu_);
        node->isDoingAnimation_ = false;
        node->isExtensionMenu_ = true;
        node->MoreOrBackAnimation(false, false);
        EXPECT_FALSE(node->isExtensionMenu_);
    }
    {
        FourteenFontScaleGuard fontGuard(3.0f);
        auto originUiMaterialLevel = g_uiMaterialLevel;
        g_uiMaterialLevel = UiMaterialLevel::SMOOTH;
        auto info = CreateFourteenInfo();
        auto node = CreateNode(info);
        ASSERT_NE(node, nullptr);
        PrepareFourteenAnimationNode(node);
        node->isExtensionMenu_ = true;
        node->MoreOrBackAnimation(false, false);
        EXPECT_FALSE(node->isExtensionMenu_);
        g_uiMaterialLevel = originUiMaterialLevel;
    }
}

/**
 * @tc.name: UseSmoothMaterialCreateMenu001
 * @tc.desc: Test create menu node with smooth material level downgrade path.
 * @tc.target: select_overlay_node.cpp:5199:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFourteenTestNg, UseSmoothMaterialCreateMenu001, TestSize.Level1)
{
    FourteenMaterialGuard guard(UiMaterialLevel::SMOOTH);
    auto info = CreateFourteenInfo();
    auto caller = CreateFourteenCaller();
    info->callerFrameNode = AceType::WeakClaim(AceType::RawPtr(caller));
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    auto menuNode = node->CreateMenuNode(info);
    EXPECT_NE(menuNode, nullptr);
}

/**
 * @tc.name: GetExtensionMenuTargetInfoNewMaterial001
 * @tc.desc: Test extension menu target info with new material enabled and select menu attached.
 * @tc.target: select_overlay_node.cpp:473:3
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFourteenTestNg, GetExtensionMenuTargetInfoNewMaterial001, TestSize.Level1)
{
    FourteenMaterialGuard guard;
    auto info = CreateFourteenInfo();
    auto caller = CreateFourteenCaller();
    info->callerFrameNode = AceType::WeakClaim(AceType::RawPtr(caller));
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    ASSERT_NE(node->selectMenu_, nullptr);
    PrepareFourteenAnimationNode(node);
    std::vector<NG::MenuOptionsParam> menuOptionItems;
    NG::MenuOptionsParam customItem;
    customItem.id = "FourteenCustom";
    customItem.content = std::string("custom");
    menuOptionItems.push_back(customItem);
    std::vector<OptionParam> params;
    std::vector<std::string> paramIds;
    node->AddCreateMenuExtensionMenuParams(menuOptionItems, info, 0, params, paramIds);
    MenuParam menuParam;
    menuParam.placement = Placement::BOTTOM_RIGHT;
    menuParam.isShowInSubWindow = false;
    menuParam.type = MenuType::SELECT_OVERLAY_EXTENSION_MENU;
    BlurStyleOption targetStyleOption;
    targetStyleOption.colorMode = ThemeColorMode::LIGHT;
    menuParam.blurStyleOption = targetStyleOption;
    auto extensionMenu = node->GetExtensionMenuOutterrMenu(params, menuParam, info->callerFrameNode.Upgrade());
    EXPECT_NE(extensionMenu, nullptr);
    {
        auto infoNoMenu = CreateFourteenInfo();
        auto callerNoMenu = CreateFourteenCaller();
        infoNoMenu->callerFrameNode = AceType::WeakClaim(AceType::RawPtr(callerNoMenu));
        auto nodeNoMenu = CreateNode(infoNoMenu);
        ASSERT_NE(nodeNoMenu, nullptr);
        PrepareFourteenAnimationNode(nodeNoMenu);
        nodeNoMenu->selectMenu_ = nullptr;
        std::vector<NG::MenuOptionsParam> noMenuItems;
        NG::MenuOptionsParam noMenuItem;
        noMenuItem.id = "FourteenNoMenu";
        noMenuItem.content = std::string("nomenu");
        noMenuItems.push_back(noMenuItem);
        std::vector<OptionParam> noMenuParams;
        std::vector<std::string> noMenuParamIds;
        nodeNoMenu->AddCreateMenuExtensionMenuParams(noMenuItems, infoNoMenu, 0, noMenuParams, noMenuParamIds);
        auto extensionMenuNoSelect = nodeNoMenu->GetExtensionMenuOutterrMenu(
            noMenuParams, menuParam, infoNoMenu->callerFrameNode.Upgrade());
        EXPECT_NE(extensionMenuNoSelect, nullptr);
    }
}

/**
 * @tc.name: GridPasteButtonEventClick001
 * @tc.desc: Test grid paste button event with action presence matrix.
 * @tc.target: select_overlay_node.cpp:408:0
 * @tc.target: select_overlay_node.cpp:408:1
 * @tc.target: select_overlay_node.cpp:411:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFourteenTestNg, GridPasteButtonEventClick001, TestSize.Level1)
{
    FourteenMaterialGuard guard;
    FourteenFontScaleGuard fontGuard(1.0f);
    int32_t pasteCount = 0;
    auto info = CreateFourteenInfo();
    auto caller = CreateFourteenCaller();
    info->callerFrameNode = AceType::WeakClaim(AceType::RawPtr(caller));
    info->menuCallback.onPaste = [&pasteCount]() { ++pasteCount; };
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    PrepareFourteenAnimationNode(node);
    std::vector<NG::MenuOptionsParam> menuOptionItems;
    NG::MenuOptionsParam pasteItem;
    pasteItem.id = OH_DEFAULT_PASTE;
    pasteItem.content = std::string("Paste");
    menuOptionItems.push_back(pasteItem);
    std::vector<OptionParam> params;
    std::vector<std::string> paramIds;
    node->AddCreateMenuExtensionMenuParams(menuOptionItems, info, 0, params, paramIds);
    ASSERT_GE(params.size(), 1u);
    MenuParam menuParam;
    menuParam.placement = Placement::BOTTOM_RIGHT; menuParam.isShowInSubWindow = false;
    menuParam.type = MenuType::SELECT_OVERLAY_EXTENSION_MENU;
    BlurStyleOption styleOption;
    styleOption.colorMode = ThemeColorMode::LIGHT;
    menuParam.blurStyleOption = styleOption;
    auto extensionMenu = node->GetExtensionMenuOutterrMenu(params, menuParam, info->callerFrameNode.Upgrade());
    ASSERT_NE(extensionMenu, nullptr);
    auto innerPattern = FindFourteenInnerMenuPattern(extensionMenu);
    ASSERT_NE(innerPattern, nullptr);
    auto defaultGridItem = FrameNode::CreateFrameNode("FourteenGridItem",
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));
    ASSERT_NE(defaultGridItem, nullptr);
    auto pasteItemNode = innerPattern->BuildGridMenuPasteItem(params.front(), defaultGridItem, 0);
    ASSERT_NE(pasteItemNode, nullptr);
    auto gridPasteButton = FindFourteenTag(pasteItemNode, V2::PASTE_BUTTON_ETS_TAG);
    ASSERT_NE(gridPasteButton, nullptr);
    InvokeFourteenUserClick(gridPasteButton);
    EXPECT_GE(pasteCount, 1);
    InvokeFourteenDropClick(gridPasteButton);
    EXPECT_GE(pasteCount, 1);
}

/**
 * @tc.name: GridPasteButtonNoActionClick001
 * @tc.desc: Test grid paste button click with no action param.
 * @tc.target: select_overlay_node.cpp:411:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFourteenTestNg, GridPasteButtonNoActionClick001, TestSize.Level1)
{
    FourteenMaterialGuard guard;
    FourteenFontScaleGuard fontGuard(1.0f);
    int32_t pasteCount = 0;
    auto info = CreateFourteenInfo();
    auto caller = CreateFourteenCaller();
    info->callerFrameNode = AceType::WeakClaim(AceType::RawPtr(caller));
    info->menuCallback.onPaste = [&pasteCount]() { ++pasteCount; };
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    PrepareFourteenAnimationNode(node);
    std::vector<NG::MenuOptionsParam> menuOptionItems;
    NG::MenuOptionsParam pasteItem;
    pasteItem.id = OH_DEFAULT_PASTE;
    pasteItem.content = std::string("Paste");
    menuOptionItems.push_back(pasteItem);
    std::vector<OptionParam> params;
    std::vector<std::string> paramIds;
    node->AddCreateMenuExtensionMenuParams(menuOptionItems, info, 0, params, paramIds);
    ASSERT_GE(params.size(), 1u);
    MenuParam menuParam;
    menuParam.placement = Placement::BOTTOM_RIGHT;
    menuParam.isShowInSubWindow = false;
    menuParam.type = MenuType::SELECT_OVERLAY_EXTENSION_MENU;
    auto extensionMenu = node->GetExtensionMenuOutterrMenu(params, menuParam, info->callerFrameNode.Upgrade());
    ASSERT_NE(extensionMenu, nullptr);
    auto innerPattern = FindFourteenInnerMenuPattern(extensionMenu);
    ASSERT_NE(innerPattern, nullptr);
    auto defaultGridItem = FrameNode::CreateFrameNode("FourteenNoActionGridItem",
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));
    auto noActionParam = params.front();
    noActionParam.action = nullptr;
    auto noActionItem = innerPattern->BuildGridMenuPasteItem(noActionParam, defaultGridItem, 0);
    ASSERT_NE(noActionItem, nullptr);
    auto noActionButton = FindFourteenTag(noActionItem, V2::PASTE_BUTTON_ETS_TAG);
    ASSERT_NE(noActionButton, nullptr);
    InvokeFourteenUserClick(noActionButton);
    EXPECT_EQ(pasteCount, 0);
}
} // namespace OHOS::Ace::NG
