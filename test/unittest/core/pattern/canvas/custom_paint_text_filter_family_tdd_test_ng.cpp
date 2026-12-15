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

#ifndef ACE_HOST_PRODUCT
// Keep the private/protected access hack for device builds; host builds use -fno-access-control instead.
#define private public
#define protected public
#endif
#include <cfloat>
#include <memory>
#include <optional>
#include <vector>

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"
#include "test/mock/frameworks/core/rosen/testing_typography.h"

#include "base/geometry/size.h"
#include "base/memory/ace_type.h"
#include "core/components/common/properties/color.h"
#include "core/components/common/properties/gradient.h"
#include "core/components_ng/pattern/canvas/canvas_paint_method.h"
#include "core/components_ng/pattern/canvas/custom_paint_paint_method.h"
#include "core/components_ng/render/drawing.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr double TEXT_X = 1.0;
constexpr double TEXT_Y = 2.0;
constexpr double TEXT_BASELINE_Y = 2.0;
constexpr float TEXT_WIDTH = 200.0f;
constexpr double MAX_WIDTH_HALF = 50.0;
constexpr double INTRINSIC_WIDTH = 100.0;
constexpr double SHADOW_INTRINSIC_WIDTH = 50.0;
constexpr double SHADOW_OFFSET_X = 5.0;
constexpr double TEXT_SCALE = 0.5;
constexpr double SCALED_DX = 2.0;
constexpr double SHADOW_PAINT_X = 12.0;
constexpr double SHADOW_PAINT_X_FLAT = 6.0;
constexpr double MAX_WIDTH_ZERO = 0.0;
constexpr int32_t API_VERSION_NINE = 9;
constexpr int32_t API_VERSION_TEN = 10;
constexpr int32_t API_VERSION_THIRTEEN = 13;
constexpr double BLUR_PX_VALUE = 10.0;
constexpr double DENSITY_FOR_TEST = 2.0;
constexpr uint32_t HIGH_SAVE_COUNT = 2;

// Restores the MockContainer api target version on scope exit (apiVersion_ is a construction
// snapshot and relies on Container version gates).
class ApiVersionGuard {
public:
    explicit ApiVersionGuard(int32_t targetVersion) : backup_(MockContainer::Current()->GetApiTargetVersion())
    {
        MockContainer::Current()->SetApiTargetVersion(targetVersion);
    }
    ~ApiVersionGuard()
    {
        MockContainer::Current()->SetApiTargetVersion(backup_);
    }
    ApiVersionGuard(const ApiVersionGuard&) = delete;
    ApiVersionGuard& operator=(const ApiVersionGuard&) = delete;

private:
    int32_t backup_ = 0;
};

// Records Layout, Paint and intrinsic width so PaintText coordinates are observable in-test.
class RecordingTypography final : public Testing::TestingTypography {
public:
    RecordingTypography() = default;
    ~RecordingTypography() override = default;
    void Layout(double width) override
    {
        ++layoutCount_;
        layoutWidths_.push_back(width);
    }
    double GetMaxIntrinsicWidth() override
    {
        return intrinsicWidth_;
    }
    void Paint(Testing::TestingCanvas* canvas, double x, double y) override
    {
        ++paintCount_;
        paintXs_.push_back(x);
        paintYs_.push_back(y);
    }
    double intrinsicWidth_ = INTRINSIC_WIDTH;
    int32_t layoutCount_ = 0;
    int32_t paintCount_ = 0;
    std::vector<double> layoutWidths_;
    std::vector<double> paintXs_;
    std::vector<double> paintYs_;
};

// Counts GetSaveCount and RestoreToCount so the Reset save-count gate is observable in-test.
class SaveCountCanvas final : public Testing::TestingCanvas {
public:
    SaveCountCanvas() = default;
    ~SaveCountCanvas() override = default;
    uint32_t GetSaveCount() const override
    {
        return saveCount_;
    }
    void RestoreToCount(uint32_t count) override
    {
        ++restoreToCount_;
        lastRestoreCount_ = count;
    }
    uint32_t saveCount_ = 0;
    int32_t restoreToCount_ = 0;
    uint32_t lastRestoreCount_ = 0;
};

// Records SetShaderEffect so the gradient colorspace path is observable in-test.
class RecordingBrush final : public RSBrush {
public:
    RecordingBrush() = default;
    ~RecordingBrush() = default;
    void SetShaderEffect(std::shared_ptr<RSShaderEffect> effect) override
    {
        ++shaderSetCount_;
        lastShader_ = effect;
    }
    int32_t shaderSetCount_ = 0;
    std::shared_ptr<RSShaderEffect> lastShader_;
};

void BindMockCanvas(const RefPtr<CanvasPaintMethod>& paintMethod, std::shared_ptr<Testing::MockCanvas>& mockCanvas)
{
    mockCanvas = std::make_shared<Testing::MockCanvas>();
    paintMethod->rsCanvas_ = mockCanvas;
}

void BindParagraph(const RefPtr<CanvasPaintMethod>& paintMethod, double intrinsicWidth)
{
    auto* typography = new RecordingTypography();
    typography->intrinsicWidth_ = intrinsicWidth;
    paintMethod->paragraph_.reset(typography);
}

