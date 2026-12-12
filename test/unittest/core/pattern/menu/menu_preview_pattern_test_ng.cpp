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

#include "gtest/gtest.h"

#define private public
#define protected public

#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/memory/ace_type.h"
#include "core/components/common/properties/color.h"
#include "core/components/common/properties/shadow.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/menu/menu_pattern.h"
#include "core/components_ng/pattern/menu/menu_theme.h"
#include "core/components_ng/pattern/menu/preview/menu_preview_layout_algorithm.h"
#include "core/components_ng/pattern/menu/preview/menu_preview_pattern.h"
#include "core/components_ng/pattern/menu/wrapper/menu_wrapper_pattern.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/property/border_property.h"
#include "core/components_ng/property/menu_property.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::Ace::Framework;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t TARGET_ID = 3;
constexpr MenuType TYPE = MenuType::MENU;
constexpr float PAN_MAX_VELOCITY = 2000.0f;
constexpr float OFFSET_FIRST = 20.0f;
constexpr float OFFSET_SECOND = 5.0f;
constexpr float OFFSET_THIRD = 50.0f;
constexpr float VELOCITY_OVER_THRESHOLD = 3000.0f;
constexpr float TEST_WIDTH = 100.0f;
constexpr float TEST_HEIGHT = 50.0f;
constexpr float SCALE_VALUE = 0.8f;
constexpr float SCALE_FROM = 1.0f;
constexpr float SCALE_TO = 0.95f;
const DirtySwapConfig configDirtySwap = { false, false, false, false, true, false };
const Dimension TEST_BORDER_RADIUS = 16.0_vp;
} // namespace

class MenuPreviewPatternTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
    void MockPipelineContextGetTheme();
    RefPtr<FrameNode> CreatePreviewNodeWithWrapper();
    RefPtr<FrameNode> CreatePreviewNodeWithWrapperAndMenu();
    RefPtr<FrameNode> CreatePreviewNodeStandalone();
    RefPtr<FrameNode> CreatePreviewNodeWithWrongWrapper();
    RefPtr<FrameNode> CreatePreviewNodeWithoutWrapperParent();

private:
    RefPtr<FrameNode> menuWrapperNode_;
};

void MenuPreviewPatternTestNg::SetUpTestCase() {}

void MenuPreviewPatternTestNg::TearDownTestCase() {}

void MenuPreviewPatternTestNg::SetUp()
{
    MockPipelineContext::SetUp();
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(AceType::MakeRefPtr<MenuTheme>()));
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<MenuTheme>()));
    MockContainer::SetUp();
}

void MenuPreviewPatternTestNg::TearDown()
{
    MockPipelineContext::TearDown();
    SystemProperties::SetDeviceType(DeviceType::PHONE);
    ScreenSystemManager::GetInstance().dipScale_ = 1.0;
    SystemProperties::orientation_ = DeviceOrientation::PORTRAIT;
    MockContainer::TearDown();
    menuWrapperNode_ = nullptr;
}

void MenuPreviewPatternTestNg::MockPipelineContextGetTheme()
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(AceType::MakeRefPtr<MenuTheme>()));
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<MenuTheme>()));
}

RefPtr<FrameNode> MenuPreviewPatternTestNg::CreatePreviewNodeWithWrapper()
{
    menuWrapperNode_ = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<MenuWrapperPattern>(TARGET_ID));
    auto previewNode = FrameNode::CreateFrameNode(V2::MENU_PREVIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<MenuPreviewPattern>());
    previewNode->MountToParent(menuWrapperNode_);
    return previewNode;
}

RefPtr<FrameNode> MenuPreviewPatternTestNg::CreatePreviewNodeWithWrapperAndMenu()
{
    auto targetNode = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    menuWrapperNode_ = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuWrapperPattern>(targetNode->GetId()));
    auto menuNode = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuPattern>(targetNode->GetId(), targetNode->GetTag(), TYPE));
    menuNode->MountToParent(menuWrapperNode_);
    auto previewNode = FrameNode::CreateFrameNode(V2::MENU_PREVIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<MenuPreviewPattern>());
    previewNode->MountToParent(menuWrapperNode_);
    return previewNode;
}

RefPtr<FrameNode> MenuPreviewPatternTestNg::CreatePreviewNodeStandalone()
{
    return FrameNode::CreateFrameNode(V2::MENU_PREVIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<MenuPreviewPattern>());
}

RefPtr<FrameNode> MenuPreviewPatternTestNg::CreatePreviewNodeWithWrongWrapper()
{
    menuWrapperNode_ = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(true));
    auto previewNode = FrameNode::CreateFrameNode(V2::MENU_PREVIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<MenuPreviewPattern>());
    previewNode->MountToParent(menuWrapperNode_);
    return previewNode;
}

RefPtr<FrameNode> MenuPreviewPatternTestNg::CreatePreviewNodeWithoutWrapperParent()
{
    menuWrapperNode_ = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(true));
    auto previewNode = FrameNode::CreateFrameNode(V2::MENU_PREVIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<MenuPreviewPattern>());
    previewNode->MountToParent(menuWrapperNode_);
    return previewNode;
}

