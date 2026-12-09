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

#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/json/json_util.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components_ng/relaxed_interaction/parsers/backpress_command_parser.h"
#include "core/components_ng/relaxed_interaction/executors/backpress_executor.h"
#include "core/pipeline_ng/pipeline_context.h"

#include <cstdlib>
#include <cstring>
#include <sys/wait.h>
#include <unistd.h>
#include "interfaces/native/node/node_model.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {

namespace {
const std::string VALID_BACKPRESS_JSON = R"({
    "type": "backpress"
})";

const std::string EMPTY_JSON = R"({})";

const std::string NULL_JSON_STR = "";
}

class BackpressCommandParserTest : public testing::Test {
public:
    static void SetUpTestCase()
    {
        mockPipelineContext_ = AceType::MakeRefPtr<MockPipelineContext>();
        ASSERT_NE(mockPipelineContext_, nullptr);
    }

    static void TearDownTestCase()
    {
        mockPipelineContext_.Reset();
    }

protected:
    inline static RefPtr<MockPipelineContext> mockPipelineContext_ = nullptr;
};

class BackpressCommandParserConstructorTest : public BackpressCommandParserTest {};
class BackpressCommandParserParseTest : public BackpressCommandParserTest {};

HWTEST_F(BackpressCommandParserConstructorTest, BackpressCommandParser_Constructor, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    BackpressCommandParser parser(context);
    EXPECT_EQ(parser.context_, context);
}

HWTEST_F(BackpressCommandParserConstructorTest, BackpressCommandParser_Constructor_WithNullContext, TestSize.Level1)
{
    WeakPtr<PipelineContext> nullContext;
    BackpressCommandParser parser(nullContext);
    EXPECT_EQ(parser.context_.Upgrade(), nullptr);
}

HWTEST_F(BackpressCommandParserConstructorTest, BackpressCommandParser_Constructor_WithValidContext, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    BackpressCommandParser parser(context);
    auto upgradedContext = parser.context_.Upgrade();
    EXPECT_NE(upgradedContext, nullptr);
    EXPECT_EQ(upgradedContext, mockPipelineContext_);
}

HWTEST_F(BackpressCommandParserParseTest, Parse_ValidJson_ReturnsOneExecutor, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    BackpressCommandParser parser(context);
    auto json = JsonUtil::ParseJsonString(VALID_BACKPRESS_JSON);
    ASSERT_NE(json, nullptr);

    auto executors = parser.Parse(json);
    EXPECT_EQ(executors.size(), 1);
    EXPECT_NE(executors[0], nullptr);
    EXPECT_EQ(executors[0]->GetType(), "backpress");
}

HWTEST_F(BackpressCommandParserParseTest, Parse_EmptyJson_ReturnsOneExecutor, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    BackpressCommandParser parser(context);
    auto json = JsonUtil::ParseJsonString(EMPTY_JSON);
    ASSERT_NE(json, nullptr);

    auto executors = parser.Parse(json);
    EXPECT_EQ(executors.size(), 1);
    EXPECT_NE(executors[0], nullptr);
    EXPECT_EQ(executors[0]->GetType(), "backpress");
}

HWTEST_F(BackpressCommandParserParseTest, Parse_NullJson_ReturnsOneExecutor, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    BackpressCommandParser parser(context);
    std::unique_ptr<JsonValue> nullJson = nullptr;

    auto executors = parser.Parse(nullJson);
    EXPECT_EQ(executors.size(), 1);
    EXPECT_NE(executors[0], nullptr);
    EXPECT_EQ(executors[0]->GetType(), "backpress");
}

HWTEST_F(BackpressCommandParserParseTest, Parse_InvalidJsonString_ReturnsOneExecutor, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    BackpressCommandParser parser(context);
    auto json = JsonUtil::ParseJsonString(NULL_JSON_STR);
    ASSERT_NE(json, nullptr);

    auto executors = parser.Parse(json);
    EXPECT_EQ(executors.size(), 1);
    EXPECT_NE(executors[0], nullptr);
}

HWTEST_F(BackpressCommandParserParseTest, Parse_ComplexJson_ReturnsOneExecutor, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    BackpressCommandParser parser(context);
    auto json = JsonUtil::ParseJsonString(R"({
        "type": "backpress",
        "mode": "auto",
        "action_info": {
            "coordinates": {
                "x1": 100.0,
                "y1": 200.0
            }
        }
    })");
    ASSERT_NE(json, nullptr);

    auto executors = parser.Parse(json);
    EXPECT_EQ(executors.size(), 1);
    EXPECT_NE(executors[0], nullptr);
    EXPECT_EQ(executors[0]->GetType(), "backpress");
}

HWTEST_F(BackpressCommandParserParseTest, Parse_ExecutorIsSingleStep, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    BackpressCommandParser parser(context);
    auto json = JsonUtil::ParseJsonString(VALID_BACKPRESS_JSON);
    ASSERT_NE(json, nullptr);

    auto executors = parser.Parse(json);
    EXPECT_EQ(executors.size(), 1);
    EXPECT_TRUE(executors[0]->IsSingleStep());
}

HWTEST_F(BackpressCommandParserParseTest, Parse_ExecutorHasValidContext, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    BackpressCommandParser parser(context);
    auto json = JsonUtil::ParseJsonString(VALID_BACKPRESS_JSON);
    ASSERT_NE(json, nullptr);

    auto executors = parser.Parse(json);
    EXPECT_EQ(executors.size(), 1);
    EXPECT_NE(executors[0], nullptr);
}

