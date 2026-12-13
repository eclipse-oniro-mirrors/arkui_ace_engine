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
#include "core/components/text_field/textfield_theme.h"
#include "core/components/text_overlay/text_overlay_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/select_overlay/magnifier_controller.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_node.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_pattern.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/pipeline/base/constants.h"
#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
class SeventeenPlainUiNode : public UINode {
public:
    SeventeenPlainUiNode() : UINode("SeventeenPlainUiNode", -1) {}
    bool IsAtomicNode() const override
    {
        return false;
    }
};

class SeventeenApiGuard {
public:
    explicit SeventeenApiGuard(int32_t apiVersion)
        : originApiVersion_(MockContainer::Current()->GetApiTargetVersion()),
          originMinPlatformVersion_(MockPipelineContext::GetCurrent()->GetMinPlatformVersion())
    {
        MockContainer::Current()->SetApiTargetVersion(apiVersion);
        MockPipelineContext::GetCurrent()->SetMinPlatformVersion(apiVersion);
    }

    ~SeventeenApiGuard()
    {
        MockContainer::Current()->SetApiTargetVersion(originApiVersion_);
        MockPipelineContext::GetCurrent()->SetMinPlatformVersion(originMinPlatformVersion_);
    }

private:
    int32_t originApiVersion_;
    int32_t originMinPlatformVersion_;
};

class SeventeenDisplayInfoGuard {
public:
    explicit SeventeenDisplayInfoGuard(int32_t height)
        : originDisplayInfo_(MockContainer::Current()->GetMockDisplayInfo())
    {
        auto displayInfo = AceType::MakeRefPtr<DisplayInfo>();
        displayInfo->SetHeight(height);
        MockContainer::Current()->SetDisplayInfo(displayInfo);
    }

    ~SeventeenDisplayInfoGuard()
    {
        MockContainer::Current()->SetDisplayInfo(originDisplayInfo_);
    }

private:
    RefPtr<DisplayInfo> originDisplayInfo_;
};

RefPtr<MockThemeManager> PrepareSeventeenThemeManager(const RefPtr<TextOverlayTheme>& textOverlayTheme)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto getTheme = [textOverlayTheme](ThemeType type) -> RefPtr<Theme> {
        if (type == TextOverlayTheme::TypeId()) {
            return textOverlayTheme;
        }
        if (type == TextFieldTheme::TypeId()) {
            return AceType::MakeRefPtr<TextFieldTheme>();
        }
        if (type == SelectTheme::TypeId()) {
            return AceType::MakeRefPtr<SelectTheme>();
        }
        return textOverlayTheme;
    };
    EXPECT_CALL(*themeManager, GetTheme(_))
        .WillRepeatedly([getTheme](ThemeType type) -> RefPtr<Theme> { return getTheme(type); });
    EXPECT_CALL(*themeManager, GetTheme(_, _))
        .WillRepeatedly([getTheme](ThemeType type, int32_t) -> RefPtr<Theme> { return getTheme(type); });
    return themeManager;
}

RefPtr<FrameNode> CreateSeventeenHost(const std::string& tag)
{
    return FrameNode::CreateFrameNode(tag, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
}

RefPtr<Pattern> GetSeventeenPattern(const RefPtr<FrameNode>& host)
{
    return host->GetPattern<Pattern>();
}
} // namespace

class SelectOverlaySeventeenTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
};

void SelectOverlaySeventeenTestNg::SetUpTestCase()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    PrepareSeventeenThemeManager(AceType::MakeRefPtr<TextOverlayTheme>());
}

void SelectOverlaySeventeenTestNg::TearDownTestCase()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

