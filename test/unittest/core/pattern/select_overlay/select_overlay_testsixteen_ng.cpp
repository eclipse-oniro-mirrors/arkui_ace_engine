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
#include "base/geometry/ng/rect_t.h"
#include "base/memory/referenced.h"
#include "core/common/ace_application_info.h"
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
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/pipeline/base/constants.h"
#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const RectF SIXTEEN_FIRST_HANDLE(0, 0, 10, 10);
const RectF SIXTEEN_SECOND_HANDLE(10, 10, 10, 10);

class SixteenDisableFlagsGuard {
public:
    explicit SixteenDisableFlagsGuard(SystemServiceMenuDisableFlag flags)
        : originFlags_(AceApplicationInfo::GetInstance().GetTextMenuInfo().disableFlags)
    {
        AceApplicationInfo::GetInstance().textMenuInfo_.disableFlags = flags;
    }

    ~SixteenDisableFlagsGuard()
    {
        AceApplicationInfo::GetInstance().textMenuInfo_.disableFlags = originFlags_;
    }

private:
    SystemServiceMenuDisableFlag originFlags_;
};

class SixteenFontScaleGuard {
public:
    explicit SixteenFontScaleGuard(float fontScale)
        : originFontScale_(MockPipelineContext::GetCurrent()->fontScale_)
    {
        MockPipelineContext::GetCurrent()->SetFontScale(fontScale);
    }

    ~SixteenFontScaleGuard()
    {
        MockPipelineContext::GetCurrent()->SetFontScale(originFontScale_);
    }

private:
    float originFontScale_;
};

class SixteenApiGuard {
public:
    explicit SixteenApiGuard(int32_t apiVersion)
        : originApiVersion_(MockContainer::Current()->GetApiTargetVersion()),
          originMinPlatformVersion_(MockPipelineContext::GetCurrent()->GetMinPlatformVersion())
    {
        MockContainer::Current()->SetApiTargetVersion(apiVersion);
        MockPipelineContext::GetCurrent()->SetMinPlatformVersion(apiVersion);
    }

    ~SixteenApiGuard()
    {
        MockContainer::Current()->SetApiTargetVersion(originApiVersion_);
        MockPipelineContext::GetCurrent()->SetMinPlatformVersion(originMinPlatformVersion_);
    }

private:
    int32_t originApiVersion_;
    int32_t originMinPlatformVersion_;
};

class SixteenNullThemeManagerGuard {
public:
    SixteenNullThemeManagerGuard()
        : originThemeManager_(MockPipelineContext::GetCurrent()->GetThemeManager())
    {
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        EXPECT_CALL(*themeManager, GetTheme(_))
            .WillRepeatedly(Return(AceType::MakeRefPtr<SelectTheme>()));
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly(Return(AceType::MakeRefPtr<SelectTheme>()));
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    }

    ~SixteenNullThemeManagerGuard()
    {
        MockPipelineContext::GetCurrent()->SetThemeManager(originThemeManager_);
    }

private:
    RefPtr<ThemeManager> originThemeManager_;
};

RefPtr<MockThemeManager> PrepareSixteenThemeManager(const RefPtr<TextOverlayTheme>& textOverlayTheme)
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

std::shared_ptr<SelectOverlayInfo> CreateSixteenInfo()
{
    auto info = std::make_shared<SelectOverlayInfo>();
    info->firstHandle.paintRect = SIXTEEN_FIRST_HANDLE;
    info->firstHandle.isShow = true;
    info->secondHandle.paintRect = SIXTEEN_SECOND_HANDLE;
    info->secondHandle.isShow = true;
    info->isSingleHandle = false;
    info->menuInfo.menuIsShow = true;
    info->menuInfo.showCut = true;
    info->menuInfo.showCopy = true;
    info->menuInfo.showPaste = true;
    info->menuInfo.showCopyAll = true;
    info->menuInfo.showTranslate = true;
    info->menuInfo.showSearch = true;
    info->menuInfo.showShare = true;
    info->menuInfo.showAIWrite = true;
    info->menuInfo.showCameraInput = true;
    info->menuInfo.showTranslateInput = true;
    info->menuInfo.showAutoFill = true;
    info->menuInfo.isAskCeliaEnabled = true;
    info->menuInfo.aiMenuOptionType = TextDataDetectType::PHONE_NUMBER;
    return info;
}

