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
#include "core/components_ng/layout/layout_property.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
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
const RectF FIFTEEN_FIRST_HANDLE(0, 0, 10, 10);
const RectF FIFTEEN_SECOND_HANDLE(10, 10, 10, 10);

RefPtr<MockThemeManager> PrepareFifteenThemeManager(const RefPtr<TextOverlayTheme>& textOverlayTheme)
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

std::shared_ptr<SelectOverlayInfo> CreateFifteenInfo()
{
    auto info = std::make_shared<SelectOverlayInfo>();
    info->firstHandle.paintRect = FIFTEEN_FIRST_HANDLE;
    info->firstHandle.isShow = true;
    info->firstHandle.isTouchable = true;
    info->secondHandle.paintRect = FIFTEEN_SECOND_HANDLE;
    info->secondHandle.isShow = true;
    info->secondHandle.isTouchable = true;
    info->isSingleHandle = false;
    info->menuInfo.menuIsShow = true;
    info->menuInfo.showCut = true;
    info->menuInfo.showCopy = true;
    info->menuInfo.showPaste = true;
    info->menuInfo.showCopyAll = true;
    return info;
}

TouchEventInfo CreateFifteenTouchInfo(TouchType type)
{
    TouchEventInfo touchInfo("fifteenTouch");
    TouchLocationInfo touchLocationInfo(1);
    touchLocationInfo.SetTouchType(type);
    touchLocationInfo.SetLocalLocation(Offset(1, 1));
    touchLocationInfo.SetGlobalLocation(Offset(1, 1));
    touchInfo.AddChangedTouchLocationInfo(std::move(touchLocationInfo));
    return touchInfo;
}
} // namespace

class SelectOverlayFifteenTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();

protected:
    RefPtr<SelectOverlayNode> CreateNode(const std::shared_ptr<SelectOverlayInfo>& info,
        SelectOverlayMode mode = SelectOverlayMode::ALL);
    RefPtr<SelectOverlayPattern> CreatePattern(const std::shared_ptr<SelectOverlayInfo>& info,
        SelectOverlayMode mode = SelectOverlayMode::ALL);
};

void SelectOverlayFifteenTestNg::SetUpTestCase()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    PrepareFifteenThemeManager(AceType::MakeRefPtr<TextOverlayTheme>());
}

void SelectOverlayFifteenTestNg::TearDownTestCase()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

RefPtr<SelectOverlayNode> SelectOverlayFifteenTestNg::CreateNode(
    const std::shared_ptr<SelectOverlayInfo>& info, SelectOverlayMode mode)
{
    return AceType::DynamicCast<SelectOverlayNode>(SelectOverlayNode::CreateSelectOverlayNode(info, mode));
}

RefPtr<SelectOverlayPattern> SelectOverlayFifteenTestNg::CreatePattern(
    const std::shared_ptr<SelectOverlayInfo>& info, SelectOverlayMode mode)
{
    auto node = CreateNode(info, mode);
    if (!node) {
        return nullptr;
    }
    return node->GetPattern<SelectOverlayPattern>();
}