void BindShadowParagraph(const RefPtr<CanvasPaintMethod>& paintMethod, double intrinsicWidth)
{
    auto* typography = new RecordingTypography();
    typography->intrinsicWidth_ = intrinsicWidth;
    paintMethod->shadowParagraph_.reset(typography);
}

void ExpectPlainCanvasCalls(Testing::MockCanvas& mockCanvas)
{
    EXPECT_CALL(mockCanvas, Save()).WillRepeatedly(Return());
    EXPECT_CALL(mockCanvas, Restore()).WillRepeatedly(Return());
    EXPECT_CALL(mockCanvas, Scale(_, _)).WillRepeatedly(Return());
    EXPECT_CALL(mockCanvas, SaveLayer(_)).WillRepeatedly(Return());
}

Ace::Gradient MakeLinearGradient(const Color& backColor)
{
    Ace::Gradient gradient;
    gradient.SetType(Ace::GradientType::LINEAR);
    gradient.SetBeginOffset(Offset(0.0, 0.0));
    gradient.SetEndOffset(Offset(1.0, 0.0));
    gradient.AddColor(Ace::GradientColor(Color::WHITE));
    gradient.AddColor(Ace::GradientColor(backColor));
    return gradient;
}
} // namespace

class CustomPaintTextFilterFamilyTddTestNg : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp();
    }

    static void TearDownTestSuite()
    {
        MockContainer::TearDown();
        MockPipelineContext::TearDown();
    }
};

/**
 * @tc.name: CustomPaintTextAlignDirectionBattery001
 * @tc.desc: Test the function 'PaintText' of the class 'CustomPaintPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintTextFilterFamilyTddTestNg, CustomPaintTextAlignDirectionBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters and bind a recording paragraph.
     * @tc.expected: All pointer is non-null.
     */
    ApiVersionGuard apiGuard(API_VERSION_TEN);
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    std::shared_ptr<Testing::MockCanvas> mockCanvas;
    BindMockCanvas(paintMethod, mockCanvas);
    BindParagraph(paintMethod, INTRINSIC_WIDTH);
    auto* typography = static_cast<RecordingTypography*>(paintMethod->paragraph_.get());
    ExpectPlainCanvasCalls(*mockCanvas);

    /**
     * @tc.steps2: call the function PaintText with isStroke false over the align and direction
     *             cases.
     * @tc.expected: the paint dx is offset per align and direction and the paint y is the baseline.
     */
    struct AlignCase {
        TextAlign align;
        TextDirection direction;
        double expectDx;
    };
    const std::vector<AlignCase> cases = {
        { TextAlign::START, TextDirection::LTR, TEXT_X },
        { TextAlign::START, TextDirection::RTL, TEXT_X - INTRINSIC_WIDTH },
        { TextAlign::END, TextDirection::LTR, TEXT_X - INTRINSIC_WIDTH },
        { TextAlign::END, TextDirection::RTL, TEXT_X },
    };
    for (const auto& alignCase : cases) {
        paintMethod->state_.fillState.SetTextAlign(alignCase.align);
        paintMethod->state_.fillState.SetOffTextDirection(alignCase.direction);
        paintMethod->PaintText(TEXT_WIDTH, TEXT_X, TEXT_Y, std::nullopt, false);
        ASSERT_GE(typography->paintCount_, 1);
        EXPECT_DOUBLE_EQ(typography->paintXs_.back(), alignCase.expectDx);
        EXPECT_DOUBLE_EQ(typography->paintYs_.back(), TEXT_BASELINE_Y);
    }
}

/**
 * @tc.name: CustomPaintTextScaleMaxWidth001
 * @tc.desc: Test the function 'PaintText' of the class 'CustomPaintPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintTextFilterFamilyTddTestNg, CustomPaintTextScaleMaxWidth001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    ApiVersionGuard apiGuard(API_VERSION_TEN);
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    std::shared_ptr<Testing::MockCanvas> mockCanvas;
    BindMockCanvas(paintMethod, mockCanvas);
    BindParagraph(paintMethod, INTRINSIC_WIDTH);
    auto* typography = static_cast<RecordingTypography*>(paintMethod->paragraph_.get());

    /**
     * @tc.steps2: call the function PaintText with maxWidth below the intrinsic width.
     * @tc.expected: the canvas is scaled and the dx is divided by the scale.
     */
    float scaleX = 0.0f;
    float scaleY = 0.0f;
    EXPECT_CALL(*mockCanvas, Save()).Times(1).WillOnce(Return());
    EXPECT_CALL(*mockCanvas, Scale(_, _)).WillOnce(DoAll(SaveArg<0>(&scaleX), SaveArg<1>(&scaleY), Return()));
    EXPECT_CALL(*mockCanvas, Restore()).Times(1).WillOnce(Return());
    EXPECT_CALL(*mockCanvas, SaveLayer(_)).Times(0);

    paintMethod->state_.fillState.SetTextAlign(TextAlign::LEFT);
    paintMethod->PaintText(TEXT_WIDTH, TEXT_X, TEXT_Y, MAX_WIDTH_HALF, false);
    EXPECT_FLOAT_EQ(scaleX, TEXT_SCALE);
    EXPECT_FLOAT_EQ(scaleY, 1.0f);
    ASSERT_GE(typography->paintCount_, 1);
    EXPECT_DOUBLE_EQ(typography->paintXs_.back(), SCALED_DX);
    EXPECT_DOUBLE_EQ(typography->paintYs_.back(), TEXT_BASELINE_Y);
}

