/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "test/unittest/core/pipeline/pipeline_context_test_ng.h"
#include "core/common/font_loader.h"
#include "iremote_object.h"
#include "core/event/resample_algo.h"

#define private public
#define protected public
#include "core/common/event_manager.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/unittest/core/pattern/scroll/mock_task_executor.h"

#include "base/log/dump_log.h"
#include "core/components_ng/animation/geometry_transition.h"
#include "core/components_ng/manager/full_screen/full_screen_manager.h"
#include "core/components_ng/manager/post_event/post_event_manager.h"
#include "core/components_ng/manager/select_overlay/select_overlay_manager.h"
#include "core/components_ng/pattern/button/button_event_hub.h"
#include "core/components_ng/pattern/navigation/navigation_pattern.h"
#include "core/components_ng/pattern/navrouter/navdestination_group_node.h"
#include "core/interfaces/native/node/node_utils.h"
#ifdef ENHANCED_ANIMATION
#include "test/mock/frameworks/core/animation/mock_animation_manager.h"
#endif
#include "core/components_ng/pattern/stage/stage_pattern.h"
#include "core/components_ng/pattern/stage/stage_manager.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace {
namespace NG {
namespace {
struct TouchTimeTestCase {
    uint64_t vsyncTime;
    uint64_t compensationValue;
    std::vector<uint64_t> touchEventTimes;
    uint32_t targetTouchEventSize;
    uint32_t originTouchEventSize;
};

const std::vector<TouchTimeTestCase> FLUSH_TOUCH_EVENTS_TESTCASES = {
    { DEFAULT_VSYNC_TIME, 0, {}, 0, 0 },
    { DEFAULT_VSYNC_TIME, 0, { BEFORE_VSYNC_TIME }, 1, 1 },
    { DEFAULT_VSYNC_TIME, 0, { BEFORE_VSYNC_TIME, BEFORE_VSYNC_TIME }, 1, 2 },
    { DEFAULT_VSYNC_TIME, 0, { DEFAULT_VSYNC_TIME, AFTER_VSYNC_TIME }, 1, 2 },
};

AvgPoint MakeAvgPoint(float x, float y, uint64_t time)
{
    AvgPoint point;
    point.x = x;
    point.y = y;
    point.time = time;
    return point;
}
} // namespace

/**
 * @tc.name: PipelineContextTestNg064
 * @tc.desc: Verify pipeline context test ng 064 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, PipelineContextTestNg064, TestSize.Level1)
{
    /**
     * @tc.steps: step1. history and current timestamps are equal to nanoTimeStamp
     * @tc.expected: Expect the result to be (0.0, 0.0)
     */
    AvgPoint history_fs = MakeAvgPoint(1.0f, 2.0f, 1000);
    AvgPoint current_fs = MakeAvgPoint(2.0f, 2.0f, 2000);
    uint64_t nanoTimeStampFs = 1000;
    auto result_fs = ResampleAlgo::LinearInterpolation(history_fs, current_fs, nanoTimeStampFs);
    EXPECT_EQ(result_fs.x, 0.0f);
    EXPECT_EQ(result_fs.y, 0.0f);
    EXPECT_EQ(result_fs.inputXDeltaSlope, 0.0f);
    EXPECT_EQ(result_fs.inputYDeltaSlope, 0.0f);

    /**
     * @tc.steps: step2. history and current timestamps are equal to nanoTimeStamp
     * @tc.expected: Expect the result to be (0.0, 0.0)
     */
    AvgPoint history_se = MakeAvgPoint(1.0f, 1.0f, 2000);
    AvgPoint current_se = MakeAvgPoint(2.0f, 2.0f, 1000);
    uint64_t nanoTimeStampSe = 1500;
    auto result_se = ResampleAlgo::LinearInterpolation(history_se, current_se, nanoTimeStampSe);
    EXPECT_EQ(result_se.x, 0.0f);
    EXPECT_EQ(result_se.y, 0.0f);
    EXPECT_EQ(result_se.inputXDeltaSlope, 0.0f);
    EXPECT_EQ(result_se.inputYDeltaSlope, 0.0f);

