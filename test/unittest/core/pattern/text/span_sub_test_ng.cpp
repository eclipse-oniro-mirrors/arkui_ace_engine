/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#include "test/mock/frameworks/core/components_ng/render/mock_paragraph.h"

#include "core/components_ng/pattern/image/image_model_ng.h"
#include "core/components_ng/pattern/text/span_model_ng.h"
#include "core/components_ng/pattern/text/span/span_object.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {
const InspectorFilter filter;
const std::string CREATE_VALUE = "Hello World";
const std::u16string CREATE_VALUE_W = u"Hello World";
const Dimension FONT_SIZE_VALUE = Dimension(20.1, DimensionUnit::PX);
const std::vector<std::string> FONT_FAMILY_VALUE = { "cursive" };
const Dimension LETTER_SPACING = Dimension(10, DimensionUnit::PX);
const Dimension LINE_HEIGHT_VALUE = Dimension(10, DimensionUnit::PX);
const Ace::FontStyle ITALIC_FONT_STYLE_VALUE = Ace::FontStyle::ITALIC;
} // namespace

class SpanTestNg : public testing::Test {};

class TestNode : public UINode {
    DECLARE_ACE_TYPE(TestNode, UINode);

public:
    static RefPtr<TestNode> CreateTestNode(int32_t nodeId)
    {
        auto spanNode = MakeRefPtr<TestNode>(nodeId);
        return spanNode;
    };

    bool IsAtomicNode() const override
    {
        return true;
    }

    explicit TestNode(int32_t nodeId) : UINode("TestNode", nodeId) {}
    ~TestNode() override = default;
};

