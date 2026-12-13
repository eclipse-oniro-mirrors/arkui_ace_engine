/**
 * Copyright (c) 2025-2026 Huawei Device Co., Ltd.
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

#include <atomic>
#include <thread>

#define protected public
#define private public
#include "core/common/layout_inspector.h"
#include <memory>
#include "pixel_map.h"
#include "common/rs_common_def.h"
#include "core/components_ng/render/adapter/component_snapshot.h"
using namespace testing;
using namespace OHOS::Ace;
using namespace std;
using namespace testing::ext;

namespace OHOS::Ace::NG {
// Defined in mock_component_snapshot.cpp for the solo capture resume tests.
void SetSoloNodeMockResults(std::vector<ComponentSnapshot::SoloNodeSnapshotResult> results);
const std::vector<uint64_t>& GetSoloNodeMockReceivedStopNodeIds();
}

namespace OHOS::Ace {
namespace {
NG::ComponentSnapshot::SoloNodeSnapshotResult MakeSoloResult(Rosen::CaptureError errorCode, uint64_t stopNodeId,
    const std::vector<uint64_t>& nodeIds)
{
    NG::ComponentSnapshot::SoloNodeSnapshotResult result;
    result.errorCode = static_cast<int32_t>(errorCode);
    result.stopNodeId = stopNodeId;
    for (auto nodeId : nodeIds) {
        result.pixelMapIdPairVector.emplace_back(nodeId, std::make_shared<Media::PixelMap>());
    }
    return result;
}
} // namespace

class LayoutInspectorTest : public testing::Test {
public:
};

/**
 * @tc.name: Filter3DSnapshot001
 * @tc.desc: Test cast to Filter3DSnapshot
 * @tc.type: FUNC
 */
HWTEST_F(LayoutInspectorTest, Filter3DSnapshot001, TestSize.Level1)
{
    std::vector<PixelMapPair> snapinfos;
    auto infos = LayoutInspector::Filter3DSnapshot(snapinfos);
    EXPECT_EQ(snapinfos.size(), 0);
    EXPECT_EQ(infos.size(), 0);

    snapinfos.emplace_back(1, nullptr);
    snapinfos.emplace_back(2, nullptr);
    snapinfos.emplace_back(3, std::make_shared<Media::PixelMap>());
    snapinfos.emplace_back(4, std::make_shared<Media::PixelMap>());
    snapinfos.emplace_back(5, nullptr);
    infos = LayoutInspector::Filter3DSnapshot(snapinfos);
    EXPECT_EQ(snapinfos.size(), 5);
    EXPECT_EQ(infos.size(), 2);
}

/**
 * @tc.name: ProcessMessagesTest
 * @tc.desc: Test cast to ProcessMessages
 * @tc.type: FUNC
 */
HWTEST_F(LayoutInspectorTest, ProcessMessagesTest, TestSize.Level1)
{
    // test1: empty msg
    std::string inspectorMsg = "";
    auto result = LayoutInspector::ProcessMessages(inspectorMsg);
    uint32_t windowId = result.first;
    int32_t methodNum = result.second;
    EXPECT_EQ(windowId, 0);
    EXPECT_EQ(methodNum, -1);
    
    // test2: invalid msg1, window id is corret, method is wrong
    inspectorMsg = "{\"method\":\"ArkUI.xxx\", \"params\":{\"windowId\":\"10\"}}";
    result = LayoutInspector::ProcessMessages(inspectorMsg);
    windowId = result.first;
    methodNum = result.second;
    EXPECT_EQ(windowId, 0);
    EXPECT_EQ(methodNum, -1);
    
    // test3: invalid msg2, window id is wrong, method is corret
    inspectorMsg = "{\"method\":\"ArkUI.tree\", \"params\":{\"windowId\":\"xxx\"}}";
    result = LayoutInspector::ProcessMessages(inspectorMsg);
    windowId = result.first;
    methodNum = result.second;
    EXPECT_EQ(windowId, 0);
    EXPECT_EQ(methodNum, 0);
    
    // test4: valid msg, window id is corret, method is ArkUI.tree
    inspectorMsg = "{\"method\":\"ArkUI.tree\", \"params\":{\"windowId\":\"11\"}}";
    result = LayoutInspector::ProcessMessages(inspectorMsg);
    windowId = result.first;
    methodNum = result.second;
    EXPECT_EQ(windowId, 11);
    EXPECT_EQ(methodNum, 0);
    
    // test5: valid msg, window id is corret, method is ArkUI.tree.3D
    inspectorMsg = "{\"method\":\"ArkUI.tree.3D\", \"params\":{\"windowId\":\"11\"}}";
    result = LayoutInspector::ProcessMessages(inspectorMsg);
    windowId = result.first;
    methodNum = result.second;
    EXPECT_EQ(windowId, 11);
    EXPECT_EQ(methodNum, 1);
    
    // test6: valid msg, window id is corret, method is ArkUI.queryAbilities
    inspectorMsg = "{\"method\":\"ArkUI.queryAbilities\", \"params\":{\"windowId\":\"11\"}}";
    result = LayoutInspector::ProcessMessages(inspectorMsg);
    windowId = result.first;
    methodNum = result.second;
    EXPECT_EQ(windowId, 11);
    EXPECT_EQ(methodNum, 2);
}