    /**
     * @tc.steps: step3. history and current timestamps are equal to nanoTimeStamp
     * @tc.expected: Expect the result to be (1.75, 1.75)
     */
    AvgPoint history_th = MakeAvgPoint(1.0f, 1.0f, 1000);
    AvgPoint current_th = MakeAvgPoint(2.0f, 2.0f, 3000);
    uint64_t nanoTimeStampTh = 2500;
    auto result_th = ResampleAlgo::LinearInterpolation(history_th, current_th, nanoTimeStampTh);
    EXPECT_EQ(result_th.x, 1.75f);
    EXPECT_EQ(result_th.y, 1.75f);
    EXPECT_EQ(result_th.inputXDeltaSlope, 500000.0f);
    EXPECT_EQ(result_th.inputYDeltaSlope, 500000.0f);
}

/**
 * @tc.name: PipelineContextTestNg065
 * @tc.desc: Verify pipeline context test ng 065 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, PipelineContextTestNg065, TestSize.Level1)
{
    /**
     * @tc.steps: step1. GetResampleCoord illegal value verification
     * @tc.expected: All result is 0.0f.
     */
    std::vector<TouchEvent> emptyHistory;
    std::vector<TouchEvent> emptyCurrent;
    uint64_t nanoTimeStamp = 1234567890;
    auto result = ResampleAlgo::GetResampleCoord(std::vector<PointerEvent>(emptyHistory.begin(), emptyHistory.end()),
        std::vector<PointerEvent>(emptyCurrent.begin(), emptyCurrent.end()), nanoTimeStamp, CoordinateType::NORMAL);
    EXPECT_FLOAT_EQ(0.0f, result.x);
    EXPECT_FLOAT_EQ(0.0f, result.y);
    auto timeStampAce = TimeStamp(std::chrono::nanoseconds(1000));
    emptyHistory.push_back(TouchEvent {}.SetX(100.0f).SetY(200.0f).SetTime(timeStampAce));
    result = ResampleAlgo::GetResampleCoord(std::vector<PointerEvent>(emptyHistory.begin(), emptyHistory.end()),
        std::vector<PointerEvent>(emptyCurrent.begin(), emptyCurrent.end()), nanoTimeStamp, CoordinateType::SCREEN);
    EXPECT_FLOAT_EQ(0.0f, result.x);
    EXPECT_FLOAT_EQ(0.0f, result.y);
    emptyHistory.clear();
    auto timeStampTwo = TimeStamp(std::chrono::nanoseconds(2000));
    emptyCurrent.push_back(TouchEvent {}.SetX(200.0f).SetY(300.0f).SetTime(timeStampTwo));
    result = ResampleAlgo::GetResampleCoord(std::vector<PointerEvent>(emptyHistory.begin(), emptyHistory.end()),
        std::vector<PointerEvent>(emptyCurrent.begin(), emptyCurrent.end()), nanoTimeStamp,
        CoordinateType::GLOBALDISPLAY);
    EXPECT_FLOAT_EQ(0.0f, result.x);
    EXPECT_FLOAT_EQ(0.0f, result.y);
    auto timeStampThree = TimeStamp(std::chrono::nanoseconds(3000));
    emptyCurrent.push_back(TouchEvent {}.SetX(300.0f).SetY(200.0f).SetTime(timeStampThree));
    auto illegalType = static_cast<CoordinateType>(999);
    result = ResampleAlgo::GetResampleCoord(std::vector<PointerEvent>(emptyHistory.begin(), emptyHistory.end()),
        std::vector<PointerEvent>(emptyCurrent.begin(), emptyCurrent.end()), nanoTimeStamp, illegalType);
    EXPECT_FLOAT_EQ(0.0f, result.x);
    EXPECT_FLOAT_EQ(0.0f, result.y);
}