/**
 * @tc.name: SpanSetBaselineOffsetTest002
 * @tc.desc: Test baseline offset of span
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;

    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(0.0, DimensionUnit::PX);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(0.0, DimensionUnit::PX));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest003
 * @tc.desc: Test baseline offset of span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(0.0, DimensionUnit::VP);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(0.0, DimensionUnit::VP));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest004
 * @tc.desc: Test baseline offset of span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(0.0, DimensionUnit::FP);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(0.0, DimensionUnit::FP));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest005
 * @tc.desc: Test baseline offset of span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(0.0, DimensionUnit::LPX);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(0.0, DimensionUnit::LPX));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest006
 * @tc.desc: Test baseline offset of span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(0.0, DimensionUnit::AUTO);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(0.0, DimensionUnit::AUTO));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest007
 * @tc.desc: Test baseline offset of span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(10.0, DimensionUnit::PX);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10.0, DimensionUnit::PX));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest008
 * @tc.desc: Test baseline offset of span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(10.0, DimensionUnit::VP);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10.0, DimensionUnit::VP));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest009
 * @tc.desc: Test baseline offset of span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest009, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(10.0, DimensionUnit::FP);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10.0, DimensionUnit::FP));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest010
 * @tc.desc: Test baseline offset of span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest010, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(10.0, DimensionUnit::LPX);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10.0, DimensionUnit::LPX));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest011
 * @tc.desc: Test baseline offset of span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest011, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(10.0, DimensionUnit::AUTO);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10.0, DimensionUnit::AUTO));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest012
 * @tc.desc: Test baseline offset of span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest012, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(-10.0, DimensionUnit::PX);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(-10.0, DimensionUnit::PX));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest013
 * @tc.desc: Test baseline offset of span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest013, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(-10.0, DimensionUnit::VP);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(-10.0, DimensionUnit::VP));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest014
 * @tc.desc: Test baseline offset of span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest014, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(-10.0, DimensionUnit::FP);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(-10.0, DimensionUnit::FP));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest015
 * @tc.desc: Test baseline offset of span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest015, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(-10.0, DimensionUnit::LPX);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(-10.0, DimensionUnit::LPX));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest016
 * @tc.desc: Test baseline offset of span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest016, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(-10.0, DimensionUnit::AUTO);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(-10.0, DimensionUnit::AUTO));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest017
 * @tc.desc: Test baseline offset of span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest017, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(10000.0, DimensionUnit::PX);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10000.0, DimensionUnit::PX));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest018
 * @tc.desc: Test baseline offset of span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest018, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(10000.0, DimensionUnit::VP);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10000.0, DimensionUnit::VP));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest019
 * @tc.desc: Test baseline offset of span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest019, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(10000.0, DimensionUnit::FP);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10000.0, DimensionUnit::FP));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest020
 * @tc.desc: Test baseline offset of span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest020, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(10000.0, DimensionUnit::LPX);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10000.0, DimensionUnit::LPX));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest021
 * @tc.desc: Test baseline offset of span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest021, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(10000.0, DimensionUnit::AUTO);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10000.0, DimensionUnit::AUTO));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest022
 * @tc.desc: Test baseline offset of span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest022, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(10.0, DimensionUnit::PX);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10.0, DimensionUnit::PX));

    /**
     * @tc.steps: step4. test baseline offset
     */
    offset = Dimension(10.0, DimensionUnit::VP);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10.0, DimensionUnit::VP));

    /**
     * @tc.steps: step5. test baseline offset
     */
    offset = Dimension(10.0, DimensionUnit::FP);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10.0, DimensionUnit::FP));

    /**
     * @tc.steps: step6. test baseline offset
     */
    offset = Dimension(10.0, DimensionUnit::LPX);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10.0, DimensionUnit::LPX));

    /**
     * @tc.steps: step7. test baseline offset
     */
    offset = Dimension(10.0, DimensionUnit::AUTO);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10.0, DimensionUnit::AUTO));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest023
 * @tc.desc: Test baseline offset of span and more attribute settings
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest023, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);
    spanModelNG.SetFontSize(FONT_SIZE_VALUE);
    spanModelNG.SetFontWeight(FontWeight::BOLD);
    spanModelNG.SetFontFamily(FONT_FAMILY_VALUE);
    spanModelNG.SetLetterSpacing(LETTER_SPACING);
    spanModelNG.SetLineHeight(LINE_HEIGHT_VALUE);
    spanModelNG.SetItalicFontStyle(ITALIC_FONT_STYLE_VALUE);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(10.0, DimensionUnit::PX);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10.0, DimensionUnit::PX));

    /**
     * @tc.steps: step4. test baseline offset
     */
    offset = Dimension(10.0, DimensionUnit::VP);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10.0, DimensionUnit::VP));

    /**
     * @tc.steps: step5. test baseline offset
     */
    offset = Dimension(10.0, DimensionUnit::FP);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10.0, DimensionUnit::FP));

    /**
     * @tc.steps: step6. test baseline offset
     */
    offset = Dimension(10.0, DimensionUnit::LPX);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10.0, DimensionUnit::LPX));

    /**
     * @tc.steps: step7. test baseline offset
     */
    offset = Dimension(10.0, DimensionUnit::AUTO);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10.0, DimensionUnit::AUTO));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest024
 * @tc.desc: Test baseline offset of span and more attribute settings
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest024, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);
    spanModelNG.SetFontSize(FONT_SIZE_VALUE);
    spanModelNG.SetFontWeight(FontWeight::BOLD);
    spanModelNG.SetFontFamily(FONT_FAMILY_VALUE);
    spanModelNG.SetLetterSpacing(LETTER_SPACING);
    spanModelNG.SetLineHeight(LINE_HEIGHT_VALUE);
    spanModelNG.SetItalicFontStyle(ITALIC_FONT_STYLE_VALUE);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(0.0, DimensionUnit::PX);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(0.0, DimensionUnit::PX));

    /**
     * @tc.steps: step4. test baseline offset
     */
    offset = Dimension(0.0, DimensionUnit::VP);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(0.0, DimensionUnit::VP));

    /**
     * @tc.steps: step5. test baseline offset
     */
    offset = Dimension(0.0, DimensionUnit::FP);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(0.0, DimensionUnit::FP));

    /**
     * @tc.steps: step6. test baseline offset
     */
    offset = Dimension(0.0, DimensionUnit::LPX);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(0.0, DimensionUnit::LPX));

    /**
     * @tc.steps: step7. test baseline offset
     */
    offset = Dimension(0.0, DimensionUnit::AUTO);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(0.0, DimensionUnit::AUTO));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest025
 * @tc.desc: Test baseline offset of span and more attribute settings
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest025, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);
    spanModelNG.SetFontSize(FONT_SIZE_VALUE);
    spanModelNG.SetFontWeight(FontWeight::BOLD);
    spanModelNG.SetFontFamily(FONT_FAMILY_VALUE);
    spanModelNG.SetLetterSpacing(LETTER_SPACING);
    spanModelNG.SetLineHeight(LINE_HEIGHT_VALUE);
    spanModelNG.SetItalicFontStyle(ITALIC_FONT_STYLE_VALUE);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(-10.0, DimensionUnit::PX);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(-10.0, DimensionUnit::PX));

    /**
     * @tc.steps: step4. test baseline offset
     */
    offset = Dimension(-10.0, DimensionUnit::VP);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(-10.0, DimensionUnit::VP));

    /**
     * @tc.steps: step5. test baseline offset
     */
    offset = Dimension(-10.0, DimensionUnit::FP);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(-10.0, DimensionUnit::FP));

    /**
     * @tc.steps: step6. test baseline offset
     */
    offset = Dimension(-10.0, DimensionUnit::LPX);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(-10.0, DimensionUnit::LPX));

    /**
     * @tc.steps: step7. test baseline offset
     */
    offset = Dimension(-10.0, DimensionUnit::AUTO);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(-10.0, DimensionUnit::AUTO));
}

