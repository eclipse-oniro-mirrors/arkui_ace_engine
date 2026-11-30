/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include <type_traits>
#include "gtest/gtest.h"

#define private public
#define protected public

#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/components_ng/render/mock_render_context.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"
#include "test/mock/frameworks/core/rosen/testing_canvas.h"

#include "core/common/ace_engine.h"
#include "core/common/multi_thread_build_manager.h"
#include "core/components/common/layout/constants.h"
#include "core/components/common/layout/grid_system_manager.h"
#include "core/components/common/properties/shadow_config.h"
#include "core/components/container_modal/container_modal_constants.h"
#include "core/components/select/select_theme.h"
#include "core/components/theme/shadow_theme.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/image/image_layout_property.h"
#include "core/components_ng/pattern/image/image_pattern.h"
#include "core/components_ng/pattern/menu/menu_item/menu_item_model_ng.h"
#include "core/components_ng/pattern/menu/menu_item/menu_item_pattern.h"
#include "core/components_ng/pattern/menu/menu_item_group/menu_item_group_pattern.h"
#include "core/components_ng/pattern/menu/menu_item_group/menu_item_group_view.h"
#include "core/components_ng/pattern/menu/menu_model_ng.h"
#include "core/components_ng/pattern/menu/menu_pattern.h"
#include "core/components_ng/pattern/menu/menu_theme.h"
#include "core/components_ng/pattern/menu/menu_view.h"
#include "core/components_ng/pattern/menu/multi_menu_layout_algorithm.h"
#include "core/components_ng/pattern/menu/preview/menu_preview_layout_algorithm.h"
#include "core/components_ng/pattern/menu/preview/menu_preview_pattern.h"
#include "core/components_ng/pattern/menu/sub_menu_layout_algorithm.h"
#include "core/components_ng/pattern/menu/wrapper/menu_wrapper_pattern.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/root/root_pattern.h"
#include "core/components_ng/pattern/scroll/scroll_pattern.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/property/border_property.h"
#include "core/components_ng/property/measure_property.h"
#include "core/components_ng/syntax/lazy_for_each_model.h"
#include "core/components_ng/syntax/lazy_layout_wrapper_builder.h"
#include "core/event/touch_event.h"
#include "base/thread/cancelable_callback.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::Ace::Framework;

namespace OHOS::Ace::NG {
namespace {
const InspectorFilter filter;
constexpr int32_t TARGET_ID = 3;
const std::string TEXT_TAG = "text";
const std::string MENU_TOUCH_EVENT_TYPE = "1";
} // namespace

class MenuWrapperThreeTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
    RefPtr<FrameNode> CreateMenuWrapperWithMenuAndItem();
    RefPtr<FrameNode> CreateMenuWrapperWithSubMenu(const RefPtr<FrameNode>& parentMenuItem);
};

void MenuWrapperThreeTestNg::SetUpTestCase()
{
    MockContainer::SetUp();
}

void MenuWrapperThreeTestNg::TearDownTestCase()
{
    MockContainer::TearDown();
}

void MenuWrapperThreeTestNg::SetUp()
{
    MockPipelineContext::SetUp();
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    RefPtr<MenuTheme> menuTheme_ = AceType::MakeRefPtr<MenuTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly([menuTheme_](ThemeType type, int32_t) -> RefPtr<Theme> {
        if (type == MenuTheme::TypeId()) {
            return menuTheme_;
        }
        return AceType::MakeRefPtr<SelectTheme>();
    });
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([menuTheme_](ThemeType type) -> RefPtr<Theme> {
        if (type == MenuTheme::TypeId()) {
            return menuTheme_;
        }
        return AceType::MakeRefPtr<SelectTheme>();
    });
}

void MenuWrapperThreeTestNg::TearDown()
{
    auto container = MockContainer::Current();
    if (container) {
        container->SetApiTargetVersion(0);
    }
    MockPipelineContext::TearDown();
    SystemProperties::SetDeviceType(DeviceType::PHONE);
    ScreenSystemManager::GetInstance().dipScale_ = 1.0;
    SystemProperties::orientation_ = DeviceOrientation::PORTRAIT;
}

