/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "test/unittest/core/syntax/lazy_for_each_utils_test_ng.h"

#include "core/components_ng/pattern/custom/custom_node_base.h"
#include "core/components_ng/syntax/lazy_for_each_builder.h"
#include "core/components_ng/syntax/lazy_for_each_utils.h"
#include "core/components_ng/syntax/repeat_virtual_scroll_2_node.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string ALLOW_REUSE_ID_A = "allow_reuse_id_a";
const std::string ALLOW_REUSE_ID_B = "allow_reuse_id_b";
const std::string ALLOW_REUSE_ID_UNKNOWN = "allow_reuse_id_unknown";
const std::string ALLOW_REUSE_ID_PARSED_A = "allow_reuse_parsed_a";
const std::string ALLOW_REUSE_ID_PARSED_B = "allow_reuse_parsed_b";
const std::string MEM_OPT_ENABLE = "ENABLE_AUTO_CACHE_OPTIMIZATION";
const std::string MEM_OPT_INVALID = "INVALID_STRATEGY";
const std::string META_NAME_FREEZE = "enableCustomComponentFreeze";
const std::string META_NAME_ALLOW_REUSE = "idsForRepeatAnimationAllowReuse";
const std::string META_NAME_LAZY_FOREACH = "lazyForEachMemoryOptimizationStrategy";
const std::string META_NAME_REPEAT = "repeatMemoryOptimizationStrategy";
const std::string META_NAME_REUSABLE = "reusableMemoryOptimizationStrategy";
const std::string META_NAME_UNKNOWN = "unknownMetaData";
const std::string META_VALUE_TRUE = "true";
const std::string META_VALUE_FALSE = "false";
const std::string EMPTY_STRING = "";
} // namespace

void LazyForEachUtilsTestNg::SetUp()
{
    MockPipelineContext::SetUp();
}

void LazyForEachUtilsTestNg::TearDown()
{
    LazyForEachUtils::SetEnableCustomComponentFreeze(false);
    LazyForEachUtils::SetIdsForRepeatAnimationAllowReuse(EMPTY_STRING);
    LazyForEachUtils::SetLazyForEachMemOptStrategy(EMPTY_STRING);
    LazyForEachUtils::SetRepeatMemOptStrategy(EMPTY_STRING);
    LazyForEachUtils::SetReusableMemOptStrategy(EMPTY_STRING);
    MockPipelineContext::TearDown();
}

/**
 * @tc.name: LazyForEachUtilsFreeze001
 * @tc.desc: Test SetEnableCustomComponentFreeze/GetEnableCustomComponentFreeze.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachUtilsTestNg, LazyForEachUtilsFreeze001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Enable and disable the custom component freeze flag.
     * @tc.expected: step1. Getter reflects the last setter call.
     */
    LazyForEachUtils::SetEnableCustomComponentFreeze(true);
    EXPECT_TRUE(LazyForEachUtils::GetEnableCustomComponentFreeze());
    LazyForEachUtils::SetEnableCustomComponentFreeze(false);
    EXPECT_FALSE(LazyForEachUtils::GetEnableCustomComponentFreeze());
}

/**
 * @tc.name: LazyForEachUtilsFreezeParseMetaData002
 * @tc.desc: Test ParseMetaData dispatching for enableCustomComponentFreeze.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachUtilsTestNg, LazyForEachUtilsFreezeParseMetaData002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Reset the flag and parse metadata with value "true".
     * @tc.expected: step1. The flag is enabled.
     */
    LazyForEachUtils::SetEnableCustomComponentFreeze(false);
    LazyForEachUtils::ParseMetaData(META_NAME_FREEZE, META_VALUE_TRUE);
    EXPECT_TRUE(LazyForEachUtils::GetEnableCustomComponentFreeze());

    /**
     * @tc.steps: step2. Parse the same metadata with a non-"true" value.
     * @tc.expected: step2. Only literal "true" can enable the flag.
     */
    LazyForEachUtils::SetEnableCustomComponentFreeze(false);
    LazyForEachUtils::ParseMetaData(META_NAME_FREEZE, META_VALUE_FALSE);
    EXPECT_FALSE(LazyForEachUtils::GetEnableCustomComponentFreeze());

    /**
     * @tc.steps: step3. Parse an unknown metadata name.
     * @tc.expected: step3. No flag change and no crash.
     */
    LazyForEachUtils::ParseMetaData(META_NAME_UNKNOWN, META_VALUE_TRUE);
    EXPECT_FALSE(LazyForEachUtils::GetEnableCustomComponentFreeze());

    LazyForEachUtils::SetEnableCustomComponentFreeze(false);
}

