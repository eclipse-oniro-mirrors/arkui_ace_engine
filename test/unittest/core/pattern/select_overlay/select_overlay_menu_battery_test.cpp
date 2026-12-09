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
#include <memory>
#include <vector>

#define private public
#define protected public
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "core/components/select/select_theme.h"
#include "core/components/text_overlay/text_overlay_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/select_overlay/magnifier_controller.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_node.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"
#include "core/pipeline/base/element_register.h"
#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t API_VERSION_AT_26 = 26;
constexpr uint32_t TEST_SYMBOL_ID = 42;
const std::string TEST_MENU_CONTENT = "menu item";
const std::string RIGHT_CLICK_WRAPPER_ID = "select_overlay_right_click_menuWrapper";

std::vector<MenuOptionsParam> MakeCustomItems(const std::string& id, bool withSymbol)
{
    std::vector<MenuOptionsParam> items;
    MenuOptionsParam item;
    item.content = TEST_MENU_CONTENT;
    item.id = id;
    if (withSymbol) {
        item.symbolId = TEST_SYMBOL_ID;
    }
    items.push_back(item);
    return items;
}
} // namespace

class SelectOverlayMenuBatteryTest : public testing::Test {
public:
    static void SetUpTestCase()
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<SelectTheme>()));
        auto textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>();
        textOverlayTheme->showShortcut_ = true;
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(textOverlayTheme));
    }

    static void TearDownTestCase()
    {
        MockPipelineContext::TearDown();
        MockContainer::TearDown();
    }

protected:
    std::shared_ptr<SelectOverlayInfo> MakeInfo(bool withCaller)
    {
        auto info = std::make_shared<SelectOverlayInfo>();
        info->menuInfo.menuIsShow = false;
        info->menuInfo.showCopy = true;
        if (withCaller) {
            info->callerFrameNode = FrameNode::CreateFrameNode("BatteryCaller",
                ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
        }
        return info;
    }

    RefPtr<SelectOverlayNode> MakeOverlayNode(const std::shared_ptr<SelectOverlayInfo>& info)
    {
        auto frameNode = SelectOverlayNode::CreateSelectOverlayNode(info);
        return AceType::DynamicCast<SelectOverlayNode>(frameNode);
    }
};