/**
 * @tc.name: EnableNodeTrace
 * @tc.desc: Test cast to EnableNodeTrace
 * @tc.type: FUNC
 */
HWTEST_F(LayoutInspectorTest, EnableNodeTrace, TestSize.Level1)
{
    // test1: enable node trace true
    LayoutInspector::SetEnableNodeTrace(true);
    auto res = LayoutInspector::GetEnableNodeTrace();
    EXPECT_EQ(res, true);

    // test1: enable node trace false
    LayoutInspector::SetEnableNodeTrace(false);
    res = LayoutInspector::GetEnableNodeTrace();
    EXPECT_EQ(res, false);
}

/**
 * @tc.name: EnableInteractionEventReport
 * @tc.desc: Test cast to EnableInteractionEventReport
 * @tc.type: FUNC
 */
HWTEST_F(LayoutInspectorTest, EnableInteractionEventReport, TestSize.Level1)
{
    // test1: enable Interaction Event
    std::string inspectorMsg = "{\"method\":\"ArkUI.InteractionEventOpen\"}";
    LayoutInspector::ProcessMessages(inspectorMsg);
    bool res = LayoutInspector::GetInteractionEventStatus();
    EXPECT_EQ(res, true);

    // test1: disable Interaction Event
    inspectorMsg = "{\"method\":\"ArkUI.InteractionEventClose\"}";
    LayoutInspector::ProcessMessages(inspectorMsg);
    res = LayoutInspector::GetInteractionEventStatus();
    EXPECT_EQ(res, false);
}

/**
 * @tc.name: HasJsStateProfilerStatusCallback001
 * @tc.desc: Test HasJsStateProfilerStatusCallback returns false initially and true after Set
 * @tc.type: FUNC
 */
HWTEST_F(LayoutInspectorTest, HasJsStateProfilerStatusCallback001, TestSize.Level1)
{
    LayoutInspector::SetJsStateProfilerStatusCallback(nullptr);
    EXPECT_FALSE(LayoutInspector::HasJsStateProfilerStatusCallback());

    LayoutInspector::SetJsStateProfilerStatusCallback([](bool) {});
    EXPECT_TRUE(LayoutInspector::HasJsStateProfilerStatusCallback());

    LayoutInspector::SetJsStateProfilerStatusCallback(nullptr);
    EXPECT_FALSE(LayoutInspector::HasJsStateProfilerStatusCallback());
}

/**
 * @tc.name: AppendJsStateProfilerStatusCallback001
 * @tc.desc: Test Append chains callback correctly with existing callback
 * @tc.type: FUNC
 */
HWTEST_F(LayoutInspectorTest, AppendJsStateProfilerStatusCallback001, TestSize.Level1)
{
    int callCount1 = 0;
    int callCount2 = 0;

    LayoutInspector::SetJsStateProfilerStatusCallback(
        [&callCount1](bool) { callCount1++; });
    LayoutInspector::AppendJsStateProfilerStatusCallback(
        [&callCount2](bool) { callCount2++; });

    EXPECT_TRUE(LayoutInspector::HasJsStateProfilerStatusCallback());

    LayoutInspector::TriggerJsStateProfilerStatusCallback(true);
    EXPECT_EQ(callCount1, 1);
    EXPECT_EQ(callCount2, 1);

    LayoutInspector::SetJsStateProfilerStatusCallback(nullptr);
}