/**
 * @tc.name: PipelineContextTestNg066
 * @tc.desc: Verify pipeline context test ng 066 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, PipelineContextTestNg066, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise pipeline context test ng 066 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    bool originalDebugEnabled = SystemProperties::debugEnabled_;
    auto timeStampAce = TimeStamp(std::chrono::nanoseconds(1000));
    auto timeStampTwo = TimeStamp(std::chrono::nanoseconds(2000));
    auto timeStampThree = TimeStamp(std::chrono::nanoseconds(3000));
    auto timeStampFour = TimeStamp(std::chrono::nanoseconds(2000));
    std::vector<TouchEvent> history;
    history.push_back(TouchEvent {}.SetX(100.0f).SetY(200.0f).SetTime(timeStampAce));
    history.push_back(TouchEvent {}.SetX(150.0f).SetY(250.0f).SetTime(timeStampTwo));
    std::vector<TouchEvent> current;
    current.push_back(TouchEvent {}.SetX(200.0f).SetY(300.0f).SetTime(timeStampThree));
    current.push_back(TouchEvent {}.SetX(250.0f).SetY(350.0f).SetTime(timeStampFour));

    auto resampledCoord = ResampleAlgo::GetResampleCoord(std::vector<PointerEvent>(history.begin(), history.end()),
        std::vector<PointerEvent>(current.begin(), current.end()), 30000000, CoordinateType::SCREEN);

    ASSERT_FLOAT_EQ(200.0f, resampledCoord.x);
    ASSERT_FLOAT_EQ(300.0f, resampledCoord.y);

    SystemProperties::debugEnabled_ = true;
    resampledCoord = ResampleAlgo::GetResampleCoord(std::vector<PointerEvent>(history.begin(), history.end()),
        std::vector<PointerEvent>(current.begin(), current.end()), 2500, CoordinateType::SCREEN);
    EXPECT_FLOAT_EQ(0.0f, resampledCoord.x);
    EXPECT_FLOAT_EQ(0.0f, resampledCoord.y);
    SystemProperties::debugEnabled_ = originalDebugEnabled;
}

/**
 * @tc.name: PipelineContextTestNg067
 * @tc.desc: Verify pipeline context test ng 067 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, PipelineContextTestNg067, TestSize.Level1)
{
    /**
     * @tc.steps: step1. nanoTimeStamp is less than history timestamp
     * @tc.expected: Expect the result to be (0.0, 0.0)
     */
    AvgPoint history_for = MakeAvgPoint(1.0f, 1.0f, 1000);
    AvgPoint current_for = MakeAvgPoint(2.0f, 2.0f, 2000);
    uint64_t nanoTimeStampFor = 500;
    auto result_for = ResampleAlgo::LinearInterpolation(history_for, current_for, nanoTimeStampFor);
    EXPECT_EQ(result_for.x, 0.0f);
    EXPECT_EQ(result_for.y, 0.0f);
    EXPECT_EQ(result_for.inputXDeltaSlope, 0.0f);
    EXPECT_EQ(result_for.inputYDeltaSlope, 0.0f);

    /**
     * @tc.steps: step2. nanoTimeStamp is less than current timestamp
     * @tc.expected: Expect non-zero value
     */
    AvgPoint history_fie = MakeAvgPoint(1.0f, 1.0f, 1000);
    AvgPoint current_fie = MakeAvgPoint(2.0f, 2.0f, 2000);
    uint64_t nanoTimeStampFie = 1500;
    auto result_fie = ResampleAlgo::LinearInterpolation(history_fie, current_fie, nanoTimeStampFie);
    EXPECT_NE(result_fie.x, 0.0f);
    EXPECT_NE(result_fie.y, 0.0f);
    EXPECT_NE(result_fie.inputXDeltaSlope, 0.0f);
    EXPECT_NE(result_fie.inputYDeltaSlope, 0.0f);

    /**
     * @tc.steps: step3. nanoTimeStamp is greater than current timestamp
     * @tc.expected: Expect non-zero value
     */
    AvgPoint history_six = MakeAvgPoint(1.0f, 1.0f, 1000);
    AvgPoint current_six = MakeAvgPoint(2.0f, 2.0f, 2000);
    uint64_t nanoTimeStampSix = 2500;
    auto result_six = ResampleAlgo::LinearInterpolation(history_six, current_six, nanoTimeStampSix);
    EXPECT_NE(result_six.x, 0.0f);
    EXPECT_NE(result_six.y, 0.0f);
    EXPECT_NE(result_six.inputXDeltaSlope, 0.0f);
    EXPECT_NE(result_six.inputYDeltaSlope, 0.0f);
}

/**
 * @tc.name: PipelineContextTestNg087
 * @tc.desc: Verify pipeline context test ng 087 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, PipelineContextTestNg087, TestSize.Level1)
{
    /**
     * @tc.steps: step1. initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    ASSERT_NE(context_, nullptr);
    context_->dirtyPropertyNodes_.emplace(frameNode_);
    context_->needRenderNode_.emplace(WeakPtr<FrameNode>(frameNode_));
    context_->dirtyFocusNode_ = frameNode_;
    context_->dirtyFocusScope_ = frameNode_;
    context_->dirtyRequestFocusNode_ = frameNode_;
    context_->activeNode_ = frameNode_;
    context_->focusNode_ = frameNode_;

    /**
     * @tc.step2: detach framenode.
     */
    context_->DetachNode(frameNode_);

    EXPECT_NE(context_->dirtyPropertyNodes_.count(frameNode_), 1);
    EXPECT_NE(context_->needRenderNode_.count(WeakPtr<FrameNode>(frameNode_)), 1);
    EXPECT_NE(context_->dirtyFocusNode_, frameNode_);
    EXPECT_NE(context_->dirtyFocusScope_, frameNode_);
    EXPECT_NE(context_->dirtyRequestFocusNode_, frameNode_);
    EXPECT_NE(context_->activeNode_, frameNode_);
    EXPECT_NE(context_->focusNode_, frameNode_);
}

