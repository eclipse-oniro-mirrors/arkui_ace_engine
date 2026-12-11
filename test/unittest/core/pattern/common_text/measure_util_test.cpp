/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 */
#include "gtest/gtest.h"

#define private public
#define protected public
#include "base/utils/system_properties.h"
#undef private
#undef protected

#include "base/geometry/size.h"
#include "frameworks/base/utils/measure_util.h"
#include "core/components/common/properties/text_style.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::Ace;

namespace OHOS::Ace {
namespace {

class MeasureUtilTest : public testing::Test {
public:
    MeasureUtilTest() = default;
    ~MeasureUtilTest() override = default;
    void SetUp() override
    {
        originRosenEnabled_ = SystemProperties::rosenBackendEnabled_;
        SystemProperties::rosenBackendEnabled_ = false;
    }
    void TearDown() override
    {
        SystemProperties::rosenBackendEnabled_ = originRosenEnabled_;
    }

private:
    bool originRosenEnabled_ = true;
};

/**
 * @tc.name: MeasureUtilMeasureTextRosenDisabled001
 * @tc.desc: MeasureText with rosen backend disabled returns 0.0 and MeasureContext defaults are stable.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilTest, MeasureUtilMeasureTextRosenDisabled001, TestSize.Level1)
{
    MeasureContext context;
    EXPECT_EQ(context.textContent, "");
    EXPECT_EQ(context.fontWeight, "");
    EXPECT_EQ(context.fontFamily, "");
    EXPECT_FALSE(context.isFontSizeUseDefaultUnit);
    EXPECT_FALSE(context.isReturnActualWidth);
    EXPECT_FALSE(context.fontSize.has_value());
    EXPECT_FALSE(context.lineHeight.has_value());
    EXPECT_FALSE(context.constraintWidth.has_value());
    EXPECT_EQ(context.maxlines, 0);
    EXPECT_EQ(context.textAlign, TextAlign::START);
    EXPECT_EQ(context.fontStyle, FontStyle::NORMAL);
    context.textContent = "hello";
    context.fontWeight = "bold";
    EXPECT_EQ(MeasureUtil::MeasureText(context), 0.0);
}

/**
 * @tc.name: MeasureUtilMeasureTextSizeRosenDisabled001
 * @tc.desc: MeasureTextSize with rosen backend disabled returns zero size.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilTest, MeasureUtilMeasureTextSizeRosenDisabled001, TestSize.Level1)
{
    MeasureContext context;
    context.textContent = "hello world";
    context.fontWeight = "normal";
    context.maxlines = 1;
    context.textOverlayFlow = TextOverflow::ELLIPSIS;
    context.textCase = TextCase::UPPERCASE;
    context.wordBreak = WordBreak::BREAK_ALL;
    Size size = MeasureUtil::MeasureTextSize(context);
    EXPECT_EQ(size.Width(), 0.0);
    EXPECT_EQ(size.Height(), 0.0);
}

/**
 * @tc.name: MeasureUtilMeasureTextRosenEnabled001
 * @tc.desc: MeasureText with rosen backend enabled walks MeasureTextInner and returns mock actual width.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilTest, MeasureUtilMeasureTextRosenEnabled001, TestSize.Level1)
{
    SystemProperties::rosenBackendEnabled_ = true;
    MeasureContext context;
    context.textContent = "hello rosen";
    context.fontWeight = "bold";
    context.fontFamily = "sans-serif";
    context.fontSize = Dimension(16.0, DimensionUnit::PX);
    context.letterSpacing = Dimension(1.0, DimensionUnit::PX);
    EXPECT_EQ(MeasureUtil::MeasureText(context), 100.0);
}

/**
 * @tc.name: MeasureUtilMeasureTextNoLetterSpacing001
 * @tc.desc: MeasureText with letter spacing unset skips letterSpacing conversion in MeasureTextInner.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilTest, MeasureUtilMeasureTextNoLetterSpacing001, TestSize.Level1)
{
    SystemProperties::rosenBackendEnabled_ = true;
    MeasureContext context;
    context.textContent = "abc";
    context.fontWeight = "normal";
    context.fontSize = Dimension(14.0, DimensionUnit::PX);
    EXPECT_EQ(MeasureUtil::MeasureText(context), 100.0);
}

/**
 * @tc.name: MeasureUtilMeasureTextSizeRosenEnabled001
 * @tc.desc: MeasureTextSize with rosen backend enabled returns mock typography width and height.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilTest, MeasureUtilMeasureTextSizeRosenEnabled001, TestSize.Level1)
{
    SystemProperties::rosenBackendEnabled_ = true;
    MeasureContext context;
    context.textContent = "hello rosen";
    context.fontWeight = "normal";
    context.maxlines = 1;
    context.fontSize = Dimension(16.0, DimensionUnit::PX);
    context.letterSpacing = Dimension(1.0, DimensionUnit::PX);
    context.textOverlayFlow = TextOverflow::ELLIPSIS;
    context.textCase = TextCase::UPPERCASE;
    context.wordBreak = WordBreak::BREAK_ALL;
    Size size = MeasureUtil::MeasureTextSize(context);
    EXPECT_EQ(size.Width(), 100.0);
    EXPECT_EQ(size.Height(), 50.0);
}

/**
 * @tc.name: MeasureUtilMeasureTextSizeLineHeight001
 * @tc.desc: MeasureTextSize with px/percent lineHeight variants covers lineHeight conversion branches.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilTest, MeasureUtilMeasureTextSizeLineHeight001, TestSize.Level1)
{
    SystemProperties::rosenBackendEnabled_ = true;
    NG::MockPipelineContext::SetUp();
    MockContainer::SetUp(NG::MockPipelineContext::pipeline_);
    auto px = [](double value) { return Dimension(value, DimensionUnit::PX); };
    auto measure = [&px](std::optional<Dimension> fontSize, std::optional<Dimension> lineHeight) {
        MeasureContext context;
        context.textContent = "line height";
        context.fontWeight = "normal";
        if (fontSize.has_value()) {
            context.fontSize = fontSize.value();
        }
        if (lineHeight.has_value()) {
            context.lineHeight = lineHeight.value();
        }
        return MeasureUtil::MeasureTextSize(context);
    };
    Size size = measure(px(16.0), px(16.0));
    EXPECT_EQ(size.Width(), 100.0);
    EXPECT_EQ(size.Height(), 50.0);
    size = measure(px(16.0), px(32.0));
    EXPECT_EQ(size.Height(), 50.0);
    size = measure(px(16.0), px(0.0));
    EXPECT_EQ(size.Height(), 50.0);
    size = measure(px(16.0), px(-5.0));
    EXPECT_EQ(size.Height(), 50.0);
    size = measure(px(0.0), px(8.0));
    EXPECT_EQ(size.Height(), 50.0);
    size = measure(px(16.0), Dimension(2.0, DimensionUnit::PERCENT));
    EXPECT_EQ(size.Height(), 50.0);
    NG::MockPipelineContext::pipeline_->SetMinPlatformVersion(6);
    size = measure(px(16.0), px(16.0));
    EXPECT_EQ(size.Height(), 50.0);
    MockContainer::TearDown();
    NG::MockPipelineContext::TearDown();
}

/**
 * @tc.name: MeasureUtilMeasureTextSizeIndent001
 * @tc.desc: MeasureTextSize indent/baseline/constraint combos cover indent and paragraph layout branches.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilTest, MeasureUtilMeasureTextSizeIndent001, TestSize.Level1)
{
    SystemProperties::rosenBackendEnabled_ = true;
    NG::MockPipelineContext::SetUp();
    MockContainer::SetUp(NG::MockPipelineContext::pipeline_);
    bool originDebug = SystemProperties::debugEnabled_;
    SystemProperties::debugEnabled_ = true;
    MeasureContext context;
    context.textContent = "indent";
    context.fontWeight = "normal";
    context.fontSize = Dimension(16.0, DimensionUnit::PX);
    context.textIndent = Dimension(10.0, DimensionUnit::PX);
    context.constraintWidth = Dimension(100.0, DimensionUnit::PX);
    context.baselineOffset = Dimension(5.0, DimensionUnit::PX);
    context.isReturnActualWidth = true;
    Size size = MeasureUtil::MeasureTextSize(context);
    EXPECT_EQ(size.Width(), 100.0);
    EXPECT_EQ(size.Height(), 55.0);
    context.textIndent = Dimension(0.5, DimensionUnit::PERCENT);
    context.constraintWidth = Dimension(200.0, DimensionUnit::PX);
    context.baselineOffset = std::nullopt;
    size = MeasureUtil::MeasureTextSize(context);
    EXPECT_EQ(size.Width(), 200.0);
    context.constraintWidth = std::nullopt;
    size = MeasureUtil::MeasureTextSize(context);
    EXPECT_EQ(size.Width(), 100.0);
    context.textIndent = Dimension(-10.0, DimensionUnit::PX);
    size = MeasureUtil::MeasureTextSize(context);
    context.textIndent = std::nullopt;
    context.textContent = "measure text";
    context.fontWeight = "bold";
    context.letterSpacing = Dimension(1.0, DimensionUnit::PX);
    EXPECT_EQ(MeasureUtil::MeasureText(context), 100.0);
    TextStyle textStyle;
    textStyle.SetFontSize(Dimension(16.0, DimensionUnit::PX));
    size = MeasureUtil::MeasureTextSizeWithFontFamily(textStyle, "family");
    EXPECT_EQ(size.Width(), 100.0);
    SystemProperties::debugEnabled_ = originDebug;
    MockContainer::TearDown();
    NG::MockPipelineContext::TearDown();
}

/**
 * @tc.name: MeasureUtilMeasureTextSizeNoPipeline001
 * @tc.desc: Measure without pipeline/fontSize covers fallback, null indent and font family branches.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilTest, MeasureUtilMeasureTextSizeNoPipeline001, TestSize.Level1)
{
    SystemProperties::rosenBackendEnabled_ = true;
    MeasureContext context;
    context.textContent = "no pipeline";
    context.fontWeight = "normal";
    Size size = MeasureUtil::MeasureTextSize(context);
    EXPECT_EQ(size.Width(), 100.0);
    EXPECT_EQ(size.Height(), 50.0);
    context.fontSize = Dimension(16.0, DimensionUnit::PX);
    context.lineHeight = Dimension(16.0, DimensionUnit::PX);
    size = MeasureUtil::MeasureTextSize(context);
    EXPECT_EQ(size.Height(), 50.0);
    context.lineHeight = std::nullopt;
    context.textIndent = Dimension(10.0, DimensionUnit::PX);
    size = MeasureUtil::MeasureTextSize(context);
    EXPECT_EQ(size.Width(), 100.0);
    context.textIndent = std::nullopt;
    context.fontSize = std::nullopt;
    EXPECT_EQ(MeasureUtil::MeasureText(context), 0.0);
    TextStyle familyStyle;
    familyStyle.SetFontSize(Dimension(16.0, DimensionUnit::PX));
    familyStyle.SetFontFamilies({ "serif", "monospace" });
    size = MeasureUtil::MeasureTextSizeWithFontFamily(familyStyle, "families");
    EXPECT_EQ(size.Width(), 100.0);
    TextStyle plainStyle;
    plainStyle.SetFontSize(Dimension(16.0, DimensionUnit::PX));
    size = MeasureUtil::MeasureTextSize(plainStyle, "no family");
    EXPECT_EQ(size.Width(), 100.0);
}
} // namespace
} // namespace OHOS::Ace