/**
 * @tc.name: CreateLayoutAlgorithm_001
 * @tc.desc: Test CreateLayoutAlgorithm returns a valid MenuPreviewLayoutAlgorithm.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, CreateLayoutAlgorithm_001, TestSize.Level1)
{
    auto previewPattern = AceType::MakeRefPtr<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    auto layoutAlgorithm = previewPattern->CreateLayoutAlgorithm();
    ASSERT_NE(layoutAlgorithm, nullptr);
    auto previewLayoutAlgorithm = AceType::DynamicCast<MenuPreviewLayoutAlgorithm>(layoutAlgorithm);
    EXPECT_NE(previewLayoutAlgorithm, nullptr);
}

/**
 * @tc.name: SetFirstShow_001
 * @tc.desc: Test SetFirstShow sets isFirstShow_ to true.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, SetFirstShow_001, TestSize.Level1)
{
    auto previewPattern = AceType::MakeRefPtr<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    EXPECT_FALSE(previewPattern->isFirstShow_);
    previewPattern->SetFirstShow();
    EXPECT_TRUE(previewPattern->isFirstShow_);
}

/**
 * @tc.name: SetHasPreviewTransitionEffect_001
 * @tc.desc: Test SetHasPreviewTransitionEffect sets hasPreviewTransitionEffect_ correctly.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, SetHasPreviewTransitionEffect_001, TestSize.Level1)
{
    auto previewPattern = AceType::MakeRefPtr<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    EXPECT_FALSE(previewPattern->hasPreviewTransitionEffect_);
    previewPattern->SetHasPreviewTransitionEffect(true);
    EXPECT_TRUE(previewPattern->hasPreviewTransitionEffect_);
    previewPattern->SetHasPreviewTransitionEffect(false);
    EXPECT_FALSE(previewPattern->hasPreviewTransitionEffect_);
}

/**
 * @tc.name: HoverImageState_001
 * @tc.desc: Test SetIsShowHoverImage and GetIsShowHoverImage.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, HoverImageState_001, TestSize.Level1)
{
    auto previewPattern = AceType::MakeRefPtr<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    EXPECT_FALSE(previewPattern->GetIsShowHoverImage());
    previewPattern->SetIsShowHoverImage(true);
    EXPECT_TRUE(previewPattern->GetIsShowHoverImage());
    previewPattern->SetIsShowHoverImage(false);
    EXPECT_FALSE(previewPattern->GetIsShowHoverImage());
}

/**
 * @tc.name: HoverImageScalePlayingState_001
 * @tc.desc: Test SetIsHoverImageScalePlaying/IsHoverImageScalePlaying and
 *           SetIsHoverImagePreviewScalePlaying/IsHoverImagePreviewScalePlaying.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, HoverImageScalePlayingState_001, TestSize.Level1)
{
    auto previewPattern = AceType::MakeRefPtr<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    EXPECT_FALSE(previewPattern->IsHoverImageScalePlaying());
    previewPattern->SetIsHoverImageScalePlaying(true);
    EXPECT_TRUE(previewPattern->IsHoverImageScalePlaying());

    EXPECT_FALSE(previewPattern->IsHoverImagePreviewScalePlaying());
    previewPattern->SetIsHoverImagePreviewScalePlaying(true);
    EXPECT_TRUE(previewPattern->IsHoverImagePreviewScalePlaying());
}

/**
 * @tc.name: HoverImageAfterScaleParams_001
 * @tc.desc: Test hover image after-scale width/height/offset getters and setters.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, HoverImageAfterScaleParams_001, TestSize.Level1)
{
    auto previewPattern = AceType::MakeRefPtr<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);

    previewPattern->SetHoverImageAfterScaleWidth(TEST_WIDTH);
    EXPECT_EQ(previewPattern->GetHoverImageAfterScaleWidth(), TEST_WIDTH);

    previewPattern->SetHoverImageAfterScaleHeight(TEST_HEIGHT);
    EXPECT_EQ(previewPattern->GetHoverImageAfterScaleHeight(), TEST_HEIGHT);

    OffsetF offset(TEST_WIDTH, TEST_HEIGHT);
    previewPattern->SetHoverImageAfterScaleOffset(offset);
    EXPECT_EQ(previewPattern->GetHoverImageAfterScaleOffset(), offset);
}

/**
 * @tc.name: CustomPreviewParams_001
 * @tc.desc: Test custom preview width/height/scaleTo getters and setters.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, CustomPreviewParams_001, TestSize.Level1)
{
    auto previewPattern = AceType::MakeRefPtr<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);

    previewPattern->SetCustomPreviewWidth(TEST_WIDTH);
    EXPECT_EQ(previewPattern->GetCustomPreviewWidth(), TEST_WIDTH);

    previewPattern->SetCustomPreviewHeight(TEST_HEIGHT);
    EXPECT_EQ(previewPattern->GetCustomPreviewHeight(), TEST_HEIGHT);

    previewPattern->SetCustomPreviewScaleTo(SCALE_VALUE);
    EXPECT_EQ(previewPattern->GetCustomPreviewScaleTo(), SCALE_VALUE);
}

/**
 * @tc.name: StackAfterScaleParams_001
 * @tc.desc: Test stack after-scale actual width/height getters and setters.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, StackAfterScaleParams_001, TestSize.Level1)
{
    auto previewPattern = AceType::MakeRefPtr<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);

    previewPattern->SetStackAfterScaleActualWidth(TEST_WIDTH);
    EXPECT_EQ(previewPattern->GetStackAfterScaleActualWidth(), TEST_WIDTH);

    previewPattern->SetStackAfterScaleActualHeight(TEST_HEIGHT);
    EXPECT_EQ(previewPattern->GetStackAfterScaleActualHeight(), TEST_HEIGHT);
}

/**
 * @tc.name: HoverImageScaleRange_001
 * @tc.desc: Test hover image scaleFrom/scaleTo/targetOriginScale getters and setters.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, HoverImageScaleRange_001, TestSize.Level1)
{
    auto previewPattern = AceType::MakeRefPtr<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);

    previewPattern->SetHoverImageScaleFrom(SCALE_FROM);
    EXPECT_EQ(previewPattern->GetHoverImageScaleFrom(), SCALE_FROM);

    previewPattern->SetHoverImageScaleTo(SCALE_TO);
    EXPECT_EQ(previewPattern->GetHoverImageScaleTo(), SCALE_TO);

    VectorF scale(SCALE_VALUE, SCALE_VALUE);
    previewPattern->SetHoverTargetOriginScale(scale);
    EXPECT_EQ(previewPattern->GetHoverTargetOriginScale(), scale);
}

/**
 * @tc.name: GetMenuWrapper_001
 * @tc.desc: Test GetMenuWrapper returns the direct parent menu wrapper node.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, GetMenuWrapper_001, TestSize.Level1)
{
    auto previewNode = CreatePreviewNodeWithWrapper();
    ASSERT_NE(previewNode, nullptr);
    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    auto menuWrapper = previewPattern->GetMenuWrapper();
    ASSERT_NE(menuWrapper, nullptr);
    EXPECT_EQ(menuWrapper->GetTag(), V2::MENU_WRAPPER_ETS_TAG);
}

/**
 * @tc.name: GetMenuWrapper_002
 * @tc.desc: Test GetMenuWrapper returns nullptr when pattern has no host.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, GetMenuWrapper_002, TestSize.Level2)
{
    auto previewPattern = AceType::MakeRefPtr<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    auto menuWrapper = previewPattern->GetMenuWrapper();
    EXPECT_EQ(menuWrapper, nullptr);
}

/**
 * @tc.name: GetMenuWrapper_003
 * @tc.desc: Test GetMenuWrapper traverses non-wrapper ancestors to find the wrapper.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, GetMenuWrapper_003, TestSize.Level2)
{
    auto menuWrapperNode = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<MenuWrapperPattern>(TARGET_ID));
    auto intermediateNode = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(true));
    auto previewNode = FrameNode::CreateFrameNode(V2::MENU_PREVIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<MenuPreviewPattern>());
    intermediateNode->MountToParent(menuWrapperNode);
    previewNode->MountToParent(intermediateNode);

    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    auto menuWrapper = previewPattern->GetMenuWrapper();
    ASSERT_NE(menuWrapper, nullptr);
    EXPECT_EQ(menuWrapper->GetTag(), V2::MENU_WRAPPER_ETS_TAG);
}

/**
 * @tc.name: GetMenuWrapper_004
 * @tc.desc: Test GetMenuWrapper returns nullptr when no wrapper ancestor exists.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, GetMenuWrapper_004, TestSize.Level2)
{
    auto parentNode = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(true));
    auto previewNode = FrameNode::CreateFrameNode(V2::MENU_PREVIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<MenuPreviewPattern>());
    previewNode->MountToParent(parentNode);

    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    auto menuWrapper = previewPattern->GetMenuWrapper();
    EXPECT_EQ(menuWrapper, nullptr);
}

/**
 * @tc.name: GetHoverScaleInterruption_001
 * @tc.desc: Test GetHoverScaleInterruption returns the wrapper pattern's value.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, GetHoverScaleInterruption_001, TestSize.Level2)
{
    auto previewNode = CreatePreviewNodeWithWrapper();
    ASSERT_NE(previewNode, nullptr);
    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    auto menuWrapper = AceType::DynamicCast<FrameNode>(previewNode->GetParent());
    ASSERT_NE(menuWrapper, nullptr);
    auto wrapperPattern = menuWrapper->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);

    wrapperPattern->SetHoverScaleInterruption(false);
    EXPECT_FALSE(previewPattern->GetHoverScaleInterruption());

    wrapperPattern->SetHoverScaleInterruption(true);
    EXPECT_TRUE(previewPattern->GetHoverScaleInterruption());
}

/**
 * @tc.name: GetHoverScaleInterruption_002
 * @tc.desc: Test GetHoverScaleInterruption returns false when pattern has no host.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, GetHoverScaleInterruption_002, TestSize.Level2)
{
    auto previewPattern = AceType::MakeRefPtr<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    EXPECT_FALSE(previewPattern->GetHoverScaleInterruption());
}

/**
 * @tc.name: OnModifyDone_001
 * @tc.desc: Test OnModifyDone initializes pan event on the gesture hub.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, OnModifyDone_001, TestSize.Level1)
{
    auto targetNode = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(targetNode, nullptr);
    auto menuWrapperNode = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuWrapperPattern>(targetNode->GetId()));
    auto menuNode = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuPattern>(targetNode->GetId(), targetNode->GetTag(), TYPE));
    menuNode->MountToParent(menuWrapperNode);
    auto previewNode = FrameNode::CreateFrameNode(V2::MENU_PREVIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<MenuPreviewPattern>());
    previewNode->MountToParent(menuWrapperNode);

    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    auto gestureHub = previewNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);
    EXPECT_TRUE(gestureHub->IsPanEventEmpty());

    previewPattern->OnModifyDone();
    EXPECT_FALSE(gestureHub->IsPanEventEmpty());
}

/**
 * @tc.name: OnModifyDone_002
 * @tc.desc: Test OnModifyDone does not crash when pattern has no host.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, OnModifyDone_002, TestSize.Level2)
{
    auto previewPattern = AceType::MakeRefPtr<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    previewPattern->OnModifyDone();
}

/**
 * @tc.name: OnDirtyLayoutWrapperSwap_001
 * @tc.desc: Test OnDirtyLayoutWrapperSwap returns false early when isFirstShow_ is false.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, OnDirtyLayoutWrapperSwap_001, TestSize.Level2)
{
    auto previewNode = CreatePreviewNodeWithWrapper();
    ASSERT_NE(previewNode, nullptr);
    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    previewPattern->isFirstShow_ = false;

    const RefPtr<LayoutWrapperNode> layoutWrapper;
    bool result = previewPattern->OnDirtyLayoutWrapperSwap(layoutWrapper, configDirtySwap);
    EXPECT_FALSE(result);
    EXPECT_FALSE(previewPattern->isFirstShow_);
}

/**
 * @tc.name: OnDirtyLayoutWrapperSwap_002
 * @tc.desc: Test OnDirtyLayoutWrapperSwap proceeds when isFirstShow_ is true and sets it to false.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, OnDirtyLayoutWrapperSwap_002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    auto previewNode = CreatePreviewNodeWithWrapperAndMenu();
    ASSERT_NE(previewNode, nullptr);
    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    previewPattern->isFirstShow_ = true;

    const RefPtr<LayoutWrapperNode> layoutWrapper;
    bool result = previewPattern->OnDirtyLayoutWrapperSwap(layoutWrapper, configDirtySwap);
    EXPECT_FALSE(result);
    EXPECT_FALSE(previewPattern->isFirstShow_);

    auto renderContext = previewNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_EQ(renderContext->GetBackgroundColor().value_or(Color::TRANSPARENT), Color::TRANSPARENT);
}

/**
 * @tc.name: OnDirtyLayoutWrapperSwap_003
 * @tc.desc: Test OnDirtyLayoutWrapperSwap returns false when pattern has no host.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, OnDirtyLayoutWrapperSwap_003, TestSize.Level2)
{
    auto previewPattern = AceType::MakeRefPtr<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    previewPattern->isFirstShow_ = true;

    const RefPtr<LayoutWrapperNode> layoutWrapper;
    bool result = previewPattern->OnDirtyLayoutWrapperSwap(layoutWrapper, configDirtySwap);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: OnDirtyLayoutWrapperSwap_004
 * @tc.desc: Test OnDirtyLayoutWrapperSwap with hover image mode and preview transition effect.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, OnDirtyLayoutWrapperSwap_004, TestSize.Level2)
{
    MockPipelineContextGetTheme();
    auto previewNode = CreatePreviewNodeWithWrapperAndMenu();
    ASSERT_NE(previewNode, nullptr);
    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    previewPattern->isFirstShow_ = true;
    previewPattern->isShowHoverImage_ = true;
    previewPattern->hasPreviewTransitionEffect_ = true;

    const RefPtr<LayoutWrapperNode> layoutWrapper;
    bool result = previewPattern->OnDirtyLayoutWrapperSwap(layoutWrapper, configDirtySwap);
    EXPECT_FALSE(result);
    EXPECT_FALSE(previewPattern->isFirstShow_);
}

/**
 * @tc.name: InitPanEvent_001
 * @tc.desc: Test InitPanEvent adds a pan event to the gesture hub.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, InitPanEvent_001, TestSize.Level1)
{
    auto targetNode = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(targetNode, nullptr);
    auto menuWrapperNode = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuWrapperPattern>(targetNode->GetId()));
    auto menuNode = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuPattern>(targetNode->GetId(), targetNode->GetTag(), TYPE));
    menuNode->MountToParent(menuWrapperNode);
    auto previewNode = FrameNode::CreateFrameNode(V2::MENU_PREVIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<MenuPreviewPattern>());
    previewNode->MountToParent(menuWrapperNode);

    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    auto hub = previewNode->GetEventHub<EventHub>();
    ASSERT_NE(hub, nullptr);
    auto gestureHub = hub->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);
    EXPECT_TRUE(gestureHub->IsPanEventEmpty());

    previewPattern->InitPanEvent(gestureHub);
    EXPECT_FALSE(gestureHub->IsPanEventEmpty());
}

/**
 * @tc.name: InitPanEvent_002
 * @tc.desc: Test InitPanEvent does not crash with a null gesture hub.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, InitPanEvent_002, TestSize.Level2)
{
    auto previewPattern = AceType::MakeRefPtr<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    RefPtr<GestureEventHub> nullGestureHub;
    previewPattern->InitPanEvent(nullGestureHub);
}

/**
 * @tc.name: HandleDragEnd_001
 * @tc.desc: Test HandleDragEnd does not hide when abs(offsetY) <= abs(offsetX) and velocity <= threshold.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, HandleDragEnd_001, TestSize.Level2)
{
    auto previewNode = CreatePreviewNodeWithWrapperAndMenu();
    ASSERT_NE(previewNode, nullptr);
    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);

    auto menuWrapper = previewPattern->GetMenuWrapper();
    ASSERT_NE(menuWrapper, nullptr);
    auto wrapperPattern = menuWrapper->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);
    wrapperPattern->SetMenuStatus(MenuStatus::SHOW);
    EXPECT_FALSE(wrapperPattern->IsHide());

    // abs(offsetY)=20 <= abs(offsetX)=20, velocity=2000 <= 2000 → early return, no hide
    previewPattern->HandleDragEnd(OFFSET_FIRST, OFFSET_FIRST, PAN_MAX_VELOCITY);
    EXPECT_FALSE(wrapperPattern->IsHide());
}

/**
 * @tc.name: HandleDragEnd_002
 * @tc.desc: Test HandleDragEnd does not hide when offsetY <= 0 and velocity <= threshold.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, HandleDragEnd_002, TestSize.Level2)
{
    auto previewNode = CreatePreviewNodeWithWrapperAndMenu();
    ASSERT_NE(previewNode, nullptr);
    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);

    auto menuWrapper = previewPattern->GetMenuWrapper();
    ASSERT_NE(menuWrapper, nullptr);
    auto wrapperPattern = menuWrapper->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);
    wrapperPattern->SetMenuStatus(MenuStatus::SHOW);

    // abs(offsetY)=50 > abs(offsetX)=5, but offsetY=-50 <= 0 → early return, no hide
    previewPattern->HandleDragEnd(OFFSET_SECOND, -OFFSET_THIRD, PAN_MAX_VELOCITY);
    EXPECT_FALSE(wrapperPattern->IsHide());
}

/**
 * @tc.name: HandleDragEnd_003
 * @tc.desc: Test HandleDragEnd enters hide path when velocity exceeds threshold.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, HandleDragEnd_003, TestSize.Level2)
{
    auto previewNode = CreatePreviewNodeWithWrapperAndMenu();
    ASSERT_NE(previewNode, nullptr);
    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);

    auto menuWrapper = previewPattern->GetMenuWrapper();
    ASSERT_NE(menuWrapper, nullptr);
    auto wrapperPattern = menuWrapper->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);
    wrapperPattern->SetMenuStatus(MenuStatus::SHOW);

    // velocity=3000 > 2000 → hide path entered
    previewPattern->HandleDragEnd(OFFSET_FIRST, OFFSET_THIRD, VELOCITY_OVER_THRESHOLD);
}

/**
 * @tc.name: HandleDragEnd_004
 * @tc.desc: Test HandleDragEnd enters hide path when abs(offsetY) > abs(offsetX),
 *           offsetY > 0, and velocity <= threshold.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, HandleDragEnd_004, TestSize.Level2)
{
    auto previewNode = CreatePreviewNodeWithWrapperAndMenu();
    ASSERT_NE(previewNode, nullptr);
    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);

    auto menuWrapper = previewPattern->GetMenuWrapper();
    ASSERT_NE(menuWrapper, nullptr);
    auto wrapperPattern = menuWrapper->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(wrapperPattern, nullptr);
    wrapperPattern->SetMenuStatus(MenuStatus::SHOW);

    // abs(offsetY)=50 > abs(offsetX)=5, offsetY=50 > 0, velocity=2000 <= 2000 → hide path
    previewPattern->HandleDragEnd(OFFSET_SECOND, OFFSET_THIRD, PAN_MAX_VELOCITY);
}

/**
 * @tc.name: HandleDragEnd_005
 * @tc.desc: Test HandleDragEnd does not crash when pattern has no host.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, HandleDragEnd_005, TestSize.Level2)
{
    auto previewPattern = AceType::MakeRefPtr<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    // No host → GetMenuWrapper returns nullptr → CHECK_NULL_VOID prevents crash
    previewPattern->HandleDragEnd(OFFSET_FIRST, OFFSET_THIRD, PAN_MAX_VELOCITY);
    previewPattern->HandleDragEnd(OFFSET_FIRST, OFFSET_FIRST, PAN_MAX_VELOCITY);
    previewPattern->HandleDragEnd(OFFSET_FIRST, OFFSET_SECOND, VELOCITY_OVER_THRESHOLD);
}

/**
 * @tc.name: ShowBorderRadiusAndShadowAnimation_001
 * @tc.desc: Test ShowBorderRadiusAndShadowAnimation with a normal menuParam (no hover image).
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, ShowBorderRadiusAndShadowAnimation_001, TestSize.Level2)
{
    MockPipelineContextGetTheme();
    auto previewNode = CreatePreviewNodeStandalone();
    ASSERT_NE(previewNode, nullptr);
    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    previewPattern->isShowHoverImage_ = false;

    MenuParam menuParam;
    previewPattern->ShowBorderRadiusAndShadowAnimation(menuParam);
    auto renderContext = previewNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
}

/**
 * @tc.name: ShowBorderRadiusAndShadowAnimation_002
 * @tc.desc: Test ShowBorderRadiusAndShadowAnimation with isShowHoverImage_ true.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, ShowBorderRadiusAndShadowAnimation_002, TestSize.Level2)
{
    MockPipelineContextGetTheme();
    auto previewNode = CreatePreviewNodeStandalone();
    ASSERT_NE(previewNode, nullptr);
    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    previewPattern->isShowHoverImage_ = true;

    MenuParam menuParam;
    previewPattern->ShowBorderRadiusAndShadowAnimation(menuParam);
}

/**
 * @tc.name: ShowBorderRadiusAndShadowAnimation_003
 * @tc.desc: Test ShowBorderRadiusAndShadowAnimation with previewBorderRadius set in menuParam.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, ShowBorderRadiusAndShadowAnimation_003, TestSize.Level2)
{
    MockPipelineContextGetTheme();
    auto previewNode = CreatePreviewNodeStandalone();
    ASSERT_NE(previewNode, nullptr);
    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);

    MenuParam menuParam;
    BorderRadiusProperty radius;
    radius.SetRadius(TEST_BORDER_RADIUS);
    menuParam.previewBorderRadius = radius;
    previewPattern->ShowBorderRadiusAndShadowAnimation(menuParam);
}

/**
 * @tc.name: ShowBorderRadiusAndShadowAnimation_004
 * @tc.desc: Test ShowBorderRadiusAndShadowAnimation does not crash when pattern has no host.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, ShowBorderRadiusAndShadowAnimation_004, TestSize.Level2)
{
    auto previewPattern = AceType::MakeRefPtr<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    MenuParam menuParam;
    previewPattern->ShowBorderRadiusAndShadowAnimation(menuParam);
}

/**
 * @tc.name: UpdateShowScale_001
 * @tc.desc: Test UpdateShowScale when hasPreviewTransitionEffect_ is true.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, UpdateShowScale_001, TestSize.Level1)
{
    auto menuNode = FrameNode::GetOrCreateFrameNode(V2::MENU_ETS_TAG,
        ViewStackProcessor::GetInstance()->ClaimNodeId(),
        []() { return AceType::MakeRefPtr<MenuPattern>(TARGET_ID, "", TYPE); });
    ASSERT_NE(menuNode, nullptr);
    auto menuRenderContext = menuNode->GetRenderContext();
    ASSERT_NE(menuRenderContext, nullptr);
    auto menuTheme = AceType::MakeRefPtr<MenuTheme>();
    ASSERT_NE(menuTheme, nullptr);
    auto menuPattern = AceType::MakeRefPtr<MenuPattern>(TARGET_ID, "", TYPE);
    ASSERT_NE(menuPattern, nullptr);

    MenuPreviewPattern previewPattern;
    previewPattern.hasPreviewTransitionEffect_ = true;
    previewPattern.UpdateShowScale(menuRenderContext, menuTheme, menuPattern);
}

/**
 * @tc.name: UpdateShowScale_002
 * @tc.desc: Test UpdateShowScale when hasPreviewTransitionEffect_ is true and menuPattern is null.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, UpdateShowScale_002, TestSize.Level2)
{
    auto menuNode = FrameNode::GetOrCreateFrameNode(V2::MENU_ETS_TAG,
        ViewStackProcessor::GetInstance()->ClaimNodeId(),
        []() { return AceType::MakeRefPtr<MenuPattern>(TARGET_ID, "", TYPE); });
    ASSERT_NE(menuNode, nullptr);
    auto menuRenderContext = menuNode->GetRenderContext();
    ASSERT_NE(menuRenderContext, nullptr);
    auto menuTheme = AceType::MakeRefPtr<MenuTheme>();
    ASSERT_NE(menuTheme, nullptr);
    RefPtr<MenuPattern> nullMenuPattern;

    MenuPreviewPattern previewPattern;
    previewPattern.hasPreviewTransitionEffect_ = true;
    previewPattern.UpdateShowScale(menuRenderContext, menuTheme, nullMenuPattern);
}

/**
 * @tc.name: UpdateShowScale_003
 * @tc.desc: Test UpdateShowScale when hasPreviewTransitionEffect_ is false (ShowScaleAnimation path).
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, UpdateShowScale_003, TestSize.Level2)
{
    auto menuNode = FrameNode::GetOrCreateFrameNode(V2::MENU_ETS_TAG,
        ViewStackProcessor::GetInstance()->ClaimNodeId(),
        []() { return AceType::MakeRefPtr<MenuPattern>(TARGET_ID, "", TYPE); });
    ASSERT_NE(menuNode, nullptr);
    auto menuRenderContext = menuNode->GetRenderContext();
    ASSERT_NE(menuRenderContext, nullptr);
    auto menuTheme = AceType::MakeRefPtr<MenuTheme>();
    ASSERT_NE(menuTheme, nullptr);
    auto menuPattern = AceType::MakeRefPtr<MenuPattern>(TARGET_ID, "", TYPE);
    ASSERT_NE(menuPattern, nullptr);

    MenuPreviewPattern previewPattern;
    previewPattern.hasPreviewTransitionEffect_ = false;
    previewPattern.UpdateShowScale(menuRenderContext, menuTheme, menuPattern);
}

/**
 * @tc.name: UpdateShowScale_004
 * @tc.desc: Test UpdateShowScale when hasPreviewTransitionEffect_ is false and menuPattern is null.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, UpdateShowScale_004, TestSize.Level2)
{
    auto menuNode = FrameNode::GetOrCreateFrameNode(V2::MENU_ETS_TAG,
        ViewStackProcessor::GetInstance()->ClaimNodeId(),
        []() { return AceType::MakeRefPtr<MenuPattern>(TARGET_ID, "", TYPE); });
    ASSERT_NE(menuNode, nullptr);
    auto menuRenderContext = menuNode->GetRenderContext();
    ASSERT_NE(menuRenderContext, nullptr);
    auto menuTheme = AceType::MakeRefPtr<MenuTheme>();
    ASSERT_NE(menuTheme, nullptr);
    RefPtr<MenuPattern> nullMenuPattern;

    MenuPreviewPattern previewPattern;
    previewPattern.hasPreviewTransitionEffect_ = false;
    previewPattern.UpdateShowScale(menuRenderContext, menuTheme, nullMenuPattern);
}

/**
 * @tc.name: UpdateShowScale_005
 * @tc.desc: Test UpdateShowScale does not crash with null render context.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, UpdateShowScale_005, TestSize.Level2)
{
    auto menuTheme = AceType::MakeRefPtr<MenuTheme>();
    ASSERT_NE(menuTheme, nullptr);
    auto menuPattern = AceType::MakeRefPtr<MenuPattern>(TARGET_ID, "", TYPE);
    ASSERT_NE(menuPattern, nullptr);
    RefPtr<RenderContext> nullContext;

    MenuPreviewPattern previewPattern;
    previewPattern.hasPreviewTransitionEffect_ = false;
    previewPattern.UpdateShowScale(nullContext, menuTheme, menuPattern);
}

/**
 * @tc.name: UpdateShowScale_006
 * @tc.desc: Test ShowScaleAnimation early return when menuPattern's GetIsShowHoverImage() is true.
 *           Covers branch: CHECK_NULL_VOID(!menuPattern->GetIsShowHoverImage()) → return.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, UpdateShowScale_006, TestSize.Level2)
{
    auto menuNode = FrameNode::GetOrCreateFrameNode(V2::MENU_ETS_TAG,
        ViewStackProcessor::GetInstance()->ClaimNodeId(),
        []() { return AceType::MakeRefPtr<MenuPattern>(TARGET_ID, "", TYPE); });
    auto menuRenderContext = menuNode->GetRenderContext();
    auto menuTheme = AceType::MakeRefPtr<MenuTheme>();
    auto menuPattern = AceType::MakeRefPtr<MenuPattern>(TARGET_ID, "", TYPE);
    ASSERT_NE(menuPattern, nullptr);
    menuPattern->SetIsShowHoverImage(true);

    MenuPreviewPattern previewPattern;
    previewPattern.hasPreviewTransitionEffect_ = false;
    // ShowScaleAnimation: menuPattern != nullptr, GetIsShowHoverImage()=true → early return
    previewPattern.UpdateShowScale(menuRenderContext, menuTheme, menuPattern);
}

/**
 * @tc.name: UpdateShowScale_007
 * @tc.desc: Test ShowScaleAnimation uses menuPattern's scale values when they are > 0.
 *           Covers branches: scaleBefore > 0 → use scaleBefore, scaleAfter > 0 → use scaleAfter.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, UpdateShowScale_007, TestSize.Level2)
{
    auto menuNode = FrameNode::GetOrCreateFrameNode(V2::MENU_ETS_TAG,
        ViewStackProcessor::GetInstance()->ClaimNodeId(),
        []() { return AceType::MakeRefPtr<MenuPattern>(TARGET_ID, "", TYPE); });
    auto menuRenderContext = menuNode->GetRenderContext();
    auto menuTheme = AceType::MakeRefPtr<MenuTheme>();
    auto menuPattern = AceType::MakeRefPtr<MenuPattern>(TARGET_ID, "", TYPE);
    ASSERT_NE(menuPattern, nullptr);
    menuPattern->SetPreviewBeforeAnimationScale(0.8f);
    menuPattern->SetPreviewAfterAnimationScale(0.9f);

    MenuPreviewPattern previewPattern;
    previewPattern.hasPreviewTransitionEffect_ = false;
    // scaleBefore=0.8 > 0 → uses menuPattern value, scaleAfter=0.9 > 0 → uses menuPattern value
    previewPattern.UpdateShowScale(menuRenderContext, menuTheme, menuPattern);
}

/**
 * @tc.name: UpdateShowScale_008
 * @tc.desc: Test UpdateShowScale (hasPreviewTransitionEffect_=true) uses menuPattern's scaleAfter > 0.
 *           Covers branch: scaleAfter > 0 in hasPreviewTransitionEffect_ path.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, UpdateShowScale_008, TestSize.Level2)
{
    auto menuNode = FrameNode::GetOrCreateFrameNode(V2::MENU_ETS_TAG,
        ViewStackProcessor::GetInstance()->ClaimNodeId(),
        []() { return AceType::MakeRefPtr<MenuPattern>(TARGET_ID, "", TYPE); });
    auto menuRenderContext = menuNode->GetRenderContext();
    auto menuTheme = AceType::MakeRefPtr<MenuTheme>();
    auto menuPattern = AceType::MakeRefPtr<MenuPattern>(TARGET_ID, "", TYPE);
    ASSERT_NE(menuPattern, nullptr);
    menuPattern->SetPreviewAfterAnimationScale(0.9f);

    MenuPreviewPattern previewPattern;
    previewPattern.hasPreviewTransitionEffect_ = true;
    // scaleAfter=0.9 > 0 → uses menuPattern value instead of theme
    previewPattern.UpdateShowScale(menuRenderContext, menuTheme, menuPattern);
}

/**
 * @tc.name: ShowBorderRadiusAndShadowAnimation_005
 * @tc.desc: Test ShowBorderRadiusAndShadowAnimation when render context already has a shadow.
 *           Covers branch: !shadow.has_value() → false (shadow exists, skip default creation).
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, ShowBorderRadiusAndShadowAnimation_005, TestSize.Level2)
{
    MockPipelineContextGetTheme();
    auto previewNode = CreatePreviewNodeStandalone();
    ASSERT_NE(previewNode, nullptr);
    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    auto renderContext = previewNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    // Set existing shadow → shadow.has_value() = true
    renderContext->UpdateBackShadow(Shadow::CreateShadow(ShadowStyle::OuterDefaultMD));

    MenuParam menuParam;
    previewPattern->ShowBorderRadiusAndShadowAnimation(menuParam);
}

/**
 * @tc.name: ShowBorderRadiusAndShadowAnimation_006
 * @tc.desc: Test ShowBorderRadiusAndShadowAnimation with negative radius values in previewBorderRadius.
 *           Covers branch: UpdateWhenNonNegative skips negative values (IsNonNegative()=false).
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, ShowBorderRadiusAndShadowAnimation_006, TestSize.Level2)
{
    MockPipelineContextGetTheme();
    auto previewNode = CreatePreviewNodeStandalone();
    ASSERT_NE(previewNode, nullptr);
    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);

    MenuParam menuParam;
    BorderRadiusProperty radius;
    // Negative values → IsNonNegative() returns false → corners are NOT updated
    Dimension negDim(-10.0, DimensionUnit::VP);
    radius.radiusTopLeft = negDim;
    radius.radiusTopRight = negDim;
    radius.radiusBottomLeft = negDim;
    radius.radiusBottomRight = negDim;
    menuParam.previewBorderRadius = radius;
    previewPattern->ShowBorderRadiusAndShadowAnimation(menuParam);
}

/**
 * @tc.name: HandleDragEnd_006
 * @tc.desc: Test HandleDragEnd when wrapper node has wrong pattern type (GetPattern returns null).
 *           Covers branch: CHECK_NULL_VOID(wrapperPattern) → return.
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, HandleDragEnd_006, TestSize.Level2)
{
    auto previewNode = CreatePreviewNodeWithWrongWrapper();
    ASSERT_NE(previewNode, nullptr);
    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    // Wrapper has MENU_WRAPPER_ETS_TAG tag but LinearLayoutPattern (not MenuWrapperPattern)
    // GetMenuWrapper() returns wrapper, GetPattern<MenuWrapperPattern>() returns null
    // velocity > threshold → enters hide path → wrapperPattern null → return
    previewPattern->HandleDragEnd(OFFSET_SECOND, OFFSET_THIRD, VELOCITY_OVER_THRESHOLD);
}

/**
 * @tc.name: GetHoverScaleInterruption_003
 * @tc.desc: Test GetHoverScaleInterruption when wrapper node has wrong pattern type.
 *           Covers branch: CHECK_NULL_RETURN(menuWrapperPattern, false).
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, GetHoverScaleInterruption_003, TestSize.Level2)
{
    auto previewNode = CreatePreviewNodeWithWrongWrapper();
    ASSERT_NE(previewNode, nullptr);
    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    // Wrapper found but GetPattern<MenuWrapperPattern>() returns null
    EXPECT_FALSE(previewPattern->GetHoverScaleInterruption());
}

/**
 * @tc.name: OnDirtyLayoutWrapperSwap_005
 * @tc.desc: Test OnDirtyLayoutWrapperSwap when preview node has no wrapper parent.
 *           Covers branch: CHECK_NULL_RETURN(previewMenuWrapper, false).
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, OnDirtyLayoutWrapperSwap_005, TestSize.Level2)
{
    MockPipelineContextGetTheme();
    auto previewNode = CreatePreviewNodeWithoutWrapperParent();
    ASSERT_NE(previewNode, nullptr);
    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    previewPattern->isFirstShow_ = true;
    // No wrapper ancestor → GetMenuWrapper() returns null → L195 returns false
    const RefPtr<LayoutWrapperNode> layoutWrapper;
    bool result = previewPattern->OnDirtyLayoutWrapperSwap(layoutWrapper, configDirtySwap);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: OnDirtyLayoutWrapperSwap_006
 * @tc.desc: Test OnDirtyLayoutWrapperSwap when wrapper has wrong pattern type.
 *           Covers branch: CHECK_NULL_RETURN(menuWrapperPattern, false).
 * @tc.type: FUNC
 */
HWTEST_F(MenuPreviewPatternTestNg, OnDirtyLayoutWrapperSwap_006, TestSize.Level2)
{
    MockPipelineContextGetTheme();
    auto previewNode = CreatePreviewNodeWithWrongWrapper();
    ASSERT_NE(previewNode, nullptr);
    auto previewPattern = previewNode->GetPattern<MenuPreviewPattern>();
    ASSERT_NE(previewPattern, nullptr);
    previewPattern->isFirstShow_ = true;
    // Wrapper found (tag matches) but GetPattern<MenuWrapperPattern>() returns null → L197 returns false
    const RefPtr<LayoutWrapperNode> layoutWrapper;
    bool result = previewPattern->OnDirtyLayoutWrapperSwap(layoutWrapper, configDirtySwap);
    EXPECT_FALSE(result);
}
} // namespace OHOS::Ace::NG