/**
 * @tc.name: TestAddIgnoreLayoutSafeAreaBundle
 * @tc.desc: Verify test add ignore layout safe area bundle behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, TestAddIgnoreLayoutSafeAreaBundle, TestSize.Level0)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise test add ignore layout safe area bundle and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    UITaskScheduler taskScheduler;
    taskScheduler.AddIgnoreLayoutSafeAreaBundle(IgnoreLayoutSafeAreaBundle());
    taskScheduler.AddIgnoreLayoutSafeAreaBundle(IgnoreLayoutSafeAreaBundle());
    taskScheduler.AddIgnoreLayoutSafeAreaBundle(IgnoreLayoutSafeAreaBundle());

    EXPECT_EQ(taskScheduler.ignoreLayoutSafeAreaBundles_.size(), 3);
}

/**
 * @tc.name: UITaskSchedulerTestNg001
 * @tc.desc: Verify ui task scheduler test ng 001 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, UITaskSchedulerTestNg001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create taskScheduler.
     */
    UITaskScheduler taskScheduler;

    /**
     * @tc.steps: step2. Create frameInfo and StartRecordFrameInfo.
     */
    FrameInfo frameInfo;
    taskScheduler.StartRecordFrameInfo(&frameInfo);

    /**
     * @tc.steps: step3. Create some frameNode.
     */
    auto frameNode = FrameNode::GetOrCreateFrameNode(TEST_TAG, 1, nullptr);
    frameNode->SetInDestroying();
    auto frameNode2 = FrameNode::GetOrCreateFrameNode(TEST_TAG, 2, nullptr);

    /**
     * @tc.steps: step4. Calling FlushLayoutTask with no layout.
     * @tc.expected: frame info not record.
     */
    taskScheduler.FlushLayoutTask(false);
    EXPECT_EQ(frameInfo.layoutInfos_.size(), 0);

    /**
     * @tc.steps: step5. add some layoutNode and recall FlushLayoutTask with false .
     * @tc.expected: frame info not record.
     */
    taskScheduler.AddDirtyLayoutNode(frameNode);
    taskScheduler.AddDirtyLayoutNode(frameNode2);
    taskScheduler.FlushLayoutTask(false);
    EXPECT_EQ(frameInfo.layoutInfos_.size(), 1);

    /**
     * @tc.steps: step6. add layoutNode again and set isLayoutDirtyMarked_ true  and recall FlushLayoutTask with false .
     * @tc.expected: frame info record true frameInfo.layoutInfos_.size is 2.
     */
    taskScheduler.AddDirtyLayoutNode(frameNode2);
    frameNode2->isLayoutDirtyMarked_ = true;
    taskScheduler.FlushLayoutTask(false);
    EXPECT_EQ(frameInfo.layoutInfos_.size(), 2);

    /**
     * @tc.steps: step7. add layoutNode again and call FlushLayoutTask with true .
     * @tc.expected: frame info record true frameInfo.layoutInfos_.size is 3.
     */
    taskScheduler.AddDirtyLayoutNode(frameNode2);
    frameNode2->isLayoutDirtyMarked_ = true;
    taskScheduler.FlushLayoutTask(true);
    EXPECT_EQ(frameInfo.layoutInfos_.size(), 3);

    /**
     * @tc.steps: step8. finish FinishRecordFrameInfo and do step7.
     * @tc.expected: frame info stop record frameInfo.layoutInfos_.size is 3.
     */
    taskScheduler.FinishRecordFrameInfo();
    taskScheduler.AddDirtyLayoutNode(frameNode2);
    frameNode2->isLayoutDirtyMarked_ = true;
    taskScheduler.FlushLayoutTask(true);
    EXPECT_EQ(frameInfo.layoutInfos_.size(), 3);
}

