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
#include "base/geometry/ng/size_t.h"
#include "base/memory/referenced.h"
#include "core/components/select/select_theme.h"
#include "core/components/text_overlay/text_overlay_theme.h"
#include "core/components/theme/icon_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/layout/layout_property.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/manager/avoid_info/avoid_info_manager.h"
#include "core/components_ng/pattern/button/button_pattern.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/menu/menu_pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_layout_algorithm.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_node.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"
#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr float TEST_MENU_WIDTH = 150.0f;
constexpr float TEST_MENU_HEIGHT = 60.0f;
const RectF TEST_SHOW_AREA(0.0f, 0.0f, 1080.0f, 2400.0f);
const RectF TEST_FIRST_HANDLE(100.0f, 200.0f, 20.0f, 40.0f);
const RectF TEST_SECOND_HANDLE(300.0f, 200.0f, 20.0f, 40.0f);
const RectF TEST_SELECT_AREA(100.0f, 200.0f, 220.0f, 40.0f);

SafeAreaInsets MakeTenSafeAreaTop(uint32_t length)
{
    SafeAreaInsets::Inset zero;
    SafeAreaInsets::Inset top { 0, length };
    return SafeAreaInsets(zero, top, zero, zero);
}

RefPtr<MockThemeManager> PrepareTenThemeManager(
    const RefPtr<TextOverlayTheme>& textOverlayTheme = AceType::MakeRefPtr<TextOverlayTheme>(),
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
        return textOverlayTheme;
    };
    EXPECT_CALL(*themeManager, GetTheme(_))
        .WillRepeatedly([getTheme](ThemeType type) -> RefPtr<Theme> { return getTheme(type); });
    EXPECT_CALL(*themeManager, GetTheme(_, _))
        .WillRepeatedly([getTheme](ThemeType type, int32_t) -> RefPtr<Theme> { return getTheme(type); });
    return themeManager;
}

std::shared_ptr<SelectOverlayInfo> CreateTenInfo()
{
    auto info = std::make_shared<SelectOverlayInfo>();
    info->firstHandle.paintRect = TEST_FIRST_HANDLE;
    info->firstHandle.isShow = true;
    info->secondHandle.paintRect = TEST_SECOND_HANDLE;
    info->secondHandle.isShow = true;
    info->isSingleHandle = false;
    info->showArea = TEST_SHOW_AREA;
    info->selectArea = TEST_SELECT_AREA;
    info->menuInfo.menuIsShow = true;
    return info;
}

RefPtr<LayoutWrapperNode> CreateTenWrapper(const RefPtr<FrameNode>& host, const SizeF& frameSize)
{
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    geometryNode->SetFrameSize(frameSize);
    return AceType::MakeRefPtr<LayoutWrapperNode>(host, geometryNode, host->GetLayoutProperty());
}

RefPtr<LayoutWrapperNode> CreateTenChildWrapper(const std::string& tag, const SizeF& size)
{
    auto child = FrameNode::CreateFrameNode(
        tag, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    geometryNode->SetFrameSize(size);
    return AceType::MakeRefPtr<LayoutWrapperNode>(child, geometryNode, child->GetLayoutProperty());
}
} // namespace

class SelectOverlayTenTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();

protected:
    RefPtr<SelectOverlayLayoutAlgorithm> CreateAlgorithm(const std::shared_ptr<SelectOverlayInfo>& info);
    RefPtr<SelectOverlayNode> CreateTenNode(const std::shared_ptr<SelectOverlayInfo>& info);
};

void SelectOverlayTenTestNg::SetUpTestCase()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    PrepareTenThemeManager();
}

void SelectOverlayTenTestNg::TearDownTestCase()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

RefPtr<SelectOverlayNode> SelectOverlayTenTestNg::CreateTenNode(const std::shared_ptr<SelectOverlayInfo>& info)
{
    return AceType::DynamicCast<SelectOverlayNode>(SelectOverlayNode::CreateSelectOverlayNode(info));
}

RefPtr<SelectOverlayLayoutAlgorithm> SelectOverlayTenTestNg::CreateAlgorithm(
    const std::shared_ptr<SelectOverlayInfo>& info)
{
    auto node = CreateTenNode(info);
    if (!node) {
        return nullptr;
    }
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    if (!pattern) {
        return nullptr;
    }
    return AceType::DynamicCast<SelectOverlayLayoutAlgorithm>(pattern->CreateLayoutAlgorithm());
}

