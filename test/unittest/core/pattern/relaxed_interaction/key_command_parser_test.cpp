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

#include <string>

#include "gtest/gtest.h"

#include "base/json/json_util.h"
#include "core/components_ng/relaxed_interaction/base_executor.h"
#include "core/components_ng/relaxed_interaction/executor_generator.h"
#include "core/components_ng/relaxed_interaction/parsers/key_command_parser.h"
#include "core/event/key_event.h"

using namespace testing::ext;

namespace OHOS::Ace::NG {

namespace {
const std::string VALID_KEY_JSON = R"({
    "type": "key",
    "action_info": {
        "code": 2049
    }
})";

const std::string MISSING_ACTION_INFO_JSON = R"({
    "type": "key"
})";

const std::string MISSING_KEY_CODE_JSON = R"({
    "type": "key",
    "action_info": {}
})";

const std::string INVALID_KEY_CODE_JSON = R"({
    "type": "key",
    "action_info": {
        "code": "not_a_number"
    }
})";

const std::string EMPTY_JSON = R"({})";

class JsonWithoutValue final : public JsonValue {
public:
    explicit JsonWithoutValue(bool nested = false)
        : JsonValue(JsonUtil::ParseJsonString("{}")->ReleaseJsonObject(), true), nested_(nested)
    {}

    std::unique_ptr<JsonValue> GetValue(const std::string&) const override
    {
        return nested_ ? std::make_unique<JsonWithoutValue>() : nullptr;
    }

private:
    bool nested_;
};
}

class KeyCommandParserParseTest : public testing::Test {};

HWTEST_F(KeyCommandParserParseTest, Parse_ValidJson_ReturnsOneExecutor, TestSize.Level1)
{
    KeyCommandParser parser { WeakPtr<PipelineContext>() };
    auto json = JsonUtil::ParseJsonString(VALID_KEY_JSON);
    ASSERT_NE(json, nullptr);
    auto executors = parser.Parse(json);
    ASSERT_EQ(executors.size(), 1UL);
    ASSERT_NE(executors[0], nullptr);
    EXPECT_EQ(executors[0]->GetType(), KEY);
    EXPECT_TRUE(executors[0]->IsSingleStep());
}

HWTEST_F(KeyCommandParserParseTest, Parse_NullJson_ReturnsEmpty, TestSize.Level1)
{
    KeyCommandParser parser { WeakPtr<PipelineContext>() };
    std::unique_ptr<JsonValue> json = nullptr;
    auto executors = parser.Parse(json);
    EXPECT_TRUE(executors.empty());
}

HWTEST_F(KeyCommandParserParseTest, ValidationRejectsNullMemberValues, TestSize.Level1)
{
    std::unique_ptr<JsonValue> missingValue = std::make_unique<JsonWithoutValue>();
    EXPECT_FALSE(ExecutorGenerator::ValidateCommand(missingValue));
    EXPECT_FALSE(KeyCommandParser::Validate(missingValue));
    std::unique_ptr<JsonValue> missingCode = std::make_unique<JsonWithoutValue>(true);
    EXPECT_FALSE(KeyCommandParser::Validate(missingCode));
}

HWTEST_F(KeyCommandParserParseTest, Parse_EmptyJson_ReturnsEmpty, TestSize.Level1)
{
    KeyCommandParser parser { WeakPtr<PipelineContext>() };
    auto json = JsonUtil::ParseJsonString(EMPTY_JSON);
    ASSERT_NE(json, nullptr);
    auto executors = parser.Parse(json);
    EXPECT_TRUE(executors.empty());
}

HWTEST_F(KeyCommandParserParseTest, Parse_MissingActionInfo_ReturnsEmpty, TestSize.Level1)
{
    KeyCommandParser parser { WeakPtr<PipelineContext>() };
    auto json = JsonUtil::ParseJsonString(MISSING_ACTION_INFO_JSON);
    ASSERT_NE(json, nullptr);
    auto executors = parser.Parse(json);
    EXPECT_TRUE(executors.empty());
}

HWTEST_F(KeyCommandParserParseTest, Parse_MissingKeyCode_ReturnsEmpty, TestSize.Level1)
{
    KeyCommandParser parser { WeakPtr<PipelineContext>() };
    auto json = JsonUtil::ParseJsonString(MISSING_KEY_CODE_JSON);
    ASSERT_NE(json, nullptr);
    auto executors = parser.Parse(json);
    EXPECT_TRUE(executors.empty());
}

HWTEST_F(KeyCommandParserParseTest, Parse_InvalidKeyCode_ReturnsEmpty, TestSize.Level1)
{
    KeyCommandParser parser { WeakPtr<PipelineContext>() };
    auto json = JsonUtil::ParseJsonString(INVALID_KEY_CODE_JSON);
    ASSERT_NE(json, nullptr);
    auto executors = parser.Parse(json);
    EXPECT_TRUE(executors.empty());
}

HWTEST_F(KeyCommandParserParseTest, Parse_NonIntegralOrOutOfRangeKeyCode_ReturnsEmpty, TestSize.Level1)
{
    KeyCommandParser parser { WeakPtr<PipelineContext>() };
    for (const auto* value : { "2049.5", "2147483648", "-2147483649", "-1", "1e309" }) {
        auto json = JsonUtil::ParseJsonString(
            std::string(R"({"type":"key","action_info":{"code":)") + value + "}}");
        ASSERT_NE(json, nullptr);
        EXPECT_TRUE(parser.Parse(json).empty()) << value;
    }
}

HWTEST_F(KeyCommandParserParseTest, Parse_RejectsNonObjectAndAcceptsWristTurn, TestSize.Level1)
{
    KeyCommandParser parser { WeakPtr<PipelineContext>() };
    auto array = JsonUtil::ParseJsonString("[]");
    EXPECT_TRUE(parser.Parse(array).empty());
    const auto code = static_cast<int32_t>(KeyCode::KEY_WRIST_TURN);
    auto command = JsonUtil::ParseJsonString(
        std::string(R"({"type":"key","action_info":{"code":)") + std::to_string(code) + "}}");
    EXPECT_TRUE(KeyCommandParser::Validate(command));
    EXPECT_EQ(parser.Parse(command).size(), 1u);
}
} // namespace OHOS::Ace::NG
