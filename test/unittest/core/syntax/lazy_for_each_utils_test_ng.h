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

#ifndef FOUNDATION_ACE_TEST_UNITTEST_CORE_SYNTAX_LAZY_FOR_EACH_UTILS_TEST_NG_H
#define FOUNDATION_ACE_TEST_UNITTEST_CORE_SYNTAX_LAZY_FOR_EACH_UTILS_TEST_NG_H

#include "gtest/gtest.h"

#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

namespace OHOS::Ace::NG {

class LazyForEachUtilsTestNg : public testing::Test {
public:
    void SetUp() override;
    void TearDown() override;
};

} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_TEST_UNITTEST_CORE_SYNTAX_LAZY_FOR_EACH_UTILS_TEST_NG_H