/**
 * @tc.name: UITaskSchedulerTestNg002
 * @tc.desc: Verify ui task scheduler test ng 002 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, UITaskSchedulerTestNg002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create taskScheduler.
     */
    UITaskScheduler taskScheduler;

    /**
     * @tc.steps: step2. Call FlushAfterLayoutTask.
     */
    taskScheduler.FlushAfterLayoutTask();

    /**
     * @tc.steps: step3. Call AddAfterLayoutTask.
     * @tc.expected: afterLayoutTasks_ in the taskScheduler size is 2.
     */
    taskScheduler.AddAfterLayoutTask([]() {});
    taskScheduler.AddAfterLayoutTask(nullptr);
    EXPECT_EQ(taskScheduler.afterLayoutTasks_.size(), 2);

    /**
     * @tc.steps: step4. Call FlushTaskWithCheck.
     * @tc.expected: afterLayoutTasks_ in the taskScheduler size is 0.
     */
    taskScheduler.FlushTaskWithCheck();
    EXPECT_EQ(taskScheduler.afterLayoutTasks_.size(), 0);
}

/**
 * @tc.name: UITaskSchedulerTestNg003
 * @tc.desc: Verify ui task scheduler test ng 003 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, UITaskSchedulerTestNg003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create taskScheduler.
     */
    UITaskScheduler taskScheduler;

    /**
     * @tc.steps: step2. Call FlushPredictTask.
     */
    taskScheduler.FlushPredictTask(0);

    /**
     * @tc.steps: step3. Call AddPredictTask.
     * @tc.expected: predictTask_ in the taskScheduler size is 2.
     */
    taskScheduler.AddPredictTask([](int64_t, bool) {});
    taskScheduler.AddPredictTask(nullptr);
    EXPECT_EQ(taskScheduler.predictTask_.size(), 2);

    /**
     * @tc.steps: step4. Call FlushPredictTask.
     * @tc.expected: predictTask_ in the taskScheduler size is 0.
     */
    taskScheduler.FlushPredictTask(0);
    EXPECT_EQ(taskScheduler.predictTask_.size(), 0);
}

/**
 * @tc.name: UITaskSchedulerTestNg004
 * @tc.desc: Verify ui task scheduler test ng 004 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, UITaskSchedulerTestNg004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create taskScheduler.
     */
    UITaskScheduler taskScheduler;

    /**
     * @tc.steps: step2. Create some frameNode and configure the required parameters.
     */
    auto frameNode = FrameNode::GetOrCreateFrameNode(TEST_TAG, 1, nullptr);
    frameNode->layoutProperty_ = nullptr;
    auto frameNode2 = FrameNode::GetOrCreateFrameNode(TEST_TAG, 2, nullptr);

    /**
     * @tc.steps: step3. Call AddDirtyLayoutNode with different parameters.
     * @tc.expected: NeedAdditionalLayout return false.
     */
    taskScheduler.AddDirtyLayoutNode(frameNode);
    taskScheduler.AddDirtyLayoutNode(frameNode2);
    EXPECT_FALSE(taskScheduler.NeedAdditionalLayout());

    /**
     * @tc.steps: step4. Create a appropriate node and recall AddDirtyLayoutNode.
     * @tc.expected: NeedAdditionalLayout return true.
     */
    auto frameNode3 = FrameNode::GetOrCreateFrameNode(TEST_TAG, 3, nullptr);
    auto geometryTransition = AceType::MakeRefPtr<NG::GeometryTransition>("test", frameNode3);
    geometryTransition->hasOutAnim_ = true;
    geometryTransition->inNode_ = frameNode2;
    geometryTransition->outNode_ = frameNode3;
    frameNode3->GetLayoutProperty()->geometryTransition_ = geometryTransition;
    taskScheduler.AddDirtyLayoutNode(frameNode3);
    EXPECT_TRUE(taskScheduler.NeedAdditionalLayout());
    taskScheduler.CleanUp();
}