/**
 * @tc.name: RsProfilerNodeMountCallback001
 * @tc.desc: Test GetRsProfilerNodeMountCallback returns nullptr by default, the published callback after
 *           Set with a valid callback, and nullptr again after Set(nullptr)
 * @tc.type: FUNC
 */
HWTEST_F(LayoutInspectorTest, RsProfilerNodeMountCallback001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. no recording is active
     * @tc.expected: returns nullptr
     */
    LayoutInspector::SetRsProfilerNodeMountCallback(nullptr);
    EXPECT_FALSE(static_cast<bool>(LayoutInspector::GetRsProfilerNodeMountCallback()));

    /**
     * @tc.steps: step2. recording starts and a callback is published
     * @tc.expected: the returned copy is invocable
     */
    int32_t callCount = 0;
    LayoutInspector::SetRsProfilerNodeMountCallback([&callCount](FrameNodeInfo) { callCount++; });
    auto callback = LayoutInspector::GetRsProfilerNodeMountCallback();
    ASSERT_TRUE(static_cast<bool>(callback));
    FrameNodeInfo info;
    callback(info);
    EXPECT_EQ(callCount, 1);

    /**
     * @tc.steps: step3. recording stops
     * @tc.expected: returns nullptr
     */
    LayoutInspector::SetRsProfilerNodeMountCallback(nullptr);
    EXPECT_FALSE(static_cast<bool>(LayoutInspector::GetRsProfilerNodeMountCallback()));
}

/**
 * @tc.name: RsProfilerNodeMountCallback002
 * @tc.desc: Test Get/Set RsProfilerNodeMountCallback are race free when the UI thread copies the callback
 *           while the connect-server thread starts and stops recording repeatedly
 * @tc.type: FUNC
 */
HWTEST_F(LayoutInspectorTest, RsProfilerNodeMountCallback002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. a reader thread keeps copying the callback while recording is toggled
     * @tc.expected: the concurrent copy and assignment never crash (data-race free under ThreadSanitizer)
     */
    std::atomic<bool> stop { false };
    std::thread reader([&stop]() {
        while (!stop.load()) {
            auto callback = LayoutInspector::GetRsProfilerNodeMountCallback();
            if (callback) {
                FrameNodeInfo info;
                callback(info);
            }
        }
    });
    constexpr int32_t toggleCount = 100;
    for (int32_t i = 0; i < toggleCount; ++i) {
        LayoutInspector::SetRsProfilerNodeMountCallback([](FrameNodeInfo) {});
        LayoutInspector::SetRsProfilerNodeMountCallback(nullptr);
    }
    stop.store(true);
    reader.join();

    /**
     * @tc.steps: step2. recording is stopped after the concurrent phase
     * @tc.expected: readers observe the stopped state
     */
    EXPECT_FALSE(static_cast<bool>(LayoutInspector::GetRsProfilerNodeMountCallback()));
}

/**
 * @tc.name: GetSoloNodeSnapshots001
 * @tc.desc: Test GetSoloNodeSnapshots returns the round result when capture finishes
 * @tc.type: FUNC
 */
HWTEST_F(LayoutInspectorTest, GetSoloNodeSnapshots001, TestSize.Level1)
{
    std::vector<NG::ComponentSnapshot::SoloNodeSnapshotResult> results;
    results.push_back(MakeSoloResult(Rosen::CaptureError::CAPTURE_OK, 0, { 1, 2 }));
    NG::SetSoloNodeMockResults(std::move(results));

    auto snapInfos = LayoutInspector::GetSoloNodeSnapshots(nullptr);
    EXPECT_EQ(snapInfos.size(), 2);
    if (snapInfos.size() == 2) {
        EXPECT_EQ(snapInfos[0].first, 1);
        EXPECT_EQ(snapInfos[1].first, 2);
    }
    const auto& calls = NG::GetSoloNodeMockReceivedStopNodeIds();
    EXPECT_EQ(calls.size(), 1);
    if (calls.size() == 1) {
        // Rosen::INVALID_NODEID, capture starts from the first child.
        EXPECT_EQ(calls[0], 0);
    }
}

