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
#include <optional>

#include "gtest/gtest.h"

#define private public
#define protected public
#include "core/components_ng/manager/force_split/force_split_manager.h"
#include "core/pipeline/container_window_manager.h"

#include "base/utils/system_properties.h"
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "core/components_ng/manager/navigation/navigation_manager.h"
#include "core/components_ng/pattern/stack/stack_layout_property.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr float TEST_RATIO = 0.5f;
constexpr float TEST_OTHER_RATIO = 0.6f;

RefPtr<ForceSplitManager> GetForceSplitManager()
{
    auto pipeline = MockPipelineContext::GetCurrent();
    return pipeline ? pipeline->GetForceSplitManager() : nullptr;
}
} // namespace

class ForceSplitManagerTddTestNg : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    }

    static void TearDownTestSuite()
    {
        MockContainer::TearDown();
        MockPipelineContext::TearDown();
    }

    void SetUp() override
    {
        auto pipeline = MockPipelineContext::GetCurrent();
        ASSERT_NE(pipeline, nullptr);
        auto manager = AceType::MakeRefPtr<ForceSplitManager>();
        manager->SetPipelineContext(WeakPtr(pipeline));
        pipeline->forceSplitMgr_ = manager;
    }
};

/**
 * @tc.name: TddNotifyIsDraggableChange001
 * @tc.desc: NotifyIsDraggableChange invokes the registered listeners and skips null ones
 * @tc.type: FUNC
 */
HWTEST_F(ForceSplitManagerTddTestNg, TddNotifyIsDraggableChange001, TestSize.Level1)
{
    auto manager = GetForceSplitManager();
    ASSERT_NE(manager, nullptr);

    bool receivedDraggable = false;
    int32_t notifyCount = 0;
    manager->AddIsDraggableChangeListener(ElementRegister::GetInstance()->MakeUniqueId(), nullptr);
    manager->AddIsDraggableChangeListener(ElementRegister::GetInstance()->MakeUniqueId(),
        [&receivedDraggable, &notifyCount](bool isDraggable) {
            receivedDraggable = isDraggable;
            notifyCount++;
        });

    manager->NotifyIsDraggableChange(true);
    EXPECT_TRUE(receivedDraggable);
    EXPECT_EQ(notifyCount, 1);

    manager->NotifyIsDraggableChange(false);
    EXPECT_FALSE(receivedDraggable);
    EXPECT_EQ(notifyCount, 2);

}

/**
 * @tc.name: TddNotifyWindowFirstTimeDraggableRatio001
 * @tc.desc: NotifyWindowFirstTimeDraggableRatioIfNeeded records the first ratio per split mode
 *           only when the split is draggable and keeps it on repeated calls
 * @tc.type: FUNC
 */
HWTEST_F(ForceSplitManagerTddTestNg, TddNotifyWindowFirstTimeDraggableRatio001, TestSize.Level1)
{
    auto manager = GetForceSplitManager();
    ASSERT_NE(manager, nullptr);

    // Not draggable: nothing is recorded.
    manager->mode_ = ForceSplitMode::WIDE_SPLIT;
    manager->wideSplitIsDraggable_ = false;
    manager->preWideSplitWindowNotifyRatio_ = std::nullopt;
    manager->NotifyWindowFirstTimeDraggableRatioIfNeeded(TEST_RATIO);
    EXPECT_FALSE(manager->preWideSplitWindowNotifyRatio_.has_value());

    // Draggable in wide mode: the first ratio is recorded.
    manager->wideSplitIsDraggable_ = true;
    manager->NotifyWindowFirstTimeDraggableRatioIfNeeded(TEST_RATIO);
    ASSERT_TRUE(manager->preWideSplitWindowNotifyRatio_.has_value());
    EXPECT_FLOAT_EQ(manager->preWideSplitWindowNotifyRatio_.value(), TEST_RATIO);

    // Repeated call with another ratio: the recorded value is kept.
    manager->NotifyWindowFirstTimeDraggableRatioIfNeeded(TEST_OTHER_RATIO);
    ASSERT_TRUE(manager->preWideSplitWindowNotifyRatio_.has_value());
    EXPECT_FLOAT_EQ(manager->preWideSplitWindowNotifyRatio_.value(), TEST_RATIO);

    // Square mode has its own recorded ratio.
    manager->mode_ = ForceSplitMode::SQUARE_SPLIT;
    manager->squareSplitIsDraggable_ = true;
    manager->preSquareSplitWindowNotifyRatio_ = std::nullopt;
    manager->NotifyWindowFirstTimeDraggableRatioIfNeeded(TEST_RATIO);
    ASSERT_TRUE(manager->preSquareSplitWindowNotifyRatio_.has_value());
    EXPECT_FLOAT_EQ(manager->preSquareSplitWindowNotifyRatio_.value(), TEST_RATIO);
}