/**
 * @tc.name: UITaskSchedulerTestNg005
 * @tc.desc: Verify ui task scheduler test ng 005 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, UITaskSchedulerTestNg005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create taskScheduler.
     */
    UITaskScheduler taskScheduler;

    /**
     * @tc.steps: step2. Create frameInfo and StartRecordFrameInfo.
     */
    FrameInfo frameInfo;
    taskScheduler.StartRecordFrameInfo(&frameInfo);

    /**
     * @tc.steps: step3. Create some frameNode.
     */
    auto frameNode = FrameNode::GetOrCreateFrameNode(TEST_TAG, 1, nullptr);
    frameNode->SetInDestroying();
    taskScheduler.dirtyRenderNodes_[1].emplace(nullptr);
    auto pattern = AceType::MakeRefPtr<Pattern>();
    auto frameNode2 = FrameNode::CreateFrameNode(TEST_TAG, 2, pattern);

    /**
     * @tc.steps: step4. Calling FlushRenderTask with no layout.
     * @tc.expected: frame info not record.
     */
    taskScheduler.FlushRenderTask(false);

    /**
     * @tc.steps: step5. add some layoutNode and recall FlushRenderTask with false .
     * @tc.expected: frame info not record.
     */
    taskScheduler.AddDirtyRenderNode(frameNode);
    taskScheduler.AddDirtyRenderNode(frameNode2);
    taskScheduler.FlushRenderTask(false);
    EXPECT_EQ(frameInfo.renderInfos_.size(), 0);
}

/**
 * @tc.name: UITaskSchedulerTestNg006
 * @tc.desc: Verify ui task scheduler test ng 006 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, UITaskSchedulerTestNg006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create taskScheduler.
     */
    UITaskScheduler taskScheduler;

    /**
     * @tc.steps: step2. Call FlushAfterLayoutTask.
     */
    taskScheduler.FlushAfterLayoutTask();

    /**
     * @tc.steps: step3. Call AddAfterLayoutTask.
     * @tc.expected: afterLayoutTasks_ in the taskScheduler size is 2.
     */
    taskScheduler.AddPersistAfterLayoutTask([]() {});
    taskScheduler.AddPersistAfterLayoutTask(nullptr);
    EXPECT_EQ(taskScheduler.persistAfterLayoutTasks_.size(), 2);

    /**
     * @tc.steps: step4. Call FlushTaskWithCheck.
     * @tc.expected: afterLayoutTasks_ in the taskScheduler size is 0.
     */
    taskScheduler.FlushTaskWithCheck();
    EXPECT_EQ(taskScheduler.afterLayoutTasks_.size(), 0);
}

/**
 * @tc.name: UITaskSchedulerTestNg007
 * @tc.desc: Verify ui task scheduler test ng 007 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, UITaskSchedulerTestNg007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create taskScheduler add layoutNode.
     */
    UITaskScheduler taskScheduler;
    auto layoutNode = AceType::MakeRefPtr<FrameNode>("test", -1, AceType::MakeRefPtr<Pattern>(), false);

    /**
     * @tc.steps: step2. Call AddLayoutNode.
     * @tc.expected: taskScheduler.layoutNodes_.size() = 1
     */
    taskScheduler.AddLayoutNode(layoutNode);
    EXPECT_EQ(taskScheduler.layoutNodes_.size(), 1);
}

/**
 * @tc.name: UITaskSchedulerTestNg008
 * @tc.desc: Verify ui task scheduler test ng 008 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, UITaskSchedulerTestNg008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function.
     * @tc.expected: All assertions pass as expected.
     */
    UITaskScheduler taskScheduler;
    auto layoutNode = AceType::MakeRefPtr<FrameNode>("test", -1, AceType::MakeRefPtr<Pattern>(), false);
    taskScheduler.AddLayoutNode(layoutNode);
    layoutNode->isFind_ = true;

    /**
     * @tc.steps: step2. test SetLayoutNodeRect.
     */
    taskScheduler.SetLayoutNodeRect();
    EXPECT_EQ(layoutNode->isFind_, false);
}

/**
 * @tc.name: UITaskSchedulerTestNg009
 * @tc.desc: Verify ui task scheduler test ng 009 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, UITaskSchedulerTestNg009, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function.
     * @tc.expected: All assertions pass as expected.
     */
    UITaskScheduler taskScheduler;
    auto frameNode = FrameNode::GetOrCreateFrameNode(TEST_TAG, 1, nullptr);
    taskScheduler.dirtyRenderNodes_.clear();

    /**
     * @tc.steps: step2. test AddDirtyRenderNode.
     */
    taskScheduler.AddDirtyRenderNode(frameNode);
    taskScheduler.AddDirtyRenderNode(frameNode);
    EXPECT_TRUE(DumpLog::GetInstance().result_.find("Fail to emplace"));
}

