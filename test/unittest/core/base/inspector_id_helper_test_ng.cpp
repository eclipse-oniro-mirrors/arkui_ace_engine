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
 * @tc.desc: Empty / exact prefix / NN__ are auto; user-keyed ids are not.
 * @tc.type: FUNC
 */
HWTEST_F(InspectorIdHelperTestNg, IsAutoManagedInspectorId001, TestSize.Level1)
{
    const std::string prefix = "__CounterField__";
    const std::string numbered = "__CounterField";
    EXPECT_TRUE(InspectorIdHelper::IsAutoManagedInspectorId("", prefix, numbered));
    EXPECT_TRUE(InspectorIdHelper::IsAutoManagedInspectorId(prefix, prefix, numbered));
    EXPECT_TRUE(InspectorIdHelper::IsAutoManagedInspectorId("__CounterField01__", prefix, numbered));
    EXPECT_FALSE(InspectorIdHelper::IsAutoManagedInspectorId("__CounterField__foo", prefix, numbered));
    EXPECT_FALSE(InspectorIdHelper::IsAutoManagedInspectorId("foo", prefix, numbered));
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
    EXPECT_EQ(got, "02");
    EXPECT_TRUE(InspectorIdHelper::ProcessNumberedPrefix(
        "__CounterField__user", "__CounterField", "__CounterField__", capture));
    EXPECT_EQ(got, "user");
}
} // namespace OHOS::Ace::NG
