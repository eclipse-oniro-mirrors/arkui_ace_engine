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

#include <chrono>
#include <cmath>

#include "gmock/gmock.h"
#include "gtest/gtest.h"

#define private public
#define protected public
#include "base/memory/ace_type.h"
#include "core/components_ng/pattern/select_overlay/magnifier_controller.h"
#include "core/components_ng/pattern/select_overlay/magnifier_pattern.h"
#include "core/components_ng/base/frame_node.h"
#include "core/pipeline/base/element_register.h"
#undef private
#undef protected

#include "core/components/text_field/textfield_theme.h"
#include "core/components/text_overlay/text_overlay_theme.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr float SHAPE_ATTACK_ALPHA = 0.18f;
constexpr float SHAPE_RELEASE_ALPHA = 0.10f;
constexpr float FAST_VELOCITY = 8000.0f;
constexpr float MID_PROGRESS = 0.5f;
const RectF HOST_VIEW_PORT(0.0f, 0.0f, 500.0f, 500.0f);
} // namespace

class SelectOverlayMagnifierBatteryTest : public testing::Test {
public:
    static inline int32_t backupContainerApiVersion_ = 0;
    static inline int32_t backupMinPlatformVersion_ = 0;
    static inline int32_t backupApplicationApiVersion_ = 0;