/**
 * @tc.name: CustomPaintTextCompositeApi13Battery001
 * @tc.desc: Test the function 'PaintText' of the class 'CustomPaintPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintTextFilterFamilyTddTestNg, CustomPaintTextCompositeApi13Battery001, TestSize.Level1)
{
    /**
     * @tc.steps1: set the api version to thirteen with the XOR composite operation and call the
     *             function PaintText.
     * @tc.expected: a layer is saved and restored and the text is painted once.
     */
    {
        ApiVersionGuard apiGuard(API_VERSION_THIRTEEN);
        auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
        ASSERT_NE(paintMethod, nullptr);
        std::shared_ptr<Testing::MockCanvas> mockCanvas;
        BindMockCanvas(paintMethod, mockCanvas);
        BindParagraph(paintMethod, INTRINSIC_WIDTH);
        auto* typography = static_cast<RecordingTypography*>(paintMethod->paragraph_.get());
        paintMethod->state_.globalState.SetType(CompositeOperation::XOR);
        EXPECT_CALL(*mockCanvas, Save()).Times(0);
        EXPECT_CALL(*mockCanvas, Scale(_, _)).Times(0);
        EXPECT_CALL(*mockCanvas, Restore()).Times(1).WillOnce(Return());
        EXPECT_CALL(*mockCanvas, SaveLayer(_)).Times(1).WillOnce(Return());

        paintMethod->PaintText(TEXT_WIDTH, TEXT_X, TEXT_Y, std::nullopt, false);
        EXPECT_EQ(typography->paintCount_, 1);
    }
    /**
     * @tc.steps2: set the api version to thirteen with the default composite operation and call
     *             the function PaintText.
     * @tc.expected: no layer is saved and the text is painted once.
     */
    {
        ApiVersionGuard apiGuard(API_VERSION_THIRTEEN);
        auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
        ASSERT_NE(paintMethod, nullptr);
        std::shared_ptr<Testing::MockCanvas> mockCanvas;
        BindMockCanvas(paintMethod, mockCanvas);
        BindParagraph(paintMethod, INTRINSIC_WIDTH);
        auto* typography = static_cast<RecordingTypography*>(paintMethod->paragraph_.get());
        EXPECT_CALL(*mockCanvas, Save()).Times(0);
        EXPECT_CALL(*mockCanvas, Scale(_, _)).Times(0);
        EXPECT_CALL(*mockCanvas, Restore()).Times(0);
        EXPECT_CALL(*mockCanvas, SaveLayer(_)).Times(0);

        paintMethod->PaintText(TEXT_WIDTH, TEXT_X, TEXT_Y, std::nullopt, false);
        EXPECT_EQ(typography->paintCount_, 1);
    }
}

/**
 * @tc.name: CustomPaintTextShadowChain001
 * @tc.desc: Test the function 'HasShadow' of the class 'CustomPaintPaintMethod' with offset and
 *           blur combinations.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintTextFilterFamilyTddTestNg, CustomPaintTextShadowChain001, TestSize.Level1)
{
    /**
     * @tc.steps1: call the function HasShadow with offset and blur combinations.
     * @tc.expected: a shadow is reported only when the offset or the blur is non-zero.
     */
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    paintMethod->state_.shadow.SetOffsetX(0.0);
    paintMethod->state_.shadow.SetOffsetY(SHADOW_OFFSET_X);
    paintMethod->state_.shadow.SetBlurRadius(0.0);
    EXPECT_TRUE(paintMethod->HasShadow());
    paintMethod->state_.shadow.SetOffsetX(SHADOW_OFFSET_X);
    paintMethod->state_.shadow.SetOffsetY(0.0);
    EXPECT_TRUE(paintMethod->HasShadow());
    paintMethod->state_.shadow.SetOffsetX(0.0);
    EXPECT_FALSE(paintMethod->HasShadow());
}

