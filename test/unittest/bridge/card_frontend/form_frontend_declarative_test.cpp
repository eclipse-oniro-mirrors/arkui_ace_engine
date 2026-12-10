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

#include "frameworks/bridge/card_frontend/form_frontend_declarative.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace {
class FormFrontendDeclarativeTest : public testing::Test {
public:
    static void SetUpTestSuite() {}
    static void TearDownTestSuite() {}
    void SetUp() override {}
    void TearDown() override {}

    static constexpr const char* fileTypeBin = ".abc";
};

/**
 * @tc.name: GetFormSrcPathNormalizedPrefix001
 * @tc.desc: Test GetFormSrcPath returns the uri unchanged when it starts with "@normalized:N".
 * @tc.type: FUNC
 */
HWTEST_F(FormFrontendDeclarativeTest, GetFormSrcPathNormalizedPrefix001, TestSize.Level1)
{
    FormFrontendDeclarative frontend;
    std::string uri = "@normalized:N&&&formhar/src/main/ets/widget/WidgetCard&";

    std::string result = frontend.GetFormSrcPath(uri, fileTypeBin);

    EXPECT_EQ(result, uri);
}

/**
 * @tc.name: GetFormSrcPathNormalizedPrefixWithEts002
 * @tc.desc: Test GetFormSrcPath keeps the ".ets" suffix when the normalized prefix matches, because the
 *           normalized branch returns before the ".ets" stripping branch.
 * @tc.type: FUNC
 */
HWTEST_F(FormFrontendDeclarativeTest, GetFormSrcPathNormalizedPrefixWithEts002, TestSize.Level1)
{
    FormFrontendDeclarative frontend;
    std::string uri = "@normalized:N&&&formhar/src/main/ets/widget/WidgetCard.ets";

    std::string result = frontend.GetFormSrcPath(uri, fileTypeBin);

    EXPECT_EQ(result, uri);
}

/**
 * @tc.name: GetFormSrcPathRelativeEtsWithoutPrefix003
 * @tc.desc: Test GetFormSrcPath returns empty for a relative ".ets" path that has neither "/" nor "./" prefix,
 *           because the ".ets" suffix is stripped and no prefix branch matches.
 * @tc.type: FUNC
 */
HWTEST_F(FormFrontendDeclarativeTest, GetFormSrcPathRelativeEtsWithoutPrefix003, TestSize.Level1)
{
    FormFrontendDeclarative frontend;

    std::string result = frontend.GetFormSrcPath("ets/widgetability/WidgetCard.ets", fileTypeBin);

    EXPECT_EQ(result, "");
}

/**
 * @tc.name: GetFormSrcPathSlashPrefix004
 * @tc.desc: Test GetFormSrcPath removes the leading "/" and appends ".abc".
 * @tc.type: FUNC
 */
HWTEST_F(FormFrontendDeclarativeTest, GetFormSrcPathSlashPrefix004, TestSize.Level1)
{
    FormFrontendDeclarative frontend;

    std::string result = frontend.GetFormSrcPath("/pages/Index", fileTypeBin);

    EXPECT_EQ(result, "pages/Index.abc");
}

/**
 * @tc.name: GetFormSrcPathSlashPrefixWithEts005
 * @tc.desc: Test GetFormSrcPath strips ".ets" first, then removes the leading "/" and appends ".abc".
 * @tc.type: FUNC
 */
HWTEST_F(FormFrontendDeclarativeTest, GetFormSrcPathSlashPrefixWithEts005, TestSize.Level1)
{
    FormFrontendDeclarative frontend;

    std::string result = frontend.GetFormSrcPath("/pages/Index.ets", fileTypeBin);

    EXPECT_EQ(result, "pages/Index.abc");
}

/**
 * @tc.name: GetFormSrcPathDotSlashPrefix006
 * @tc.desc: Test GetFormSrcPath removes the leading "./" and appends ".abc".
 * @tc.type: FUNC
 */
HWTEST_F(FormFrontendDeclarativeTest, GetFormSrcPathDotSlashPrefix006, TestSize.Level1)
{
    FormFrontendDeclarative frontend;

    std::string result = frontend.GetFormSrcPath("./pages/Index", fileTypeBin);

    EXPECT_EQ(result, "pages/Index.abc");
}

/**
 * @tc.name: GetFormSrcPathDotSlashPrefixWithEts007
 * @tc.desc: Test GetFormSrcPath strips ".ets" first, then removes the leading "./" and appends ".abc".
 * @tc.type: FUNC
 */
HWTEST_F(FormFrontendDeclarativeTest, GetFormSrcPathDotSlashPrefixWithEts007, TestSize.Level1)
{
    FormFrontendDeclarative frontend;

    std::string result = frontend.GetFormSrcPath("./pages/Index.ets", fileTypeBin);

    EXPECT_EQ(result, "pages/Index.abc");
}

/**
 * @tc.name: GetFormSrcPathEmptyUri008
 * @tc.desc: Test GetFormSrcPath returns empty for an empty uri.
 * @tc.type: FUNC
 */
HWTEST_F(FormFrontendDeclarativeTest, GetFormSrcPathEmptyUri008, TestSize.Level1)
{
    FormFrontendDeclarative frontend;

    std::string result = frontend.GetFormSrcPath("", fileTypeBin);

    EXPECT_EQ(result, "");
}

/**
 * @tc.name: GetFormSrcPathShortUri009
 * @tc.desc: Test GetFormSrcPath handles 1 to 3 character uris without underflow and returns empty.
 * @tc.type: FUNC
 */
HWTEST_F(FormFrontendDeclarativeTest, GetFormSrcPathShortUri009, TestSize.Level1)
{
    FormFrontendDeclarative frontend;

    EXPECT_EQ(frontend.GetFormSrcPath("a", fileTypeBin), "");
    EXPECT_EQ(frontend.GetFormSrcPath("ab", fileTypeBin), "");
    EXPECT_EQ(frontend.GetFormSrcPath("abc", fileTypeBin), "");
}

/**
 * @tc.name: GetFormSrcPathNormalizedYVariant010
 * @tc.desc: Test GetFormSrcPath returns empty for the "@normalized:Y" variant, which does not match the
 *           "@normalized:N" prefix and whose remaining branches do not match either.
 * @tc.type: FUNC
 */
HWTEST_F(FormFrontendDeclarativeTest, GetFormSrcPathNormalizedYVariant010, TestSize.Level1)
{
    FormFrontendDeclarative frontend;
    std::string uri = "@normalized:Y&&&formhar/src/main/ets/widget/WidgetCard&";

    std::string result = frontend.GetFormSrcPath(uri, fileTypeBin);

    EXPECT_EQ(result, "");
}
} // namespace OHOS::Ace
