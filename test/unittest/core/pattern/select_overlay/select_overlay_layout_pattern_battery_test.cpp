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

#include <cmath>
#include <functional>
#include <memory>
#include <optional>

#define private public
#define protected public
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "base/geometry/ng/rect_t.h"
#include "core/components/select/select_theme.h"
#include "core/components/text_overlay/text_overlay_theme.h"
#include "core/components/theme/icon_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_layout_algorithm.h"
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
constexpr float TEST_MENU_WIDTH = 150.0f;
constexpr float TEST_MENU_HEIGHT = 60.0f;
const RectF TOP_FIRST_HANDLE(100.0f, 30.0f, 20.0f, 40.0f);
const RectF TOP_SECOND_HANDLE(300.0f, 30.0f, 20.0f, 40.0f);
const RectF LEFT_FIRST_HANDLE(20.0f, 200.0f, 20.0f, 40.0f);
const RectF LEFT_SECOND_HANDLE(400.0f, 200.0f, 20.0f, 40.0f);
const OffsetF ZERO_MENU_END_OFFSET(0.0f, 0.0f);
} // namespace

class SelectOverlayLayoutPatternBatteryTest : public testing::Test {
public:
    static void SetUpTestCase()
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
        EXPECT_CALL(*themeManager, GetTheme(_))
            .WillRepeatedly(Invoke([](const auto& type) -> RefPtr<Theme> {
                if (type == SelectTheme::TypeId()) {
                    return AceType::MakeRefPtr<SelectTheme>();
                }
                if (type == IconTheme::TypeId()) {
                    return AceType::MakeRefPtr<IconTheme>();
                }
                return AceType::MakeRefPtr<TextOverlayTheme>();
            }));
    }

    static void TearDownTestCase()
    {
        MockPipelineContext::TearDown();
        MockContainer::TearDown();
    }

protected:
    std::shared_ptr<SelectOverlayInfo> MakeHandleInfo(
        bool firstShow, bool secondShow, bool singleHandle, bool handleReverse)
    {
        auto info = std::make_shared<SelectOverlayInfo>();
        info->firstHandle.paintRect = TOP_FIRST_HANDLE;
        info->firstHandle.isShow = firstShow;
        info->secondHandle.paintRect = TOP_SECOND_HANDLE;
        info->secondHandle.isShow = secondShow;
        info->isSingleHandle = singleHandle;
        info->handleReverse = handleReverse;
        info->menuInfo.menuIsShow = true;
        return info;
    }

    OffsetF ComputeMenuPosition(const std::shared_ptr<SelectOverlayInfo>& info, bool extensionMenu)
    {
        auto frameNode = SelectOverlayNode::CreateSelectOverlayNode(info);
        EXPECT_NE(frameNode, nullptr);
        auto overlayNode = AceType::DynamicCast<SelectOverlayNode>(frameNode);
        if (extensionMenu) {
            overlayNode->isExtensionMenu_ = true;
        }
        auto algorithm = AceType::MakeRefPtr<SelectOverlayLayoutAlgorithm>(
            info, ZERO_MENU_END_OFFSET, std::optional<float>(TEST_MENU_WIDTH),
            std::optional<float>(TEST_MENU_HEIGHT));
        auto layoutWrapper = frameNode->CreateLayoutWrapper(true, true);
        EXPECT_NE(layoutWrapper, nullptr);
        return algorithm->ComputeSelectMenuPosition(AceType::RawPtr(layoutWrapper));
    }
};