/**
 * @tc.name: TddNotifyWindowDraggableRatioChange001
 * @tc.desc: NotifyWindowDraggableRatioChangeIfNeeded updates the recorded ratio only when a
 *           previous ratio exists and the new ratio differs
 * @tc.type: FUNC
 */
HWTEST_F(ForceSplitManagerTddTestNg, TddNotifyWindowDraggableRatioChange001, TestSize.Level1)
{
    auto manager = GetForceSplitManager();
    ASSERT_NE(manager, nullptr);
    manager->mode_ = ForceSplitMode::WIDE_SPLIT;
    manager->wideSplitIsDraggable_ = true;

    // No previous ratio: nothing is updated.
    manager->preWideSplitWindowNotifyRatio_ = std::nullopt;
    manager->NotifyWindowDraggableRatioChangeIfNeeded(TEST_RATIO);
    EXPECT_FALSE(manager->preWideSplitWindowNotifyRatio_.has_value());

    // Previous ratio set and a different ratio arrives: updated.
    manager->preWideSplitWindowNotifyRatio_ = TEST_RATIO;
    manager->NotifyWindowDraggableRatioChangeIfNeeded(TEST_OTHER_RATIO);
    ASSERT_TRUE(manager->preWideSplitWindowNotifyRatio_.has_value());
    EXPECT_FLOAT_EQ(manager->preWideSplitWindowNotifyRatio_.value(), TEST_OTHER_RATIO);

    // Same ratio: not updated.
    manager->NotifyWindowDraggableRatioChangeIfNeeded(TEST_OTHER_RATIO);
    ASSERT_TRUE(manager->preWideSplitWindowNotifyRatio_.has_value());
    EXPECT_FLOAT_EQ(manager->preWideSplitWindowNotifyRatio_.value(), TEST_OTHER_RATIO);

    // Square mode has its own ratio tracking.
    manager->mode_ = ForceSplitMode::SQUARE_SPLIT;
    manager->squareSplitIsDraggable_ = true;
    manager->preSquareSplitWindowNotifyRatio_ = TEST_RATIO;
    manager->NotifyWindowDraggableRatioChangeIfNeeded(TEST_OTHER_RATIO);
    ASSERT_TRUE(manager->preSquareSplitWindowNotifyRatio_.has_value());
    EXPECT_FLOAT_EQ(manager->preSquareSplitWindowNotifyRatio_.value(), TEST_OTHER_RATIO);
}

/**
 * @tc.name: TddOnForceSplitRatioUpdate001
 * @tc.desc: OnForceSplitRatioUpdate notifies the ratio listeners and stops at the navigation
 *           lookup when no force split navigation exists
 * @tc.type: FUNC
 */
HWTEST_F(ForceSplitManagerTddTestNg, TddOnForceSplitRatioUpdate001, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->navigationMgr_ = AceType::MakeRefPtr<NavigationManager>();
    auto manager = GetForceSplitManager();
    ASSERT_NE(manager, nullptr);
    manager->isRouter_ = false;

    float receivedRatio = -1.0f;
    int32_t notifyCount = 0;
    manager->AddForceSplitRatioListener(ElementRegister::GetInstance()->MakeUniqueId(),
        [&receivedRatio, &notifyCount](float ratio) {
            receivedRatio = ratio;
            notifyCount++;
        });

    manager->OnForceSplitRatioUpdate(TEST_RATIO);
    EXPECT_FLOAT_EQ(receivedRatio, TEST_RATIO);
    EXPECT_EQ(notifyCount, 1);

    // Router mode stops right after the listeners when no stage manager is present.
    receivedRatio = -1.0f;
    manager->isRouter_ = true;
    manager->OnForceSplitRatioUpdate(TEST_OTHER_RATIO);
    EXPECT_FLOAT_EQ(receivedRatio, TEST_OTHER_RATIO);
    EXPECT_EQ(notifyCount, 2);
}