/**
 * @tc.name: MeasureChildSelectMenuTag001
 * @tc.desc: Test MeasureChild when custom menu node tag is SelectMenu.
 * @tc.target: select_overlay_layout_algorithm.cpp:87:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, MeasureChildSelectMenuTag001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->menuInfo.menuBuilder = []() {};
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    auto algorithm = AceType::DynamicCast<SelectOverlayLayoutAlgorithm>(pattern->CreateLayoutAlgorithm());
    ASSERT_NE(algorithm, nullptr);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto menuWrapper = CreateTenChildWrapper("SelectMenu", SizeF(TEST_MENU_WIDTH, TEST_MENU_HEIGHT));
    wrapper->AppendChild(menuWrapper);
    algorithm->MeasureChild(AceType::RawPtr(wrapper));
    EXPECT_EQ(wrapper->GetAllChildrenWithBuild().size(), 1);
}

/**
 * @tc.name: MeasureChildCustomMenuMaxHeight001
 * @tc.desc: Test MeasureChild when custom menu max height is not greater than zero.
 * @tc.target: select_overlay_layout_algorithm.cpp:90:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, MeasureChildCustomMenuMaxHeight001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->menuInfo.menuBuilder = []() {};
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    auto algorithm = AceType::DynamicCast<SelectOverlayLayoutAlgorithm>(pattern->CreateLayoutAlgorithm());
    ASSERT_NE(algorithm, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetDisplayWindowRectInfo(Rect(0.0f, 0.0f, 100.0f, 0.0f));
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto menuWrapper = CreateTenChildWrapper("Row", SizeF(TEST_MENU_WIDTH, TEST_MENU_HEIGHT));
    wrapper->AppendChild(menuWrapper);
    algorithm->MeasureChild(AceType::RawPtr(wrapper));
    pipeline->SetDisplayWindowRectInfo(Rect(0.0f, 0.0f, 1080.0f, 2400.0f));
    EXPECT_EQ(wrapper->GetAllChildrenWithBuild().size(), 1);
}

/**
 * @tc.name: CalculateCustomMenuLayoutConstraintArms001
 * @tc.desc: Test CalculateCustomMenuLayoutConstraint with new avoid and mouse flags.
 * @tc.target: select_overlay_layout_algorithm.cpp:136:0
 * @tc.target: select_overlay_layout_algorithm.cpp:137:0
 * @tc.target: select_overlay_layout_algorithm.cpp:141:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, CalculateCustomMenuLayoutConstraintArms001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    LayoutConstraintF constraint;
    constraint.maxSize = SizeF(1080.0f, 2000.0f);
    info->isNewAvoid = true;
    info->isUsingMouse = true;
    algorithm->CalculateCustomMenuLayoutConstraint(AceType::RawPtr(wrapper), constraint);
    EXPECT_FLOAT_EQ(constraint.selfIdealSize.Height().value_or(-1.0f), 2000.0f);
    info->isNewAvoid = false;
    info->isUsingMouse = false;
    algorithm->CalculateCustomMenuLayoutConstraint(AceType::RawPtr(wrapper), constraint);
    EXPECT_GT(constraint.selfIdealSize.Height().value_or(-1.0f), 0.0f);
}

/**
 * @tc.name: CalculateCustomMenuByMouseOffsetXArms001
 * @tc.desc: Test mouse offset X adjustments for no overflow, clamp and half menu cases.
 * @tc.target: select_overlay_layout_algorithm.cpp:159:0
 * @tc.target: select_overlay_layout_algorithm.cpp:162:1
 * @tc.target: select_overlay_layout_algorithm.cpp:164:0
 * @tc.target: select_overlay_layout_algorithm.cpp:164:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, CalculateCustomMenuByMouseOffsetXArms001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto menuWrapper = CreateTenChildWrapper("Row", SizeF(50.0f, 40.0f));
    wrapper->AppendChild(menuWrapper);
    LayoutConstraintF constraint = { .selfIdealSize = OptionalSizeF(100.0f, 100.0f) };
    node->GetLayoutProperty()->layoutConstraint_ = constraint;
    info->rightClickOffset = OffsetF(10.0f, 10.0f);
    auto offset = algorithm->CalculateCustomMenuByMouseOffset(AceType::RawPtr(wrapper));
    EXPECT_FLOAT_EQ(offset.GetX(), 10.0f);
    menuWrapper->GetGeometryNode()->SetFrameSize(SizeF(80.0f, 40.0f));
    info->rightClickOffset = OffsetF(30.0f, 10.0f);
    offset = algorithm->CalculateCustomMenuByMouseOffset(AceType::RawPtr(wrapper));
    EXPECT_FLOAT_EQ(offset.GetX(), 20.0f);
    menuWrapper->GetGeometryNode()->SetFrameSize(SizeF(150.0f, 40.0f));
    info->rightClickOffset = OffsetF(10.0f, 10.0f);
    offset = algorithm->CalculateCustomMenuByMouseOffset(AceType::RawPtr(wrapper));
    EXPECT_FLOAT_EQ(offset.GetX(), -65.0f);
}

/**
 * @tc.name: CalculateCustomMenuByMouseOffsetYArms001
 * @tc.desc: Test mouse offset Y adjustments for no overflow, move up and keyboard cases.
 * @tc.target: select_overlay_layout_algorithm.cpp:176:0
 * @tc.target: select_overlay_layout_algorithm.cpp:178:0
 * @tc.target: select_overlay_layout_algorithm.cpp:182:1
 * @tc.target: select_overlay_layout_algorithm.cpp:185:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, CalculateCustomMenuByMouseOffsetYArms001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto menuWrapper = CreateTenChildWrapper("Row", SizeF(50.0f, 50.0f));
    wrapper->AppendChild(menuWrapper);
    LayoutConstraintF constraint = { .selfIdealSize = OptionalSizeF(100.0f, 100.0f) };
    node->GetLayoutProperty()->layoutConstraint_ = constraint;
    auto pipeline = MockPipelineContext::GetCurrent();
    auto safeAreaManager = pipeline->GetSafeAreaManager();
    SafeAreaInsets::Inset keyboard = { 100, 140 };
    safeAreaManager->keyboardInset_ = SafeAreaInsets::Inset(keyboard);
    info->rightClickOffset = OffsetF(10.0f, 10.0f);
    auto offset = algorithm->CalculateCustomMenuByMouseOffset(AceType::RawPtr(wrapper));
    EXPECT_FLOAT_EQ(offset.GetY(), 10.0f);
    info->rightClickOffset = OffsetF(10.0f, 80.0f);
    offset = algorithm->CalculateCustomMenuByMouseOffset(AceType::RawPtr(wrapper));
    EXPECT_FLOAT_EQ(offset.GetY(), 30.0f);
    menuWrapper->GetGeometryNode()->SetFrameSize(SizeF(50.0f, 70.0f));
    info->rightClickOffset = OffsetF(10.0f, 15.0f);
    pipeline->UpdateSystemSafeArea(MakeTenSafeAreaTop(100));
    offset = algorithm->CalculateCustomMenuByMouseOffset(AceType::RawPtr(wrapper));
    EXPECT_FLOAT_EQ(offset.GetY(), 100.0f);
    safeAreaManager->keyboardInset_ = SafeAreaInsets::Inset();
    pipeline->UpdateSystemSafeArea(SafeAreaInsets());
}

/**
 * @tc.name: LayoutModeArms001
 * @tc.desc: Test Layout with ALL mode and HANDLE_ONLY mode.
 * @tc.target: select_overlay_layout_algorithm.cpp:199:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, LayoutModeArms001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    auto algorithm = AceType::DynamicCast<SelectOverlayLayoutAlgorithm>(pattern->CreateLayoutAlgorithm());
    ASSERT_NE(algorithm, nullptr);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    pattern->overlayMode_ = SelectOverlayMode::ALL;
    algorithm->Layout(AceType::RawPtr(wrapper));
    EXPECT_NE(node->GetPattern<SelectOverlayPattern>(), nullptr);
    pattern->overlayMode_ = SelectOverlayMode::HANDLE_ONLY;
    algorithm->Layout(AceType::RawPtr(wrapper));
    EXPECT_EQ(pattern->GetMode(), SelectOverlayMode::HANDLE_ONLY);
}

/**
 * @tc.name: LayoutChildCustomMenuLoop001
 * @tc.desc: Test LayoutChild with custom menu builder iterates all children.
 * @tc.target: select_overlay_layout_algorithm.cpp:214:0
 * @tc.target: select_overlay_layout_algorithm.cpp:215:0
 * @tc.target: select_overlay_layout_algorithm.cpp:215:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, LayoutChildCustomMenuLoop001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->menuInfo.menuBuilder = []() {};
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    auto algorithm = AceType::DynamicCast<SelectOverlayLayoutAlgorithm>(pattern->CreateLayoutAlgorithm());
    ASSERT_NE(algorithm, nullptr);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto menuWrapper = CreateTenChildWrapper("Row", SizeF(TEST_MENU_WIDTH, TEST_MENU_HEIGHT));
    auto subWrapper = CreateTenChildWrapper("Row", SizeF(100.0f, 40.0f));
    wrapper->AppendChild(menuWrapper);
    wrapper->AppendChild(subWrapper);
    pattern->overlayMode_ = SelectOverlayMode::ALL;
    algorithm->LayoutChild(AceType::RawPtr(wrapper), pattern->GetMode());
    EXPECT_NE(menuWrapper->GetGeometryNode(), nullptr);
}

/**
 * @tc.name: ShouldSkipMenuLayoutHandleMatrix001
 * @tc.desc: Test ShouldSkipMenuLayout with handle show and region visible combos.
 * @tc.target: none (regression case, no uncovered branch arm driven)
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, ShouldSkipMenuLayoutHandleMatrix001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto menuWrapper = CreateTenChildWrapper("Row", SizeF(TEST_MENU_WIDTH, TEST_MENU_HEIGHT));
    info->firstHandle.isShow = false;
    info->secondHandle.isShow = false;
    info->isSelectRegionVisible = true;
    EXPECT_FALSE(algorithm->ShouldSkipMenuLayout(AceType::RawPtr(wrapper), menuWrapper));
    EXPECT_TRUE(menuWrapper->IsActive());
    info->firstHandle.isShow = false;
    info->secondHandle.isShow = true;
    EXPECT_FALSE(algorithm->ShouldSkipMenuLayout(AceType::RawPtr(wrapper), menuWrapper));
    info->secondHandle.isShow = false;
    info->isSelectRegionVisible = false;
    EXPECT_TRUE(algorithm->ShouldSkipMenuLayout(AceType::RawPtr(wrapper), menuWrapper));
    EXPECT_FALSE(menuWrapper->IsActive());
}

/**
 * @tc.name: ShouldSkipMenuLayoutInactiveByHandle001
 * @tc.desc: Test ShouldSkipMenuLayout inactivate menu when handles unshown.
 * @tc.target: select_overlay_layout_algorithm.cpp:228:3
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, ShouldSkipMenuLayoutInactiveByHandle001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->useFullScreen = false;
    info->firstHandle.isShow = false;
    info->secondHandle.isShow = false;
    info->isSelectRegionVisible = false;
    info->isNewAvoid = false;
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto menuWrapper = CreateTenChildWrapper("Row", SizeF(TEST_MENU_WIDTH, TEST_MENU_HEIGHT));
    EXPECT_TRUE(algorithm->ShouldSkipMenuLayout(AceType::RawPtr(wrapper), menuWrapper));
    EXPECT_FALSE(menuWrapper->IsActive());
    info->isUsingMouse = true;
    EXPECT_FALSE(algorithm->ShouldSkipMenuLayout(AceType::RawPtr(wrapper), menuWrapper));
    info->isUsingMouse = false;
    info->isNewAvoid = true;
    EXPECT_FALSE(algorithm->ShouldSkipMenuLayout(AceType::RawPtr(wrapper), menuWrapper));
    EXPECT_TRUE(menuWrapper->IsActive());
}

/**
 * @tc.name: LayoutMenuAndGetOffsetMousePath001
 * @tc.desc: Test LayoutMenuAndGetOffset uses mouse offset path when using mouse.
 * @tc.target: select_overlay_layout_algorithm.cpp:240:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, LayoutMenuAndGetOffsetMousePath001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->rightClickOffset = OffsetF(30.0f, 30.0f);
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto menuWrapper = CreateTenChildWrapper("Row", SizeF(100.0f, 40.0f));
    wrapper->AppendChild(menuWrapper);
    LayoutConstraintF constraint = { .selfIdealSize = OptionalSizeF(1000.0f, 1000.0f) };
    node->GetLayoutProperty()->layoutConstraint_ = constraint;
    info->isUsingMouse = true;
    auto menuOffset = algorithm->LayoutMenuAndGetOffset(AceType::RawPtr(wrapper), menuWrapper);
    EXPECT_FLOAT_EQ(menuOffset.GetX(), 30.0f);
    EXPECT_FLOAT_EQ(menuOffset.GetY(), 30.0f);
    info->isUsingMouse = false;
}

/**
 * @tc.name: LayoutMoreButtonArms001
 * @tc.desc: Test LayoutMoreButton placement for wide menu with normal and reverse layout.
 * @tc.target: select_overlay_layout_algorithm.cpp:262:0
 * @tc.target: select_overlay_layout_algorithm.cpp:264:0
 * @tc.target: select_overlay_layout_algorithm.cpp:264:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, LayoutMoreButtonArms001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->menuInfo.menuIsShow = true;
    info->menuInfo.menuDisable = false;
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto menuWrapper = CreateTenChildWrapper("Row", SizeF(200.0f, 50.0f));
    auto buttonWrapper = CreateTenChildWrapper("Row", SizeF(40.0f, 40.0f));
    wrapper->AppendChild(menuWrapper);
    wrapper->AppendChild(buttonWrapper);
    OffsetF menuOffset(50.0f, 100.0f);
    auto button = algorithm->LayoutMoreButton(
        AceType::RawPtr(wrapper), menuWrapper, menuOffset, SelectOverlayMode::ALL);
    ASSERT_NE(button, nullptr);
    EXPECT_TRUE(algorithm->GetHasExtensionMenu());
    auto normalOffset = buttonWrapper->GetGeometryNode()->GetMarginFrameOffset();
    node->GetLayoutProperty()->UpdateLayoutDirection(TextDirection::RTL);
    algorithm->LayoutMoreButton(AceType::RawPtr(wrapper), menuWrapper, menuOffset, SelectOverlayMode::ALL);
    auto reverseOffset = buttonWrapper->GetGeometryNode()->GetMarginFrameOffset();
    EXPECT_FLOAT_EQ(reverseOffset.GetX(), 50.0f);
    EXPECT_FLOAT_EQ(normalOffset.GetX(), 50.0f + 200.0f - 40.0f);
}

/**
 * @tc.name: SyncSelectMenuPaintRectHeightZero001
 * @tc.desc: Test SyncSelectMenuPaintRectToExtensionMenu skips zero height rect.
 * @tc.target: select_overlay_layout_algorithm.cpp:291:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, SyncSelectMenuPaintRectHeightZero001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    node->CreateToolBar();
    ASSERT_NE(node->selectMenu_, nullptr);
    node->backButton_ = FrameNode::GetOrCreateFrameNode("SelectMoreOrBackButton",
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    ASSERT_NE(node->backButton_, nullptr);
    auto parentWrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto menuWrapper = CreateTenWrapper(node->selectMenu_, SizeF(TEST_MENU_WIDTH, TEST_MENU_HEIGHT));
    auto backButtonWrapper = CreateTenWrapper(node->backButton_, SizeF(40.0f, 40.0f));
    auto extensionMenu = FrameNode::GetOrCreateFrameNode(V2::MENU_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() {
            return AceType::MakeRefPtr<MenuPattern>(1, "", MenuType::SELECT_OVERLAY_EXTENSION_MENU);
        });
    ASSERT_NE(extensionMenu, nullptr);
    auto extensionWrapper = CreateTenWrapper(extensionMenu, SizeF(100.0f, 200.0f));
    parentWrapper->AppendChild(menuWrapper);
    parentWrapper->AppendChild(backButtonWrapper);
    parentWrapper->AppendChild(extensionWrapper);
    auto extensionMenuPattern = extensionMenu->GetPattern<MenuPattern>();
    ASSERT_NE(extensionMenuPattern, nullptr);
    RectF originalRect(1.0f, 2.0f, 3.0f, 4.0f);
    extensionMenuPattern->SetSelectMenuPaintRect(originalRect);
    node->selectMenu_->GetRenderContext()->UpdatePaintRect(RectF(10.0f, 20.0f, 160.0f, 0.0f));
    algorithm->SyncSelectMenuPaintRectToExtensionMenu(menuWrapper, AceType::RawPtr(parentWrapper));
    EXPECT_EQ(extensionMenuPattern->GetSelectMenuPaintRect(), originalRect);
}

/**
 * @tc.name: LayoutExtensionMenuAnimationPlaying001
 * @tc.desc: Test LayoutExtensionMenu skips layout while back animation playing.
 * @tc.target: select_overlay_layout_algorithm.cpp:313:3
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, LayoutExtensionMenuAnimationPlaying001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto buttonWrapper = CreateTenChildWrapper("Row", SizeF(40.0f, 40.0f));
    wrapper->AppendChild(buttonWrapper);
    node->isDoingAnimation_ = true;
    node->isExtensionMenu_ = false;
    algorithm->LayoutExtensionMenu(AceType::RawPtr(wrapper), buttonWrapper);
    node->isDoingAnimation_ = false;
    node->isExtensionMenu_ = true;
    algorithm->LayoutExtensionMenu(AceType::RawPtr(wrapper), buttonWrapper);
    node->isExtensionMenu_ = false;
    EXPECT_NE(buttonWrapper->GetGeometryNode(), nullptr);
}

/**
 * @tc.name: CheckHideBackOrMoreButtonNoOverlap001
 * @tc.desc: Test CheckHideBackOrMoreButton keeps flag when rects do not overlap vertically.
 * @tc.target: select_overlay_layout_algorithm.cpp:331:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, CheckHideBackOrMoreButtonNoOverlap001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto extensionWrapper = CreateTenChildWrapper("Row", SizeF(200.0f, 100.0f));
    auto buttonWrapper = CreateTenChildWrapper("Row", SizeF(200.0f, 40.0f));
    auto extensionGeometry = extensionWrapper->GetGeometryNode();
    auto buttonGeometry = buttonWrapper->GetGeometryNode();
    extensionGeometry->SetFrameOffset(OffsetF(0.0f, 300.0f));
    buttonGeometry->SetFrameOffset(OffsetF(0.0f, 0.0f));
    algorithm->CheckHideBackOrMoreButton(extensionWrapper, buttonWrapper);
    EXPECT_FALSE(algorithm->GetHideMoreOrBack());
    buttonGeometry->SetFrameOffset(OffsetF(0.0f, 350.0f));
    algorithm->CheckHideBackOrMoreButton(extensionWrapper, buttonWrapper);
    EXPECT_TRUE(algorithm->GetHideMoreOrBack());
}

/**
 * @tc.name: ComputeSelectMenuPositionSecondHandleOnly001
 * @tc.desc: Test ComputeSelectMenuPosition with only second handle shown.
 * @tc.target: select_overlay_layout_algorithm.cpp:417:0
 * @tc.target: select_overlay_layout_algorithm.cpp:417:2
 * @tc.target: select_overlay_layout_algorithm.cpp:417:3
 * @tc.target: select_overlay_layout_algorithm.cpp:417:4
 * @tc.target: select_overlay_layout_algorithm.cpp:417:5
 * @tc.target: select_overlay_layout_algorithm.cpp:428:0
 * @tc.target: select_overlay_layout_algorithm.cpp:428:2
 * @tc.target: select_overlay_layout_algorithm.cpp:428:3
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, ComputeSelectMenuPositionSecondHandleOnly001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->firstHandle.isShow = false;
    info->secondHandle.isShow = true;
    info->handleReverse = false;
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto menuWrapper = CreateTenChildWrapper("SelectMenu", SizeF(TEST_MENU_WIDTH, TEST_MENU_HEIGHT));
    wrapper->AppendChild(menuWrapper);
    auto menuPosition = algorithm->ComputeSelectMenuPosition(AceType::RawPtr(wrapper));
    EXPECT_FLOAT_EQ(menuPosition.GetX(), TEST_SECOND_HANDLE.Left() - TEST_MENU_WIDTH / 2.0f);
    info->handleReverse = true;
    menuPosition = algorithm->ComputeSelectMenuPosition(AceType::RawPtr(wrapper));
    EXPECT_GT(menuPosition.GetY(), 0.0f);
}

/**
 * @tc.name: ComputeSelectMenuPositionFirstHandleOnly001
 * @tc.desc: Test ComputeSelectMenuPosition with only first handle shown and reverse.
 * @tc.target: select_overlay_layout_algorithm.cpp:420:1
 * @tc.target: select_overlay_layout_algorithm.cpp:420:2
 * @tc.target: select_overlay_layout_algorithm.cpp:420:4
 * @tc.target: select_overlay_layout_algorithm.cpp:420:5
 * @tc.target: select_overlay_layout_algorithm.cpp:431:1
 * @tc.target: select_overlay_layout_algorithm.cpp:431:3
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, ComputeSelectMenuPositionFirstHandleOnly001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->firstHandle.isShow = true;
    info->secondHandle.isShow = false;
    info->handleReverse = true;
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto menuWrapper = CreateTenChildWrapper("SelectMenu", SizeF(TEST_MENU_WIDTH, TEST_MENU_HEIGHT));
    wrapper->AppendChild(menuWrapper);
    auto menuPosition = algorithm->ComputeSelectMenuPosition(AceType::RawPtr(wrapper));
    EXPECT_FLOAT_EQ(menuPosition.GetX(), TEST_FIRST_HANDLE.Left() - TEST_MENU_WIDTH / 2.0f);
    info->handleReverse = false;
    menuPosition = algorithm->ComputeSelectMenuPosition(AceType::RawPtr(wrapper));
    EXPECT_GT(menuPosition.GetY(), 0.0f);
}

/**
 * @tc.name: ComputeSelectMenuPositionBothHandles001
 * @tc.desc: Test ComputeSelectMenuPosition with both handles on different lines.
 * @tc.target: select_overlay_layout_algorithm.cpp:423:1
 * @tc.target: select_overlay_layout_algorithm.cpp:423:2
 * @tc.target: select_overlay_layout_algorithm.cpp:493:2
 * @tc.target: select_overlay_layout_algorithm.cpp:497:1
 * @tc.target: select_overlay_layout_algorithm.cpp:502:1
 * @tc.target: select_overlay_layout_algorithm.cpp:502:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, ComputeSelectMenuPositionBothHandles001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->secondHandle.paintRect = RectF(300.0f, 600.0f, 20.0f, 40.0f);
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto menuWrapper = CreateTenChildWrapper("SelectMenu", SizeF(TEST_MENU_WIDTH, TEST_MENU_HEIGHT));
    wrapper->AppendChild(menuWrapper);
    auto menuPosition = algorithm->ComputeSelectMenuPosition(AceType::RawPtr(wrapper));
    EXPECT_GT(menuPosition.GetY(), 0.0f);
    EXPECT_LT(menuPosition.GetY(), 200.0f);
    info->secondHandle.paintRect = RectF(300.0f, 200.5f, 20.0f, 40.0f);
    menuPosition = algorithm->ComputeSelectMenuPosition(AceType::RawPtr(wrapper));
    EXPECT_GT(menuPosition.GetY(), 0.0f);
    EXPECT_LT(menuPosition.GetY(), 210.0f);
}

/**
 * @tc.name: ComputeSelectMenuPositionBothHandlesIntersect001
 * @tc.desc: Test ComputeSelectMenuPosition moves menu below intersecting down handle.
 * @tc.target: select_overlay_layout_algorithm.cpp:502:1
 * @tc.target: select_overlay_layout_algorithm.cpp:502:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, ComputeSelectMenuPositionBothHandlesIntersect001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->firstHandle.paintRect = RectF(100.0f, 100.0f, 20.0f, 40.0f);
    info->secondHandle.paintRect = RectF(110.0f, 135.0f, 20.0f, 40.0f);
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto menuWrapper = CreateTenChildWrapper("SelectMenu", SizeF(TEST_MENU_WIDTH, TEST_MENU_HEIGHT));
    wrapper->AppendChild(menuWrapper);
    auto menuPosition = algorithm->ComputeSelectMenuPosition(AceType::RawPtr(wrapper));
    EXPECT_GT(menuPosition.GetY(), 140.0f);
}

/**
 * @tc.name: ComputeSelectMenuPositionXAdjust001
 * @tc.desc: Test ComputeSelectMenuPosition adjusts X near right edge of viewport.
 * @tc.target: select_overlay_layout_algorithm.cpp:451:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, ComputeSelectMenuPositionXAdjust001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->firstHandle.paintRect = RectF(1000.0f, 200.0f, 20.0f, 40.0f);
    info->secondHandle.paintRect = RectF(1020.0f, 200.0f, 20.0f, 40.0f);
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto menuWrapper = CreateTenChildWrapper("SelectMenu", SizeF(TEST_MENU_WIDTH, TEST_MENU_HEIGHT));
    wrapper->AppendChild(menuWrapper);
    auto menuPosition = algorithm->ComputeSelectMenuPosition(AceType::RawPtr(wrapper));
    EXPECT_LE(menuPosition.GetX(), 1080.0f - TEST_MENU_WIDTH);
    EXPECT_GE(menuPosition.GetX(), 0.0f);
}

/**
 * @tc.name: ComputeSelectMenuPositionSingleHandle001
 * @tc.desc: Test ComputeSelectMenuPosition single handle menu smaller than handle area.
 * @tc.target: select_overlay_layout_algorithm.cpp:461:0
 * @tc.target: select_overlay_layout_algorithm.cpp:461:2
 * @tc.target: select_overlay_layout_algorithm.cpp:461:3
 * @tc.target: select_overlay_layout_algorithm.cpp:463:0
 * @tc.target: select_overlay_layout_algorithm.cpp:463:1
 * @tc.target: select_overlay_layout_algorithm.cpp:463:2
 * @tc.target: select_overlay_layout_algorithm.cpp:463:3
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, ComputeSelectMenuPositionSingleHandle001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->isSingleHandle = true;
    info->firstHandle.paintRect = RectF(100.0f, 20.0f, 20.0f, 500.0f);
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    pipeline->UpdateSystemSafeArea(MakeTenSafeAreaTop(200));
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto menuWrapper = CreateTenChildWrapper("SelectMenu", SizeF(TEST_MENU_WIDTH, TEST_MENU_HEIGHT));
    wrapper->AppendChild(menuWrapper);
    auto menuPosition = algorithm->ComputeSelectMenuPosition(AceType::RawPtr(wrapper));
    EXPECT_GT(menuPosition.GetY(), 500.0f);
    pipeline->UpdateSystemSafeArea(SafeAreaInsets());
    info->firstHandle.paintRect = RectF(100.0f, 20.0f, 20.0f, 40.0f);
    menuPosition = algorithm->ComputeSelectMenuPosition(AceType::RawPtr(wrapper));
    EXPECT_GE(menuPosition.GetY(), 40.0f);
}

/**
 * @tc.name: ComputeSelectMenuPositionViewPortClamp001
 * @tc.desc: Test ComputeSelectMenuPosition clamps menu Y by ancestor viewport.
 * @tc.target: select_overlay_layout_algorithm.cpp:473:1
 * @tc.target: select_overlay_layout_algorithm.cpp:473:2
 * @tc.target: select_overlay_layout_algorithm.cpp:476:0
 * @tc.target: select_overlay_layout_algorithm.cpp:476:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, ComputeSelectMenuPositionViewPortClamp001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->isSingleHandle = true;
    info->firstHandle.paintRect = RectF(100.0f, 20.0f, 20.0f, 500.0f);
    info->secondHandle.isShow = false;
    info->ancestorViewPort = RectF(0.0f, 100.0f, 1080.0f, 2300.0f);
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto menuWrapper = CreateTenChildWrapper("SelectMenu", SizeF(TEST_MENU_WIDTH, TEST_MENU_HEIGHT));
    wrapper->AppendChild(menuWrapper);
    auto menuPosition = algorithm->ComputeSelectMenuPosition(AceType::RawPtr(wrapper));
    EXPECT_GT(menuPosition.GetY(), 0.0f);
    EXPECT_LT(menuPosition.GetY(), 100.0f);
    info->ancestorViewPort = RectF(0.0f, 0.0f, 1080.0f, 2300.0f);
    menuPosition = algorithm->ComputeSelectMenuPosition(AceType::RawPtr(wrapper));
    EXPECT_GE(menuPosition.GetY(), 0.0f);
    info->ancestorViewPort = std::nullopt;
}

/**
 * @tc.name: ComputeSelectMenuPositionSafeArea001
 * @tc.desc: Test ComputeSelectMenuPosition lifts menu Y by safe area top.
 * @tc.target: select_overlay_layout_algorithm.cpp:485:1
 * @tc.target: select_overlay_layout_algorithm.cpp:489:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, ComputeSelectMenuPositionSafeArea001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->firstHandle.paintRect = RectF(100.0f, 20.0f, 20.0f, 40.0f);
    info->secondHandle.paintRect = RectF(300.0f, 20.0f, 20.0f, 40.0f);
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    pipeline->UpdateSystemSafeArea(MakeTenSafeAreaTop(100));
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto menuWrapper = CreateTenChildWrapper("SelectMenu", SizeF(TEST_MENU_WIDTH, TEST_MENU_HEIGHT));
    wrapper->AppendChild(menuWrapper);
    auto menuPosition = algorithm->ComputeSelectMenuPosition(AceType::RawPtr(wrapper));
    EXPECT_GE(menuPosition.GetY(), 100.0f);
    pipeline->UpdateSystemSafeArea(SafeAreaInsets());
    menuPosition = algorithm->ComputeSelectMenuPosition(AceType::RawPtr(wrapper));
    EXPECT_LT(menuPosition.GetY(), 100.0f);
}

/**
 * @tc.name: ComputeSelectMenuPositionNewAvoid001
 * @tc.desc: Test ComputeSelectMenuPosition uses new avoid strategy and extension early return.
 * @tc.target: select_overlay_layout_algorithm.cpp:380:2
 * @tc.target: select_overlay_layout_algorithm.cpp:509:0
 * @tc.target: select_overlay_layout_algorithm.cpp:509:2
 * @tc.target: select_overlay_layout_algorithm.cpp:509:3
 * @tc.target: select_overlay_layout_algorithm.cpp:518:3
 * @tc.target: select_overlay_layout_algorithm.cpp:518:4
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, ComputeSelectMenuPositionNewAvoid001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->isNewAvoid = true;
    info->isSingleHandle = false;
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto menuWrapper = CreateTenChildWrapper("SelectMenu", SizeF(TEST_MENU_WIDTH, TEST_MENU_HEIGHT));
    wrapper->AppendChild(menuWrapper);
    auto menuPosition = algorithm->ComputeSelectMenuPosition(AceType::RawPtr(wrapper));
    EXPECT_GT(menuPosition.GetY(), 0.0f);
    node->isExtensionMenu_ = true;
    auto extensionPosition = algorithm->ComputeSelectMenuPosition(AceType::RawPtr(wrapper));
    EXPECT_FLOAT_EQ(extensionPosition.GetY(), menuPosition.GetY());
    node->isExtensionMenu_ = false;
}

/**
 * @tc.name: AdjustSelectMenuOffsetUpHandleOnly001
 * @tc.desc: Test AdjustSelectMenuOffset moves menu below shown up handle.
 * @tc.target: select_overlay_layout_algorithm.cpp:567:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, AdjustSelectMenuOffsetUpHandleOnly001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->firstHandle.isShow = true;
    info->secondHandle.isShow = false;
    info->handleReverse = false;
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    RectF menuRect(90.0f, 190.0f, TEST_MENU_WIDTH, TEST_MENU_HEIGHT);
    auto menuOffset = algorithm->AdjustSelectMenuOffset(
        AceType::RawPtr(wrapper), menuRect, 10.0, 14.0);
    EXPECT_GE(menuOffset.GetY(), TEST_FIRST_HANDLE.Bottom());
    RectF farMenuRect(900.0f, 190.0f, TEST_MENU_WIDTH, TEST_MENU_HEIGHT);
    menuOffset = algorithm->AdjustSelectMenuOffset(AceType::RawPtr(wrapper), farMenuRect, 10.0, 14.0);
    EXPECT_FLOAT_EQ(menuOffset.GetY(), farMenuRect.GetY());
}

/**
 * @tc.name: AdjustSelectMenuOffsetKeyboard001
 * @tc.desc: Test AdjustSelectMenuOffset avoids keyboard and root bottom.
 * @tc.target: select_overlay_layout_algorithm.cpp:580:1
 * @tc.target: select_overlay_layout_algorithm.cpp:583:0
 * @tc.target: select_overlay_layout_algorithm.cpp:586:1
 * @tc.target: select_overlay_layout_algorithm.cpp:587:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, AdjustSelectMenuOffsetKeyboard001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->firstHandle.isShow = false;
    info->secondHandle.isShow = true;
    info->handleReverse = false;
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    auto safeAreaManager = pipeline->GetSafeAreaManager();
    SafeAreaInsets::Inset keyboard = { 2000, 2200 };
    safeAreaManager->keyboardInset_ = SafeAreaInsets::Inset(keyboard);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    RectF menuRect(100.0f, 2200.0f, TEST_MENU_WIDTH, TEST_MENU_HEIGHT);
    auto menuOffset = algorithm->AdjustSelectMenuOffset(
        AceType::RawPtr(wrapper), menuRect, 10.0, 14.0);
    EXPECT_LT(menuOffset.GetY(), menuRect.GetY());
    RectF topMenuRect(100.0f, 100.0f, TEST_MENU_WIDTH, TEST_MENU_HEIGHT);
    menuOffset = algorithm->AdjustSelectMenuOffset(AceType::RawPtr(wrapper), topMenuRect, 10.0, 14.0);
    EXPECT_FLOAT_EQ(menuOffset.GetY(), topMenuRect.GetY());
    safeAreaManager->keyboardInset_ = SafeAreaInsets::Inset();
}

/**
 * @tc.name: AdjustSelectMenuOffsetSingleHandle001
 * @tc.desc: Test AdjustSelectMenuOffset drops menu below handle for single handle.
 * @tc.target: select_overlay_layout_algorithm.cpp:592:0
 * @tc.target: select_overlay_layout_algorithm.cpp:592:2
 * @tc.target: select_overlay_layout_algorithm.cpp:592:3
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, AdjustSelectMenuOffsetSingleHandle001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->isSingleHandle = true;
    info->firstHandle.isShow = false;
    info->secondHandle.isShow = true;
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    pipeline->UpdateSystemSafeArea(MakeTenSafeAreaTop(300));
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    RectF menuRect(100.0f, 100.0f, TEST_MENU_WIDTH, TEST_MENU_HEIGHT);
    auto menuOffset = algorithm->AdjustSelectMenuOffset(
        AceType::RawPtr(wrapper), menuRect, 10.0, 14.0);
    EXPECT_GE(menuOffset.GetY(), TEST_SECOND_HANDLE.Bottom());
    pipeline->UpdateSystemSafeArea(SafeAreaInsets());
}

/**
 * @tc.name: AdjustSelectMenuOffsetWhenHandlesUnshown002
 * @tc.desc: Test AdjustSelectMenuOffsetWhenHandlesUnshown avoids keyboard bottom.
 * @tc.target: select_overlay_layout_algorithm.cpp:638:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, AdjustSelectMenuOffsetWhenHandlesUnshown002, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->isSingleHandle = true;
    info->firstHandle.isShow = false;
    info->secondHandle.isShow = false;
    info->selectArea = RectF(100.0f, 1000.0f, 220.0f, 200.0f);
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto safeAreaManager = MockPipelineContext::GetCurrent()->GetSafeAreaManager();
    SafeAreaInsets::Inset keyboard = { 1300, 1400 };
    safeAreaManager->keyboardInset_ = SafeAreaInsets::Inset(keyboard);
    RectF menuRect(100.0f, 1350.0f, TEST_MENU_WIDTH, TEST_MENU_HEIGHT);
    auto menuOffset = algorithm->AdjustSelectMenuOffsetWhenHandlesUnshown(menuRect, 10.0);
    EXPECT_FLOAT_EQ(menuOffset.GetY(), info->selectArea.Bottom() - 10.0 - menuRect.Height());
    info->selectArea = RectF(100.0f, 1000.0f, 220.0f, 500.0f);
    menuOffset = algorithm->AdjustSelectMenuOffsetWhenHandlesUnshown(menuRect, 10.0);
    EXPECT_FLOAT_EQ(menuOffset.GetY(), (info->selectArea.Top() + info->selectArea.Bottom() -
        menuRect.Height()) / 2.0f);
    safeAreaManager->keyboardInset_ = SafeAreaInsets::Inset();
}

/**
 * @tc.name: AdjustMenuTooFarAwayCallerInfo001
 * @tc.desc: Test AdjustMenuTooFarAway uses caller node info in subwindow.
 * @tc.target: select_overlay_layout_algorithm.cpp:664:1
 * @tc.target: select_overlay_layout_algorithm.cpp:668:1
 * @tc.target: select_overlay_layout_algorithm.cpp:671:0
 * @tc.target: select_overlay_layout_algorithm.cpp:671:1
 * @tc.target: select_overlay_layout_algorithm.cpp:680:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, AdjustMenuTooFarAwayCallerInfo001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->callerNodeInfo = CallerFrameNodeInfo { .paintFrameRect = RectF(200.0f, 100.0f, 300.0f, 60.0f),
        .paintOffset = OffsetF(200.0f, 100.0f) };
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    auto callerNode = FrameNode::GetOrCreateFrameNode(
        "Text", ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    callerNode->GetGeometryNode()->SetFrameWidth(5);
    callerNode->GetGeometryNode()->SetFrameHeight(100);
    info->callerFrameNode = AceType::WeakClaim(AceType::RawPtr(callerNode));
    pattern->isMenuShowInSubWindow_ = true;
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    OffsetF menuOffset(100.0f, 100.0f);
    RectF menuRect(100.0f, 100.0f, TEST_MENU_WIDTH, TEST_MENU_HEIGHT);
    algorithm->AdjustMenuTooFarAway(AceType::RawPtr(wrapper), menuOffset, menuRect);
    EXPECT_FLOAT_EQ(menuOffset.GetX(), 200.0f - TEST_MENU_WIDTH / 2.0f);
    pattern->isMenuShowInSubWindow_ = false;
}

/**
 * @tc.name: ComputeExtensionMenuPositionArms001
 * @tc.desc: Test ComputeExtensionMenuPosition flips above when covered by keyboard.
 * @tc.target: select_overlay_layout_algorithm.cpp:705:0
 * @tc.target: select_overlay_layout_algorithm.cpp:707:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, ComputeExtensionMenuPositionArms001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    auto safeAreaManager = pipeline->GetSafeAreaManager();
    SafeAreaInsets::Inset keyboard = { 1800, 2000 };
    safeAreaManager->keyboardInset_ = SafeAreaInsets::Inset(keyboard);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto menuWrapper = CreateTenChildWrapper("SelectMenu", SizeF(TEST_MENU_WIDTH, TEST_MENU_HEIGHT));
    auto buttonWrapper = CreateTenChildWrapper("Row", SizeF(40.0f, 40.0f));
    auto extensionWrapper = CreateTenChildWrapper("Row", SizeF(200.0f, 100.0f));
    wrapper->AppendChild(menuWrapper);
    wrapper->AppendChild(buttonWrapper);
    wrapper->AppendChild(extensionWrapper);
    LayoutConstraintF extensionConstraint;
    extensionConstraint.maxSize = SizeF(1080.0f, 2400.0f);
    extensionWrapper->GetLayoutProperty()->layoutConstraint_ = extensionConstraint;
    algorithm->defaultMenuEndOffset_ = OffsetF(300.0f, 2300.0f);
    auto extensionOffset = algorithm->ComputeExtensionMenuPosition(AceType::RawPtr(wrapper), OffsetF());
    EXPECT_LT(extensionOffset.GetY(), 2300.0f);
    extensionConstraint.maxSize = SizeF(1080.0f, 3000.0f);
    extensionWrapper->GetLayoutProperty()->layoutConstraint_ = extensionConstraint;
    extensionOffset = algorithm->ComputeExtensionMenuPosition(AceType::RawPtr(wrapper), OffsetF());
    EXPECT_LT(extensionOffset.GetY(), 2300.0f);
    safeAreaManager->keyboardInset_ = SafeAreaInsets::Inset();
    extensionOffset = algorithm->ComputeExtensionMenuPosition(AceType::RawPtr(wrapper), OffsetF());
    EXPECT_GT(extensionOffset.GetY(), 2300.0f);
    SafeAreaInsets::Inset highKeyboard = { 2000, 2400 };
    safeAreaManager->keyboardInset_ = SafeAreaInsets::Inset(highKeyboard);
    algorithm->defaultMenuEndOffset_ = OffsetF(300.0f, 100.0f);
    extensionOffset = algorithm->ComputeExtensionMenuPosition(AceType::RawPtr(wrapper), OffsetF());
    EXPECT_GT(extensionOffset.GetY(), 0.0f);
    EXPECT_LT(extensionOffset.GetY(), 2000.0f);
    safeAreaManager->keyboardInset_ = SafeAreaInsets::Inset();
}

/**
 * @tc.name: NewMenuAvoidStrategyHandleReverse001
 * @tc.desc: Test NewMenuAvoidStrategy with handle reverse and safe area bottom.
 * @tc.target: select_overlay_layout_algorithm.cpp:739:1
 * @tc.target: select_overlay_layout_algorithm.cpp:743:1
 * @tc.target: select_overlay_layout_algorithm.cpp:750:1
 * @tc.target: select_overlay_layout_algorithm.cpp:780:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, NewMenuAvoidStrategyHandleReverse001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->handleReverse = true;
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    auto safeAreaManager = pipeline->GetSafeAreaManager();
    SafeAreaInsets::Inset bottom = { 100, 200 };
    SafeAreaInsets safeArea(SafeAreaInsets::Inset {}, SafeAreaInsets::Inset {}, SafeAreaInsets::Inset {}, bottom);
    pipeline->UpdateSystemSafeArea(safeArea);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    auto menuPosition = algorithm->NewMenuAvoidStrategy(
        AceType::RawPtr(wrapper), TEST_MENU_WIDTH, TEST_MENU_HEIGHT);
    EXPECT_GT(menuPosition.GetY(), 0.0f);
    info->handleReverse = false;
    menuPosition = algorithm->NewMenuAvoidStrategy(AceType::RawPtr(wrapper), TEST_MENU_WIDTH, TEST_MENU_HEIGHT);
    EXPECT_FLOAT_EQ(menuPosition.GetX(), (TEST_SELECT_AREA.Left() + TEST_SELECT_AREA.Right() -
        TEST_MENU_WIDTH) / 2.0f);
    pipeline->UpdateSystemSafeArea(SafeAreaInsets());
}

/**
 * @tc.name: NewMenuAvoidStrategyGetYBottomHandle001
 * @tc.desc: Test NewMenuAvoidStrategyGetY with hidden up handle and multi-line select.
 * @tc.target: select_overlay_layout_algorithm.cpp:798:3
 * @tc.target: select_overlay_layout_algorithm.cpp:802:1
 * @tc.target: select_overlay_layout_algorithm.cpp:802:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, NewMenuAvoidStrategyGetYBottomHandle001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->firstHandle.isShow = false;
    info->isSingleLine = false;
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    pipeline->UpdateSystemSafeArea(MakeTenSafeAreaTop(100));
    AvoidStrategyMember member;
    member.menuHeight = TEST_MENU_HEIGHT;
    member.menuSpacingBetweenText = 10.0;
    member.menuSpacing = 24.0;
    member.bottomLimitOffsetY = 2000.0;
    member.selectAreaTop = 1500.0;
    member.selectAndRootRectAreaTop = 1500.0;
    member.selectAndRootRectAreaBottom = 1600.0;
    member.downHandleIsReallyShow = true;
    float offsetY = 0.0f;
    algorithm->NewMenuAvoidStrategyGetY(member, offsetY);
    EXPECT_FLOAT_EQ(offsetY, 1600.0f + 24.0f);
    member.bottomLimitOffsetY = 100.0f;
    offsetY = 0.0f;
    algorithm->NewMenuAvoidStrategyGetY(member, offsetY);
    EXPECT_LE(offsetY, 1600.0f);
    pipeline->UpdateSystemSafeArea(SafeAreaInsets());
}

/**
 * @tc.name: NewMenuAvoidStrategyGetYSingleLine001
 * @tc.desc: Test NewMenuAvoidStrategyGetY single line with keyboard limit.
 * @tc.target: select_overlay_layout_algorithm.cpp:807:0
 * @tc.target: select_overlay_layout_algorithm.cpp:808:0
 * @tc.target: select_overlay_layout_algorithm.cpp:808:1
 * @tc.target: select_overlay_layout_algorithm.cpp:815:3
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, NewMenuAvoidStrategyGetYSingleLine001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->firstHandle.isShow = false;
    info->isSingleLine = true;
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    pipeline->UpdateSystemSafeArea(MakeTenSafeAreaTop(100));
    AvoidStrategyMember member;
    member.menuHeight = TEST_MENU_HEIGHT;
    member.menuSpacingBetweenText = 10.0;
    member.menuSpacing = 24.0;
    member.hasKeyboard = true;
    member.keyboardInsertStart = 1800.0;
    member.bottomLimitOffsetY = 1500.0;
    member.selectAreaTop = 1600.0;
    member.selectAndRootRectAreaTop = 1600.0;
    member.selectAndRootRectAreaBottom = 1700.0;
    member.downHandleIsReallyShow = false;
    float offsetY = 0.0f;
    algorithm->NewMenuAvoidStrategyGetY(member, offsetY);
    EXPECT_FLOAT_EQ(offsetY, 1500.0f);
    member.selectAreaTop = 100.0f;
    member.selectAndRootRectAreaTop = 100.0f;
    offsetY = 0.0f;
    algorithm->NewMenuAvoidStrategyGetY(member, offsetY);
    EXPECT_LE(offsetY, 1500.0f);
    pipeline->UpdateSystemSafeArea(SafeAreaInsets());
}

/**
 * @tc.name: CheckHandleIsInClipViewPortArms001
 * @tc.desc: Test CheckHandleIsInClipViewPort updates handle show flags by viewport.
 * @tc.target: select_overlay_layout_algorithm.cpp:840:0
 * @tc.target: select_overlay_layout_algorithm.cpp:843:0
 * @tc.target: select_overlay_layout_algorithm.cpp:846:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, CheckHandleIsInClipViewPortArms001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->clipHandleDrawRect = true;
    info->isSingleHandle = false;
    info->handleReverse = false;
    info->ancestorViewPort = RectF(0.0f, 100.0f, 1080.0f, 2200.0f);
    info->firstHandle.paintRect = RectF(100.0f, 500.0f, 20.0f, 40.0f);
    info->secondHandle.paintRect = RectF(300.0f, 2000.0f, 20.0f, 40.0f);
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    algorithm->CheckHandleIsInClipViewPort();
    EXPECT_TRUE(info->firstHandle.isShow);
    EXPECT_TRUE(info->secondHandle.isShow);
    info->secondHandle.paintRect = RectF(300.0f, 3000.0f, 20.0f, 40.0f);
    algorithm->CheckHandleIsInClipViewPort();
    EXPECT_FALSE(info->secondHandle.isShow);
    info->handleReverse = true;
    info->firstHandle.paintRect = RectF(100.0f, 3000.0f, 20.0f, 40.0f);
    info->secondHandle.paintRect = RectF(300.0f, 500.0f, 20.0f, 40.0f);
    algorithm->CheckHandleIsInClipViewPort();
    EXPECT_FALSE(info->firstHandle.isShow);
    EXPECT_TRUE(info->secondHandle.isShow);
}

/**
 * @tc.name: UpdateMainWindowOffsetExpandDisplay001
 * @tc.desc: Test UpdateMainWindowOffset sets main window offset in expand display subwindow.
 * @tc.target: select_overlay_layout_algorithm.cpp:880:0
 * @tc.target: select_overlay_layout_algorithm.cpp:880:1
 * @tc.target: select_overlay_layout_algorithm.cpp:880:2
 * @tc.target: select_overlay_layout_algorithm.cpp:880:3
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, UpdateMainWindowOffsetExpandDisplay001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    auto selectTheme = AceType::MakeRefPtr<SelectTheme>();
    selectTheme->expandDisplay_ = true;
    PrepareTenThemeManager(AceType::MakeRefPtr<TextOverlayTheme>(), selectTheme);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->isMenuShowInSubWindow_ = true;
    pattern->SetContainerId(1);
    auto algorithm = AceType::DynamicCast<SelectOverlayLayoutAlgorithm>(pattern->CreateLayoutAlgorithm());
    ASSERT_NE(algorithm, nullptr);
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    algorithm->UpdateMainWindowOffset(AceType::RawPtr(wrapper));
    EXPECT_FLOAT_EQ(algorithm->mainWindowOffset_.GetX(), 0.0f);
    EXPECT_FLOAT_EQ(algorithm->mainWindowOffset_.GetY(), 0.0f);
    pattern->isMenuShowInSubWindow_ = false;
    PrepareTenThemeManager();
}

/**
 * @tc.name: GetSafeAreaTopNullManager001
 * @tc.desc: Test GetSafeAreaTop returns zero when safe area manager is null.
 * @tc.target: select_overlay_layout_algorithm.cpp:913:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, GetSafeAreaTopNullManager001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    auto safeAreaManager = pipeline->GetSafeAreaManager();
    pipeline->safeAreaManager_ = nullptr;
    EXPECT_EQ(algorithm->GetSafeAreaTop(), 0);
    pipeline->safeAreaManager_ = safeAreaManager;
    EXPECT_NE(safeAreaManager, nullptr);
}

/**
 * @tc.name: GetSafeAreaTopAvoidInfo001
 * @tc.desc: Test GetSafeAreaTop considers container modal buttons rect.
 * @tc.target: select_overlay_layout_algorithm.cpp:919:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, GetSafeAreaTopAvoidInfo001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    auto avoidInfoManager = AceType::MakeRefPtr<AvoidInfoManager>();
    avoidInfoManager->avoidInfo_.needAvoid = true;
    pipeline->avoidInfoMgr_ = avoidInfoManager;
    pipeline->UpdateSystemSafeArea(MakeTenSafeAreaTop(40));
    EXPECT_GE(algorithm->GetSafeAreaTop(), 40);
    pipeline->UpdateSystemSafeArea(SafeAreaInsets());
    pipeline->avoidInfoMgr_ = nullptr;
}
/**
 * @tc.name: AdjustMenuTooFarAwayCallerNoSubWindow001
 * @tc.desc: Test AdjustMenuTooFarAway keeps caller info offset without subwindow and far right menu.
 * @tc.target: select_overlay_layout_algorithm.cpp:671:0
 * @tc.target: select_overlay_layout_algorithm.cpp:680:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayTenTestNg, AdjustMenuTooFarAwayCallerNoSubWindow001, TestSize.Level1)
{
    auto info = CreateTenInfo();
    info->callerNodeInfo = CallerFrameNodeInfo { .paintFrameRect = RectF(200.0f, 100.0f, 300.0f, 60.0f),
        .paintOffset = OffsetF(200.0f, 100.0f) };
    auto algorithm = CreateAlgorithm(info);
    ASSERT_NE(algorithm, nullptr);
    auto node = CreateTenNode(info);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    auto callerNode = FrameNode::GetOrCreateFrameNode(
        "Text", ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    callerNode->GetGeometryNode()->SetFrameWidth(5);
    callerNode->GetGeometryNode()->SetFrameHeight(100);
    info->callerFrameNode = AceType::WeakClaim(AceType::RawPtr(callerNode));
    pattern->isMenuShowInSubWindow_ = false;
    auto wrapper = CreateTenWrapper(node, SizeF(1080.0f, 2400.0f));
    OffsetF menuOffset(100.0f, 100.0f);
    RectF menuRect(100.0f, 100.0f, TEST_MENU_WIDTH, TEST_MENU_HEIGHT);
    algorithm->AdjustMenuTooFarAway(AceType::RawPtr(wrapper), menuOffset, menuRect);
    EXPECT_FLOAT_EQ(menuOffset.GetX(), 200.0f - TEST_MENU_WIDTH / 2.0f);
    OffsetF farMenuOffset(400.0f, 100.0f);
    RectF farMenuRect(400.0f, 100.0f, TEST_MENU_WIDTH, TEST_MENU_HEIGHT);
    algorithm->AdjustMenuTooFarAway(AceType::RawPtr(wrapper), farMenuOffset, farMenuRect);
    EXPECT_FLOAT_EQ(farMenuOffset.GetX(), 400.0f);
}
} // namespace OHOS::Ace::NG