/**
 * @tc.name: SpanSetBaselineOffsetTest026
 * @tc.desc: Test baseline offset of span and more attribute settings
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanSetBaselineOffsetTest026, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create span node
     */
    SpanModelNG spanModelNG;
    spanModelNG.Create(CREATE_VALUE_W);

    /**
     * @tc.steps: step2. get span node
     */
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);
    spanModelNG.SetFontSize(FONT_SIZE_VALUE);
    spanModelNG.SetFontWeight(FontWeight::BOLD);
    spanModelNG.SetFontFamily(FONT_FAMILY_VALUE);
    spanModelNG.SetLetterSpacing(LETTER_SPACING);
    spanModelNG.SetLineHeight(LINE_HEIGHT_VALUE);
    spanModelNG.SetItalicFontStyle(ITALIC_FONT_STYLE_VALUE);

    /**
     * @tc.steps: step3. test baseline offset
     */
    Dimension offset = Dimension(10000.0, DimensionUnit::PX);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10000.0, DimensionUnit::PX));

    /**
     * @tc.steps: step4. test baseline offset
     */
    offset = Dimension(10000.0, DimensionUnit::VP);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10000.0, DimensionUnit::VP));

    /**
     * @tc.steps: step5. test baseline offset
     */
    offset = Dimension(10000.0, DimensionUnit::FP);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10000.0, DimensionUnit::FP));

    /**
     * @tc.steps: step6. test baseline offset
     */
    offset = Dimension(10000.0, DimensionUnit::LPX);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10000.0, DimensionUnit::LPX));

    /**
     * @tc.steps: step7. test baseline offset
     */
    offset = Dimension(10000.0, DimensionUnit::AUTO);
    spanModelNG.SetBaselineOffset(offset);
    EXPECT_EQ(spanNode->GetBaselineOffset(), Dimension(10000.0, DimensionUnit::AUTO));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset002
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset002, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(0.0, DimensionUnit::PX);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(0.0, DimensionUnit::PX));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset003
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset003, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(0.0, DimensionUnit::VP);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(0.0, DimensionUnit::VP));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset004
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset004, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(0.0, DimensionUnit::FP);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(0.0, DimensionUnit::FP));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset005
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset005, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(0.0, DimensionUnit::LPX);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(0.0, DimensionUnit::LPX));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset006
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset006, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(0.0, DimensionUnit::AUTO);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(0.0, DimensionUnit::AUTO));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset007
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset007, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(10.0, DimensionUnit::PX);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10.0, DimensionUnit::PX));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset008
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset008, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(10.0, DimensionUnit::VP);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10.0, DimensionUnit::VP));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset009
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset009, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(10.0, DimensionUnit::FP);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10.0, DimensionUnit::FP));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset010
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset010, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(10.0, DimensionUnit::LPX);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10.0, DimensionUnit::LPX));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset011
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset011, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(10.0, DimensionUnit::AUTO);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10.0, DimensionUnit::AUTO));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset012
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset012, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(-10.0, DimensionUnit::PX);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(-10.0, DimensionUnit::PX));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset013
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset013, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(-10.0, DimensionUnit::VP);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(-10.0, DimensionUnit::VP));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset014
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset014, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(-10.0, DimensionUnit::FP);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(-10.0, DimensionUnit::FP));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset015
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset015, TestSize.Level1)
{
    ImageModelNG imageSpan;
    RefPtr<PixelMap> pixMap = nullptr;
    ImageInfoConfig imageInfoConfig;
    imageInfoConfig.src = std::make_shared<std::string>("");
    imageInfoConfig.bundleName = "";
    imageInfoConfig.moduleName = "";
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(-10.0, DimensionUnit::LPX);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(-10.0, DimensionUnit::LPX));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset016
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset016, TestSize.Level1)
{
    ImageModelNG imageSpan;
    RefPtr<PixelMap> pixMap = nullptr;
    ImageInfoConfig imageInfoConfig;
    imageInfoConfig.src = std::make_shared<std::string>("");
    imageInfoConfig.bundleName = "";
    imageInfoConfig.moduleName = "";
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(-10.0, DimensionUnit::AUTO);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(-10.0, DimensionUnit::AUTO));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset017
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset017, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(10000.0, DimensionUnit::PX);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10000.0, DimensionUnit::PX));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset018
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset018, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(10000.0, DimensionUnit::VP);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10000.0, DimensionUnit::VP));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset019
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset019, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(10000.0, DimensionUnit::FP);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10000.0, DimensionUnit::FP));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset020
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset020, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(10000.0, DimensionUnit::LPX);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10000.0, DimensionUnit::LPX));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset021
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset021, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(10000.0, DimensionUnit::AUTO);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10000.0, DimensionUnit::AUTO));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset022
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset022, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(10000.0, DimensionUnit::PX);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10000.0, DimensionUnit::PX));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset023
 * @tc.desc: Test ImageSpanView set baseline offset
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset023, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    Dimension offset = Dimension(10.0, DimensionUnit::PX);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10.0, DimensionUnit::PX));

    offset = Dimension(10.0, DimensionUnit::VP);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10.0, DimensionUnit::VP));

    offset = Dimension(10.0, DimensionUnit::FP);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10.0, DimensionUnit::FP));

    offset = Dimension(10.0, DimensionUnit::LPX);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10.0, DimensionUnit::LPX));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset024
 * @tc.desc: Test ImageSpanView set baseline offset and more attribute settings
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset024, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    layoutProperty->UpdateImageFit(ImageFit::FILL);
    layoutProperty->UpdateVerticalAlign(VerticalAlign::CENTER);

    Dimension offset = Dimension(10.0, DimensionUnit::PX);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10.0, DimensionUnit::PX));

    offset = Dimension(10.0, DimensionUnit::VP);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10.0, DimensionUnit::VP));

    offset = Dimension(10.0, DimensionUnit::FP);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10.0, DimensionUnit::FP));

    offset = Dimension(10.0, DimensionUnit::LPX);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10.0, DimensionUnit::LPX));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset025
 * @tc.desc: Test ImageSpanView set baseline offset and more attribute settings
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset025, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    layoutProperty->UpdateImageFit(ImageFit::FILL);
    layoutProperty->UpdateVerticalAlign(VerticalAlign::CENTER);

    Dimension offset = Dimension(0.0, DimensionUnit::PX);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(0.0, DimensionUnit::PX));

    offset = Dimension(0.0, DimensionUnit::VP);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(0.0, DimensionUnit::VP));

    offset = Dimension(0.0, DimensionUnit::FP);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(0.0, DimensionUnit::FP));

    offset = Dimension(0.0, DimensionUnit::LPX);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(0.0, DimensionUnit::LPX));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset026
 * @tc.desc: Test ImageSpanView set baseline offset and more attribute settings
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset026, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    layoutProperty->UpdateImageFit(ImageFit::FILL);
    layoutProperty->UpdateVerticalAlign(VerticalAlign::CENTER);

    Dimension offset = Dimension(-10.0, DimensionUnit::PX);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(-10.0, DimensionUnit::PX));

    offset = Dimension(-10.0, DimensionUnit::VP);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(-10.0, DimensionUnit::VP));

    offset = Dimension(-10.0, DimensionUnit::FP);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(-10.0, DimensionUnit::FP));

    offset = Dimension(-10.0, DimensionUnit::LPX);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(-10.0, DimensionUnit::LPX));
}