HWTEST_F(BackpressCommandParserParseTest, Parse_MultipleCalls_ReturnsSameResult, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    BackpressCommandParser parser(context);
    auto json = JsonUtil::ParseJsonString(VALID_BACKPRESS_JSON);
    ASSERT_NE(json, nullptr);

    auto executors1 = parser.Parse(json);
    auto executors2 = parser.Parse(json);
    EXPECT_EQ(executors1.size(), 1);
    EXPECT_EQ(executors2.size(), 1);
    EXPECT_EQ(executors1[0]->GetType(), "backpress");
    EXPECT_EQ(executors2[0]->GetType(), "backpress");
}

HWTEST_F(BackpressCommandParserParseTest, Parse_ExecutorDescription, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    BackpressCommandParser parser(context);
    auto json = JsonUtil::ParseJsonString(VALID_BACKPRESS_JSON);
    ASSERT_NE(json, nullptr);

    auto executors = parser.Parse(json);
    EXPECT_EQ(executors.size(), 1);
    auto description = executors[0]->GetDescription();
    EXPECT_FALSE(description.empty());
}

} // namespace OHOS::Ace::NG

namespace OHOS::Ace::NG {
namespace {
enum class LoaderCase { NONE, NO_MODULE, NO_SYMBOL, NO_API, WRONG_VERSION, SUCCESS };
LoaderCase g_loaderCase = LoaderCase::NONE;
ArkUIFullNodeAPI g_api = {};
int32_t g_resolveCount = 0;

ArkUIAnyAPI* ResolveApi(int32_t version)
{
    ++g_resolveCount;
    if (version != ARKUI_NODE_API_VERSION || g_loaderCase == LoaderCase::NO_API) {
        return nullptr;
    }
    return reinterpret_cast<ArkUIAnyAPI*>(&g_api);
}
} // namespace

extern "C" void* RealOpenLibrary(const char* file, int flags) asm("__real_dlopen");
extern "C" void* WrapOpenLibrary(const char* file, int flags) asm("__wrap_dlopen");
extern "C" void* RealFindSymbol(void* module, const char* name) asm("__real_dlsym");
extern "C" void* WrapFindSymbol(void* module, const char* name) asm("__wrap_dlsym");

extern "C" void* WrapOpenLibrary(const char* file, int flags)
{
    if (g_loaderCase != LoaderCase::NONE && file && std::strcmp(file, "libace_compatible.z.so") == 0) {
        return g_loaderCase == LoaderCase::NO_MODULE ? nullptr : &g_api;
    }
    return RealOpenLibrary(file, flags);
}

extern "C" void* WrapFindSymbol(void* module, const char* name)
{
    if (g_loaderCase != LoaderCase::NONE && module == &g_api &&
        std::strcmp(name, "GetArkUIAnyFullNodeAPI") == 0) {
        return g_loaderCase == LoaderCase::NO_SYMBOL ? nullptr : reinterpret_cast<void*>(ResolveApi);
    }
    return RealFindSymbol(module, name);
}

class RelaxedInjectionBoundaryTest : public testing::Test {};

HWTEST_F(RelaxedInjectionBoundaryTest, LoaderValidatesApiAndCachesResolution, TestSize.Level1)
{
    for (auto item : { LoaderCase::NO_MODULE, LoaderCase::NO_SYMBOL, LoaderCase::NO_API,
             LoaderCase::WRONG_VERSION, LoaderCase::SUCCESS }) {
        // Each child starts with an uninitialized production cache; std::exit also flushes LLVM profiles.
        const auto child = fork();
        ASSERT_GE(child, 0);
        if (child == 0) {
            g_loaderCase = item;
            g_api.version = ARKUI_NODE_API_VERSION + (item == LoaderCase::WRONG_VERSION ? 1 : 0);
            auto* expected = item == LoaderCase::SUCCESS ? &g_api : nullptr;
            auto* first = NodeModel::GetFullImplForAnyThread();
            auto* second = NodeModel::GetFullImplForAnyThread();
            auto expectedCount = item == LoaderCase::NO_MODULE || item == LoaderCase::NO_SYMBOL ? 0 : 1;
            std::exit(first == expected && second == expected && g_resolveCount == expectedCount ? 0 : 1);
        }
        int status = 0;
        ASSERT_EQ(waitpid(child, &status, 0), child);
        ASSERT_TRUE(WIFEXITED(status));
        EXPECT_EQ(WEXITSTATUS(status), 0);
    }
}

HWTEST_F(RelaxedInjectionBoundaryTest, BackpressReportsMissingContextAndContent, TestSize.Level1)
{
    BackpressExecutor missingContext { WeakPtr<PipelineContext>() };
    EXPECT_EQ(missingContext.ExecuteStep(), ExecutorResult::FAILED);
    EXPECT_EQ(missingContext.GetFailureState(), ExecutionState::TARGET_NOT_FOUND);
    auto context = AceType::MakeRefPtr<MockPipelineContext>();
    BackpressExecutor missingContent(context);
    EXPECT_EQ(missingContent.ExecuteStep(), ExecutorResult::FAILED);
    EXPECT_EQ(missingContent.GetFailureState(), ExecutionState::TARGET_NOT_FOUND);
}
} // namespace OHOS::Ace::NG