/**
 * @tc.name: CustomPaintTextShadowChain002
 * @tc.desc: Test the function 'PaintText' of the class 'CustomPaintPaintMethod' with the api
 *           version thirteen, the XOR composite, isStroke true and a constrained maxWidth.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintTextFilterFamilyTddTestNg, CustomPaintTextShadowChain002, TestSize.Level1)
{
    /**
     * @tc.steps1: set the api version to thirteen with the XOR composite and call the function
     *             PaintText with isStroke true and a constrained maxWidth.
     * @tc.expected: the shadow paragraph is painted with scaled offsets and two layers run.
     */
    ApiVersionGuard apiGuard(API_VERSION_THIRTEEN);
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    std::shared_ptr<Testing::MockCanvas> mockCanvas;
    BindMockCanvas(paintMethod, mockCanvas);
    BindParagraph(paintMethod, INTRINSIC_WIDTH);
    BindShadowParagraph(paintMethod, SHADOW_INTRINSIC_WIDTH);
    auto* typography = static_cast<RecordingTypography*>(paintMethod->paragraph_.get());
    auto* shadowTypography = static_cast<RecordingTypography*>(paintMethod->shadowParagraph_.get());
    paintMethod->state_.globalState.SetType(CompositeOperation::XOR);
    paintMethod->state_.shadow.SetOffsetX(SHADOW_OFFSET_X);
    paintMethod->state_.shadow.SetOffsetY(0.0);
    ASSERT_TRUE(paintMethod->HasShadow());

    float scaleX = 0.0f;
    float scaleY = 0.0f;
    EXPECT_CALL(*mockCanvas, Save()).Times(2).WillRepeatedly(Return());
    EXPECT_CALL(*mockCanvas, Scale(_, _)).WillRepeatedly(DoAll(SaveArg<0>(&scaleX), SaveArg<1>(&scaleY), Return()));
    EXPECT_CALL(*mockCanvas, Restore()).Times(4).WillRepeatedly(Return());
    EXPECT_CALL(*mockCanvas, SaveLayer(_)).Times(2).WillRepeatedly(Return());

    paintMethod->state_.strokeState.SetTextAlign(TextAlign::LEFT);
    paintMethod->PaintText(TEXT_WIDTH, TEXT_X, TEXT_Y, MAX_WIDTH_HALF, true);
    EXPECT_EQ(shadowTypography->paintCount_, 1);
    ASSERT_GE(shadowTypography->layoutCount_, 2);
    EXPECT_DOUBLE_EQ(shadowTypography->layoutWidths_[0], FLT_MAX);
    EXPECT_DOUBLE_EQ(shadowTypography->layoutWidths_[1], SHADOW_INTRINSIC_WIDTH);
    EXPECT_EQ(typography->paintCount_, 1);
    EXPECT_DOUBLE_EQ(typography->paintXs_.back(), SCALED_DX);
    EXPECT_DOUBLE_EQ(shadowTypography->paintXs_.back(), SHADOW_PAINT_X);
    EXPECT_FLOAT_EQ(scaleX, TEXT_SCALE);
    EXPECT_FLOAT_EQ(scaleY, 1.0f);
}

/**
 * @tc.name: CustomPaintTextShadowChain003
 * @tc.desc: Test the function 'PaintText' of the class 'CustomPaintPaintMethod' with the
 *           default composite operation and a bound shadow paragraph.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintTextFilterFamilyTddTestNg, CustomPaintTextShadowChain003, TestSize.Level1)
{
    /**
     * @tc.steps1: call the function PaintText with the default composite operation.
     * @tc.expected: no layer runs and the shadow paragraph paints flat without scaling.
     */
    ApiVersionGuard apiGuard(API_VERSION_THIRTEEN);
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    std::shared_ptr<Testing::MockCanvas> mockCanvas;
    BindMockCanvas(paintMethod, mockCanvas);
    BindParagraph(paintMethod, INTRINSIC_WIDTH);
    BindShadowParagraph(paintMethod, SHADOW_INTRINSIC_WIDTH);
    auto* typography = static_cast<RecordingTypography*>(paintMethod->paragraph_.get());
    auto* shadowTypography = static_cast<RecordingTypography*>(paintMethod->shadowParagraph_.get());
    paintMethod->state_.strokeState.SetTextAlign(TextAlign::LEFT);
    paintMethod->state_.shadow.SetOffsetX(SHADOW_OFFSET_X);
    paintMethod->state_.shadow.SetOffsetY(0.0);
    ASSERT_TRUE(paintMethod->HasShadow());
    EXPECT_CALL(*mockCanvas, Save()).Times(1).WillOnce(Return());
    EXPECT_CALL(*mockCanvas, Scale(_, _)).Times(0);
    EXPECT_CALL(*mockCanvas, Restore()).Times(1).WillOnce(Return());
    EXPECT_CALL(*mockCanvas, SaveLayer(_)).Times(0);

    paintMethod->PaintText(TEXT_WIDTH, TEXT_X, TEXT_Y, std::nullopt, true);
    EXPECT_EQ(shadowTypography->paintCount_, 1);
    EXPECT_DOUBLE_EQ(shadowTypography->paintXs_.back(), SHADOW_PAINT_X_FLAT);
    EXPECT_DOUBLE_EQ(shadowTypography->paintYs_.back(), TEXT_BASELINE_Y);
    EXPECT_EQ(typography->paintCount_, 1);
}