/**
 * @tc.name: GetSoloNodeSnapshots002
 * @tc.desc: Test GetSoloNodeSnapshots resumes from the stop node on capture timeout
 * @tc.type: FUNC
 */
HWTEST_F(LayoutInspectorTest, GetSoloNodeSnapshots002, TestSize.Level1)
{
    std::vector<NG::ComponentSnapshot::SoloNodeSnapshotResult> results;
    results.push_back(MakeSoloResult(Rosen::CaptureError::CAPTURE_TIMEOUT, 5, { 1, 2 }));
    results.push_back(MakeSoloResult(Rosen::CaptureError::CAPTURE_OK, 0, { 5, 6 }));
    NG::SetSoloNodeMockResults(std::move(results));

    auto snapInfos = LayoutInspector::GetSoloNodeSnapshots(nullptr);
    EXPECT_EQ(snapInfos.size(), 4);
    const auto& calls = NG::GetSoloNodeMockReceivedStopNodeIds();
    EXPECT_EQ(calls.size(), 2);
    if (calls.size() == 2) {
        EXPECT_EQ(calls[0], 0);
        EXPECT_EQ(calls[1], 5);
    }
}

/**
 * @tc.name: GetSoloNodeSnapshots003
 * @tc.desc: Test GetSoloNodeSnapshots resumes from the stop node on memory limit
 * @tc.type: FUNC
 */
HWTEST_F(LayoutInspectorTest, GetSoloNodeSnapshots003, TestSize.Level1)
{
    std::vector<NG::ComponentSnapshot::SoloNodeSnapshotResult> results;
    results.push_back(MakeSoloResult(Rosen::CaptureError::CAPTURE_MEMORY_LIMIT_EXCEEDED, 7, { 1 }));
    results.push_back(MakeSoloResult(Rosen::CaptureError::CAPTURE_MEMORY_LIMIT_EXCEEDED, 9, { 7, 8 }));
    results.push_back(MakeSoloResult(Rosen::CaptureError::CAPTURE_OK, 0, { 9 }));
    NG::SetSoloNodeMockResults(std::move(results));

    auto snapInfos = LayoutInspector::GetSoloNodeSnapshots(nullptr);
    EXPECT_EQ(snapInfos.size(), 4);
    const auto& calls = NG::GetSoloNodeMockReceivedStopNodeIds();
    EXPECT_EQ(calls.size(), 3);
    if (calls.size() == 3) {
        EXPECT_EQ(calls[0], 0);
        EXPECT_EQ(calls[1], 7);
        EXPECT_EQ(calls[2], 9);
    }
}

/**
 * @tc.name: GetSoloNodeSnapshots004
 * @tc.desc: Test GetSoloNodeSnapshots stops on non-resumable errors with partial results
 * @tc.type: FUNC
 */
HWTEST_F(LayoutInspectorTest, GetSoloNodeSnapshots004, TestSize.Level1)
{
    std::vector<NG::ComponentSnapshot::SoloNodeSnapshotResult> results;
    results.push_back(MakeSoloResult(Rosen::CaptureError::CAPTURE_NO_NODE, 5, { 1 }));
    results.push_back(MakeSoloResult(Rosen::CaptureError::CAPTURE_OK, 0, { 9 }));
    NG::SetSoloNodeMockResults(std::move(results));

    auto snapInfos = LayoutInspector::GetSoloNodeSnapshots(nullptr);
    EXPECT_EQ(snapInfos.size(), 1);
    EXPECT_EQ(NG::GetSoloNodeMockReceivedStopNodeIds().size(), 1);
}

/**
 * @tc.name: GetSoloNodeSnapshots005
 * @tc.desc: Test GetSoloNodeSnapshots is bounded by the max resume rounds
 * @tc.type: FUNC
 */
HWTEST_F(LayoutInspectorTest, GetSoloNodeSnapshots005, TestSize.Level1)
{
    constexpr uint32_t expectedRounds = 5;
    std::vector<NG::ComponentSnapshot::SoloNodeSnapshotResult> results;
    for (uint32_t i = 0; i < expectedRounds + 2; i++) {
        results.push_back(MakeSoloResult(Rosen::CaptureError::CAPTURE_TIMEOUT, 100 + i, { i }));
    }
    NG::SetSoloNodeMockResults(std::move(results));

    auto snapInfos = LayoutInspector::GetSoloNodeSnapshots(nullptr);
    EXPECT_EQ(NG::GetSoloNodeMockReceivedStopNodeIds().size(), expectedRounds);
    EXPECT_EQ(snapInfos.size(), expectedRounds);
}