/**
 * @tc.name: ImageSpanSetBaselineOffset027
 * @tc.desc: Test ImageSpanView set baseline offset and more attribute settings
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, ImageSpanSetBaselineOffset027, TestSize.Level1)
{
    ImageModelNG imageSpan;
    ImageInfoConfig imageInfoConfig;
    RefPtr<PixelMap> pixMap = nullptr;
    imageInfoConfig.pixelMap = pixMap;
    imageSpan.Create(imageInfoConfig);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    layoutProperty->UpdateImageFit(ImageFit::FILL);
    layoutProperty->UpdateVerticalAlign(VerticalAlign::CENTER);

    Dimension offset = Dimension(10000.0, DimensionUnit::PX);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10000.0, DimensionUnit::PX));

    offset = Dimension(10000.0, DimensionUnit::VP);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10000.0, DimensionUnit::VP));

    offset = Dimension(10000.0, DimensionUnit::FP);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10000.0, DimensionUnit::FP));

    offset = Dimension(10000.0, DimensionUnit::LPX);
    layoutProperty->UpdateBaselineOffset(offset);
    EXPECT_TRUE(layoutProperty->HasBaselineOffset());
    EXPECT_EQ(layoutProperty->GetBaselineOffset(), Dimension(10000.0, DimensionUnit::LPX));
}

// ===================== round5 G4: span_object.cpp ToString/equality/subspan/mutate batteries =====================
/**
 * @tc.name: SpanObjectToStringBattery001
 * @tc.desc: Cover FontSpan/LineSpacingSpan/DecorationSpan ToString optional-field sweep arms.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanObjectToStringBattery001, TestSize.Level1)
{
    // ===== 靶点 span_object.cpp:236-278 FontSpan::ToString 全字段 =====
    Font font;
    font.fontColor = Color::FromRGB(11, 22, 33);
    font.fontFamiliesNG = std::vector<std::string> { "cursive" };
    font.fontSize = Dimension(20.0, DimensionUnit::FP);
    font.fontStyle = Ace::FontStyle::ITALIC;
    font.fontWeight = FontWeight::W700;
    font.strokeWidth = Dimension(1.0, DimensionUnit::VP);
    font.strokeColor = Color::FromRGB(1, 2, 3);
    font.superscript = SuperscriptStyle::SUPERSCRIPT;
    font.variableFontWeight = 400;
    font.enableVariableFontWeight = true;
    font.enableDeviceFontWeightCategory = false;
    font.strokeJoinStyle = StrokeJoinStyle::ROUND_JOIN;
    FontVariation variation;
    variation.axis = "wght";
    variation.value = 300.0f;
    variation.isNormalized = true;
    font.fontVariations = FONT_VARIATIONS_LIST { variation };
    auto fullSpan = AceType::MakeRefPtr<FontSpan>(font, 0, 5);
    std::string fullText = fullSpan->ToString();
    EXPECT_NE(fullText.find("FontColor"), std::string::npos);
    EXPECT_NE(fullText.find("cursive"), std::string::npos);
    EXPECT_NE(fullText.find("wght"), std::string::npos);
    // ===== 靶点 span_object.cpp:236-278 FontSpan::ToString 缺省字段 =====
    auto bareSpan = AceType::MakeRefPtr<FontSpan>(Font(), 0, 5);
    EXPECT_EQ(bareSpan->ToString(), "FontSpan [0:5]");
    // ===== 靶点 span_object.cpp:284/286 FontVariationsToString =====
    FontVariation noNormalized;
    noNormalized.axis = "ital";
    noNormalized.value = 1.0f;
    Font noNormFont = font;
    noNormFont.fontVariations = FONT_VARIATIONS_LIST { noNormalized };
    auto noNormSpan = AceType::MakeRefPtr<FontSpan>(noNormFont, 0, 5);
    EXPECT_NE(noNormSpan->ToString().find("ital"), std::string::npos);
    // ===== 靶点 span_object.cpp:1434/1438 LineSpacingSpan::ToString =====
    LineSpacingOptions spacingOptions;
    spacingOptions.onlyBetweenLines = true;
    auto spacingSpan = AceType::MakeRefPtr<LineSpacingSpan>(Dimension(10.0, DimensionUnit::PX), spacingOptions, 0, 5);
    EXPECT_NE(spacingSpan->ToString().find("onlyBetweenLines:true"), std::string::npos);
    auto noOptionSpan = AceType::MakeRefPtr<LineSpacingSpan>(Dimension(10.0, DimensionUnit::PX), std::nullopt, 0, 5);
    EXPECT_NE(noOptionSpan->ToString().find("onlyBetweenLines:false"), std::string::npos);
    // ===== 靶点 span_object.cpp:500-504 DecorationSpan::ToString =====
    auto decorationSpan = AceType::MakeRefPtr<DecorationSpan>(std::vector<TextDecoration> { TextDecoration::UNDERLINE },
        Color::RED, TextDecorationStyle::SOLID, std::nullopt, 0, 5, nullptr);
    EXPECT_NE(decorationSpan->ToString().find("type"), std::string::npos);
    auto bareDecoration = AceType::MakeRefPtr<DecorationSpan>(std::vector<TextDecoration> { TextDecoration::NONE },
        std::nullopt, std::nullopt, std::nullopt, 0, 5, nullptr);
    EXPECT_NE(bareDecoration->ToString().find("None"), std::string::npos);
}

/**
 * @tc.name: SpanObjectEqualityBattery001
 * @tc.desc: Cover LineSpacingSpan/GestureSpan/NapiGestureSpan/NapiParagraphStyleSpan IsAttributesEqual arms.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanObjectEqualityBattery001, TestSize.Level1)
{
    auto fontAsOther = AceType::MakeRefPtr<FontSpan>(Font(), 0, 5);
    // ===== 靶点 span_object.cpp:1443/1448 LineSpacingSpan::IsAttributesEqual =====
    LineSpacingOptions options;
    options.onlyBetweenLines = true;
    auto spacingA = AceType::MakeRefPtr<LineSpacingSpan>(Dimension(10.0, DimensionUnit::PX), options, 0, 5);
    auto spacingB = AceType::MakeRefPtr<LineSpacingSpan>(Dimension(10.0, DimensionUnit::PX), options, 6, 10);
    auto spacingOther = AceType::MakeRefPtr<LineSpacingSpan>(Dimension(20.0, DimensionUnit::PX), std::nullopt, 0, 5);
    EXPECT_TRUE(spacingA->IsAttributesEqual(spacingB));
    EXPECT_FALSE(spacingA->IsAttributesEqual(spacingOther));
    EXPECT_FALSE(spacingA->IsAttributesEqual(fontAsOther));
    // ===== 靶点 span_object.cpp:697 GestureSpan::IsAttributesEqual =====
    auto gesture = AceType::MakeRefPtr<GestureSpan>(GestureStyle(), 0, 10);
    auto gestureSub = gesture->GetSubSpan(0, 3);
    auto gestureOther = AceType::MakeRefPtr<GestureSpan>(GestureStyle(), 6, 10);
    EXPECT_TRUE(gesture->IsAttributesEqual(gestureSub));
    EXPECT_FALSE(gesture->IsAttributesEqual(gestureOther));
    EXPECT_FALSE(gesture->IsAttributesEqual(fontAsOther));
    // ===== 靶点 span_object.cpp:764-768 NapiGestureSpan::IsAttributesEqual =====
    auto napiA = AceType::MakeRefPtr<NapiGestureSpan>(GestureStyle(), 0, 10);
    napiA->onNapiClick_ = reinterpret_cast<void*>(1);
    auto napiSub = napiA->GetSubSpan(0, 3);
    auto napiOther = AceType::MakeRefPtr<NapiGestureSpan>(GestureStyle(), 6, 10);
    napiOther->onNapiLongPress_ = reinterpret_cast<void*>(2);
    EXPECT_TRUE(napiA->IsAttributesEqual(napiSub));
    EXPECT_FALSE(napiA->IsAttributesEqual(napiOther));
    EXPECT_FALSE(napiA->IsAttributesEqual(fontAsOther));
    // ===== 靶点 span_object.cpp:1250/1253 NapiParagraphStyleSpan::IsAttributesEqual =====
    auto paraA = AceType::MakeRefPtr<NapiParagraphStyleSpan>(SpanParagraphStyle(), 0, 10);
    auto paraB = AceType::MakeRefPtr<NapiParagraphStyleSpan>(SpanParagraphStyle(), 6, 10);
    auto paraOther = AceType::MakeRefPtr<NapiParagraphStyleSpan>(SpanParagraphStyle(), 6, 10);
    paraOther->onNapiDrawLeadingMargin_ = reinterpret_cast<void*>(3);
    EXPECT_TRUE(paraA->IsAttributesEqual(paraB));
    EXPECT_FALSE(paraA->IsAttributesEqual(paraOther));
    EXPECT_FALSE(paraA->IsAttributesEqual(fontAsOther));
}

/**
 * @tc.name: SpanObjectSubSpanBattery001
 * @tc.desc: Cover GetSubSpan of Gesture/NapiGesture/NapiCustom/NapiParagraphStyle spans and SetPixelMap.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanObjectSubSpanBattery001, TestSize.Level1)
{
    // ===== 靶点 span_object.cpp:683/689 GestureSpan::GetSubSpan =====
    auto gesture = AceType::MakeRefPtr<GestureSpan>(GestureStyle(), 0, 10);
    auto gestureSub = AceType::DynamicCast<GestureSpan>(gesture->GetSubSpan(2, 6));
    ASSERT_NE(gestureSub, nullptr);
    EXPECT_EQ(gestureSub->GetStartIndex(), 2);
    gesture->GetSubSpan(6, 8);
    // ===== 靶点 span_object.cpp:750-759 NapiGestureSpan::GetSubSpan =====
    auto napi = AceType::MakeRefPtr<NapiGestureSpan>(GestureStyle(), 0, 10);
    auto napiSub = AceType::DynamicCast<NapiGestureSpan>(napi->GetSubSpan(2, 6));
    ASSERT_NE(napiSub, nullptr);
    EXPECT_EQ(napiSub->GetStartIndex(), 2);
    napi->GetSubSpan(6, 8);
    // ===== 靶点 span_object.cpp:1054-1064 NapiCustomSpan::GetSubSpan =====
    auto custom = AceType::MakeRefPtr<NapiCustomSpan>(std::nullopt, std::nullopt, 0, 10);
    EXPECT_EQ(custom->GetSubSpan(2, 6), nullptr);
    auto customSub = AceType::DynamicCast<NapiCustomSpan>(custom->GetSubSpan(2, 3));
    ASSERT_NE(customSub, nullptr);
    EXPECT_EQ(customSub->GetStartIndex(), 2);
    // ===== 靶点 span_object.cpp:1224 ParagraphStyleSpan::SetPixelMap =====
    auto noMargin = AceType::MakeRefPtr<ParagraphStyleSpan>(SpanParagraphStyle(), 0, 10);
    noMargin->SetPixelMap(nullptr);
    SpanParagraphStyle paraWithMargin;
    paraWithMargin.leadingMargin = LeadingMargin();
    auto withMargin = AceType::MakeRefPtr<ParagraphStyleSpan>(paraWithMargin, 0, 10);
    withMargin->SetPixelMap(nullptr);
    EXPECT_FALSE(withMargin->GetParagraphStyle().leadingMargin->pixmap);
    // ===== 靶点 span_object.cpp:1240/1245 NapiParagraphStyleSpan::GetSubSpan =====
    auto para = AceType::MakeRefPtr<NapiParagraphStyleSpan>(SpanParagraphStyle(), 0, 10);
    auto paraSub = AceType::DynamicCast<NapiParagraphStyleSpan>(para->GetSubSpan(2, 6));
    ASSERT_NE(paraSub, nullptr);
    EXPECT_EQ(paraSub->GetStartIndex(), 2);
}

/**
 * @tc.name: SpanObjectMutateBattery001
 * @tc.desc: Cover DecorationSpan add/remove decoration type and TextShadowSpan remove span style arms.
 * @tc.type: FUNC
 */