/**
 * @tc.name: LazyForEachUtilsAllowReuseIds003
 * @tc.desc: Test SetIdsForRepeatAnimationAllowReuse with multiple ids and
 *           IsIdInRepeatAnimationAllowReuseSet membership query.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachUtilsTestNg, LazyForEachUtilsAllowReuseIds003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Set two comma separated ids and query membership.
     * @tc.expected: step1. Both ids are in the set, unknown id is not.
     */
    LazyForEachUtils::SetIdsForRepeatAnimationAllowReuse(ALLOW_REUSE_ID_A + "," + ALLOW_REUSE_ID_B);
    EXPECT_TRUE(LazyForEachUtils::IsIdInRepeatAnimationAllowReuseSet(ALLOW_REUSE_ID_A));
    EXPECT_TRUE(LazyForEachUtils::IsIdInRepeatAnimationAllowReuseSet(ALLOW_REUSE_ID_B));
    EXPECT_FALSE(LazyForEachUtils::IsIdInRepeatAnimationAllowReuseSet(ALLOW_REUSE_ID_UNKNOWN));
}

/**
 * @tc.name: LazyForEachUtilsAllowReuseIdsReset004
 * @tc.desc: Test SetIdsForRepeatAnimationAllowReuse with empty string clears the id set.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachUtilsTestNg, LazyForEachUtilsAllowReuseIds004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Set one id, then set an empty id list.
     * @tc.expected: step1. The previous id is removed from the set.
     */
    LazyForEachUtils::SetIdsForRepeatAnimationAllowReuse(ALLOW_REUSE_ID_A);
    EXPECT_TRUE(LazyForEachUtils::IsIdInRepeatAnimationAllowReuseSet(ALLOW_REUSE_ID_A));
    LazyForEachUtils::SetIdsForRepeatAnimationAllowReuse(EMPTY_STRING);
    EXPECT_FALSE(LazyForEachUtils::IsIdInRepeatAnimationAllowReuseSet(ALLOW_REUSE_ID_A));
}

/**
 * @tc.name: LazyForEachUtilsAllowReuseIdsOverwrite005
 * @tc.desc: Test SetIdsForRepeatAnimationAllowReuse overwrites instead of appending.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachUtilsTestNg, LazyForEachUtilsAllowReuseIds005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Set one id, then set another single id.
     * @tc.expected: step1. Only the id of the last call is in the set.
     */
    LazyForEachUtils::SetIdsForRepeatAnimationAllowReuse(ALLOW_REUSE_ID_A);
    LazyForEachUtils::SetIdsForRepeatAnimationAllowReuse(ALLOW_REUSE_ID_B);
    EXPECT_FALSE(LazyForEachUtils::IsIdInRepeatAnimationAllowReuseSet(ALLOW_REUSE_ID_A));
    EXPECT_TRUE(LazyForEachUtils::IsIdInRepeatAnimationAllowReuseSet(ALLOW_REUSE_ID_B));
}

/**
 * @tc.name: LazyForEachUtilsAllowReuseIdsParseMetaData006
 * @tc.desc: Test ParseMetaData dispatching for idsForRepeatAnimationAllowReuse.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachUtilsTestNg, LazyForEachUtilsAllowReuseIdsParseMetaData006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Parse idsForRepeatAnimationAllowReuse metadata with two ids.
     * @tc.expected: step1. Both parsed ids are members of the allow reuse set.
     */
    LazyForEachUtils::SetIdsForRepeatAnimationAllowReuse(EMPTY_STRING);
    LazyForEachUtils::ParseMetaData(
        META_NAME_ALLOW_REUSE, ALLOW_REUSE_ID_PARSED_A + "," + ALLOW_REUSE_ID_PARSED_B);
    EXPECT_TRUE(LazyForEachUtils::IsIdInRepeatAnimationAllowReuseSet(ALLOW_REUSE_ID_PARSED_A));
    EXPECT_TRUE(LazyForEachUtils::IsIdInRepeatAnimationAllowReuseSet(ALLOW_REUSE_ID_PARSED_B));
    EXPECT_FALSE(LazyForEachUtils::IsIdInRepeatAnimationAllowReuseSet(ALLOW_REUSE_ID_UNKNOWN));
}