RefPtr<SelectOverlayNode> CreateSixteenNode(const std::shared_ptr<SelectOverlayInfo>& info)
{
    return AceType::DynamicCast<SelectOverlayNode>(SelectOverlayNode::CreateSelectOverlayNode(info));
}
} // namespace

class SelectOverlaySixteenTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();

protected:
    RefPtr<SelectOverlayNode> CreateNode(const std::shared_ptr<SelectOverlayInfo>& info);
};

void SelectOverlaySixteenTestNg::SetUpTestCase()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    PrepareSixteenThemeManager(AceType::MakeRefPtr<TextOverlayTheme>());
}

void SelectOverlaySixteenTestNg::TearDownTestCase()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

RefPtr<SelectOverlayNode> SelectOverlaySixteenTestNg::CreateNode(const std::shared_ptr<SelectOverlayInfo>& info)
{
    return CreateSixteenNode(info);
}

/**
 * @tc.name: ToolbarShowBasicWidthArms001
 * @tc.desc: Test toolbar basic show methods with width and flag matrix.
 * @tc.target: select_overlay_node.cpp:1444:0
 * @tc.target: select_overlay_node.cpp:1445:0
 * @tc.target: select_overlay_node.cpp:1452:0
 * @tc.target: select_overlay_node.cpp:4484:1
 * @tc.target: select_overlay_node.cpp:4501:1
 * @tc.target: select_overlay_node.cpp:4507:0
 * @tc.target: select_overlay_node.cpp:4507:1
 * @tc.target: select_overlay_node.cpp:4534:0
 * @tc.target: select_overlay_node.cpp:4540:0
 * @tc.target: select_overlay_node.cpp:4540:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlaySixteenTestNg, ToolbarShowBasicWidthArms001, TestSize.Level1)
{
    SixteenApiGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto info = CreateSixteenInfo();
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    node->isDefaultBtnOverMaxWidth_ = false;
    float allocated = 0.0f;
    {
        SixteenFontScaleGuard fontScaleGuard(3.0f);
        node->ShowCopyAll(10000.0f, allocated, info, std::string("selectall"));
        EXPECT_TRUE(node->isShowInDefaultMenu_[3]);
    }
    node->isDefaultBtnOverMaxWidth_ = false;
    allocated = 0.0f;
    node->ShowCopyAll(1.0f, allocated, info, std::string("selectall"));
    EXPECT_TRUE(node->isDefaultBtnOverMaxWidth_);
    node->isDefaultBtnOverMaxWidth_ = false;
    allocated = 0.0f;
    {
        SixteenDisableFlagsGuard flagsGuard(DISABLE_NORMAL_FLAG);
        node->ShowAutoFill(10000.0f, allocated, info, std::string("autofill"));
        EXPECT_TRUE(node->isShowInDefaultMenu_[11]);
        node->isDefaultBtnOverMaxWidth_ = false;
        allocated = 0.0f;
        node->ShowAutoFill(1.0f, allocated, info, std::string("autofill"));
        EXPECT_TRUE(node->isDefaultBtnOverMaxWidth_);
        node->isDefaultBtnOverMaxWidth_ = false;
        allocated = 0.0f;
        node->AddSystemAutoFillSubMenuOptions(10000.0f, info);
        node->AddSystemAutoFillSubMenuOptions(1.0f, info);
        EXPECT_FALSE(node->isDefaultBtnOverMaxWidth_);
        auto offInfo = CreateSixteenInfo();
        offInfo->menuInfo.showAutoFill = false;
        node->isDefaultBtnOverMaxWidth_ = false;
        allocated = 0.0f;
        node->ShowAutoFill(10000.0f, allocated, offInfo, std::string("autofill"));
        EXPECT_TRUE(node->isShowInDefaultMenu_[11]);
    }
}

/**
 * @tc.name: ToolbarShowAdvancedWidthArms001
 * @tc.desc: Test toolbar translate search share with api guard and width arms.
 * @tc.target: select_overlay_node.cpp:4556:1
 * @tc.target: select_overlay_node.cpp:4582:1
 * @tc.target: select_overlay_node.cpp:4592:1
 * @tc.target: select_overlay_node.cpp:4608:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlaySixteenTestNg, ToolbarShowAdvancedWidthArms001, TestSize.Level1)
{
    {
        SixteenApiGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
        auto info = CreateSixteenInfo();
        auto node = CreateNode(info);
        ASSERT_NE(node, nullptr);
        node->isDefaultBtnOverMaxWidth_ = false;
        float allocated = 0.0f;
        node->ShowTranslate(10000.0f, allocated, info, std::string("translate"));
        node->ShowSearch(10000.0f, allocated, info, std::string("search"));
        node->ShowShare(10000.0f, allocated, info, std::string("share"));
        EXPECT_TRUE(node->isShowInDefaultMenu_[4]);
        EXPECT_TRUE(node->isShowInDefaultMenu_[5]);
        EXPECT_TRUE(node->isShowInDefaultMenu_[6]);
    }
    {
        SixteenApiGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
        SixteenDisableFlagsGuard flagsGuard(DISABLE_NORMAL_FLAG);
        auto info = CreateSixteenInfo();
        auto node = CreateNode(info);
        ASSERT_NE(node, nullptr);
        float allocated = 0.0f;
        node->ShowTranslate(10000.0f, allocated, info, std::string("translate"));
        EXPECT_TRUE(node->isShowInDefaultMenu_[4]);
        node->isDefaultBtnOverMaxWidth_ = false;
        allocated = 0.0f;
        node->ShowSearch(10000.0f, allocated, info, std::string("search"));
        EXPECT_TRUE(node->isShowInDefaultMenu_[5]);
        node->isDefaultBtnOverMaxWidth_ = false;
        allocated = 0.0f;
        node->ShowSearch(1.0f, allocated, info, std::string("search"));
        EXPECT_TRUE(node->isDefaultBtnOverMaxWidth_);
        node->isDefaultBtnOverMaxWidth_ = false;
        allocated = 0.0f;
        node->ShowShare(10000.0f, allocated, info, std::string("share"));
        EXPECT_TRUE(node->isShowInDefaultMenu_[6]);
    }
}

/**
 * @tc.name: CreateMenuItemsRemainderWidthArms001
 * @tc.desc: Test create menu items remainder width and first option ellipsis.
 * @tc.target: select_overlay_node.cpp:1550:2
 * @tc.target: select_overlay_node.cpp:4802:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlaySixteenTestNg, CreateMenuItemsRemainderWidthArms001, TestSize.Level1)
{
    SixteenApiGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto info = CreateSixteenInfo();
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    std::vector<NG::MenuOptionsParam> menuItems;
    NG::MenuOptionsParam firstItem;
    firstItem.id = "SixteenFirst";
    firstItem.content = std::string("first option");
    menuItems.push_back(firstItem);
    NG::MenuOptionsParam secondItem;
    secondItem.id = "SixteenSecond";
    secondItem.content = std::string("second option");
    menuItems.push_back(secondItem);
    auto narrowIndex = node->AddCreateMenuItems(menuItems, info, 1.0f);
    EXPECT_EQ(narrowIndex, 0);
    auto wideIndex = node->AddCreateMenuItems(menuItems, info, 10000.0f);
    EXPECT_EQ(wideIndex, 1);
    std::vector<NG::MenuOptionsParam> pasteItems;
    NG::MenuOptionsParam pasteItem;
    pasteItem.id = OH_DEFAULT_PASTE;
    pasteItem.content = std::string("paste");
    pasteItems.push_back(pasteItem);
    auto pasteIndex = node->AddCreateMenuItems(pasteItems, info, 10000.0f);
    EXPECT_GE(pasteIndex, 0);
}

/**
 * @tc.name: BackButtonPaddingAgingArms001
 * @tc.desc: Test back button padding with aging font scale and registered overlay.
 * @tc.target: select_overlay_node.cpp:1606:1
 * @tc.target: select_overlay_node.cpp:1614:0
 * @tc.target: select_overlay_node.cpp:1614:1
 * @tc.target: select_overlay_node.cpp:1639:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlaySixteenTestNg, BackButtonPaddingAgingArms001, TestSize.Level1)
{
    auto originFontScale = MockPipelineContext::GetCurrent()->fontScale_;
    RefPtr<PipelineContext> pipeline = MockPipelineContext::GetCurrent();
    auto originOverlayItem = pipeline->GetSelectOverlayManager()->selectOverlayItem_;
    auto info = CreateSixteenInfo();
    NG::MenuOptionsParam extensionItem;
    extensionItem.id = "SixteenExtension";
    extensionItem.content = std::string("extension");
    info->menuOptionItems.push_back(extensionItem);
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    auto selectMenu = AceType::DynamicCast<FrameNode>(node->GetFirstChild());
    ASSERT_NE(selectMenu, nullptr);
    selectMenu->GetGeometryNode()->SetFrameSize(SizeF(400.0f, 100.0f));
    pipeline->GetSelectOverlayManager()->selectOverlayItem_ = AceType::WeakClaim(AceType::RawPtr(node));
    MockPipelineContext::GetCurrent()->SetFontScale(3.0f);
    {
        SixteenApiGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
        node->UpdateMenuOptions(info);
        ASSERT_NE(node->backButton_, nullptr);
        auto* paddingSymbol = node->backButton_->GetLayoutProperty()->GetPaddingProperty().get();
        ASSERT_NE(paddingSymbol, nullptr);
        ASSERT_TRUE(paddingSymbol->top.has_value());
        EXPECT_FLOAT_EQ(paddingSymbol->top->GetDimension().Value(), 0.0f);
    }
    {
        SixteenApiGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN));
        node->UpdateMenuOptions(info);
        ASSERT_NE(node->backButton_, nullptr);
        auto* paddingPlain = node->backButton_->GetLayoutProperty()->GetPaddingProperty().get();
        ASSERT_NE(paddingPlain, nullptr);
        ASSERT_TRUE(paddingPlain->top.has_value());
        EXPECT_FLOAT_EQ(paddingPlain->top->GetDimension().Value(), 30.0f);
    }
    pipeline->GetSelectOverlayManager()->selectOverlayItem_ = originOverlayItem;
    MockPipelineContext::GetCurrent()->SetFontScale(originFontScale);
}

/**
 * @tc.name: FlexibleOptionsParamsThemeArms001
 * @tc.desc: Test flexible options params with prepared theme and flag matrix.
 * @tc.target: select_overlay_node.cpp:3853:1
 * @tc.target: select_overlay_node.cpp:3860:1
 * @tc.target: select_overlay_node.cpp:3869:1
 * @tc.target: select_overlay_node.cpp:3880:1
 * @tc.target: select_overlay_node.cpp:3886:4
 * @tc.target: select_overlay_node.cpp:3888:1
 * @tc.target: select_overlay_node.cpp:3889:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlaySixteenTestNg, FlexibleOptionsParamsThemeArms001, TestSize.Level1)
{
    SixteenDisableFlagsGuard flagsGuard(DISABLE_NORMAL_FLAG);
    SixteenApiGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto info = CreateSixteenInfo();
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    std::vector<std::string> paramIds;
    auto params = node->GetDefaultOptionsParams(info, paramIds);
    EXPECT_FALSE(params.empty());
    for (auto& shown : node->isShowInDefaultMenu_) {
        shown = true;
    }
    node->isShowInDefaultMenu_[7] = false;
    node->isShowInDefaultMenu_[8] = false;
    node->isShowInDefaultMenu_[9] = false;
    node->isShowInDefaultMenu_[10] = false;
    node->isShowInDefaultMenu_[12] = false;
    std::vector<std::string> flexibleParamIds;
    auto flexibleParams = node->GetDefaultOptionsParams(info, flexibleParamIds);
    EXPECT_FALSE(flexibleParams.empty());
    EXPECT_EQ(flexibleParamIds.back(), OH_DEFAULT_TRANSLATE_INPUT);
    auto offInfo = CreateSixteenInfo();
    offInfo->menuInfo.showTranslateInput = false;
    std::vector<std::string> offParamIds;
    auto offParams = node->GetDefaultOptionsParams(offInfo, offParamIds);
    EXPECT_FALSE(offParams.empty());
    SixteenNullThemeManagerGuard themeGuard;
    std::vector<OptionParam> nullParams;
    std::vector<std::string> nullParamIds;
    node->GetFlexibleOptionsParams(info, nullParams, nullParamIds);
    EXPECT_EQ(nullParams.size(), 5u);
    EXPECT_EQ(nullParamIds.back(), OH_DEFAULT_TRANSLATE_INPUT);
    for (auto& param : nullParams) {
        EXPECT_TRUE(param.value.empty());
        EXPECT_TRUE(param.icon.empty());
    }
}

/**
 * @tc.name: OptionsParamsSystemFlagsArms001
 * @tc.desc: Test options params system flags with api and disable flag matrix.
 * @tc.target: select_overlay_node.cpp:1758:2
 * @tc.target: select_overlay_node.cpp:1765:0
 * @tc.target: select_overlay_node.cpp:1770:0
 * @tc.target: select_overlay_node.cpp:1783:2
 * @tc.target: select_overlay_node.cpp:1789:0
 * @tc.target: select_overlay_node.cpp:1789:2
 * @tc.target: select_overlay_node.cpp:1789:3
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlaySixteenTestNg, OptionsParamsSystemFlagsArms001, TestSize.Level1)
{
    {
        SixteenApiGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
        SixteenDisableFlagsGuard flagsGuard(DISABLE_NORMAL_FLAG);
        auto info = CreateSixteenInfo();
        auto node = CreateNode(info);
        ASSERT_NE(node, nullptr);
        auto menuNode = node->CreateMenuNode(info);
        EXPECT_NE(menuNode, nullptr);
    }
    {
        SixteenApiGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
        SixteenDisableFlagsGuard flagsGuard(DISABLE_ALL_FLAG);
        auto info = CreateSixteenInfo();
        auto node = CreateNode(info);
        ASSERT_NE(node, nullptr);
        auto menuNode = node->CreateMenuNode(info);
        EXPECT_NE(menuNode, nullptr);
    }
    {
        SixteenApiGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN));
        auto info = CreateSixteenInfo();
        auto node = CreateNode(info);
        ASSERT_NE(node, nullptr);
        auto menuNode = node->CreateMenuNode(info);
        EXPECT_NE(menuNode, nullptr);
    }
}

/**
 * @tc.name: AIMenuOptionIdsBattery001
 * @tc.desc: Test AI menu option id chain with each id variant.
 * @tc.target: select_overlay_node.cpp:161:3
 * @tc.target: select_overlay_node.cpp:161:5
 * @tc.target: select_overlay_node.cpp:162:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlaySixteenTestNg, AIMenuOptionIdsBattery001, TestSize.Level1)
{
    SixteenApiGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto info = CreateSixteenInfo();
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    std::vector<std::string> aiIds = { OH_DEFAULT_AI_MENU_PHONE, OH_DEFAULT_AI_MENU_URL, OH_DEFAULT_AI_MENU_EMAIL,
        OH_DEFAULT_AI_MENU_ADDRESS, OH_DEFAULT_AI_MENU_DATETIME, OH_DEFAULT_CUT };
    std::vector<NG::MenuOptionsParam> menuItems;
    for (const auto& id : aiIds) {
        NG::MenuOptionsParam item;
        item.id = id;
        item.content = std::string("option");
        menuItems.push_back(item);
    }
    std::vector<OptionParam> params;
    std::vector<std::string> paramIds;
    node->AddCreateMenuExtensionMenuParams(menuItems, info, 0, params, paramIds);
    EXPECT_EQ(paramIds.size(), aiIds.size());
}

/**
 * @tc.name: SystemMenuItemParamsFlagsArms001
 * @tc.desc: Test system menu item params with autofill disabled and askcelia enabled.
 * @tc.target: select_overlay_node.cpp:4859:0
 * @tc.target: select_overlay_node.cpp:4884:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlaySixteenTestNg, SystemMenuItemParamsFlagsArms001, TestSize.Level1)
{
    SixteenApiGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto info = CreateSixteenInfo();
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    {
        SixteenDisableFlagsGuard flagsGuard(DISABLE_NORMAL_FLAG);
        auto enabledParams = SelectOverlayNode::GetSystemMenuItemParams(info);
        EXPECT_FALSE(enabledParams.empty());
    }
    {
        SixteenDisableFlagsGuard flagsGuard(DISABLE_AUTO_FILL_FLAG);
        auto disabledParams = SelectOverlayNode::GetSystemMenuItemParams(info);
        EXPECT_FALSE(disabledParams.empty());
    }
}
} // namespace OHOS::Ace::NG
