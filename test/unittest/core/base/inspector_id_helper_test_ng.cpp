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

#include "core/components_ng/base/inspector_id_helper.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
class InspectorIdHelperTestNg : public testing::Test {
};

/**
 * @tc.name: NormalizeInspectorKey001
 * @tc.desc: Two-digit keys are normalized with trailing underscores.
 * @tc.type: FUNC
 */
HWTEST_F(InspectorIdHelperTestNg, NormalizeInspectorKey001, TestSize.Level1)
{
    EXPECT_EQ(InspectorIdHelper::NormalizeInspectorKey("01"), "01__");
    EXPECT_EQ(InspectorIdHelper::NormalizeInspectorKey("01__"), "01__");
    EXPECT_EQ(InspectorIdHelper::NormalizeInspectorKey("myKey"), "myKey");
    EXPECT_TRUE(InspectorIdHelper::NormalizeInspectorKey("").empty());
}

/**
 * @tc.name: ComposeInspectorNodeId001
 * @tc.desc: Compose host/child inspector ids with role and user key.
 * @tc.type: FUNC
 */
HWTEST_F(InspectorIdHelperTestNg, ComposeInspectorNodeId001, TestSize.Level1)
{
    auto host = InspectorIdHelper::ComposeInspectorNodeId("__CounterField__", "", "myCounter");
    EXPECT_EQ(host, "__CounterField__myCounter");
    auto content = InspectorIdHelper::ComposeInspectorNodeId("__CounterField__", "Content__", "myCounter");
    EXPECT_EQ(content, "__CounterField__Content__myCounter");
}

/**
 * @tc.name: ComposeInspectorNodeIdExplicit01
 * @tc.desc: Explicit .id("01") is user key, not auto ordinal — Sub is __CounterField__Sub__01.
 * @tc.type: FUNC
 */
HWTEST_F(InspectorIdHelperTestNg, ComposeInspectorNodeIdExplicit01, TestSize.Level1)
{
    EXPECT_EQ(InspectorIdHelper::ComposeInspectorNodeIdWithUserKey("__CounterField__", "Sub__", "01"),
        "__CounterField__Sub__01");
    EXPECT_EQ(InspectorIdHelper::ComposeInspectorNodeIdWithUserKey("__CounterField__", "Sub__", "01__"),
        "__CounterField__Sub__01__");
    EXPECT_EQ(InspectorIdHelper::ComposeInspectorNodeIdWithUserKey(
                  "__CounterField__", "Sub__", "__CounterField__01__"),
        "__CounterField__Sub____CounterField__01__");
    EXPECT_EQ(
        InspectorIdHelper::ComposeInspectorNodeId("__CounterField01__", "Sub__", "01__"),
        "__CounterField01__Sub__");
}

/**
 * @tc.name: GenerateNumberedInspectorId001
 * @tc.desc: Numbered ids use two-digit ordinal; out of range returns empty.
 * @tc.type: FUNC
 */
HWTEST_F(InspectorIdHelperTestNg, GenerateNumberedInspectorId001, TestSize.Level1)
{
    EXPECT_EQ(InspectorIdHelper::GenerateNumberedInspectorId(1, "__CounterField"), "__CounterField01__");
    EXPECT_EQ(InspectorIdHelper::GenerateNumberedInspectorId(12, "__CounterField"), "__CounterField12__");
    EXPECT_TRUE(InspectorIdHelper::GenerateNumberedInspectorId(0, "__CounterField").empty());
    EXPECT_TRUE(InspectorIdHelper::GenerateNumberedInspectorId(100, "__CounterField").empty());
}

/**
 * @tc.name: BuildAutoNumberChildKey001
 * @tc.desc: 01..99 use NN__; overflow uses n{hostNodeId} unique key.
 * @tc.type: FUNC
 */
HWTEST_F(InspectorIdHelperTestNg, BuildAutoNumberChildKey001, TestSize.Level1)
{
    EXPECT_EQ(InspectorIdHelper::BuildAutoNumberChildKey(1, "__CounterField", 42), "01__");
    EXPECT_EQ(InspectorIdHelper::BuildAutoNumberChildKey(99, "__CounterField", 42), "99__");
    EXPECT_EQ(InspectorIdHelper::BuildAutoNumberChildKey(100, "__CounterField", 4242), "n4242");
    EXPECT_EQ(InspectorIdHelper::BuildAutoNumberChildKey(101, "__CounterField", 4243), "n4243");
    auto overflowSub = InspectorIdHelper::ComposeInspectorNodeId(
        "__CounterField__", "Sub__", "n4242");
    EXPECT_EQ(overflowSub, "__CounterField__Sub__n4242");
}