/**
 * @tc.name: CustomPaintTextShadowChain004
 * @tc.desc: Test the function 'PaintText' of the class 'CustomPaintPaintMethod' with isStroke
 *           true, a bound shadow paragraph and zero offset and blur.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintTextFilterFamilyTddTestNg, CustomPaintTextShadowChain004, TestSize.Level1)
{
    /**
     * @tc.steps1: call the function PaintText with isStroke true, a bound shadow paragraph and
     *             zero offset and blur.
     * @tc.expected: HasShadow is false and the shadow paragraph is skipped.
     */
    ApiVersionGuard apiGuard(API_VERSION_THIRTEEN);
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    std::shared_ptr<Testing::MockCanvas> mockCanvas;
    BindMockCanvas(paintMethod, mockCanvas);
    BindParagraph(paintMethod, INTRINSIC_WIDTH);
    BindShadowParagraph(paintMethod, SHADOW_INTRINSIC_WIDTH);
    auto* typography = static_cast<RecordingTypography*>(paintMethod->paragraph_.get());
    auto* shadowTypography = static_cast<RecordingTypography*>(paintMethod->shadowParagraph_.get());
    paintMethod->state_.shadow.SetOffsetX(0.0);
    paintMethod->state_.shadow.SetOffsetY(0.0);
    paintMethod->state_.shadow.SetBlurRadius(0.0);
    EXPECT_FALSE(paintMethod->HasShadow());
    EXPECT_CALL(*mockCanvas, Save()).Times(0);
    EXPECT_CALL(*mockCanvas, Scale(_, _)).Times(0);
    EXPECT_CALL(*mockCanvas, Restore()).Times(0);
    EXPECT_CALL(*mockCanvas, SaveLayer(_)).Times(0);

    paintMethod->PaintText(TEXT_WIDTH, TEXT_X, TEXT_Y, std::nullopt, true);
    EXPECT_EQ(shadowTypography->paintCount_, 0);
    EXPECT_EQ(typography->paintCount_, 1);
}

/**
 * @tc.name: CustomPaintTextShadowChain005
 * @tc.desc: Test the function 'PaintText' of the class 'CustomPaintPaintMethod' with maxWidth
 *           zero against the intrinsic width.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintTextFilterFamilyTddTestNg, CustomPaintTextShadowChain005, TestSize.Level1)
{
    /**
     * @tc.steps1: call the function PaintText with maxWidth zero against the intrinsic width.
     * @tc.expected: the scale is zero and the dx and the shadow offset stay undivided.
     */
    ApiVersionGuard apiGuard(API_VERSION_THIRTEEN);
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    std::shared_ptr<Testing::MockCanvas> mockCanvas;
    BindMockCanvas(paintMethod, mockCanvas);
    BindParagraph(paintMethod, INTRINSIC_WIDTH);
    BindShadowParagraph(paintMethod, SHADOW_INTRINSIC_WIDTH);
    auto* typography = static_cast<RecordingTypography*>(paintMethod->paragraph_.get());
    auto* shadowTypography = static_cast<RecordingTypography*>(paintMethod->shadowParagraph_.get());
    paintMethod->state_.strokeState.SetTextAlign(TextAlign::LEFT);
    paintMethod->state_.shadow.SetOffsetX(SHADOW_OFFSET_X);
    paintMethod->state_.shadow.SetOffsetY(0.0);
    ASSERT_TRUE(paintMethod->HasShadow());
    float scaleX = 0.0f;
    float scaleY = 0.0f;
    EXPECT_CALL(*mockCanvas, Save()).Times(2).WillRepeatedly(Return());
    EXPECT_CALL(*mockCanvas, Scale(_, _)).WillRepeatedly(DoAll(SaveArg<0>(&scaleX), SaveArg<1>(&scaleY), Return()));
    EXPECT_CALL(*mockCanvas, Restore()).Times(2).WillRepeatedly(Return());
    EXPECT_CALL(*mockCanvas, SaveLayer(_)).Times(0);

    paintMethod->PaintText(TEXT_WIDTH, TEXT_X, TEXT_Y, MAX_WIDTH_ZERO, true);
    EXPECT_EQ(shadowTypography->paintCount_, 1);
    EXPECT_DOUBLE_EQ(shadowTypography->paintXs_.back(), SHADOW_PAINT_X_FLAT);
    EXPECT_DOUBLE_EQ(shadowTypography->paintYs_.back(), TEXT_BASELINE_Y);
    EXPECT_EQ(typography->paintCount_, 1);
    EXPECT_DOUBLE_EQ(typography->paintXs_.back(), TEXT_X);
    EXPECT_FLOAT_EQ(scaleX, 0.0f);
    EXPECT_FLOAT_EQ(scaleY, 1.0f);
}

/**
 * @tc.name: CustomPaintTextShadowChain006
 * @tc.desc: Test the function 'PaintText' of the class 'CustomPaintPaintMethod' with isStroke
 *           false and the XOR composite.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintTextFilterFamilyTddTestNg, CustomPaintTextShadowChain006, TestSize.Level1)
{
    /**
     * @tc.steps1: call the function PaintText with isStroke false and the XOR composite.
     * @tc.expected: the shadow paragraph is not painted.
     */
    ApiVersionGuard apiGuard(API_VERSION_THIRTEEN);
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    std::shared_ptr<Testing::MockCanvas> mockCanvas;
    BindMockCanvas(paintMethod, mockCanvas);
    BindParagraph(paintMethod, INTRINSIC_WIDTH);
    BindShadowParagraph(paintMethod, SHADOW_INTRINSIC_WIDTH);
    auto* shadowTypography = static_cast<RecordingTypography*>(paintMethod->shadowParagraph_.get());
    paintMethod->state_.globalState.SetType(CompositeOperation::XOR);
    paintMethod->state_.shadow.SetOffsetX(SHADOW_OFFSET_X);
    ASSERT_TRUE(paintMethod->HasShadow());
    EXPECT_CALL(*mockCanvas, Save()).Times(0);
    EXPECT_CALL(*mockCanvas, Scale(_, _)).Times(0);
    EXPECT_CALL(*mockCanvas, Restore()).Times(1).WillOnce(Return());
    EXPECT_CALL(*mockCanvas, SaveLayer(_)).Times(1).WillOnce(Return());

    paintMethod->PaintText(TEXT_WIDTH, TEXT_X, TEXT_Y, std::nullopt, false);
    EXPECT_EQ(shadowTypography->paintCount_, 0);
}