/**
 * @tc.name: GetSoloNodeSnapshots006
 * @tc.desc: Test GetSoloNodeSnapshots stops resuming when the elapsed budget is exceeded
 * @tc.type: FUNC
 */
HWTEST_F(LayoutInspectorTest, GetSoloNodeSnapshots006, TestSize.Level1)
{
    // Fake clock: each read advances 30s, so startTime is 30s and elapsed reaches 60s
    // in the second round, beyond the 40s budget.
    uint32_t clockCalls = 0;
    auto fakeNow = [&clockCalls]() {
        ++clockCalls;
        return std::chrono::steady_clock::time_point() + std::chrono::seconds(clockCalls * 30);
    };
    std::vector<NG::ComponentSnapshot::SoloNodeSnapshotResult> results;
    results.push_back(MakeSoloResult(Rosen::CaptureError::CAPTURE_TIMEOUT, 5, { 1 }));
    results.push_back(MakeSoloResult(Rosen::CaptureError::CAPTURE_TIMEOUT, 6, { 2 }));
    results.push_back(MakeSoloResult(Rosen::CaptureError::CAPTURE_OK, 0, { 3 }));
    NG::SetSoloNodeMockResults(std::move(results));

    auto snapInfos = LayoutInspector::GetSoloNodeSnapshots(nullptr, fakeNow);
    // Round 1 done (30s elapsed, within budget, resume), round 2 done (60s elapsed,
    // beyond budget, stop before round 3).
    EXPECT_EQ(snapInfos.size(), 2);
    EXPECT_EQ(NG::GetSoloNodeMockReceivedStopNodeIds().size(), 2);
}

/**
 * @tc.name: GetSoloNodeSnapshots007
 * @tc.desc: Test GetSoloNodeSnapshots stops when a resumable error has no stop node
 * @tc.type: FUNC
 */
HWTEST_F(LayoutInspectorTest, GetSoloNodeSnapshots007, TestSize.Level1)
{
    std::vector<NG::ComponentSnapshot::SoloNodeSnapshotResult> results;
    results.push_back(MakeSoloResult(Rosen::CaptureError::CAPTURE_TIMEOUT, 0, { 1 }));
    results.push_back(MakeSoloResult(Rosen::CaptureError::CAPTURE_OK, 0, { 2 }));
    NG::SetSoloNodeMockResults(std::move(results));

    auto snapInfos = LayoutInspector::GetSoloNodeSnapshots(nullptr);
    EXPECT_EQ(snapInfos.size(), 1);
    EXPECT_EQ(NG::GetSoloNodeMockReceivedStopNodeIds().size(), 1);
}

/**
 * @tc.name: GetSoloNodeSnapshots008
 * @tc.desc: Test GetSoloNodeSnapshots stops when the same stop node is reported again
 * @tc.type: FUNC
 */
HWTEST_F(LayoutInspectorTest, GetSoloNodeSnapshots008, TestSize.Level1)
{
    // Round 1 reports node 5; round 2 reports node 5 again because the single oversized
    // node keeps failing, so resuming would make no progress and must stop.
    std::vector<NG::ComponentSnapshot::SoloNodeSnapshotResult> results;
    results.push_back(MakeSoloResult(Rosen::CaptureError::CAPTURE_TIMEOUT, 5, { 1 }));
    results.push_back(MakeSoloResult(Rosen::CaptureError::CAPTURE_TIMEOUT, 5, {}));
    results.push_back(MakeSoloResult(Rosen::CaptureError::CAPTURE_OK, 0, { 9 }));
    NG::SetSoloNodeMockResults(std::move(results));

    auto snapInfos = LayoutInspector::GetSoloNodeSnapshots(nullptr);
    EXPECT_EQ(snapInfos.size(), 1);
    const auto& calls = NG::GetSoloNodeMockReceivedStopNodeIds();
    EXPECT_EQ(calls.size(), 2);
    if (calls.size() == 2) {
        EXPECT_EQ(calls[0], 0);
        EXPECT_EQ(calls[1], 5);
    }
}
} // namespace OHOS::Ace::NG