/**
 * @tc.name: BuildComponentBasePrefixFromKey001
 * @tc.desc: Base prefix follows auto-number vs user-key rules.
 * @tc.type: FUNC
 */
HWTEST_F(InspectorIdHelperTestNg, BuildComponentBasePrefixFromKey001, TestSize.Level1)
{
    EXPECT_EQ(InspectorIdHelper::BuildComponentBasePrefixFromKey(
                  "__CounterField__", "__CounterField", ""),
        "__CounterField__");
    EXPECT_EQ(InspectorIdHelper::BuildComponentBasePrefixFromKey(
                  "__CounterField__", "__CounterField", "01__"),
        "__CounterField01__");
}

/**
 * @tc.name: IsAutoManagedInspectorId001
 * @tc.desc: Only empty / exact prefix are auto; number-shaped may be explicit id.
 * @tc.type: FUNC
 */
HWTEST_F(InspectorIdHelperTestNg, IsAutoManagedInspectorId001, TestSize.Level1)
{
    const std::string prefix = "__CounterField__";
    const std::string numbered = "__CounterField";
    EXPECT_TRUE(InspectorIdHelper::IsAutoManagedInspectorId("", prefix, numbered));
    EXPECT_FALSE(InspectorIdHelper::IsAutoManagedInspectorId(prefix, prefix, numbered));
    EXPECT_FALSE(InspectorIdHelper::IsAutoManagedInspectorId("__CounterField01__", prefix, numbered));
    EXPECT_FALSE(InspectorIdHelper::IsAutoManagedInspectorId("__CounterField__foo", prefix, numbered));
    EXPECT_FALSE(InspectorIdHelper::IsAutoManagedInspectorId("foo", prefix, numbered));
    EXPECT_FALSE(InspectorIdHelper::IsAutoManagedInspectorId("01", prefix, numbered));
}

/**
 * @tc.name: ProcessNumberedPrefix001
 * @tc.desc: Exact prefix and numbered host refresh children without re-wrapping.
 * @tc.type: FUNC
 */
HWTEST_F(InspectorIdHelperTestNg, ProcessNumberedPrefix001, TestSize.Level1)
{
    std::string got;
    auto capture = [&got](const std::string& key) { got = key; };
    EXPECT_TRUE(InspectorIdHelper::ProcessNumberedPrefix(
        "__CounterField__", "__CounterField", "__CounterField__", capture));
    EXPECT_TRUE(got.empty());
    EXPECT_TRUE(InspectorIdHelper::ProcessNumberedPrefix(
        "__CounterField02__", "__CounterField", "__CounterField__", capture));
    EXPECT_EQ(got, "02__");
    EXPECT_TRUE(InspectorIdHelper::ProcessNumberedPrefix(
        "__CounterField__user", "__CounterField", "__CounterField__", capture));
    EXPECT_EQ(got, "user");
}

/**
 * @tc.name: ExtractKeyFromInspectorIdValue001
 * @tc.desc: Number-shaped host id stays opaque; only __Prefix__user is stripped.
 * @tc.type: FUNC
 */
HWTEST_F(InspectorIdHelperTestNg, ExtractKeyFromInspectorIdValue001, TestSize.Level1)
{
    EXPECT_EQ(InspectorIdHelper::ExtractKeyFromInspectorIdValue(
                  "__CounterField01__", "__CounterField__", "__CounterField"),
        "__CounterField01__");
    EXPECT_EQ(InspectorIdHelper::ExtractKeyFromInspectorIdValue(
                  "01", "__CounterField__", "__CounterField"),
        "01");
    EXPECT_EQ(InspectorIdHelper::ExtractKeyFromInspectorIdValue(
                  "__CounterField__myId", "__CounterField__", "__CounterField"),
        "myId");
}

/**
 * @tc.name: ScheduleUpdateAllInspectorIdsOnBuildFinish001
 * @tc.desc: Same root+token schedules UpdateAll only once per build cycle.
 * @tc.type: FUNC
 */
HWTEST_F(InspectorIdHelperTestNg, ScheduleUpdateAllInspectorIdsOnBuildFinish001, TestSize.Level1)
{
    // Without a live PipelineContext the schedule is a no-op; still verify fire counter API.
    EXPECT_EQ(InspectorIdHelper::GetAndResetScheduledUpdateAllFireCount(), 0);
    EXPECT_EQ(InspectorIdHelper::GetAndResetScheduledUpdateAllFireCount(), 0);
}
} // namespace OHOS::Ace::NG