/**
 * @tc.name: UITaskSchedulerTestNg010
 * @tc.desc: Verify ui task scheduler test ng 010 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, UITaskSchedulerTestNg010, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function.
     * @tc.expected: All assertions pass as expected.
     */
    UITaskScheduler taskScheduler;
    auto frameNode = FrameNode::GetOrCreateFrameNode(TEST_TAG, 1, nullptr);
    taskScheduler.AddDirtyLayoutNode(frameNode);
    taskScheduler.isLayouting_ = true;

    /**
     * @tc.steps: step2. test FlushLayoutTask.
     */
    taskScheduler.FlushLayoutTask(false);
    EXPECT_TRUE(DumpLog::GetInstance().result_.find("you are already"));
}

/**
 * @tc.name: UITaskSchedulerTestNg012
 * @tc.desc: Verify ui task scheduler test ng 012 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, UITaskSchedulerTestNg012, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function.
     * @tc.expected: All assertions pass as expected.
     */
    UITaskScheduler taskScheduler;
    int record = taskScheduler.multiLayoutCount_;
    taskScheduler.isLayouting_ = true;

    /**
     * @tc.steps: step2. test FlushTaskWithCheck.
     */
    taskScheduler.FlushTaskWithCheck();
    EXPECT_EQ(record + 1, taskScheduler.multiLayoutCount_);
}

/**
 * @tc.name: UITaskSchedulerTestNg013
 * @tc.desc: Verify ui task scheduler test ng 013 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, UITaskSchedulerTestNg013, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function and test FlushAllSingleNodeTasks.
     * @tc.expected: All assertions pass as expected.
     */
    UITaskScheduler taskScheduler;
    auto frameNode = FrameNode::GetOrCreateFrameNode(TEST_TAG, 1, nullptr);
    taskScheduler.AddSingleNodeToFlush(frameNode);
    taskScheduler.FlushAllSingleNodeTasks();

    /**
     * @tc.steps: step2. test FlushPersistAfterLayoutTask.
     */
    taskScheduler.AddPersistAfterLayoutTask([]() {});
    taskScheduler.AddPersistAfterLayoutTask(nullptr);
    taskScheduler.FlushPersistAfterLayoutTask();

    /**
     * @tc.steps: step3. set the variables to meet the conditional values and test RequestFrameOnLayoutCountExceeds.
     */
    UITaskScheduler taskScheduler2;
    RefPtr<NG::UINode> previewCustomNode = NG::ViewStackProcessor::GetInstance()->Finish();
    ElementRegister::GetInstance()->AddUINode(previewCustomNode);
    NG::FrameNode* frameNode2 = ElementRegister::GetInstance()->GetFrameNodePtrById(1);
    taskScheduler2.AddSafeAreaPaddingProcessTask(frameNode2);
    taskScheduler2.FlushSafeAreaPaddingProcess();
    taskScheduler.RequestFrameOnLayoutCountExceeds();
}

/**
 * @tc.name: UITaskSchedulerTestNg014
 * @tc.desc: Verify ui task scheduler test ng 014 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, UITaskSchedulerTestNg014, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function.
     * @tc.expected: All assertions pass as expected.
     */
    UITaskScheduler taskScheduler;
    RefPtr<NG::UINode> previewCustomNode = NG::ViewStackProcessor::GetInstance()->Finish();
    ElementRegister::GetInstance()->AddUINode(previewCustomNode);
    NG::FrameNode* frameNode = ElementRegister::GetInstance()->GetFrameNodePtrById(1);

    /**
     * @tc.steps: step1. test FlushSafeAreaPaddingProcess.
     */
    taskScheduler.AddSafeAreaPaddingProcessTask(frameNode);
    taskScheduler.FlushSafeAreaPaddingProcess();
    bool isempty = taskScheduler.safeAreaPaddingProcessTasks_.empty();
    EXPECT_EQ(isempty, true);
}

/**
 * @tc.name: UITaskSchedulerTestNg015
 * @tc.desc: Verify ui task scheduler test ng 015 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, UITaskSchedulerTestNg015, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create taskScheduler.
     */
    UITaskScheduler taskScheduler;

    /**
     * @tc.steps: step2. Call FlushAfterModifierTask.
     */
    taskScheduler.FlushAfterModifierTask();

    /**
     * @tc.steps: step3. Call FlushAfterModifierTask.
     * @tc.expected: afterModifierTasks_ in the taskScheduler size is 2.
     */
    taskScheduler.AddAfterModifierTask([]() {});
    taskScheduler.AddAfterModifierTask(nullptr);
    EXPECT_EQ(taskScheduler.afterModifierTasks_.size(), 2);

    /**
     * @tc.steps: step4. Call FlushAfterModifierTask.
     * @tc.expected: afterModifierTasks_ in the taskScheduler size is 0.
     */
    taskScheduler.FlushAfterModifierTask();
    EXPECT_EQ(taskScheduler.afterModifierTasks_.size(), 0);
}