/**
 * @tc.name: TddSetDragStoppedRatio001
 * @tc.desc: SetDragStoppedRatio stores the ratio for the current split mode only when that
 *           mode is draggable
 * @tc.type: FUNC
 */
HWTEST_F(ForceSplitManagerTddTestNg, TddSetDragStoppedRatio001, TestSize.Level1)
{
    auto manager = GetForceSplitManager();
    ASSERT_NE(manager, nullptr);

    // Wide mode draggable: the wide ratio is stored; the square ratio stays untouched.
    manager->mode_ = ForceSplitMode::WIDE_SPLIT;
    manager->wideSplitIsDraggable_ = true;
    manager->squareSplitIsDraggable_ = false;
    manager->wideSplitRatio_ = 0.0f;
    manager->squareSplitRatio_ = 0.0f;
    manager->splitRatio_ = TEST_RATIO; // avoid triggering OnForceSplitRatioUpdate
    manager->SetDragStoppedRatio(TEST_RATIO);
    EXPECT_FLOAT_EQ(manager->wideSplitRatio_.value_or(-1.0f), TEST_RATIO);
    EXPECT_FLOAT_EQ(manager->squareSplitRatio_.value_or(-1.0f), 0.0f);

    // Square mode draggable: the square ratio is stored.
    manager->mode_ = ForceSplitMode::SQUARE_SPLIT;
    manager->squareSplitIsDraggable_ = true;
    manager->squareSplitRatio_ = 0.0f;
    manager->SetDragStoppedRatio(TEST_OTHER_RATIO);
    EXPECT_FLOAT_EQ(manager->squareSplitRatio_.value_or(-1.0f), TEST_OTHER_RATIO);

    // Neither mode draggable: no ratio is stored.
    manager->mode_ = ForceSplitMode::WIDE_SPLIT;
    manager->wideSplitIsDraggable_ = false;
    manager->squareSplitIsDraggable_ = false;
    manager->wideSplitRatio_ = 0.0f;
    manager->SetDragStoppedRatio(0.9f);
    EXPECT_FLOAT_EQ(manager->wideSplitRatio_.value_or(-1.0f), 0.0f);
}

/**
 * @tc.name: TddCreateDragMaskNode001
 * @tc.desc: CreateDragMaskNode builds a stack node aligned to the top-left expanding over the
 *           system safe area
 * @tc.type: FUNC
 */
HWTEST_F(ForceSplitManagerTddTestNg, TddCreateDragMaskNode001, TestSize.Level1)
{
    auto manager = GetForceSplitManager();
    ASSERT_NE(manager, nullptr);

    auto maskNode = manager->CreateDragMaskNode();
    ASSERT_NE(maskNode, nullptr);
    EXPECT_EQ(maskNode->GetTag(), "ForceSplitDragMask");
    auto layoutProperty = maskNode->GetLayoutProperty<StackLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    const auto& positionProperty = layoutProperty->GetPositionProperty();
    ASSERT_NE(positionProperty, nullptr);
    EXPECT_EQ(positionProperty->GetAlignment().value_or(Alignment::CENTER), Alignment::TOP_LEFT);
    const auto& expandOpts = layoutProperty->GetSafeAreaExpandOpts();
    ASSERT_NE(expandOpts, nullptr);
    EXPECT_EQ(expandOpts->edges, SAFE_AREA_EDGE_ALL);
    EXPECT_EQ(expandOpts->type, SAFE_AREA_TYPE_SYSTEM | SAFE_AREA_TYPE_CUTOUT);
    EXPECT_NE(maskNode->GetRenderContext(), nullptr);
}
} // namespace OHOS::Ace::NG