/**
 * @tc.name: CustomPaintTextShadowChain007
 * @tc.desc: Test the function 'PaintText' of the class 'CustomPaintPaintMethod' with isStroke
 *           true and no shadow paragraph bound.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintTextFilterFamilyTddTestNg, CustomPaintTextShadowChain007, TestSize.Level1)
{
    /**
     * @tc.steps1: call the function PaintText with isStroke true and no shadow paragraph bound.
     * @tc.expected: the text is painted once without crash.
     */
    ApiVersionGuard apiGuard(API_VERSION_THIRTEEN);
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    std::shared_ptr<Testing::MockCanvas> mockCanvas;
    BindMockCanvas(paintMethod, mockCanvas);
    BindParagraph(paintMethod, INTRINSIC_WIDTH);
    paintMethod->state_.globalState.SetType(CompositeOperation::XOR);
    paintMethod->state_.shadow.SetOffsetX(SHADOW_OFFSET_X);
    ASSERT_TRUE(paintMethod->HasShadow());
    EXPECT_EQ(paintMethod->shadowParagraph_, nullptr);
    EXPECT_CALL(*mockCanvas, Save()).Times(0);
    EXPECT_CALL(*mockCanvas, Scale(_, _)).Times(0);
    EXPECT_CALL(*mockCanvas, Restore()).Times(1).WillOnce(Return());
    EXPECT_CALL(*mockCanvas, SaveLayer(_)).Times(1).WillOnce(Return());

    paintMethod->PaintText(TEXT_WIDTH, TEXT_X, TEXT_Y, std::nullopt, true);
    auto* typography = static_cast<RecordingTypography*>(paintMethod->paragraph_.get());
    EXPECT_EQ(typography->paintCount_, 1);
}

/**
 * @tc.name: CustomPaintTextShadowChain008
 * @tc.desc: Test the function 'PaintText' of the class 'CustomPaintPaintMethod' with the api
 *           version nine and isStroke true.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintTextFilterFamilyTddTestNg, CustomPaintTextShadowChain008, TestSize.Level1)
{
    /**
     * @tc.steps1: set the api version to nine and call the function PaintText with isStroke true.
     * @tc.expected: the shadow paragraph is painted with the text width as the layout width.
     */
    ApiVersionGuard apiGuard(API_VERSION_NINE);
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    std::shared_ptr<Testing::MockCanvas> mockCanvas;
    BindMockCanvas(paintMethod, mockCanvas);
    BindParagraph(paintMethod, INTRINSIC_WIDTH);
    BindShadowParagraph(paintMethod, SHADOW_INTRINSIC_WIDTH);
    auto* shadowTypography = static_cast<RecordingTypography*>(paintMethod->shadowParagraph_.get());
    paintMethod->state_.shadow.SetOffsetX(SHADOW_OFFSET_X);
    ASSERT_TRUE(paintMethod->HasShadow());
    ExpectPlainCanvasCalls(*mockCanvas);

    paintMethod->PaintText(TEXT_WIDTH, TEXT_X, TEXT_Y, std::nullopt, true);
    EXPECT_EQ(shadowTypography->paintCount_, 1);
    ASSERT_GE(shadowTypography->layoutCount_, 2);
    EXPECT_DOUBLE_EQ(shadowTypography->layoutWidths_[0], TEXT_WIDTH);
}