HWTEST_F(SpanTestNg, SpanObjectMutateBattery001, TestSize.Level1)
{
    // ===== 靶点 span_object.cpp:359/363 DecorationSpan::AddTextDecorationType =====
    auto decoration = AceType::MakeRefPtr<DecorationSpan>(std::vector<TextDecoration> { TextDecoration::NONE },
        std::nullopt, std::nullopt, std::nullopt, 0, 5, nullptr);
    decoration->AddTextDecorationType(TextDecoration::UNDERLINE);
    EXPECT_EQ(decoration->GetTextDecorationTypes().size(), 1u);
    EXPECT_EQ(decoration->GetTextDecorationTypes()[0], TextDecoration::UNDERLINE);
    decoration->AddTextDecorationType(TextDecoration::OVERLINE);
    EXPECT_EQ(decoration->GetTextDecorationTypes().size(), 2u);
    decoration->AddTextDecorationType(TextDecoration::UNDERLINE);
    decoration->AddTextDecorationType(TextDecoration::NONE);
    EXPECT_EQ(decoration->GetTextDecorationTypes().size(), 2u);
    // ===== 靶点 span_object.cpp:348/352 DecorationSpan::RemoveTextDecorationType =====
    decoration->RemoveTextDecorationType(TextDecoration::LINE_THROUGH);
    EXPECT_EQ(decoration->GetTextDecorationTypes().size(), 2u);
    decoration->RemoveTextDecorationType(TextDecoration::UNDERLINE);
    EXPECT_EQ(decoration->GetTextDecorationTypes().size(), 1u);
    EXPECT_EQ(decoration->GetTextDecorationTypes()[0], TextDecoration::OVERLINE);
    // ===== 靶点 span_object.cpp:840-850 TextShadowSpan::RemoveSpanStyle =====
    auto shadowSpan = AceType::MakeRefPtr<TextShadowSpan>(std::vector<Shadow> { Shadow() }, 0, 5);
    auto spanItem = AceType::MakeRefPtr<SpanItem>();
    spanItem->fontStyle->UpdateTextShadow(std::vector<Shadow> { Shadow() });
    shadowSpan->ApplyToSpanItem(spanItem, SpanOperation::REMOVE);
    EXPECT_FALSE(spanItem->fontStyle->GetTextShadow().has_value());
    auto noShadowItem = AceType::MakeRefPtr<SpanItem>();
    shadowSpan->ApplyToSpanItem(noShadowItem, SpanOperation::REMOVE);
    auto noStyleItem = AceType::MakeRefPtr<SpanItem>();
    noStyleItem->fontStyle = nullptr;
    shadowSpan->ApplyToSpanItem(noStyleItem, SpanOperation::REMOVE);
    shadowSpan->ApplyToSpanItem(nullptr, SpanOperation::REMOVE);
}

} // namespace OHOS::Ace::NG