/**
 * @tc.name: PipelineFlushTouchEvents002
 * @tc.desc: Verify pipeline flush touch events 002 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, PipelineFlushTouchEvents002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    ASSERT_NE(context_, nullptr);
    ASSERT_NE(context_->eventManager_, nullptr);
    context_->SetupRootElement();
    context_->vsyncTime_ = AFTER_VSYNC_TIME;
    context_->eventManager_->idToTouchPoints_.clear();
    bool isAcc = context_->touchAccelarate_;
    context_->touchAccelarate_ = false;

    for (auto& testCase : FLUSH_TOUCH_EVENTS_TESTCASES) {
        context_->resampleTimeStamp_ = testCase.vsyncTime;
        context_->compensationValue_ = testCase.compensationValue;
        context_->touchEvents_.clear();
        context_->historyPointsById_.clear();
        for (auto& touchTimes : testCase.touchEventTimes) {
            TouchEvent event;
            event.type = TouchType::MOVE;
            event.time = TimeStamp(std::chrono::nanoseconds(touchTimes));
            context_->touchEvents_.emplace_back(event);
        }
        context_->FlushTouchEvents();
        EXPECT_EQ(context_->historyPointsById_.size(), testCase.targetTouchEventSize);
        auto idToTouchPoint = context_->eventManager_->GetIdToTouchPoint();
        EXPECT_EQ(idToTouchPoint[DEFAULT_INT0].history.size(), testCase.originTouchEventSize);
    }
    context_->touchAccelarate_ = isAcc;
}

/**
 * @tc.name: PipelineOnHoverMove001
 * @tc.desc: Verify pipeline on hover move 001 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, PipelineOnHoverMove001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    ASSERT_NE(context_, nullptr);
    ASSERT_NE(context_->eventManager_, nullptr);

    TouchEvent event;
    RefPtr<HoverEventTarget> penHoverMoveEventTarget_ = AceType::MakeRefPtr<HoverEventTarget>("Button", 25);
    penHoverMoveEventTarget_->onPenHoverMoveEventCallback_ = nullptr;
    bool ret = penHoverMoveEventTarget_->HandlePenHoverMoveEvent(event);
    EXPECT_EQ(ret, false);
}

/**
 * @tc.name: PipelineOnHoverMove002
 * @tc.desc: Verify pipeline on hover move 002 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, PipelineOnHoverMove002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    ASSERT_NE(context_, nullptr);
    ASSERT_NE(context_->eventManager_, nullptr);

    TouchEvent event;
    RefPtr<HoverEventTarget> penHoverMoveEventTarget_ = AceType::MakeRefPtr<HoverEventTarget>("Button", 25);
    penHoverMoveEventTarget_->onPenHoverMoveEventCallback_ = [](HoverInfo& penHoverMoveInfo) {};
    bool ret = penHoverMoveEventTarget_->HandlePenHoverMoveEvent(event);
    EXPECT_EQ(ret, true);
}

/**
 * @tc.name: LinearColorGetValue001
 * @tc.desc: Verify linear color get value 001 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, LinearColorGetValue001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise linear color get value 001 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    LinearColor linearColor(-1, -1, -1, -1);
    EXPECT_EQ(linearColor.GetValue(), 0x00000000);
}

/**
 * @tc.name: FlushPendingDeleteCustomNode001
 * @tc.desc: Verify flush pending delete custom node 001 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, FlushPendingDeleteCustomNode001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    ASSERT_NE(context_, nullptr);
    /**
     * @tc.steps: make context_->pendingDeleteCustomNode_ is empty.
     */
    while (!context_->pendingDeleteCustomNode_.empty()) {
        context_->pendingDeleteCustomNode_.pop();
    }

    RefPtr<CustomNode> node1 = CustomNode::CreateCustomNode(11, "test1");
    node1->SetOnCleanupFunc([](){});
    context_->pendingDeleteCustomNode_.push(node1);

    context_->FlushPendingDeleteCustomNode();
    auto size = context_->pendingDeleteCustomNode_.size();
    EXPECT_EQ(size, 0);
}

} // namespace NG
} // namespace OHOS::Ace