/**
 * @tc.name: CustomPaintFilterParseBattery001
 * @tc.desc: Test the functions 'GetFilterType/SetFilterParam' of the class
 *           'CustomPaintPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintTextFilterFamilyTddTestNg, CustomPaintFilterParseBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: the pointer is non-null.
     */
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);

    /**
     * @tc.steps2: call the function GetFilterType with an illegal tail after a valid blur.
     * @tc.expected: the parse fails but the partial blur filter is kept.
     */
    std::vector<FilterProperty> filters;
    EXPECT_FALSE(paintMethod->GetFilterType("blur(5px)abc", filters));
    ASSERT_EQ(filters.size(), 1);
    EXPECT_EQ(filters[0].filterType_, FilterType::BLUR);
    EXPECT_EQ(filters[0].filterParam_, "5px");
    filters.clear();
    EXPECT_TRUE(paintMethod->GetFilterType("blur(10px)", filters));
    ASSERT_EQ(filters.size(), 1);
    EXPECT_EQ(filters[0].filterType_, FilterType::BLUR);
    EXPECT_EQ(filters[0].filterParam_, "10px");
    /**
     * @tc.steps3: call the function GetFilterType with an unterminated saturate tail.
     * @tc.expected: the parse succeeds and both filters land in the result.
     */
    filters.clear();
    EXPECT_TRUE(paintMethod->GetFilterType("blur(5px)saturate(", filters));
    ASSERT_EQ(filters.size(), 2);
    EXPECT_EQ(filters[0].filterType_, FilterType::BLUR);
    EXPECT_EQ(filters[0].filterParam_, "5px");
    EXPECT_EQ(filters[1].filterType_, FilterType::SATURATE);
    EXPECT_EQ(filters[1].filterParam_, "");

    /**
     * @tc.steps4: call the function GetFilterType with hue-rotate and call the functions
     *             SetFilterParam and SetHueRotateFilter with a unit.
     * @tc.expected: the color filter is rebuilt.
     */
    auto filterBefore = paintMethod->colorFilter_;
    filters.clear();
    EXPECT_TRUE(paintMethod->GetFilterType("hue-rotate(90rad)", filters));
    ASSERT_EQ(filters.size(), 1);
    EXPECT_EQ(filters[0].filterType_, FilterType::HUE_ROTATE);
    EXPECT_EQ(filters[0].filterParam_, "90rad");
    paintMethod->SetFilterParam("hue-rotate(90rad)");
    paintMethod->SetHueRotateFilter("90rad");
    EXPECT_NE(paintMethod->colorFilter_, nullptr);
    EXPECT_NE(paintMethod->colorFilter_.get(), filterBefore.get());

    /**
     * @tc.steps5: call the function SetHueRotateFilter with a param that contains no unit.
     * @tc.expected: the call completes without crash and the color filter stays non-null.
     */
    paintMethod->SetHueRotateFilter("90");
    EXPECT_NE(paintMethod->colorFilter_, nullptr);

    /**
     * @tc.steps6: call the functions GetFilterType and SetFilterParam with drop-shadow.
     * @tc.expected: the parse fails and the color filter is untouched.
     */
    auto filterStable = paintMethod->colorFilter_;
    filters.clear();
    EXPECT_FALSE(paintMethod->GetFilterType("drop-shadow(90)", filters));
    EXPECT_TRUE(filters.empty());
    paintMethod->SetFilterParam("drop-shadow(90)");
    EXPECT_EQ(paintMethod->colorFilter_.get(), filterStable.get());

    /**
     * @tc.steps7: call the function SetFilterParam with a valid grayscale.
     * @tc.expected: the color filter is rebuilt.
     */
    auto filterGrayBefore = paintMethod->colorFilter_;
    paintMethod->SetFilterParam("grayscale(90)");
    EXPECT_NE(paintMethod->colorFilter_.get(), filterGrayBefore.get());
}

/**
 * @tc.name: CustomPaintBlurVpDimension001
 * @tc.desc: Test the function 'BlurStrToDouble' of the class 'CustomPaintPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintTextFilterFamilyTddTestNg, CustomPaintBlurVpDimension001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters with density set.
     * @tc.expected: the pointer is non-null.
     */
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    paintMethod->SetDensity(DENSITY_FOR_TEST);

    /**
     * @tc.steps2: call the function BlurStrToDouble with vp and px params.
     * @tc.expected: the vp value is scaled by density and the px value stays untouched.
     */
    EXPECT_DOUBLE_EQ(paintMethod->BlurStrToDouble("10vp"), BLUR_PX_VALUE * DENSITY_FOR_TEST);
    EXPECT_DOUBLE_EQ(paintMethod->BlurStrToDouble("10px"), BLUR_PX_VALUE);

    /**
     * @tc.steps3: call the functions GetFilterType and SetFilterParam with a vp blur.
     * @tc.expected: the filter is parsed and the color filter is created.
     */
    std::vector<FilterProperty> filters;
    EXPECT_TRUE(paintMethod->GetFilterType("blur(10vp)", filters));
    ASSERT_EQ(filters.size(), 1);
    EXPECT_EQ(filters[0].filterType_, FilterType::BLUR);
    EXPECT_EQ(filters[0].filterParam_, "10vp");
    paintMethod->SetFilterParam("blur(10vp)");
    EXPECT_NE(paintMethod->colorFilter_, nullptr);

    /**
     * @tc.steps4: call the function BlurStrToDouble with larger values.
     * @tc.expected: the scaling stays consistent.
     */
    EXPECT_DOUBLE_EQ(paintMethod->BlurStrToDouble("20px"), 2 * BLUR_PX_VALUE);
    EXPECT_DOUBLE_EQ(paintMethod->BlurStrToDouble("20vp"), 2 * BLUR_PX_VALUE * DENSITY_FOR_TEST);
}