/**
 * @tc.name: MagnifierShapeVelocityBattery001
 * @tc.desc: Test magnifier shape velocity dead zone, smooth epsilon and dynamic switch arms.
 * @tc.target: magnifier_controller.cpp:77:0
 * @tc.target: magnifier_controller.cpp:77:1
 * @tc.target: magnifier_controller.cpp:88:0
 * @tc.target: magnifier_controller.cpp:88:1
 * @tc.target: magnifier_controller.cpp:203:0
 * @tc.target: magnifier_controller.cpp:203:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlaySeventeenTestNg, MagnifierShapeVelocityBattery001, TestSize.Level1)
{
    auto host = CreateSeventeenHost(V2::TEXT_ETS_TAG);
    ASSERT_NE(host, nullptr);
    auto pattern = GetSeventeenPattern(host);
    ASSERT_NE(pattern, nullptr);
    {
        SeventeenApiGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN));
        auto controller = AceType::MakeRefPtr<MagnifierController>(WeakPtr<Pattern>(pattern));
        controller->touchVelocityX_ = 2000.0f;
        controller->UpdateMagnifierShapeByVelocity();
        EXPECT_FLOAT_EQ(controller->params_.width_, 0.0f);
    }
    {
        SeventeenApiGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
        auto controller = AceType::MakeRefPtr<MagnifierController>(WeakPtr<Pattern>(pattern));
        controller->touchVelocityX_ = 0.0f;
        controller->shapeProgress_ = 0.0f;
        controller->UpdateMagnifierShapeByVelocity();
        EXPECT_FLOAT_EQ(controller->shapeProgress_, 0.0f);
        auto baseWidth = controller->params_.width_;
        auto baseHeight = controller->params_.height_;
        EXPECT_FLOAT_EQ(baseWidth, MAGNIFIER_WIDTH.ConvertToPx());
        controller->touchVelocityX_ = 2000.0f;
        controller->UpdateMagnifierShapeByVelocity();
        EXPECT_GT(controller->params_.width_, baseWidth);
        EXPECT_LT(controller->params_.height_, baseHeight);
        EXPECT_FLOAT_EQ(controller->shapeProgress_, 0.18f);
    }
}

/**
 * @tc.name: MagnifierEdgeParentMismatchArms001
 * @tc.desc: Test magnifier edge update with mismatched search field parents.
 * @tc.target: magnifier_controller.cpp:243:0
 * @tc.target: magnifier_controller.cpp:243:3
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlaySeventeenTestNg, MagnifierEdgeParentMismatchArms001, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto rowField = CreateSeventeenHost(V2::SEARCH_Field_ETS_TAG);
    ASSERT_NE(rowField, nullptr);
    rowField->GetGeometryNode()->SetFrameSize(SizeF(200.0f, 60.0f));
    auto rowParent = CreateSeventeenHost(V2::ROW_ETS_TAG);
    rowField->MountToParent(rowParent);
    auto rowPattern = GetSeventeenPattern(rowField);
    auto rowController = AceType::MakeRefPtr<MagnifierController>(WeakPtr<Pattern>(rowPattern));
    float magnifierY = 10.0f;
    float patternVisibleBottom = 0.0f;
    float windowScale = 0.0f;
    int32_t screenHeight = 0;
    EXPECT_TRUE(rowController->UpdateMagnifierEdgeY(pipeline, magnifierY, patternVisibleBottom, windowScale,
        screenHeight));
    auto plainField = CreateSeventeenHost(V2::SEARCH_Field_ETS_TAG);
    ASSERT_NE(plainField, nullptr);
    plainField->GetGeometryNode()->SetFrameSize(SizeF(200.0f, 60.0f));
    auto plainParent = AceType::MakeRefPtr<SeventeenPlainUiNode>();
    plainField->MountToParent(plainParent);
    auto plainPattern = GetSeventeenPattern(plainField);
    auto plainController = AceType::MakeRefPtr<MagnifierController>(WeakPtr<Pattern>(plainPattern));
    EXPECT_TRUE(plainController->UpdateMagnifierEdgeY(pipeline, magnifierY, patternVisibleBottom, windowScale,
        screenHeight));
}

/**
 * @tc.name: MagnifierOffsetClampBattery001
 * @tc.desc: Test magnifier offset clamp with local range, zoom bounds and window scale.
 * @tc.target: magnifier_controller.cpp:311:1
 * @tc.target: magnifier_controller.cpp:311:2
 * @tc.target: magnifier_controller.cpp:379:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlaySeventeenTestNg, MagnifierOffsetClampBattery001, TestSize.Level1)
{
    SeventeenApiGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto host = CreateSeventeenHost(V2::TEXT_ETS_TAG);
    ASSERT_NE(host, nullptr);
    host->GetGeometryNode()->SetFrameSize(SizeF(400.0f, 300.0f));
    auto pattern = GetSeventeenPattern(host);
    ASSERT_NE(pattern, nullptr);
    auto controller = AceType::MakeRefPtr<MagnifierController>(WeakPtr<Pattern>(pattern));
    controller->CreateMagnifierChildNode();
    ASSERT_NE(controller->magnifierFrameNode_, nullptr);
    controller->magnifierNodeWidth_ = Dimension(100.0f);
    controller->magnifierNodeHeight_ = Dimension(80.0f);
    controller->localOffsetWithoutTrans_ = OffsetF(1.0f, 1.0f);
    auto rootUINode = controller->GetRootNode();
    ASSERT_NE(rootUINode, nullptr);
    rootUINode->GetGeometryNode()->SetFrameSize(SizeF(720.0f, 1280.0f));
    EXPECT_TRUE(controller->IsLocalOffsetInHostRange(host));
    OffsetF magnifierPaintOffset;
    VectorF magnifierOffset(0.f, 0.f);
    VectorF zoomOffset(0.f, 0.f);
    controller->globalOffset_.SetX(-100.0f);
    controller->globalOffset_.SetY(50.0f);
    controller->patternOffset_.SetX(0.0f);
    controller->patternOffset_.SetY(0.0f);
    EXPECT_TRUE(controller->UpdateMagnifierOffsetX(magnifierPaintOffset, magnifierOffset, zoomOffset));
    EXPECT_FLOAT_EQ(magnifierPaintOffset.GetX(), 0.0f);
    controller->patternOffset_.SetX(-500.0f);
    EXPECT_TRUE(controller->UpdateMagnifierOffsetX(magnifierPaintOffset, magnifierOffset, zoomOffset));
    controller->patternOffset_.SetX(0.0f);
    controller->globalOffset_.SetX(720.0f + 100.0f);
    EXPECT_TRUE(controller->UpdateMagnifierOffsetX(magnifierPaintOffset, magnifierOffset, zoomOffset));
    EXPECT_FLOAT_EQ(magnifierPaintOffset.GetX(), 620.0f);
    controller->globalOffset_.SetX(50.0f);
    EXPECT_TRUE(controller->UpdateMagnifierOffsetX(magnifierPaintOffset, magnifierOffset, zoomOffset));
    EXPECT_FLOAT_EQ(magnifierPaintOffset.GetX(), 0.0f);
    EXPECT_TRUE(controller->UpdateMagnifierOffsetY(magnifierPaintOffset, magnifierOffset, zoomOffset));
    EXPECT_GE(magnifierPaintOffset.GetY(), 0.0f);
    EXPECT_TRUE(controller->UpdateMagnifierOffset());
    EXPECT_FLOAT_EQ(controller->params_.factor_, MAGNIFIER_FACTOR);
}

/**
 * @tc.name: MagnifierOffsetZeroWidthClamp001
 * @tc.desc: Test magnifier offset clamp skipped when zero-width pattern stays inside the screen.
 * @tc.target: magnifier_controller.cpp:299:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlaySeventeenTestNg, MagnifierOffsetZeroWidthClamp001, TestSize.Level1)
{
    auto host = CreateSeventeenHost(V2::TEXT_ETS_TAG);
    ASSERT_NE(host, nullptr);
    host->GetGeometryNode()->SetFrameSize(SizeF(0.0f, 300.0f));
    auto pattern = GetSeventeenPattern(host);
    ASSERT_NE(pattern, nullptr);
    auto controller = AceType::MakeRefPtr<MagnifierController>(WeakPtr<Pattern>(pattern));
    controller->magnifierNodeWidth_ = Dimension(100.0f);
    auto rootUINode = controller->GetRootNode();
    ASSERT_NE(rootUINode, nullptr);
    rootUINode->GetGeometryNode()->SetFrameSize(SizeF(720.0f, 1280.0f));
    OffsetF magnifierPaintOffset;
    VectorF magnifierOffset(0.f, 0.f);
    VectorF zoomOffset(0.f, 0.f);
    controller->globalOffset_.SetX(50.0f);
    controller->patternOffset_.SetX(0.0f);
    EXPECT_TRUE(controller->UpdateMagnifierOffsetX(magnifierPaintOffset, magnifierOffset, zoomOffset));
    EXPECT_FLOAT_EQ(magnifierPaintOffset.GetX(), 0.0f);
    EXPECT_FLOAT_EQ(zoomOffset.x, 0.0f);
}

/**
 * @tc.name: MagnifierOffsetKeyboardBattery001
 * @tc.desc: Test magnifier offset with keyboard inset shown and hidden.
 * @tc.target: magnifier_controller.cpp:335:0
 * @tc.target: magnifier_controller.cpp:335:2
 * @tc.target: magnifier_controller.cpp:335:3
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlaySeventeenTestNg, MagnifierOffsetKeyboardBattery001, TestSize.Level1)
{
    auto host = CreateSeventeenHost(V2::TEXT_ETS_TAG);
    ASSERT_NE(host, nullptr);
    host->GetGeometryNode()->SetFrameSize(SizeF(400.0f, 300.0f));
    auto pattern = GetSeventeenPattern(host);
    ASSERT_NE(pattern, nullptr);
    auto controller = AceType::MakeRefPtr<MagnifierController>(WeakPtr<Pattern>(pattern));
    controller->CreateMagnifierChildNode();
    ASSERT_NE(controller->magnifierFrameNode_, nullptr);
    controller->magnifierNodeWidth_ = Dimension(100.0f);
    controller->magnifierNodeHeight_ = Dimension(80.0f);
    controller->localOffsetWithoutTrans_ = OffsetF(1.0f, 1.0f);
    auto rootUINode = controller->GetRootNode();
    ASSERT_NE(rootUINode, nullptr);
    rootUINode->GetGeometryNode()->SetFrameSize(SizeF(720.0f, 1280.0f));
    OffsetF magnifierPaintOffset;
    VectorF magnifierOffset(0.f, 0.f);
    VectorF zoomOffset(0.f, 0.f);
    controller->globalOffset_.SetX(50.0f);
    controller->globalOffset_.SetY(100.0f);
    EXPECT_TRUE(controller->UpdateMagnifierOffsetY(magnifierPaintOffset, magnifierOffset, zoomOffset));
    auto safeAreaManager = MockPipelineContext::GetCurrent()->GetSafeAreaManager();
    ASSERT_NE(safeAreaManager, nullptr);
    auto originKeyboardInset = safeAreaManager->keyboardInset_;
    SafeAreaInsets::Inset keyboardInset;
    keyboardInset.start = 200.0f;
    keyboardInset.end = 280.0f;
    safeAreaManager->keyboardInset_ = keyboardInset;
    controller->globalOffset_.SetY(250.0f);
    EXPECT_FALSE(controller->UpdateMagnifierOffsetY(magnifierPaintOffset, magnifierOffset, zoomOffset));
    controller->globalOffset_.SetY(150.0f);
    EXPECT_TRUE(controller->UpdateMagnifierOffsetY(magnifierPaintOffset, magnifierOffset, zoomOffset));
    safeAreaManager->keyboardInset_ = originKeyboardInset;
}

/**
 * @tc.name: MagnifierVisibilityRemovalBattery001
 * @tc.desc: Test magnifier visibility animation and frame node removal states.
 * @tc.target: magnifier_controller.cpp:501:0
 * @tc.target: magnifier_controller.cpp:501:1
 * @tc.target: magnifier_controller.cpp:502:0
 * @tc.target: magnifier_controller.cpp:502:1
 * @tc.target: magnifier_controller.cpp:512:0
 * @tc.target: magnifier_controller.cpp:512:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlaySeventeenTestNg, MagnifierVisibilityRemovalBattery001, TestSize.Level1)
{
    auto host = CreateSeventeenHost(V2::TEXT_ETS_TAG);
    ASSERT_NE(host, nullptr);
    host->GetGeometryNode()->SetFrameSize(SizeF(400.0f, 300.0f));
    auto pattern = GetSeventeenPattern(host);
    ASSERT_NE(pattern, nullptr);
    auto controller = AceType::MakeRefPtr<MagnifierController>(WeakPtr<Pattern>(pattern));
    controller->magnifierNodeWidth_ = Dimension(100.0f);
    controller->magnifierNodeHeight_ = Dimension(80.0f);
    controller->localOffsetWithoutTrans_ = OffsetF(1.0f, 1.0f);
    controller->globalOffset_.SetX(50.0f);
    controller->globalOffset_.SetY(100.0f);
    auto rootUINode = controller->GetRootNode();
    ASSERT_NE(rootUINode, nullptr);
    rootUINode->GetGeometryNode()->SetFrameSize(SizeF(720.0f, 1280.0f));
    controller->CreateMagnifierChildNode();
    ASSERT_NE(controller->magnifierFrameNode_, nullptr);
    controller->removeFrameNode_ = true;
    controller->ChangeMagnifierVisibility(true);
    controller->ChangeMagnifierVisibility(false);
    controller->removeFrameNode_ = false;
    controller->ChangeMagnifierVisibility(true);
    controller->ChangeMagnifierVisibility(false);
    controller->isShowMagnifier_ = true;
    controller->RemoveMagnifierFrameNode();
    EXPECT_FALSE(controller->GetMagnifierNodeExist());
    controller->CreateMagnifierChildNode();
    ASSERT_NE(controller->magnifierFrameNode_, nullptr);
    controller->magnifierFrameNode_->MountToParent(rootUINode);
    controller->isShowMagnifier_ = false;
    controller->RemoveMagnifierFrameNode();
    EXPECT_FALSE(controller->GetMagnifierNodeExist());
    auto freshController = AceType::MakeRefPtr<MagnifierController>(WeakPtr<Pattern>(pattern));
    freshController->ChangeMagnifierVisibility(true);
}

/**
 * @tc.name: MagnifierLocalOffsetAncestorBattery001
 * @tc.desc: Test magnifier local offset with ancestor walk and adopted compensation check.
 * @tc.target: magnifier_controller.cpp:153:3
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlaySeventeenTestNg, MagnifierLocalOffsetAncestorBattery001, TestSize.Level1)
{
    auto parent = CreateSeventeenHost(V2::COLUMN_ETS_TAG);
    ASSERT_NE(parent, nullptr);
    parent->GetGeometryNode()->SetFrameSize(SizeF(400.0f, 300.0f));
    auto host = CreateSeventeenHost(V2::TEXT_ETS_TAG);
    ASSERT_NE(host, nullptr);
    host->GetGeometryNode()->SetFrameSize(SizeF(200.0f, 100.0f));
    host->MountToParent(parent);
    auto pattern = GetSeventeenPattern(host);
    ASSERT_NE(pattern, nullptr);
    auto controller = AceType::MakeRefPtr<MagnifierController>(WeakPtr<Pattern>(pattern));
    controller->SetLocalOffset(OffsetF(10.0f, 20.0f), TimeStamp(std::chrono::milliseconds(100)),
        TouchType::MOVE, OffsetF(10.0f, 20.0f));
    EXPECT_FLOAT_EQ(controller->GetLocalOffset().GetX(), 10.0f);
    EXPECT_FLOAT_EQ(controller->GetLocalOffset().GetY(), 20.0f);
}
} // namespace OHOS::Ace::NG