RefPtr<FrameNode> MenuWrapperThreeTestNg::CreateMenuWrapperWithMenuAndItem()
{
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto menuNode = FrameNode::CreateFrameNode(
        V2::MENU_ETS_TAG, 2, AceType::MakeRefPtr<MenuPattern>(1, TEXT_TAG, MenuType::MENU));
    menuNode->MountToParent(wrapperNode);
    auto menuItemNode = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 3, AceType::MakeRefPtr<MenuItemPattern>());
    menuItemNode->MountToParent(menuNode);
    return wrapperNode;
}

RefPtr<FrameNode> MenuWrapperThreeTestNg::CreateMenuWrapperWithSubMenu(const RefPtr<FrameNode>& parentMenuItem)
{
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto menuNode = FrameNode::CreateFrameNode(
        V2::MENU_ETS_TAG, 2, AceType::MakeRefPtr<MenuPattern>(1, TEXT_TAG, MenuType::MENU));
    menuNode->MountToParent(wrapperNode);
    auto subMenuNode = FrameNode::CreateFrameNode(
        V2::MENU_ETS_TAG, 4, AceType::MakeRefPtr<MenuPattern>(1, TEXT_TAG, MenuType::SUB_MENU));
    auto subMenuPattern = subMenuNode->GetPattern<MenuPattern>();
    if (subMenuPattern) {
        subMenuPattern->SetSubMenuDepth(1);
        subMenuPattern->SetParentMenuItem(parentMenuItem);
    }
    subMenuNode->MountToParent(wrapperNode);
    return wrapperNode;
}