/**
 * @tc.name: HandleHotZoneTouchable001
 * @tc.desc: Test update handle hot zone with untouchable and single first handle.
 * @tc.target: select_overlay_pattern.cpp:192:1
 * @tc.target: select_overlay_pattern.cpp:195:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFifteenTestNg, HandleHotZoneTouchable001, TestSize.Level1)
{
    auto info = CreateFifteenInfo();
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    SelectHandleInfo touchFirst;
    touchFirst.paintRect = RectF(0.0f, 0.0f, 20.0f, 40.0f);
    touchFirst.isTouchable = true;
    pattern->UpdateFirstSelectHandleInfo(touchFirst);
    EXPECT_FLOAT_EQ(pattern->firstHandleRegion_.Height(), pattern->firstHandleRegion_.Width() + 40.0f);
    SelectHandleInfo touchSecond;
    touchSecond.paintRect = RectF(10.0f, 10.0f, 20.0f, 40.0f);
    touchSecond.isTouchable = true;
    pattern->UpdateSecondSelectHandleInfo(touchSecond);
    EXPECT_FLOAT_EQ(pattern->secondHandleRegion_.Height(), pattern->secondHandleRegion_.Width() + 40.0f);
    SelectHandleInfo newFirst;
    newFirst.paintRect = RectF(0.0f, 0.0f, 20.0f, 40.0f);
    newFirst.isTouchable = false;
    pattern->UpdateFirstSelectHandleInfo(newFirst);
    SelectHandleInfo newSecond;
    newSecond.paintRect = RectF(10.0f, 10.0f, 20.0f, 40.0f);
    newSecond.isTouchable = false;
    pattern->UpdateSecondSelectHandleInfo(newSecond);
    EXPECT_EQ(pattern->firstHandleRegion_.Width(), 0.0f);
    EXPECT_EQ(pattern->secondHandleRegion_.Width(), 0.0f);
    pattern->info_->isSingleHandle = true;
    pattern->info_->secondHandle.isShow = false;
    SelectHandleInfo singleSecond;
    singleSecond.paintRect = RectF(30.0f, 30.0f, 20.0f, 40.0f);
    singleSecond.isTouchable = false;
    pattern->UpdateSecondSelectHandleInfo(singleSecond);
    EXPECT_TRUE(pattern->info_->secondHandle.isShow);
}

/**
 * @tc.name: HandleOnClickCallbacks001
 * @tc.desc: Test handle on click with single handle and after click callbacks.
 * @tc.target: select_overlay_pattern.cpp:260:1
 * @tc.target: select_overlay_pattern.cpp:276:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFifteenTestNg, HandleOnClickCallbacks001, TestSize.Level1)
{
    auto info = CreateFifteenInfo();
    info->isSingleHandle = true;
    int32_t clickCount = 0;
    int32_t afterCount = 0;
    info->onClick = [&clickCount](const GestureEvent& event, bool isFirst) { ++clickCount; };
    info->afterOnClick = [&afterCount](const GestureEvent& event, bool isFirst) { ++afterCount; };
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    GestureEvent gestureEvent;
    pattern->HandleOnClick(gestureEvent);
    EXPECT_EQ(clickCount, 1);
    EXPECT_EQ(afterCount, 1);
    EXPECT_FALSE(pattern->info_->menuInfo.menuIsShow);
}

/**
 * @tc.name: HandleTouchEventTypes001
 * @tc.desc: Test handle touch event with down, up and move types.
 * @tc.target: select_overlay_pattern.cpp:286:1
 * @tc.target: select_overlay_pattern.cpp:288:1
 * @tc.target: select_overlay_pattern.cpp:288:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFifteenTestNg, HandleTouchEventTypes001, TestSize.Level1)
{
    auto info = CreateFifteenInfo();
    int32_t downCount = 0;
    int32_t upCount = 0;
    int32_t moveCount = 0;
    info->onTouchDown = [&downCount](const TouchEventInfo& touchInfo) { ++downCount; };
    info->onTouchUp = [&upCount](const TouchEventInfo& touchInfo) { ++upCount; };
    info->onTouchMove = [&moveCount](const TouchEventInfo& touchInfo) { ++moveCount; };
    auto pattern = CreatePattern(info);
    ASSERT_NE(pattern, nullptr);
    pattern->HandleTouchEvent(CreateFifteenTouchInfo(TouchType::UP));
    EXPECT_EQ(downCount, 0);
    EXPECT_EQ(upCount, 1);
    pattern->HandleTouchEvent(CreateFifteenTouchInfo(TouchType::MOVE));
    EXPECT_EQ(moveCount, 1);
    pattern->HandleTouchEvent(CreateFifteenTouchInfo(TouchType::DOWN));
    EXPECT_EQ(downCount, 1);
    auto bareInfo = CreateFifteenInfo();
    auto barePattern = CreatePattern(bareInfo);
    ASSERT_NE(barePattern, nullptr);
    barePattern->HandleTouchEvent(CreateFifteenTouchInfo(TouchType::UP));
    EXPECT_FALSE(barePattern->isFirstHandleTouchDown_);
    barePattern->HandleTouchEvent(CreateFifteenTouchInfo(TouchType::MOVE));
    EXPECT_FALSE(barePattern->isSecondHandleTouchDown_);
    pattern->HandleTouchEvent(CreateFifteenTouchInfo(TouchType::CANCEL));
    EXPECT_EQ(downCount, 1);
    EXPECT_EQ(upCount, 1);
    EXPECT_EQ(moveCount, 1);
}

/**
 * @tc.name: HandleTouchEventCustomMenu001
 * @tc.desc: Test handle touch event with custom menu builder.
 * @tc.target: select_overlay_pattern.cpp:291:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFifteenTestNg, HandleTouchEventCustomMenu001, TestSize.Level1)
{
    auto info = CreateFifteenInfo();
    auto pattern = CreatePattern(info);
    ASSERT_NE(pattern, nullptr);
    pattern->info_->menuInfo.menuBuilder = []() {};
    pattern->HandleTouchEvent(CreateFifteenTouchInfo(TouchType::DOWN));
    EXPECT_NE(pattern, nullptr);
    pattern->info_->menuInfo.menuBuilder = nullptr;
}

/**
 * @tc.name: HandlePanStartTouch001
 * @tc.desc: Test handle pan start with touch source device.
 * @tc.target: select_overlay_pattern.cpp:315:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFifteenTestNg, HandlePanStartTouch001, TestSize.Level1)
{
    auto info = CreateFifteenInfo();
    int32_t moveStartCount = 0;
    info->onHandleMoveStart = [&moveStartCount](const GestureEvent& event, bool isFirst) { ++moveStartCount; };
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->isFirstHandleTouchDown_ = true;
    pattern->isSecondHandleTouchDown_ = false;
    GestureEvent gestureEvent;
    gestureEvent.SetSourceDevice(SourceType::TOUCH);
    gestureEvent.SetLocalLocation(Offset(1, 1));
    pattern->HandlePanStart(gestureEvent);
    EXPECT_TRUE(pattern->firstHandleDrag_);
    EXPECT_FALSE(pattern->secondHandleDrag_);
    EXPECT_EQ(moveStartCount, 1);
    EXPECT_FALSE(pattern->info_->menuInfo.menuIsShow);
    pattern->firstHandleDrag_ = false;
    pattern->secondHandleDrag_ = false;
    GestureEvent mouseEvent;
    mouseEvent.SetSourceDevice(SourceType::MOUSE);
    mouseEvent.SetLocalLocation(Offset(1, 1));
    pattern->isFirstHandleTouchDown_ = true;
    pattern->HandlePanStart(mouseEvent);
    EXPECT_FALSE(pattern->firstHandleDrag_);
    EXPECT_FALSE(pattern->secondHandleDrag_);
    EXPECT_EQ(moveStartCount, 1);
}

/**
 * @tc.name: HandlePanMoveDragMatrix001
 * @tc.desc: Test handle pan move with drag and handle level mode matrix.
 * @tc.target: select_overlay_pattern.cpp:357:1
 * @tc.target: select_overlay_pattern.cpp:362:1
 * @tc.target: select_overlay_pattern.cpp:371:0
 * @tc.target: select_overlay_pattern.cpp:385:0
 * @tc.target: select_overlay_pattern.cpp:385:2
 * @tc.target: select_overlay_pattern.cpp:385:3
 * @tc.target: select_overlay_pattern.cpp:388:1
 * @tc.target: select_overlay_pattern.cpp:390:1
 * @tc.target: select_overlay_pattern.cpp:390:2
 * @tc.target: select_overlay_pattern.cpp:390:4
 * @tc.target: select_overlay_pattern.cpp:390:5
 * @tc.target: select_overlay_pattern.cpp:395:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFifteenTestNg, HandlePanMoveDragMatrix001, TestSize.Level1)
{
    auto info = CreateFifteenInfo();
    int32_t panMoveCount = 0;
    int32_t moveCount = 0;
    info->onHandlePanMove = [&panMoveCount](const GestureEvent& event, bool isFirst) { ++panMoveCount; };
    info->onHandleMove = [&moveCount](const RectF& rect, bool isFirst) { ++moveCount; };
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->firstHandleDrag_ = true;
    pattern->secondHandleDrag_ = false;
    GestureEvent gestureEvent;
    gestureEvent.SetSourceDevice(SourceType::TOUCH);
    gestureEvent.SetDelta(Offset(1.0f, 1.0f));
    pattern->HandlePanMove(gestureEvent);
    EXPECT_EQ(panMoveCount, 1);
    EXPECT_GE(moveCount, 1);
    info->getDeltaHandleOffset = []() { return OffsetF(2.0f, 2.0f); };
    pattern->HandlePanMove(gestureEvent);
    EXPECT_EQ(panMoveCount, 2);
    info->handleLevelMode = HandleLevelMode::OVERLAY;
    pattern->HandlePanMove(gestureEvent);
    EXPECT_EQ(panMoveCount, 3);
    pattern->info_->firstHandle.isPaintHandleWithPoints = true;
    pattern->HandlePanMove(gestureEvent);
    EXPECT_EQ(panMoveCount, 4);
    pattern->info_->firstHandle.paintInfoConverter = [](SelectHandlePaintInfo paintInfo) {
        return RectF(1.0f, 2.0f, 10.0f, 20.0f);
    };
    pattern->HandlePanMove(gestureEvent);
    EXPECT_EQ(panMoveCount, 5);
    pattern->firstHandleDrag_ = false;
    pattern->secondHandleDrag_ = true;
    pattern->HandlePanMove(gestureEvent);
    EXPECT_EQ(panMoveCount, 6);
}

/**
 * @tc.name: HandlePanEndMatrix001
 * @tc.desc: Test handle pan end with menu show and drag matrix.
 * @tc.target: select_overlay_pattern.cpp:404:2
 * @tc.target: select_overlay_pattern.cpp:404:3
 * @tc.target: select_overlay_pattern.cpp:405:0
 * @tc.target: select_overlay_pattern.cpp:411:1
 * @tc.target: select_overlay_pattern.cpp:420:1
 * @tc.target: select_overlay_pattern.cpp:436:5
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFifteenTestNg, HandlePanEndMatrix001, TestSize.Level1)
{
    auto info = CreateFifteenInfo();
    int32_t panEndCount = 0;
    int32_t moveDoneCount = 0;
    info->onHandlePanEnd = [&panEndCount](const GestureEvent& event, bool isFirst) { ++panEndCount; };
    info->onHandleMoveDone = [&moveDoneCount](const RectF& rect, bool isFirst) { ++moveDoneCount; };
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->info_->handleLevelMode = HandleLevelMode::OVERLAY;
    pattern->info_->firstHandle.isPaintHandleWithPoints = true;
    pattern->info_->firstHandle.paintInfoConverter = [](SelectHandlePaintInfo paintInfo) {
        return RectF(3.0f, 4.0f, 11.0f, 21.0f);
    };
    GestureEvent gestureEvent;
    gestureEvent.SetSourceDevice(SourceType::TOUCH);
    pattern->orignMenuIsShow_ = true;
    pattern->info_->menuInfo.menuIsShow = false;
    pattern->firstHandleDrag_ = true;
    pattern->HandlePanEnd(gestureEvent);
    EXPECT_EQ(panEndCount, 1);
    EXPECT_EQ(moveDoneCount, 1);
    EXPECT_TRUE(pattern->info_->menuInfo.menuIsShow);
    pattern->info_->menuCallback.showMenuOnMoveDone = []() { return true; };
    pattern->info_->menuInfo.menuIsShow = false;
    pattern->secondHandleDrag_ = true;
    pattern->HandlePanEnd(gestureEvent);
    EXPECT_EQ(panEndCount, 2);
    EXPECT_EQ(moveDoneCount, 2);
    pattern->info_->menuInfo.menuIsShow = true;
    pattern->firstHandleDrag_ = true;
    pattern->HandlePanEnd(gestureEvent);
    EXPECT_EQ(panEndCount, 3);
}

/**
 * @tc.name: CheckHandleReverseCallback001
 * @tc.desc: Test check handle reverse with reversed handles and callback.
 * @tc.target: select_overlay_pattern.cpp:482:3
 * @tc.target: select_overlay_pattern.cpp:499:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFifteenTestNg, CheckHandleReverseCallback001, TestSize.Level1)
{
    auto info = CreateFifteenInfo();
    int32_t reverseCount = 0;
    info->onHandleReverse = [&reverseCount](bool reverse) { ++reverseCount; };
    auto pattern = CreatePattern(info);
    ASSERT_NE(pattern, nullptr);
    SelectHandleInfo reversedFirst;
    reversedFirst.paintRect = RectF(50.0f, 20.0f, 20.0f, 40.0f);
    reversedFirst.isShow = true;
    SelectHandleInfo reversedSecond;
    reversedSecond.paintRect = RectF(10.0f, 20.0f, 20.0f, 40.0f);
    reversedSecond.isShow = true;
    pattern->UpdateFirstAndSecondHandleInfo(reversedFirst, reversedSecond);
    EXPECT_TRUE(pattern->info_->handleReverse);
    EXPECT_GE(reverseCount, 1);
    SelectHandleInfo hugeTopFirst;
    hugeTopFirst.paintRect = RectF(1000000000.0f, 1000000000.0f, 20.0f, 40.0f);
    hugeTopFirst.isShow = true;
    SelectHandleInfo hugeTopSecond;
    hugeTopSecond.paintRect = RectF(999999980.0f, 1000000000.0f, 20.0f, 40.0f);
    hugeTopSecond.isShow = true;
    pattern->UpdateFirstAndSecondHandleInfo(hugeTopFirst, hugeTopSecond);
    EXPECT_FALSE(pattern->info_->handleReverse);
    EXPECT_GE(reverseCount, 2);
}

/**
 * @tc.name: UpdateHandleInfoNeedLayout001
 * @tc.desc: Test update handle info with need layout and drag states.
 * @tc.target: select_overlay_pattern.cpp:543:0
 * @tc.target: select_overlay_pattern.cpp:560:0
 * @tc.target: select_overlay_pattern.cpp:578:2
 * @tc.target: select_overlay_pattern.cpp:582:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFifteenTestNg, UpdateHandleInfoNeedLayout001, TestSize.Level1)
{
    auto info = CreateFifteenInfo();
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    SelectHandleInfo newFirst;
    newFirst.paintRect = RectF(30.0f, 40.0f, 25.0f, 50.0f);
    newFirst.needLayout = false;
    pattern->UpdateFirstSelectHandleInfo(newFirst);
    EXPECT_EQ(pattern->info_->firstHandle.paintRect, newFirst.paintRect);
    SelectHandleInfo newSecond;
    newSecond.paintRect = RectF(60.0f, 80.0f, 25.0f, 50.0f);
    newSecond.needLayout = false;
    pattern->UpdateSecondSelectHandleInfo(newSecond);
    EXPECT_EQ(pattern->info_->secondHandle.paintRect, newSecond.paintRect);
    pattern->secondHandleDrag_ = true;
    SelectHandleInfo dragSecond;
    dragSecond.paintRect = RectF(70.0f, 90.0f, 25.0f, 50.0f);
    pattern->UpdateFirstAndSecondHandleInfo(pattern->info_->firstHandle, dragSecond);
    EXPECT_EQ(pattern->info_->secondHandle.paintRect, newSecond.paintRect);
    pattern->secondHandleDrag_ = false;
    pattern->firstHandleDrag_ = true;
    SelectHandleInfo dragFirst;
    dragFirst.paintRect = RectF(35.0f, 45.0f, 25.0f, 50.0f);
    pattern->UpdateFirstAndSecondHandleInfo(dragFirst, pattern->info_->secondHandle);
    EXPECT_EQ(pattern->info_->firstHandle.paintRect, newFirst.paintRect);
}

/**
 * @tc.name: ShowOrHiddenMenuMatrix001
 * @tc.desc: Test show or hidden menu with handle and avoid states.
 * @tc.target: select_overlay_pattern.cpp:637:4
 * @tc.target: select_overlay_pattern.cpp:637:5
 * @tc.target: select_overlay_pattern.cpp:638:3
 * @tc.target: select_overlay_pattern.cpp:638:5
 * @tc.target: select_overlay_pattern.cpp:639:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFifteenTestNg, ShowOrHiddenMenuMatrix001, TestSize.Level1)
{
    auto info = CreateFifteenInfo();
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->ShowOrHiddenMenu(false, false);
    EXPECT_TRUE(pattern->info_->menuInfo.menuIsShow);
    pattern->ShowOrHiddenMenu(true, false);
    EXPECT_FALSE(pattern->info_->menuInfo.menuIsShow);
    pattern->ShowOrHiddenMenu(true, false);
    EXPECT_FALSE(pattern->info_->menuInfo.menuIsShow);
    pattern->info_->firstHandle.isShow = false;
    pattern->info_->secondHandle.isShow = false;
    pattern->info_->isSelectRegionVisible = true;
    pattern->ShowOrHiddenMenu(false, false);
    EXPECT_TRUE(pattern->info_->menuInfo.menuIsShow);
    pattern->info_->isSelectRegionVisible = false;
    pattern->info_->isNewAvoid = true;
    pattern->info_->isSingleHandle = false;
    pattern->ShowOrHiddenMenu(false, false);
    EXPECT_TRUE(pattern->info_->menuInfo.menuIsShow);
}

/**
 * @tc.name: OnDirtyLayoutWrapperSwapSkip001
 * @tc.desc: Test on dirty layout wrapper swap with skip measure and extension menu.
 * @tc.target: select_overlay_pattern.cpp:656:2
 * @tc.target: select_overlay_pattern.cpp:669:0
 * @tc.target: select_overlay_pattern.cpp:670:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFifteenTestNg, OnDirtyLayoutWrapperSwapSkip001, TestSize.Level1)
{
    auto info = CreateFifteenInfo();
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    auto host = pattern->GetHost();
    ASSERT_NE(host, nullptr);
    RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(host, geometryNode, host->GetLayoutProperty());
    auto algorithm = AceType::DynamicCast<SelectOverlayLayoutAlgorithm>(pattern->CreateLayoutAlgorithm());
    ASSERT_NE(algorithm, nullptr);
    algorithm->hasExtensionMenu_ = true;
    algorithm->hideMoreOrBack_ = false;
    layoutWrapper->SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(algorithm));
    layoutWrapper->skipMeasureContent_ = true;
    DirtySwapConfig config;
    config.skipMeasure = false;
    EXPECT_FALSE(pattern->OnDirtyLayoutWrapperSwap(layoutWrapper, config));
    layoutWrapper->skipMeasureContent_ = false;
    config.skipMeasure = false;
    EXPECT_TRUE(pattern->OnDirtyLayoutWrapperSwap(layoutWrapper, config));
}

/**
 * @tc.name: HiddenHandleOverlayOnly001
 * @tc.desc: Test hidden handle with overlay only mode and callback.
 * @tc.target: select_overlay_pattern.cpp:770:1
 * @tc.target: select_overlay_pattern.cpp:775:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFifteenTestNg, HiddenHandleOverlayOnly001, TestSize.Level1)
{
    auto info = CreateFifteenInfo();
    int32_t hiddenCount = 0;
    info->onHandleIsHidden = [&hiddenCount]() { ++hiddenCount; };
    auto node = CreateNode(info, SelectOverlayMode::HANDLE_ONLY);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->firstHandleRegion_.SetSize({ 30.0f, 30.0f });
    pattern->HiddenHandle();
    EXPECT_EQ(hiddenCount, 1);
    EXPECT_TRUE(pattern->isHiddenHandle_);
    EXPECT_EQ(pattern->firstHandleRegion_.Width(), 0.0f);
}

/**
 * @tc.name: OnThemeScopeUpdateApi26_001
 * @tc.desc: Test on theme scope update with api twenty six.
 * @tc.target: select_overlay_pattern.cpp:922:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFifteenTestNg, OnThemeScopeUpdateApi26_001, TestSize.Level1)
{
    auto info = CreateFifteenInfo();
    auto caller = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));
    caller->themeScopeId_ = 100;
    info->callerFrameNode = AceType::WeakClaim(AceType::RawPtr(caller));
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    node->apiVersion_ = static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX);
    EXPECT_TRUE(pattern->OnThemeScopeUpdate(100));
    node->apiVersion_ = static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN);
    EXPECT_TRUE(pattern->OnThemeScopeUpdate(100));
}

/**
 * @tc.name: InitSurfaceChangedCallbackMatrix001
 * @tc.desc: Test init surface changed callback with register twice and fire.
 * @tc.target: select_overlay_pattern.cpp:933:4
 * @tc.target: select_overlay_pattern.cpp:943:0
 * @tc.target: select_overlay_pattern.cpp:943:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFifteenTestNg, InitSurfaceChangedCallbackMatrix001, TestSize.Level1)
{
    auto info = CreateFifteenInfo();
    auto pattern = CreatePattern(info);
    ASSERT_NE(pattern, nullptr);
    pattern->pipeline_ = MockPipelineContext::GetCurrent();
    pattern->InitSurfaceChangedCallback();
    EXPECT_TRUE(pattern->surfaceChangeCallbackId_.has_value());
    pattern->InitSurfaceChangedCallback();
    EXPECT_TRUE(pattern->surfaceChangeCallbackId_.has_value());
    {
        auto scopedInfo = CreateFifteenInfo();
        auto scopedNode = CreateNode(scopedInfo);
        ASSERT_NE(scopedNode, nullptr);
        auto scopedPattern = scopedNode->GetPattern<SelectOverlayPattern>();
        ASSERT_NE(scopedPattern, nullptr);
        scopedPattern->pipeline_ = MockPipelineContext::GetCurrent();
        scopedPattern->InitSurfaceChangedCallback();
        EXPECT_TRUE(scopedPattern->surfaceChangeCallbackId_.has_value());
    }
    auto& callbackMap = MockPipelineContext::GetCurrent()->surfaceChangedCallbackMap_;
    for (auto& entry : callbackMap) {
        entry.second(100, 200, 100, 200, WindowSizeChangeReason::RESIZE);
    }
    callbackMap.clear();
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: UpdateToolBarWidthNearEqual001
 * @tc.desc: Test update tool bar width with equal max width.
 * @tc.target: select_overlay_pattern.cpp:968:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayFifteenTestNg, UpdateToolBarWidthNearEqual001, TestSize.Level1)
{
    auto info = CreateFifteenInfo();
    auto node = CreateNode(info);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->UpdateToolBarWidth();
    float syncedMaxWidth = 0.0f;
    node->GetDefaultButtonAndMenuWidth(syncedMaxWidth);
    node->maxDefaultButtonAndMenuWidth_ = syncedMaxWidth;
    pattern->UpdateToolBarWidth();
    EXPECT_FLOAT_EQ(node->GetMaxDefaultButtonAndMenuWidth(), syncedMaxWidth);
    node->maxDefaultButtonAndMenuWidth_ = node->GetMaxDefaultButtonAndMenuWidth();
    pattern->UpdateToolBarWidth();
    EXPECT_FLOAT_EQ(node->GetMaxDefaultButtonAndMenuWidth(), node->maxDefaultButtonAndMenuWidth_);
}
} // namespace OHOS::Ace::NG