/**
 * @tc.name: CustomPaintCheckParamBattery001
 * @tc.desc: Test the function 'CheckNumberAndPercentage' of the class 'CustomPaintPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintTextFilterFamilyTddTestNg, CustomPaintCheckParamBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: the pointer is non-null.
     */
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);

    /**
     * @tc.steps2: call the function CheckNumberAndPercentage with valid digits and percentages.
     * @tc.expected: the values are accepted and parsed.
     */
    float result = 0.0f;
    EXPECT_TRUE(paintMethod->CheckNumberAndPercentage("5", true, result));
    EXPECT_FLOAT_EQ(result, 1.0f);
    EXPECT_TRUE(paintMethod->CheckNumberAndPercentage("0.5", true, result));
    EXPECT_FLOAT_EQ(result, 0.5f);
    EXPECT_FALSE(paintMethod->CheckNumberAndPercentage("a", true, result));

    /**
     * @tc.steps3: call the function CheckNumberAndPercentage with illegal characters and
     *             fractions.
     * @tc.expected: the values are rejected.
     */
    EXPECT_FALSE(paintMethod->CheckNumberAndPercentage("1/2", true, result));
    EXPECT_FALSE(paintMethod->CheckNumberAndPercentage("1a2", true, result));

    /**
     * @tc.steps4: call the function CheckNumberAndPercentage with negative numbers.
     * @tc.expected: the values are rejected.
     */
    EXPECT_FALSE(paintMethod->CheckNumberAndPercentage("-5", true, result));

    /**
     * @tc.steps5: call the function SetFilterParam with a valid saturate.
     * @tc.expected: the color filter is rebuilt.
     */
    auto filterBefore = paintMethod->colorFilter_;
    paintMethod->SetFilterParam("saturate(5)");
    EXPECT_NE(paintMethod->colorFilter_.get(), filterBefore.get());
}

/**
 * @tc.name: CustomPaintGradientColorSpaceBattery001
 * @tc.desc: Test the function 'UpdatePaintShader' of the class 'CustomPaintPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintTextFilterFamilyTddTestNg, CustomPaintGradientColorSpaceBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: build a linear gradient whose last color is BT2020 and call the function
     *             UpdatePaintShader.
     * @tc.expected: a non-null shader is attached.
     */
    {
        auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
        ASSERT_NE(paintMethod, nullptr);
        Color backColor(0xFF3366AA);
        backColor.SetColorSpace(ColorSpace::BT2020);
        auto gradient = MakeLinearGradient(backColor);
        ASSERT_TRUE(gradient.IsValid());
        EXPECT_TRUE(gradient.GetColors().back().GetColor().GetColorSpace() == ColorSpace::BT2020);

        RecordingBrush recordingBrush;
        paintMethod->UpdatePaintShader(nullptr, &recordingBrush, gradient);
        EXPECT_EQ(recordingBrush.shaderSetCount_, 1);
        EXPECT_NE(recordingBrush.lastShader_, nullptr);
    }
    /**
     * @tc.steps2: build gradients with DISPLAY_P3 and srgb last colors and call the function
     *             UpdatePaintShader.
     * @tc.expected: a non-null shader is attached.
     */
    {
        auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
        ASSERT_NE(paintMethod, nullptr);
        Color displayP3Color(0xFF3366AA);
        displayP3Color.SetColorSpace(ColorSpace::DISPLAY_P3);
        RecordingBrush recordingBrush;
        paintMethod->UpdatePaintShader(nullptr, &recordingBrush, MakeLinearGradient(displayP3Color));
        EXPECT_EQ(recordingBrush.shaderSetCount_, 1);
        EXPECT_NE(recordingBrush.lastShader_, nullptr);

        RecordingBrush srgbBrush;
        paintMethod->UpdatePaintShader(nullptr, &srgbBrush, MakeLinearGradient(Color::WHITE));
        EXPECT_EQ(srgbBrush.shaderSetCount_, 1);
        EXPECT_NE(srgbBrush.lastShader_, nullptr);
    }
}

/**
 * @tc.name: CanvasPaintMethodResetSaveCount001
 * @tc.desc: Test the function 'Reset' of the class 'CanvasPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintTextFilterFamilyTddTestNg, CanvasPaintMethodResetSaveCount001, TestSize.Level1)
{
    /**
     * @tc.steps1: bind a canvas with a high save count and call the function Reset.
     * @tc.expected: the canvas is restored to count zero.
     */
    {
        auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
        ASSERT_NE(paintMethod, nullptr);
        auto saveCountCanvas = std::make_shared<SaveCountCanvas>();
        saveCountCanvas->saveCount_ = HIGH_SAVE_COUNT;
        paintMethod->rsCanvas_ = saveCountCanvas;
        paintMethod->Reset();
        EXPECT_EQ(saveCountCanvas->restoreToCount_, 1);
        EXPECT_EQ(saveCountCanvas->lastRestoreCount_, 0);
    }
    /**
     * @tc.steps2: bind a canvas with a zero save count and call the function Reset.
     * @tc.expected: the restore is skipped.
     */
    {
        auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
        ASSERT_NE(paintMethod, nullptr);
        auto saveCountCanvas = std::make_shared<SaveCountCanvas>();
        saveCountCanvas->saveCount_ = 0;
        paintMethod->rsCanvas_ = saveCountCanvas;
        paintMethod->Reset();
        EXPECT_EQ(saveCountCanvas->restoreToCount_, 0);
    }
}
} // namespace OHOS::Ace::NG
