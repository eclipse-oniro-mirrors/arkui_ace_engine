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

#define protected public
#define private public

#include "base/log/dump_log.h"
#include "base/utils/time_util.h"
#include "frameworks/bridge/declarative_frontend/jsview/js_state_mgmt_profiler.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::Framework {

class JSStateMgmtProfilerTest : public testing::Test {
public:
    static void SetUpTestCase() {}
    static void TearDownTestCase() {}
};

HWTEST_F(JSStateMgmtProfilerTest, BeginEndReportClear001, TestSize.Level1)
{
    JSStateMgmtProfiler profiler("testPackage");
    profiler.Begin("root");
    profiler.End();
    EXPECT_EQ(profiler.rootBlocks_.size(), 1);
    profiler.Report();
    EXPECT_EQ(profiler.rootBlocks_.size(), 0);
}

HWTEST_F(JSStateMgmtProfilerTest, BeginReuseRoot001, TestSize.Level1)
{
    JSStateMgmtProfiler profiler("testPackage");
    profiler.Begin("root");
    profiler.End();
    profiler.Begin("root");
    profiler.End();
    EXPECT_EQ(profiler.rootBlocks_.size(), 1);
    EXPECT_EQ(profiler.rootBlocks_[0]->numberOfCalls_, 2);
}

HWTEST_F(JSStateMgmtProfilerTest, BeginChildBlock001, TestSize.Level1)
{
    JSStateMgmtProfiler profiler("testPackage");
    profiler.Begin("root");
    profiler.Begin("child");
    profiler.End();
    profiler.End();
    EXPECT_EQ(profiler.rootBlocks_.size(), 1);
    EXPECT_EQ(profiler.rootBlocks_[0]->childrenBlocks_.size(), 1);
}

HWTEST_F(JSStateMgmtProfilerTest, ReportEmpty001, TestSize.Level1)
{
    JSStateMgmtProfiler profiler("testPackage");
    profiler.Report();
    EXPECT_EQ(profiler.rootBlocks_.size(), 0);
}

HWTEST_F(JSStateMgmtProfilerTest, Clear001, TestSize.Level1)
{
    JSStateMgmtProfiler profiler("testPackage");
    profiler.Begin("root");
    profiler.Begin("child");
    profiler.Clear();
    EXPECT_EQ(profiler.rootBlocks_.size(), 0);
    EXPECT_TRUE(profiler.currentBlocks_.empty());
}

HWTEST_F(JSStateMgmtProfilerTest, EndWithParent001, TestSize.Level1)
{
    JSStateMgmtProfiler profiler("testPackage");
    profiler.Begin("root");
    profiler.Begin("child");
    profiler.End();
    EXPECT_FALSE(profiler.currentBlocks_.empty());
    profiler.End();
    EXPECT_TRUE(profiler.currentBlocks_.empty());
}

HWTEST_F(JSStateMgmtProfilerTest, ProfileBlockReport001, TestSize.Level1)
{
    JSStateMgmtProfiler profiler("testPackage");
    profiler.Begin("root");
    profiler.Begin("child1");
    profiler.End();
    profiler.Begin("child2");
    profiler.End();
    profiler.End();
    profiler.rootBlocks_[0]->Report(1);
    SUCCEED();
}

} // namespace OHOS::Ace::Framework