/**
 * @tc.name: HideSubMenuByDepthBranchTest001
 * @tc.desc: test HideSubMenuByDepth with null menuItem
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, HideSubMenuByDepthBranchTest001, TestSize.Level1)
{
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);
    wrapperPattern->HideSubMenuByDepth(nullptr);
    EXPECT_EQ(wrapperNode->GetChildren().size(), 0);
}

/**
 * @tc.name: HideSubMenuByDepthBranchTest002
 * @tc.desc: test HideSubMenuByDepth with children size <= 1 (sub menu not show)
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, HideSubMenuByDepthBranchTest002, TestSize.Level1)
{
    auto wrapperNode = CreateMenuWrapperWithMenuAndItem();
    ASSERT_NE(wrapperNode, nullptr);
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);
    auto menuItemNode = AceType::DynamicCast<FrameNode>(wrapperNode->GetChildAtIndex(0)->GetChildAtIndex(0));
    ASSERT_NE(menuItemNode, nullptr);
    EXPECT_EQ(wrapperNode->GetChildren().size(), 1);
    wrapperPattern->HideSubMenuByDepth(menuItemNode);
    EXPECT_EQ(wrapperNode->GetChildren().size(), 1);
}

/**
 * @tc.name: HideSubMenuByDepthBranchTest003
 * @tc.desc: test HideSubMenuByDepth with child tag != MENU_ETS_TAG then depth <= curDepth break
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, HideSubMenuByDepthBranchTest003, TestSize.Level1)
{
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);

    auto menuNode = FrameNode::CreateFrameNode(
        V2::MENU_ETS_TAG, 2, AceType::MakeRefPtr<MenuPattern>(1, TEXT_TAG, MenuType::MENU));
    auto menuPattern = menuNode->GetPattern<MenuPattern>();
    ASSERT_NE(menuPattern, nullptr);
    menuPattern->SetSubMenuDepth(0);
    menuNode->MountToParent(wrapperNode);

    auto menuItemNode = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 3, AceType::MakeRefPtr<MenuItemPattern>());
    menuItemNode->MountToParent(menuNode);

    auto nonMenuChild = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 5, AceType::MakeRefPtr<TextPattern>());
    nonMenuChild->MountToParent(wrapperNode);

    auto subMenuNode = FrameNode::CreateFrameNode(
        V2::MENU_ETS_TAG, 6, AceType::MakeRefPtr<MenuPattern>(1, TEXT_TAG, MenuType::SUB_MENU));
    auto subMenuPattern = subMenuNode->GetPattern<MenuPattern>();
    ASSERT_NE(subMenuPattern, nullptr);
    subMenuPattern->SetSubMenuDepth(0);
    subMenuPattern->SetParentMenuItem(menuItemNode);
    subMenuNode->MountToParent(wrapperNode);

    EXPECT_EQ(wrapperNode->GetChildren().size(), 3);
    wrapperPattern->HideSubMenuByDepth(menuItemNode);
    EXPECT_EQ(wrapperNode->GetChildren().size(), 3);
}

/**
 * @tc.name: HideSubMenuByDepthBranchTest004
 * @tc.desc: test HideSubMenuByDepth with hasHideTask true (clearShowedSubMenu = false, continue)
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, HideSubMenuByDepthBranchTest004, TestSize.Level1)
{
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);

    auto menuNode = FrameNode::CreateFrameNode(
        V2::MENU_ETS_TAG, 2, AceType::MakeRefPtr<MenuPattern>(1, TEXT_TAG, MenuType::MENU));
    auto menuPattern = menuNode->GetPattern<MenuPattern>();
    ASSERT_NE(menuPattern, nullptr);
    menuPattern->SetSubMenuDepth(0);
    menuNode->MountToParent(wrapperNode);

    auto parentMenuItemNode =
        FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 3, AceType::MakeRefPtr<MenuItemPattern>());
    auto parentMenuItemPattern = parentMenuItemNode->GetPattern<MenuItemPattern>();
    ASSERT_NE(parentMenuItemPattern, nullptr);
    parentMenuItemPattern->hideTask_.Reset([]() {});
    parentMenuItemNode->MountToParent(menuNode);

    auto subMenuNode = FrameNode::CreateFrameNode(
        V2::MENU_ETS_TAG, 6, AceType::MakeRefPtr<MenuPattern>(1, TEXT_TAG, MenuType::SUB_MENU));
    auto subMenuPattern = subMenuNode->GetPattern<MenuPattern>();
    ASSERT_NE(subMenuPattern, nullptr);
    subMenuPattern->SetSubMenuDepth(1);
    subMenuPattern->SetParentMenuItem(parentMenuItemNode);
    subMenuNode->MountToParent(wrapperNode);

    EXPECT_EQ(wrapperNode->GetChildren().size(), 2);
    wrapperPattern->HideSubMenuByDepth(parentMenuItemNode);
    EXPECT_EQ(wrapperNode->GetChildren().size(), 2);
}

/**
 * @tc.name: HideSubMenuByDepthBranchTest005
 * @tc.desc: test HideSubMenuByDepth with parentMenuItem id == menuItem id (clearShowedSubMenu = false, break)
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, HideSubMenuByDepthBranchTest005, TestSize.Level1)
{
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);

    auto menuNode = FrameNode::CreateFrameNode(
        V2::MENU_ETS_TAG, 2, AceType::MakeRefPtr<MenuPattern>(1, TEXT_TAG, MenuType::MENU));
    auto menuPattern = menuNode->GetPattern<MenuPattern>();
    ASSERT_NE(menuPattern, nullptr);
    menuPattern->SetSubMenuDepth(0);
    menuNode->MountToParent(wrapperNode);

    auto menuItemNode = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 10, AceType::MakeRefPtr<MenuItemPattern>());
    menuItemNode->MountToParent(menuNode);

    auto subMenuNode = FrameNode::CreateFrameNode(
        V2::MENU_ETS_TAG, 6, AceType::MakeRefPtr<MenuPattern>(1, TEXT_TAG, MenuType::SUB_MENU));
    auto subMenuPattern = subMenuNode->GetPattern<MenuPattern>();
    ASSERT_NE(subMenuPattern, nullptr);
    subMenuPattern->SetSubMenuDepth(1);
    subMenuPattern->SetParentMenuItem(menuItemNode);
    subMenuNode->MountToParent(wrapperNode);

    EXPECT_EQ(wrapperNode->GetChildren().size(), 2);
    wrapperPattern->HideSubMenuByDepth(menuItemNode);
    EXPECT_EQ(wrapperNode->GetChildren().size(), 2);
}

/**
 * @tc.name: HideSubMenuByDepthBranchTest006
 * @tc.desc: test HideSubMenuByDepth with else branch (removeParentHoverStyle, RemoveChild) and clearShowedSubMenu true
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, HideSubMenuByDepthBranchTest006, TestSize.Level1)
{
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);

    auto menuNode = FrameNode::CreateFrameNode(
        V2::MENU_ETS_TAG, 2, AceType::MakeRefPtr<MenuPattern>(1, TEXT_TAG, MenuType::MENU));
    auto menuPattern = menuNode->GetPattern<MenuPattern>();
    ASSERT_NE(menuPattern, nullptr);
    menuPattern->SetSubMenuDepth(0);
    menuNode->MountToParent(wrapperNode);

    auto menuItemNode = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 10, AceType::MakeRefPtr<MenuItemPattern>());
    menuItemNode->MountToParent(menuNode);

    auto differentMenuItemNode =
        FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 20, AceType::MakeRefPtr<MenuItemPattern>());
    differentMenuItemNode->MountToParent(menuNode);

    auto subMenuNode = FrameNode::CreateFrameNode(
        V2::MENU_ETS_TAG, 6, AceType::MakeRefPtr<MenuPattern>(1, TEXT_TAG, MenuType::SUB_MENU));
    auto subMenuPattern = subMenuNode->GetPattern<MenuPattern>();
    ASSERT_NE(subMenuPattern, nullptr);
    subMenuPattern->SetSubMenuDepth(1);
    subMenuPattern->SetParentMenuItem(differentMenuItemNode);
    subMenuNode->MountToParent(wrapperNode);

    EXPECT_EQ(wrapperNode->GetChildren().size(), 2);
    wrapperPattern->HideSubMenuByDepth(menuItemNode);
    EXPECT_EQ(wrapperNode->GetChildren().size(), 1);
}

/**
 * @tc.name: OnTouchEventBranchTest001
 * @tc.desc: test OnTouchEvent with empty changedTouches
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, OnTouchEventBranchTest001, TestSize.Level1)
{
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);
    TouchEventInfo info(MENU_TOUCH_EVENT_TYPE);
    EXPECT_EQ(info.GetChangedTouches().size(), 0);
    wrapperPattern->OnTouchEvent(info);
    EXPECT_EQ(info.GetChangedTouches().size(), 0);
}

/**
 * @tc.name: OnTouchEventBranchTest002
 * @tc.desc: test OnTouchEvent with touch type != DOWN and version < 12
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, OnTouchEventBranchTest002, TestSize.Level1)
{
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TEN));
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);

    TouchEventInfo info(MENU_TOUCH_EVENT_TYPE);
    TouchLocationInfo locationInfo(TARGET_ID);
    locationInfo.SetTouchType(TouchType::MOVE);
    locationInfo.SetGlobalLocation(Offset(10, 10));
    info.changedTouches_.emplace_back(locationInfo);

    wrapperPattern->OnTouchEvent(info);
    EXPECT_EQ(wrapperPattern->fingerId_, -1);
}

/**
 * @tc.name: OnTouchEventBranchTest003
 * @tc.desc: test OnTouchEvent with touch type != DOWN, version >= 12, IsHide() true
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, OnTouchEventBranchTest003, TestSize.Level1)
{
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);
    wrapperPattern->SetMenuStatus(MenuStatus::HIDE);
    wrapperPattern->fingerId_ = 5;

    TouchEventInfo info(MENU_TOUCH_EVENT_TYPE);
    TouchLocationInfo locationInfo(TARGET_ID);
    locationInfo.SetTouchType(TouchType::MOVE);
    locationInfo.SetGlobalLocation(Offset(10, 10));
    info.changedTouches_.emplace_back(locationInfo);

    wrapperPattern->OnTouchEvent(info);
    EXPECT_EQ(wrapperPattern->fingerId_, 5);
}

/**
 * @tc.name: OnTouchEventBranchTest004
 * @tc.desc: test OnTouchEvent with DOWN touch, CheckPointInMenuZone true -> HandleInteraction break
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, OnTouchEventBranchTest004, TestSize.Level1)
{
    MockPipelineContext::GetCurrent()->SetMinPlatformVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);

    MenuModelNG model;
    model.Create();
    auto menu = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(menu, nullptr);
    auto mockMenuContext = AceType::DynamicCast<MockRenderContext>(menu->GetRenderContext());
    mockMenuContext->SetPaintRectWithTransform(RectF(0.0f, 0.0f, 200.0f, 200.0f));
    menu->MountToParent(wrapperNode);

    auto menuItemNode = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 1, AceType::MakeRefPtr<MenuItemPattern>());
    menuItemNode->MountToParent(menu);

    TouchEventInfo info(MENU_TOUCH_EVENT_TYPE);
    TouchLocationInfo locationInfo(TARGET_ID);
    locationInfo.SetTouchType(TouchType::DOWN);
    locationInfo.SetGlobalLocation(Offset(10, 10));
    info.changedTouches_.emplace_back(locationInfo);

    wrapperPattern->OnTouchEvent(info);
    EXPECT_EQ(wrapperPattern->fingerId_, TARGET_ID);
}

/**
 * @tc.name: OnTouchEventBranchTest005
 * @tc.desc: test OnTouchEvent with DOWN, isSubMenu && HasSideSubMenu
 *           && IsTouchWithinParentMenuItemZone
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, OnTouchEventBranchTest005, TestSize.Level1)
{
    MockPipelineContext::GetCurrent()->SetMinPlatformVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);

    auto menuNode1 = FrameNode::GetOrCreateFrameNode(
        V2::MENU_ETS_TAG, 3, []() { return AceType::MakeRefPtr<MenuPattern>(3, V2::MENU_ETS_TAG, MenuType::MENU); });
    ASSERT_NE(menuNode1, nullptr);
    auto menuNodeInner1 = FrameNode::GetOrCreateFrameNode(
        V2::MENU_ETS_TAG, 4, []() { return AceType::MakeRefPtr<MenuPattern>(4, V2::MENU_ETS_TAG, MenuType::MENU); });
    ASSERT_NE(menuNodeInner1, nullptr);
    menuNode1->MountToParent(wrapperNode);
    menuNodeInner1->MountToParent(menuNode1);
    auto menuNodeInnerPattern = menuNodeInner1->GetPattern<MenuPattern>();
    ASSERT_NE(menuNodeInnerPattern, nullptr);
    auto layoutProps = menuNodeInnerPattern->GetLayoutProperty<MenuLayoutProperty>();
    ASSERT_NE(layoutProps, nullptr);
    layoutProps->UpdateExpandingMode(SubMenuExpandingMode::SIDE);

    auto menuItemNode1 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 2, AceType::MakeRefPtr<MenuItemPattern>());
    ASSERT_NE(menuItemNode1, nullptr);
    menuItemNode1->MountToParent(menuNodeInner1);

    menuNode1->GetGeometryNode()->SetFrameSize(SizeF(30.0f, 30.0f));
    auto mockMenuNodeContext1 = AceType::DynamicCast<MockRenderContext>(menuNode1->GetRenderContext());
    mockMenuNodeContext1->SetPaintRectWithTransform(RectF(0.0f, 0.0f, 30.0f, 30.0f));

    menuItemNode1->GetGeometryNode()->SetFrameSize(SizeF(30.0f, 30.0f));
    auto mockmenuItemNodeContext1 = AceType::DynamicCast<MockRenderContext>(menuItemNode1->GetRenderContext());
    mockmenuItemNodeContext1->SetPaintRectWithTransform(RectF(0.0f, 0.0f, 30.0f, 30.0f));

    auto menuNode2 = FrameNode::GetOrCreateFrameNode(
        V2::MENU_ETS_TAG, 7,
        []() { return AceType::MakeRefPtr<MenuPattern>(7, V2::MENU_ETS_TAG, MenuType::SUB_MENU); });
    ASSERT_NE(menuNode2, nullptr);
    menuNode2->GetGeometryNode()->SetFrameSize(SizeF(30.0f, 30.0f));
    auto mockMenuNodeContext2 = AceType::DynamicCast<MockRenderContext>(menuNode2->GetRenderContext());
    mockMenuNodeContext2->SetPaintRectWithTransform(RectF(30.0f, 30.0f, 60.0f, 60.0f));
    menuNode2->MountToParent(wrapperNode);

    auto menuNodeParent2 = menuNode2->GetPattern<MenuPattern>();
    menuNodeParent2->SetParentMenuItem(menuItemNode1);

    TouchEventInfo info(MENU_TOUCH_EVENT_TYPE);
    TouchLocationInfo locationInfo(TARGET_ID);
    locationInfo.SetTouchType(TouchType::DOWN);
    locationInfo.SetGlobalLocation(Offset(1, 1));
    info.changedTouches_.emplace_back(locationInfo);

    wrapperPattern->OnTouchEvent(info);
    EXPECT_EQ(wrapperPattern->fingerId_, TARGET_ID);
}

/**
 * @tc.name: OnTouchEventBranchTest006
 * @tc.desc: test OnTouchEvent with DOWN touch not in zone, not submenu -> toHideMenus push, HideMenu called
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, OnTouchEventBranchTest006, TestSize.Level1)
{
    MockPipelineContext::GetCurrent()->SetMinPlatformVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::SELECT_OVERLAY_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);

    MenuModelNG model;
    model.Create();
    auto menu = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(menu, nullptr);
    auto mockMenuContext = AceType::DynamicCast<MockRenderContext>(menu->GetRenderContext());
    mockMenuContext->SetPaintRectWithTransform(RectF(0.0f, 0.0f, 10.0f, 10.0f));
    menu->MountToParent(wrapperNode);

    TouchEventInfo info(MENU_TOUCH_EVENT_TYPE);
    TouchLocationInfo locationInfo(TARGET_ID);
    locationInfo.SetTouchType(TouchType::DOWN);
    locationInfo.SetGlobalLocation(Offset(500, 500));
    info.changedTouches_.emplace_back(locationInfo);

    wrapperPattern->OnTouchEvent(info);
    EXPECT_EQ(wrapperPattern->fingerId_, TARGET_ID);
}

/**
 * @tc.name: OnTouchEventBranchTest007
 * @tc.desc: test OnTouchEvent with fingerId mismatch -> return early
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, OnTouchEventBranchTest007, TestSize.Level1)
{
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);
    wrapperPattern->SetMenuStatus(MenuStatus::SHOW);
    wrapperPattern->fingerId_ = 99;

    TouchEventInfo info(MENU_TOUCH_EVENT_TYPE);
    TouchLocationInfo locationInfo(TARGET_ID);
    locationInfo.SetTouchType(TouchType::MOVE);
    locationInfo.SetGlobalLocation(Offset(10, 10));
    info.changedTouches_.emplace_back(locationInfo);

    wrapperPattern->OnTouchEvent(info);
    EXPECT_EQ(wrapperPattern->fingerId_, 99);
}

/**
 * @tc.name: OnTouchEventBranchTest008
 * @tc.desc: test OnTouchEvent with MOVE touch matching fingerId -> ChangeTouchItem called
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, OnTouchEventBranchTest008, TestSize.Level1)
{
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);
    wrapperPattern->SetMenuStatus(MenuStatus::SHOW);
    wrapperPattern->fingerId_ = TARGET_ID;

    MenuModelNG model;
    model.Create();
    auto menu = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(menu, nullptr);
    auto menuPattern = menu->GetPattern<MenuPattern>();
    ASSERT_NE(menuPattern, nullptr);
    menuPattern->SetPreviewMode(MenuPreviewMode::NONE);
    auto mockMenuContext = AceType::DynamicCast<MockRenderContext>(menu->GetRenderContext());
    mockMenuContext->SetPaintRectWithTransform(RectF(0.0f, 0.0f, 200.0f, 200.0f));
    menu->MountToParent(wrapperNode);

    auto menuItemNode = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 1, AceType::MakeRefPtr<MenuItemPattern>());
    menuItemNode->MountToParent(menu);

    TouchEventInfo info(MENU_TOUCH_EVENT_TYPE);
    TouchLocationInfo locationInfo(TARGET_ID);
    locationInfo.SetTouchType(TouchType::MOVE);
    locationInfo.SetGlobalLocation(Offset(10, 10));
    info.changedTouches_.emplace_back(locationInfo);

    wrapperPattern->OnTouchEvent(info);
    EXPECT_EQ(wrapperPattern->isClearLastMenuItem_, true);
}

/**
 * @tc.name: OnTouchEventBranchTest009
 * @tc.desc: test OnTouchEvent with UP touch matching fingerId -> ChangeTouchItem called, fingerId reset
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, OnTouchEventBranchTest009, TestSize.Level1)
{
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);
    wrapperPattern->SetMenuStatus(MenuStatus::SHOW);
    wrapperPattern->fingerId_ = TARGET_ID;

    auto menuItemNode = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 1, AceType::MakeRefPtr<MenuItemPattern>());
    wrapperPattern->currentTouchItem_ = menuItemNode;

    TouchEventInfo info(MENU_TOUCH_EVENT_TYPE);
    TouchLocationInfo locationInfo(TARGET_ID);
    locationInfo.SetTouchType(TouchType::UP);
    locationInfo.SetGlobalLocation(Offset(10, 10));
    info.changedTouches_.emplace_back(locationInfo);

    wrapperPattern->OnTouchEvent(info);
    EXPECT_EQ(wrapperPattern->fingerId_, -1);
    EXPECT_EQ(wrapperPattern->currentTouchItem_, nullptr);
}

/**
 * @tc.name: ChangeTouchItemBranchTest001
 * @tc.desc: test ChangeTouchItem with null host (standalone pattern)
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, ChangeTouchItemBranchTest001, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<MenuWrapperPattern>(1);
    ASSERT_NE(pattern, nullptr);
    TouchEventInfo info(MENU_TOUCH_EVENT_TYPE);
    pattern->ChangeTouchItem(info, TouchType::MOVE);
    EXPECT_EQ(pattern->fingerId_, -1);
}

/**
 * @tc.name: ChangeTouchItemBranchTest002
 * @tc.desc: test ChangeTouchItem with MOVE and menuNode null (no child at index 0)
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, ChangeTouchItemBranchTest002, TestSize.Level1)
{
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);

    TouchEventInfo info(MENU_TOUCH_EVENT_TYPE);
    wrapperPattern->ChangeTouchItem(info, TouchType::MOVE);
    EXPECT_EQ(wrapperPattern->fingerId_, -1);
}

/**
 * @tc.name: ChangeTouchItemBranchTest003
 * @tc.desc: test ChangeTouchItem with MOVE and GetPreviewMode != NONE -> return
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, ChangeTouchItemBranchTest003, TestSize.Level1)
{
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);

    auto menuNode = FrameNode::CreateFrameNode(
        V2::MENU_ETS_TAG, 2, AceType::MakeRefPtr<MenuPattern>(1, TEXT_TAG, MenuType::MENU));
    auto menuPattern = menuNode->GetPattern<MenuPattern>();
    ASSERT_NE(menuPattern, nullptr);
    menuPattern->SetPreviewMode(MenuPreviewMode::IMAGE);
    menuNode->MountToParent(wrapperNode);

    wrapperPattern->fingerId_ = 5;
    TouchEventInfo info(MENU_TOUCH_EVENT_TYPE);
    wrapperPattern->ChangeTouchItem(info, TouchType::MOVE);
    EXPECT_EQ(wrapperPattern->fingerId_, 5);
}

/**
 * @tc.name: ChangeTouchItemBranchTest004
 * @tc.desc: test ChangeTouchItem with MOVE and IsSelectOverlayCustomMenu true -> return
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, ChangeTouchItemBranchTest004, TestSize.Level1)
{
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);

    auto menuNode = FrameNode::CreateFrameNode(
        V2::MENU_ETS_TAG, 2, AceType::MakeRefPtr<MenuPattern>(1, TEXT_TAG, MenuType::MENU));
    auto menuPattern = menuNode->GetPattern<MenuPattern>();
    ASSERT_NE(menuPattern, nullptr);
    menuPattern->type_ = MenuType::SELECT_OVERLAY_CUSTOM_MENU;
    menuPattern->SetPreviewMode(MenuPreviewMode::NONE);
    menuNode->MountToParent(wrapperNode);

    wrapperPattern->fingerId_ = 5;
    TouchEventInfo info(MENU_TOUCH_EVENT_TYPE);
    wrapperPattern->ChangeTouchItem(info, TouchType::MOVE);
    EXPECT_EQ(wrapperPattern->fingerId_, 5);
}

/**
 * @tc.name: ChangeTouchItemBranchTest005
 * @tc.desc: test ChangeTouchItem with MOVE, neither preview nor selectOverlay -> HandleInteraction called
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, ChangeTouchItemBranchTest005, TestSize.Level1)
{
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);

    MenuModelNG model;
    model.Create();
    auto menu = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(menu, nullptr);
    auto menuPattern = menu->GetPattern<MenuPattern>();
    ASSERT_NE(menuPattern, nullptr);
    menuPattern->SetPreviewMode(MenuPreviewMode::NONE);
    auto mockMenuContext = AceType::DynamicCast<MockRenderContext>(menu->GetRenderContext());
    mockMenuContext->SetPaintRectWithTransform(RectF(0.0f, 0.0f, 200.0f, 200.0f));
    menu->MountToParent(wrapperNode);

    auto menuItemNode = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 1, AceType::MakeRefPtr<MenuItemPattern>());
    menuItemNode->MountToParent(menu);

    TouchEventInfo info(MENU_TOUCH_EVENT_TYPE);
    TouchLocationInfo locationInfo(TARGET_ID);
    locationInfo.SetTouchType(TouchType::MOVE);
    locationInfo.SetGlobalLocation(Offset(10, 10));
    info.changedTouches_.emplace_back(locationInfo);

    wrapperPattern->ChangeTouchItem(info, TouchType::MOVE);
    EXPECT_EQ(wrapperPattern->isClearLastMenuItem_, true);
}

/**
 * @tc.name: ChangeTouchItemBranchTest006
 * @tc.desc: test ChangeTouchItem with UP and currentTouchItem not null -> notifyPressStatus, reset
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, ChangeTouchItemBranchTest006, TestSize.Level1)
{
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);

    auto menuItemNode = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 1, AceType::MakeRefPtr<MenuItemPattern>());
    wrapperPattern->currentTouchItem_ = menuItemNode;
    wrapperPattern->fingerId_ = 5;

    TouchEventInfo info(MENU_TOUCH_EVENT_TYPE);
    wrapperPattern->ChangeTouchItem(info, TouchType::UP);
    EXPECT_EQ(wrapperPattern->currentTouchItem_, nullptr);
    EXPECT_EQ(wrapperPattern->fingerId_, -1);
}

/**
 * @tc.name: ChangeTouchItemBranchTest007
 * @tc.desc: test ChangeTouchItem with UP and currentTouchItem null -> just reset fingerId
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, ChangeTouchItemBranchTest007, TestSize.Level1)
{
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);
    wrapperPattern->currentTouchItem_ = nullptr;
    wrapperPattern->fingerId_ = 5;

    TouchEventInfo info(MENU_TOUCH_EVENT_TYPE);
    wrapperPattern->ChangeTouchItem(info, TouchType::UP);
    EXPECT_EQ(wrapperPattern->currentTouchItem_, nullptr);
    EXPECT_EQ(wrapperPattern->fingerId_, -1);
}

/**
 * @tc.name: ChangeTouchItemBranchTest008
 * @tc.desc: test ChangeTouchItem with CANCEL -> reset fingerId and currentTouchItem
 * @tc.type: FUNC
 */
HWTEST_F(MenuWrapperThreeTestNg, ChangeTouchItemBranchTest008, TestSize.Level1)
{
    auto wrapperNode =
        FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 1, AceType::MakeRefPtr<MenuWrapperPattern>(1));
    auto wrapperPattern = wrapperNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);

    auto menuItemNode = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 1, AceType::MakeRefPtr<MenuItemPattern>());
    wrapperPattern->currentTouchItem_ = menuItemNode;
    wrapperPattern->fingerId_ = 7;

    TouchEventInfo info(MENU_TOUCH_EVENT_TYPE);
    wrapperPattern->ChangeTouchItem(info, TouchType::CANCEL);
    EXPECT_EQ(wrapperPattern->currentTouchItem_, nullptr);
    EXPECT_EQ(wrapperPattern->fingerId_, -1);
}
} // namespace OHOS::Ace::NG