    static void SetUpTestCase()
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp();
        MockContainer::Current()->SetTaskExecutor(AceType::MakeRefPtr<MockTaskExecutor>());
        backupContainerApiVersion_ = MockContainer::Current()->GetApiTargetVersion();
        backupMinPlatformVersion_ = MockPipelineContext::GetCurrent()->GetMinPlatformVersion();
        backupApplicationApiVersion_ = AceApplicationInfo::GetInstance().GetApiTargetVersion();
        MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
        MockPipelineContext::GetCurrent()->SetMinPlatformVersion(
            static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
        AceApplicationInfo::GetInstance().SetApiTargetVersion(
            static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
        EXPECT_CALL(*themeManager, GetTheme(_))
            .WillRepeatedly(Invoke([](const auto& type) -> RefPtr<Theme> {
                if (type == TextFieldTheme::TypeId()) {
                    return AceType::MakeRefPtr<TextFieldTheme>();
                }
                return AceType::MakeRefPtr<TextOverlayTheme>();
            }));
    }

    static void TearDownTestCase()
    {
        MockContainer::Current()->SetApiTargetVersion(backupContainerApiVersion_);
        MockPipelineContext::GetCurrent()->SetMinPlatformVersion(backupMinPlatformVersion_);
        AceApplicationInfo::GetInstance().SetApiTargetVersion(backupApplicationApiVersion_);
        MockPipelineContext::TearDown();
        MockContainer::TearDown();
    }

protected:
    RefPtr<Pattern> keeperPattern_;
    RefPtr<FrameNode> keeperHost_;

    RefPtr<MagnifierController> CreateController()
    {
        keeperPattern_ = AceType::MakeRefPtr<Pattern>();
        return AceType::MakeRefPtr<MagnifierController>(keeperPattern_);
    }

    RefPtr<MagnifierController> CreateHostedController(const std::string& tag)
    {
        keeperPattern_ = AceType::MakeRefPtr<Pattern>();
        keeperHost_ = FrameNode::CreateFrameNode(
            tag, ElementRegister::GetInstance()->MakeUniqueId(), keeperPattern_);
        EXPECT_NE(keeperHost_, nullptr);
        return AceType::MakeRefPtr<MagnifierController>(keeperPattern_);
    }
};

/**
 * @tc.name: MagnifierTouchTypeSwitchBattery001
 * @tc.desc: SetLocalOffset logs and handles every touch type branch
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayMagnifierBatteryTest, MagnifierTouchTypeSwitchBattery001, TestSize.Level1)
{
    auto controller = CreateController();
    controller->ResetTouchInfo();
    auto time = TimeStamp(std::chrono::milliseconds(10));
    controller->SetLocalOffset(OffsetF(10.0f, 10.0f), time, TouchType::DOWN);
    controller->SetLocalOffset(OffsetF(30.0f, 10.0f), time, TouchType::MOVE);
    controller->SetLocalOffset(OffsetF(60.0f, 10.0f), time, TouchType::UP);
    controller->SetLocalOffset(OffsetF(90.0f, 10.0f), time, TouchType::CANCEL);
    controller->SetLocalOffset(OffsetF(120.0f, 10.0f), time, TouchType::UNKNOWN);
    EXPECT_FLOAT_EQ(controller->GetLocalOffset().GetX(), 120.0f);
}

/**
 * @tc.name: MagnifierShapeProgressBattery002
 * @tc.desc: velocity shape state machine covers dead zone, attack and release smoothing
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayMagnifierBatteryTest, MagnifierShapeProgressBattery002, TestSize.Level1)
{
    auto controller = CreateController();
    controller->ResetTouchInfo();
    controller->touchVelocityX_ = 0.0f;
    controller->UpdateMagnifierShapeByVelocity();
    EXPECT_FLOAT_EQ(controller->shapeProgress_, 0.0f);
    controller->touchVelocityX_ = FAST_VELOCITY;
    controller->UpdateMagnifierShapeByVelocity();
    EXPECT_NEAR(controller->shapeProgress_, SHAPE_ATTACK_ALPHA, 0.001f);
    controller->touchVelocityX_ = 0.0f;
    controller->shapeProgress_ = MID_PROGRESS;
    controller->UpdateMagnifierShapeByVelocity();
    EXPECT_NEAR(controller->shapeProgress_, MID_PROGRESS * (1.0f - SHAPE_RELEASE_ALPHA), 0.001f);
}

/**
 * @tc.name: MagnifierEdgeYGuardBattery003
 * @tc.desc: edge Y handles null pipeline, null pattern guard and search field host tag
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayMagnifierBatteryTest, MagnifierEdgeYGuardBattery003, TestSize.Level1)
{
    RefPtr<MagnifierController> emptyPatternController =
        AceType::MakeRefPtr<MagnifierController>(WeakPtr<Pattern>());
    float magnifierY = 0.0f;
    float patternVisibleBottom = 0.0f;
    float windowScale = 1.0f;
    int32_t screenHeight = 0;
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    EXPECT_FALSE(emptyPatternController->UpdateMagnifierEdgeY(
        pipeline, magnifierY, patternVisibleBottom, windowScale, screenHeight));
    EXPECT_FALSE(emptyPatternController->UpdateMagnifierEdgeY(
        nullptr, magnifierY, patternVisibleBottom, windowScale, screenHeight));
    auto controller = CreateHostedController(V2::SEARCH_Field_ETS_TAG);
    EXPECT_TRUE(controller->UpdateMagnifierEdgeY(
        pipeline, magnifierY, patternVisibleBottom, windowScale, screenHeight));
}

/**
 * @tc.name: MagnifierOffsetGuardBattery004
 * @tc.desc: offset update guards return false when pattern or root node is unavailable
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayMagnifierBatteryTest, MagnifierOffsetGuardBattery004, TestSize.Level1)
{
    RefPtr<MagnifierController> emptyPatternController =
        AceType::MakeRefPtr<MagnifierController>(WeakPtr<Pattern>());
    OffsetF magnifierPaintOffset;
    VectorF magnifierOffset(0.0f, 0.0f);
    VectorF zoomOffset(0.0f, 0.0f);
    EXPECT_FALSE(emptyPatternController->UpdateMagnifierOffset());
    EXPECT_FALSE(emptyPatternController->UpdateMagnifierOffsetX(
        magnifierPaintOffset, magnifierOffset, zoomOffset));
    EXPECT_FALSE(emptyPatternController->UpdateMagnifierOffsetY(
        magnifierPaintOffset, magnifierOffset, zoomOffset));
}

/**
 * @tc.name: MagnifierViewPortBattery005
 * @tc.desc: view port falls back to frame rect and merges custom host view port
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayMagnifierBatteryTest, MagnifierViewPortBattery005, TestSize.Level1)
{
    auto controller = CreateController();
    EXPECT_FLOAT_EQ(controller->GetViewPort(nullptr).Width(), 0.0f);
    auto pattern = AceType::MakeRefPtr<Pattern>();
    auto host = FrameNode::CreateFrameNode(
        V2::TEXTAREA_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), pattern);
    ASSERT_NE(host, nullptr);
    EXPECT_FLOAT_EQ(controller->GetViewPort(host).Width(), 0.0f);
    controller->SetHostViewPort(HOST_VIEW_PORT);
    EXPECT_FLOAT_EQ(controller->GetViewPort(host).Width(), HOST_VIEW_PORT.Width());
}

/**
 * @tc.name: MagnifierFindWindowSceneBattery006
 * @tc.desc: window scene lookup walks ancestors and returns null for orphan nodes
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayMagnifierBatteryTest, MagnifierFindWindowSceneBattery006, TestSize.Level1)
{
    auto controller = CreateController();
    EXPECT_EQ(controller->FindWindowScene(nullptr), nullptr);
    auto orphan = FrameNode::CreateFrameNode(
        V2::TEXTAREA_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(orphan, nullptr);
    EXPECT_EQ(controller->FindWindowScene(orphan), nullptr);
    auto scene = FrameNode::CreateFrameNode(
        V2::WINDOW_SCENE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(scene, nullptr);
    orphan->MountToParent(scene);
    EXPECT_EQ(controller->FindWindowScene(orphan), scene);
}

/**
 * @tc.name: MagnifierCreateChildNodeBattery007
 * @tc.desc: create magnifier child node with theme params then close it
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayMagnifierBatteryTest, MagnifierCreateChildNodeBattery007, TestSize.Level1)
{
    auto controller = CreateController();
    controller->CreateMagnifierChildNode();
    EXPECT_NE(controller->GetMagnifierNode(), nullptr);
    controller->CloseMagnifier();
    EXPECT_NE(controller->GetMagnifierNode(), nullptr);
}

/**
 * @tc.name: MagnifierRemoveFrameNodeBattery008
 * @tc.desc: remove frame node handles shown magnifier and missing node cases
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayMagnifierBatteryTest, MagnifierRemoveFrameNodeBattery008, TestSize.Level1)
{
    auto shownController = CreateController();
    shownController->CreateMagnifierChildNode();
    shownController->isShowMagnifier_ = true;
    shownController->RemoveMagnifierFrameNode();
    EXPECT_FALSE(shownController->GetMagnifierNodeExist());
    auto hiddenController = CreateController();
    hiddenController->isShowMagnifier_ = false;
    hiddenController->RemoveMagnifierFrameNode();
    EXPECT_FALSE(hiddenController->GetMagnifierNodeExist());
}

/**
 * @tc.name: MagnifierOffsetHostRangeBattery009
 * @tc.desc: offset update closes magnifier when local offset leaves host range
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayMagnifierBatteryTest, MagnifierOffsetHostRangeBattery009, TestSize.Level1)
{
    auto controller = CreateHostedController(V2::TEXTAREA_ETS_TAG);
    controller->CreateMagnifierChildNode();
    controller->SetHostViewPort(HOST_VIEW_PORT);
    EXPECT_TRUE(controller->UpdateMagnifierOffset());
    EXPECT_FLOAT_EQ(controller->GetLocalOffset().GetX(), 0.0f);
}
} // namespace OHOS::Ace::NG
