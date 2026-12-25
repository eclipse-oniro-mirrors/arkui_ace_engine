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

#include "test/mock/frameworks/base/image/mock_pixel_map.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components_ng/pattern/text/span/mutable_span_string.h"
#include "core/components_ng/pattern/text/span/span_object.h"
#include "core/components_ng/pattern/text/span/span_string.h"
#include "core/components_ng/pattern/text/span_node.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const Dimension TEST_DIMENSION(5.0);

class TestSpanWatcher : public SpanWatcher {
public:
    void UpdateSpanItems(const std::list<RefPtr<NG::SpanItem>>& spanItems) override
    {
        updated_ = true;
    }
    bool updated_ = false;
};
} // namespace

class SpanMutableBatteryTest : public testing::Test {
public:
    void SetUp() override
    {
        MockPipelineContext::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<TextTheme>()));
    }

    void TearDown() override
    {
        MockPipelineContext::TearDown();
    }
};

/**
 * @tc.name: MutableInsertRemoveBattery001
 * @tc.desc: Test MutableSpanString insert/remove/replace branches around special nodes.
 * @tc.type: FUNC
 */
HWTEST_F(SpanMutableBatteryTest, MutableInsertRemoveBattery001, TestSize.Level1)
{
    auto mutableStr = AceType::MakeRefPtr<MutableSpanString>(u"0123456789");
    ImageSpanOptions imgOptions;
    imgOptions.image = "picture.png";
    mutableStr->AddSpan(AceType::MakeRefPtr<ImageSpan>(imgOptions, 3));
    mutableStr->AddSpan(AceType::MakeRefPtr<FontSpan>(Font(), 0, 5));

    mutableStr->InsertString(0, u"ab");
    mutableStr->InsertString(4, u"cd");
    mutableStr->InsertString(3, u"xy");
    mutableStr->InsertString(20, u"ef");
    mutableStr->InsertString(1, u"gh");
    EXPECT_GT(mutableStr->GetLength(), 0);

    mutableStr->RemoveString(2, 3);
    mutableStr->RemoveString(0, 1);
    mutableStr->RemoveString(0, 100);
    EXPECT_GT(mutableStr->GetLength(), 0);

    mutableStr->ReplaceString(1, 2, u"zz");
    mutableStr->ReplaceString(0, 100, u"reset");
    EXPECT_GT(mutableStr->GetLength(), 0);
}

/**
 * @tc.name: MutableSpanStringOpsBattery002
 * @tc.desc: Test span string insert/append/replace, split by newline, watcher and special node checks.
 * @tc.type: FUNC
 */
HWTEST_F(SpanMutableBatteryTest, MutableSpanStringOpsBattery002, TestSize.Level1)
{
    auto mutableStr = AceType::MakeRefPtr<MutableSpanString>(u"0123456789");
    mutableStr->AddSpan(AceType::MakeRefPtr<LineHeightSpan>(TEST_DIMENSION, std::nullopt, 0, 10));
    auto other = AceType::MakeRefPtr<SpanString>(u"abc");
    mutableStr->InsertSpanString(2, other);
    mutableStr->AppendSpanString(other);
    mutableStr->ReplaceSpanString(0, 2, AceType::MakeRefPtr<SpanString>(u"XY"));
    mutableStr->ReplaceSpan(2, 3, AceType::MakeRefPtr<FontSpan>(Font(), 0, 3));
    EXPECT_GT(mutableStr->GetLength(), 0);

    auto watcher = AceType::MakeRefPtr<TestSpanWatcher>();
    mutableStr->SetSpanWatcher(Referenced::WeakClaim(AceType::RawPtr(watcher)));
    mutableStr->NotifySpanWatcher();
    EXPECT_TRUE(watcher->updated_);

    mutableStr->RemoveSpans(0, 2, false);
    mutableStr->RemoveSpans(0, 2, true);
    EXPECT_FALSE(mutableStr->IsSpeicalNode(2, SpanType::Image));

    auto newLineStr = AceType::MakeRefPtr<MutableSpanString>(u"01234\n56789");
    newLineStr->AddSpan(AceType::MakeRefPtr<LineHeightSpan>(TEST_DIMENSION, std::nullopt, 0, 11));
    newLineStr->SplitSpansByNewLine();
    EXPECT_GT(newLineStr->GetLength(), 0);

    auto specialStr = AceType::MakeRefPtr<MutableSpanString>(u"0123456789");
    ImageSpanOptions imgOptions;
    imgOptions.image = "picture.png";
    specialStr->AddSpan(AceType::MakeRefPtr<ImageSpan>(imgOptions, 5));
    EXPECT_TRUE(specialStr->IsSpeicalNode(5, SpanType::Image));
    EXPECT_FALSE(specialStr->IsSpeicalNode(6, SpanType::Image));
    EXPECT_FALSE(specialStr->IsSpeicalNode(2, SpanType::Image));
    EXPECT_FALSE(specialStr->IsSpeicalNode(2, SpanType::CustomSpan));
    specialStr->ClearAllSpans();
}
} // namespace OHOS::Ace::NG