/**
 * @tc.name: LazyForEachUtilsMemOptStrategy007
 * @tc.desc: Test memory optimization strategy setters and getters for
 *           LazyForEach/Repeat/Reusable.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachUtilsTestNg, LazyForEachUtilsMemOptStrategy007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Set the enable value for all three strategies.
     * @tc.expected: step1. Getters return ENABLE_AUTO_CACHE_OPTIMIZATION.
     */
    LazyForEachUtils::SetLazyForEachMemOptStrategy(MEM_OPT_ENABLE);
    EXPECT_EQ(LazyForEachUtils::GetLazyForEachMemOptStrategy(),
        LazyForEachMemOptStrategy::ENABLE_AUTO_CACHE_OPTIMIZATION);
    LazyForEachUtils::SetRepeatMemOptStrategy(MEM_OPT_ENABLE);
    EXPECT_EQ(LazyForEachUtils::GetRepeatMemOptStrategy(),
        RepeatMemOptStrategy::ENABLE_AUTO_CACHE_OPTIMIZATION);
    LazyForEachUtils::SetReusableMemOptStrategy(MEM_OPT_ENABLE);
    EXPECT_EQ(LazyForEachUtils::GetReusableMemOptStrategy(),
        ReusableMemOptStrategy::ENABLE_AUTO_CACHE_OPTIMIZATION);

    /**
     * @tc.steps: step2. Set an invalid strategy string for all three strategies.
     * @tc.expected: step2. Getters fall back to DEFAULT.
     */
    LazyForEachUtils::SetLazyForEachMemOptStrategy(MEM_OPT_INVALID);
    EXPECT_EQ(LazyForEachUtils::GetLazyForEachMemOptStrategy(), LazyForEachMemOptStrategy::DEFAULT);
    LazyForEachUtils::SetRepeatMemOptStrategy(MEM_OPT_INVALID);
    EXPECT_EQ(LazyForEachUtils::GetRepeatMemOptStrategy(), RepeatMemOptStrategy::DEFAULT);
    LazyForEachUtils::SetReusableMemOptStrategy(MEM_OPT_INVALID);
    EXPECT_EQ(LazyForEachUtils::GetReusableMemOptStrategy(), ReusableMemOptStrategy::DEFAULT);
}

/**
 * @tc.name: LazyForEachUtilsMemOptStrategyParseMetaData008
 * @tc.desc: Test ParseMetaData dispatching for all three memory optimization
 *           strategy metadata names.
 * @tc.type: FUNC
 */
HWTEST_F(LazyForEachUtilsTestNg, LazyForEachUtilsMemOptStrategyParseMetaData008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Reset strategies to DEFAULT and parse each metadata name.
     * @tc.expected: step1. Each strategy switches to ENABLE_AUTO_CACHE_OPTIMIZATION.
     */
    LazyForEachUtils::SetLazyForEachMemOptStrategy(MEM_OPT_INVALID);
    LazyForEachUtils::SetRepeatMemOptStrategy(MEM_OPT_INVALID);
    LazyForEachUtils::SetReusableMemOptStrategy(MEM_OPT_INVALID);

    LazyForEachUtils::ParseMetaData(META_NAME_LAZY_FOREACH, MEM_OPT_ENABLE);
    EXPECT_EQ(LazyForEachUtils::GetLazyForEachMemOptStrategy(),
        LazyForEachMemOptStrategy::ENABLE_AUTO_CACHE_OPTIMIZATION);
    EXPECT_EQ(LazyForEachUtils::GetRepeatMemOptStrategy(), RepeatMemOptStrategy::DEFAULT);

    LazyForEachUtils::ParseMetaData(META_NAME_REPEAT, MEM_OPT_ENABLE);
    EXPECT_EQ(LazyForEachUtils::GetRepeatMemOptStrategy(),
        RepeatMemOptStrategy::ENABLE_AUTO_CACHE_OPTIMIZATION);
    EXPECT_EQ(LazyForEachUtils::GetReusableMemOptStrategy(), ReusableMemOptStrategy::DEFAULT);

    LazyForEachUtils::ParseMetaData(META_NAME_REUSABLE, MEM_OPT_ENABLE);
    EXPECT_EQ(LazyForEachUtils::GetReusableMemOptStrategy(),
        ReusableMemOptStrategy::ENABLE_AUTO_CACHE_OPTIMIZATION);

    /**
     * @tc.steps: step2. Parse an invalid strategy value through metadata.
     * @tc.expected: step2. The strategy falls back to DEFAULT.
     */
    LazyForEachUtils::ParseMetaData(META_NAME_REPEAT, MEM_OPT_INVALID);
    EXPECT_EQ(LazyForEachUtils::GetRepeatMemOptStrategy(), RepeatMemOptStrategy::DEFAULT);

    LazyForEachUtils::SetLazyForEachMemOptStrategy(MEM_OPT_INVALID);
    LazyForEachUtils::SetRepeatMemOptStrategy(MEM_OPT_INVALID);
    LazyForEachUtils::SetReusableMemOptStrategy(MEM_OPT_INVALID);
}
} // namespace OHOS::Ace::NG