/**
 * @tc.name: MenuWrapperApi26Battery001
 * @tc.desc: right click menu wrapper theme scope update path at api target version 26
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayMenuBatteryTest, MenuWrapperApi26Battery001, TestSize.Level1)
{
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    int32_t backupApi = container->GetApiTargetVersion();
    container->SetApiTargetVersion(API_VERSION_AT_26);
    auto info = MakeInfo(true);
    auto node = MakeOverlayNode(info);
    ASSERT_NE(node, nullptr);
    auto menuWrapper = node->CreateMenuNode(info);
    container->SetApiTargetVersion(backupApi);
    ASSERT_NE(menuWrapper, nullptr);
    EXPECT_EQ(menuWrapper->GetInspectorId().value_or(""), RIGHT_CLICK_WRAPPER_ID);
}

/**
 * @tc.name: MenuWrapperNoCallerBattery002
 * @tc.desc: right click menu wrapper without caller frame node keeps default theme scope
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayMenuBatteryTest, MenuWrapperNoCallerBattery002, TestSize.Level1)
{
    auto info = MakeInfo(false);
    auto node = MakeOverlayNode(info);
    ASSERT_NE(node, nullptr);
    auto menuWrapper = node->CreateMenuNode(info);
    ASSERT_NE(menuWrapper, nullptr);
    EXPECT_EQ(menuWrapper->GetInspectorId().value_or(""), RIGHT_CLICK_WRAPPER_ID);
}

/**
 * @tc.name: MenuSymbolOptionBattery003
 * @tc.desc: custom menu item with symbol id keeps menu wrapper creation
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayMenuBatteryTest, MenuSymbolOptionBattery003, TestSize.Level1)
{
    auto info = MakeInfo(true);
    auto items = MakeCustomItems("", true);
    info->menuOptionItems = items;
    info->onCreateCallback.onCreateMenuCallback = [items](const std::vector<NG::MenuItemParam>&) {
        return items;
    };
    auto node = MakeOverlayNode(info);
    ASSERT_NE(node, nullptr);
    auto menuWrapper = node->CreateMenuNode(info);
    ASSERT_NE(menuWrapper, nullptr);
    EXPECT_EQ(menuWrapper->GetInspectorId().value_or(""), RIGHT_CLICK_WRAPPER_ID);
}

/**
 * @tc.name: MenuAIOptionBattery004
 * @tc.desc: AI gradient option id routes menu item through gradient styling path
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayMenuBatteryTest, MenuAIOptionBattery004, TestSize.Level1)
{
    auto info = MakeInfo(true);
    auto items = MakeCustomItems(OH_DEFAULT_AI_MENU_PHONE, false);
    info->menuOptionItems = items;
    info->onCreateCallback.onCreateMenuCallback = [items](const std::vector<NG::MenuItemParam>&) {
        return items;
    };
    auto node = MakeOverlayNode(info);
    ASSERT_NE(node, nullptr);
    auto menuWrapper = node->CreateMenuNode(info);
    ASSERT_NE(menuWrapper, nullptr);
}

/**
 * @tc.name: MenuPrepareCallbackBattery005
 * @tc.desc: onPrepareMenuCallback path builds menu options from prepared items
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayMenuBatteryTest, MenuPrepareCallbackBattery005, TestSize.Level1)
{
    auto info = MakeInfo(true);
    auto items = MakeCustomItems("", true);
    info->onCreateCallback.onPrepareMenuCallback = [items](const std::vector<NG::MenuItemParam>&) {
        return items;
    };
    auto node = MakeOverlayNode(info);
    ASSERT_NE(node, nullptr);
    auto menuWrapper = node->CreateMenuNode(info);
    ASSERT_NE(menuWrapper, nullptr);
}

/**
 * @tc.name: MagnifierEdgeYBattery006
 * @tc.desc: UpdateMagnifierEdgeY resolves scale fallback and pattern bottom with hosted pattern
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayMenuBatteryTest, MagnifierEdgeYBattery006, TestSize.Level1)
{
    auto info = std::make_shared<SelectOverlayInfo>();
    info->menuInfo.menuIsShow = true;
    auto frameNode = SelectOverlayNode::CreateSelectOverlayNode(info);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    auto controller = AceType::MakeRefPtr<MagnifierController>(WeakPtr<Pattern>(pattern));
    float magnifierY = 10.0f;
    float patternVisibleBottom = 0.0f;
    float windowScale = 0.0f;
    int32_t screenHeight = 0;
    auto result = controller->UpdateMagnifierEdgeY(
        MockPipelineContext::GetCurrent(), magnifierY, patternVisibleBottom, windowScale, screenHeight);
    EXPECT_TRUE(result);
    EXPECT_FLOAT_EQ(windowScale, 1.0f);
}

/**
 * @tc.name: NewMaterialBackAnimationBattery007
 * @tc.desc: new material back select animation plays without crash for both directions
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayMenuBatteryTest, NewMaterialBackAnimationBattery007, TestSize.Level1)
{
    auto info = MakeInfo(true);
    auto node = MakeOverlayNode(info);
    ASSERT_NE(node, nullptr);
    node->PlayNewMaterialBackSelectAnimation(0);
    node->PlayNewMaterialBackSelectAnimation(1);
    EXPECT_NE(node, nullptr);
}

/**
 * @tc.name: BackAnimationBattery008
 * @tc.desc: back animation registration for forward and reverse directions
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayMenuBatteryTest, BackAnimationBattery008, TestSize.Level1)
{
    auto info = MakeInfo(true);
    auto node = MakeOverlayNode(info);
    ASSERT_NE(node, nullptr);
    node->BackAnimation(true);
    node->BackAnimation(false);
    EXPECT_NE(node, nullptr);
}
} // namespace OHOS::Ace::NG