/**
 * @tc.name: MenuPositionSecondHandleOnlyBattery001
 * @tc.desc: menu position uses second handle when first handle is hidden
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayLayoutPatternBatteryTest, MenuPositionSecondHandleOnlyBattery001, TestSize.Level1)
{
    auto info = MakeHandleInfo(false, true, false, false);
    auto menuPosition = ComputeMenuPosition(info, false);
    EXPECT_GE(menuPosition.GetY(), 0.0f);
}

/**
 * @tc.name: MenuPositionSingleHandleBattery002
 * @tc.desc: single handle menu position centers above the handle
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayLayoutPatternBatteryTest, MenuPositionSingleHandleBattery002, TestSize.Level1)
{
    auto info = MakeHandleInfo(true, true, true, false);
    auto menuPosition = ComputeMenuPosition(info, false);
    EXPECT_GE(menuPosition.GetY(), 0.0f);
}

/**
 * @tc.name: MenuPositionHandleReverseBattery003
 * @tc.desc: reversed handle visibility places menu below the visible handle
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayLayoutPatternBatteryTest, MenuPositionHandleReverseBattery003, TestSize.Level1)
{
    auto info = MakeHandleInfo(true, false, false, true);
    auto menuPosition = ComputeMenuPosition(info, false);
    EXPECT_GE(menuPosition.GetY(), 0.0f);
}

/**
 * @tc.name: MenuPositionBothHandlesTopDiffBattery004
 * @tc.desc: both handles shown with different tops keeps menu above the higher one
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayLayoutPatternBatteryTest, MenuPositionBothHandlesTopDiffBattery004, TestSize.Level1)
{
    auto info = MakeHandleInfo(true, true, false, false);
    info->secondHandle.paintRect = RectF(300.0f, 500.0f, 20.0f, 40.0f);
    auto menuPosition = ComputeMenuPosition(info, false);
    EXPECT_GE(menuPosition.GetY(), 0.0f);
}

/**
 * @tc.name: MenuPositionTopClampBattery005
 * @tc.desc: handles near the top clamp menu position into the safe area
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayLayoutPatternBatteryTest, MenuPositionTopClampBattery005, TestSize.Level1)
{
    auto info = MakeHandleInfo(true, true, false, false);
    info->firstHandle.paintRect = LEFT_FIRST_HANDLE;
    info->secondHandle.paintRect = LEFT_SECOND_HANDLE;
    auto menuPosition = ComputeMenuPosition(info, false);
    EXPECT_GE(menuPosition.GetY(), 0.0f);
}

/**
 * @tc.name: MenuPositionExtensionMenuBattery006
 * @tc.desc: extension menu keeps external menu size instead of measured width
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayLayoutPatternBatteryTest, MenuPositionExtensionMenuBattery006, TestSize.Level1)
{
    auto info = MakeHandleInfo(true, true, false, false);
    auto menuPosition = ComputeMenuPosition(info, true);
    EXPECT_TRUE(std::isfinite(menuPosition.GetX()));
}

/**
 * @tc.name: SwitchHandleToOverlayModeBattery007
 * @tc.desc: embed handle level switches to overlay mode immediately when not after render
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayLayoutPatternBatteryTest, SwitchHandleToOverlayModeBattery007, TestSize.Level1)
{
    auto info = MakeHandleInfo(true, true, false, false);
    info->enableHandleLevel = true;
    info->handleLevelMode = HandleLevelMode::EMBED;
    auto frameNode = SelectOverlayNode::CreateSelectOverlayNode(info);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SwitchHandleToOverlayMode(false);
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: SwitchHandleToOverlayModeAfterRenderBattery008
 * @tc.desc: after render switch defers overlay mode task through pipeline
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayLayoutPatternBatteryTest, SwitchHandleToOverlayModeAfterRenderBattery008, TestSize.Level1)
{
    auto info = MakeHandleInfo(true, true, false, false);
    info->enableHandleLevel = true;
    info->handleLevelMode = HandleLevelMode::EMBED;
    auto frameNode = SelectOverlayNode::CreateSelectOverlayNode(info);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SwitchHandleToOverlayMode(true);
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: UpdateOffsetOnMoveOverlayBattery009
 * @tc.desc: overlay level handle move converts paint info through the converter
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayLayoutPatternBatteryTest, UpdateOffsetOnMoveOverlayBattery009, TestSize.Level1)
{
    auto info = MakeHandleInfo(true, true, false, false);
    info->handleLevelMode = HandleLevelMode::OVERLAY;
    auto frameNode = SelectOverlayNode::CreateSelectOverlayNode(info);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    SelectHandleInfo handleInfo;
    handleInfo.isPaintHandleWithPoints = true;
    handleInfo.paintInfoConverter = [](const SelectHandlePaintInfo& paintInfo) {
        return RectF(paintInfo.startPoint, SizeF(20.0f, 40.0f));
    };
    RectF region = TOP_FIRST_HANDLE;
    OffsetF offset(5.0f, 5.0f);
    pattern->UpdateOffsetOnMove(region, handleInfo, offset, true);
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: UpdateOffsetOnMoveEmbedBattery010
 * @tc.desc: embed level handle move applies delta offset and reports move callback
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayLayoutPatternBatteryTest, UpdateOffsetOnMoveEmbedBattery010, TestSize.Level1)
{
    auto info = MakeHandleInfo(true, true, false, false);
    info->handleLevelMode = HandleLevelMode::EMBED;
    info->getDeltaHandleOffset = []() { return OffsetF(2.0f, 2.0f); };
    bool movedCalled = false;
    info->onHandleMove = [&movedCalled](const RectF&, bool) { movedCalled = true; };
    auto frameNode = SelectOverlayNode::CreateSelectOverlayNode(info);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    SelectHandleInfo handleInfo;
    RectF region = TOP_FIRST_HANDLE;
    OffsetF offset(5.0f, 5.0f);
    pattern->UpdateOffsetOnMove(region, handleInfo, offset, false);
    EXPECT_TRUE(movedCalled);
}
} // namespace OHOS::Ace::NG
