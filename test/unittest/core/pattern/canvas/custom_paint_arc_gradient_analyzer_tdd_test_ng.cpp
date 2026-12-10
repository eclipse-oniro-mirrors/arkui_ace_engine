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
#include <cmath>
#include <memory>
#include <optional>
#include <vector>

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "test/mock/frameworks/base/image/mock_pixel_map.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_image_analyzer_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"

#include "base/geometry/offset.h"
#include "base/geometry/rect.h"
#include "base/geometry/size.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components/common/properties/color.h"
#include "core/components/common/properties/gradient.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/geometry_node.h"
#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/canvas/canvas_model_ng.h"
#include "core/components_ng/pattern/canvas/canvas_modifier.h"
#include "core/components_ng/pattern/canvas/canvas_paint_method.h"
#include "core/components_ng/pattern/canvas/canvas_pattern.h"
#include "core/components_ng/pattern/canvas/custom_paint_paint_method.h"
#include "core/components_ng/pattern/canvas/offscreen_canvas_paint_method.h"
#include "core/components_ng/pattern/canvas/offscreen_canvas_pattern.h"
#include "core/components_ng/render/drawing.h"
#include "core/components_ng/render/render_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t OFFSCREEN_WIDTH = 10;
constexpr int32_t OFFSCREEN_HEIGHT = 10;
constexpr double INNER_RADIUS_POSITIVE = 10.0;
constexpr double OUTER_RADIUS_VALUE = 100.0;
constexpr double CENTER_OFFSET_VALUE = 50.0;
constexpr float GRADIENT_HDR_HEADROOM = 2.2f;
constexpr double RECT_LEFT = 1.0;
constexpr double RECT_TOP = 2.0;
constexpr double RECT_WIDTH = 3.0;
constexpr double RECT_HEIGHT = 4.0;
constexpr double SHADOW_BLUR_RADIUS = 5.0;
constexpr double SHADOW_OFFSET_X = 1.0;
constexpr double SHADOW_OFFSET_Y = 1.0;
constexpr double IMAGE_DX = 6.0;
constexpr double IMAGE_DY = 7.0;
constexpr double IMAGE_DWIDTH = 8.0;
constexpr double IMAGE_DHEIGHT = 9.0;
constexpr int MOCK_IMAGE_WIDTH = 40;
constexpr int MOCK_IMAGE_HEIGHT = 50;
constexpr double ARC_CENTER_X = 50.0;
constexpr double ARC_CENTER_Y = 60.0;
constexpr double ARC_RADIUS = 10.0;
constexpr double ARC_RADIUS_X = 12.0;
constexpr double ARC_RADIUS_Y = 14.0;
constexpr double ANGLE_ZERO = 0.0;
constexpr double ANGLE_HALF_PI = M_PI / 2.0;
constexpr double ANGLE_PI = M_PI;
constexpr double ANGLE_TWO_PI = 2.0 * M_PI;
constexpr double ANGLE_OVER_FULL = 3.0 * M_PI + M_PI / 2.0;
constexpr double PATH2D_LINE_X = 1.0;
constexpr double PATH2D_LINE_Y = 2.0;
constexpr double PATH2D_POINT_X1 = 3.0;
constexpr double PATH2D_POINT_Y1 = 4.0;
constexpr double PATH2D_POINT_X2 = 5.0;
constexpr double PATH2D_POINT_Y2 = 6.0;
constexpr double PATH2D_RADIUS = 2.0;
constexpr double PATH2D_CP_X = 7.0;
constexpr double PATH2D_CP_Y = 8.0;
constexpr double PATH2D_END_X = 9.0;
constexpr double PATH2D_END_Y = 10.0;
constexpr float PIXEL_GRID_WIDTH = 5.0f;
constexpr float PIXEL_GRID_HEIGHT = 5.0f;
constexpr float RECORDING_CANVAS_WIDTH = 10.0f;
constexpr float RECORDING_CANVAS_HEIGHT = 10.0f;

// Restores the MockContainer api target version on scope exit; apiVersion_ is a construction
// snapshot, so the guard must precede construction.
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

// Resets the MockImageAnalyzerManager feature globals even when an ASSERT aborts the case body.
class AnalyzerFeatureGuard {
public:
    AnalyzerFeatureGuard() = default;
    ~AnalyzerFeatureGuard()
    {
        MockImageAnalyzerManager::SetUp();
    }
    AnalyzerFeatureGuard(const AnalyzerFeatureGuard&) = delete;
    AnalyzerFeatureGuard& operator=(const AnalyzerFeatureGuard&) = delete;
};

// Records shader attachment so UpdatePaintShader branch outcomes are observable in-test.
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

// Counts dimension queries: the DrawImageInternal THREE_PARAMS branch reads image GetWidth and
// GetHeight only on the true side, so the counters separate the branch sides.
class RecordingImage final : public RSImage {
public:
    RecordingImage() = default;
    ~RecordingImage() override = default;
    int GetWidth() override
    {
        ++widthCallCount_;
        return mockWidth_;
    }
    int GetHeight() override
    {
        ++heightCallCount_;
        return mockHeight_;
    }
    int32_t widthCallCount_ = 0;
    int32_t heightCallCount_ = 0;
    int mockWidth_ = MOCK_IMAGE_WIDTH;
    int mockHeight_ = MOCK_IMAGE_HEIGHT;
};

// Injectable thumbnail pixel map: the analyzer overlay chain reads GetThumbnailPixelMap, which
// returns nullptr by default.
class ThumbnailRenderContext final : public RenderContext {
    DECLARE_ACE_TYPE(ThumbnailRenderContext, RenderContext);

public:
    ThumbnailRenderContext() = default;
    ~ThumbnailRenderContext() override = default;
    RefPtr<PixelMap> GetThumbnailPixelMap(bool, bool) override
    {
        return thumbnail_;
    }
    RefPtr<PixelMap> thumbnail_;
};

void BindMockCanvas(
    const RefPtr<OffscreenCanvasPaintMethod>& paintMethod, std::shared_ptr<Testing::MockCanvas>& mockCanvas)
{
    mockCanvas = std::make_shared<Testing::MockCanvas>();
    paintMethod->rsCanvas_ = mockCanvas;
}

Ace::Gradient MakeRadialGradient(double innerRadius, bool withHdr)
{
    Ace::Gradient gradient;
    gradient.SetType(Ace::GradientType::RADIAL);
    gradient.SetInnerRadius(innerRadius);
    gradient.SetOuterRadius(OUTER_RADIUS_VALUE);
    gradient.SetBeginOffset(Offset(CENTER_OFFSET_VALUE, CENTER_OFFSET_VALUE));
    gradient.SetEndOffset(Offset(CENTER_OFFSET_VALUE, CENTER_OFFSET_VALUE));
    Ace::GradientColor firstStop(
        withHdr ? Color::FromFloat(1.0f, 0.2f, 0.4f, 1.0f, GRADIENT_HDR_HEADROOM) : Color::BLACK);
    gradient.AddColor(firstStop);
    Ace::GradientColor secondStop(Color::WHITE);
    gradient.AddColor(secondStop);
    return gradient;
}

RefPtr<FrameNode> CreateCanvasNode()
{
    CanvasModelNG canvasModelNG;
    canvasModelNG.Create();
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    EXPECT_NE(frameNode, nullptr);
    return frameNode;
}

// Injects the mock analyzer manager with the support flag and isEnableAnalyzer_ set.
void InjectMockAnalyzer(const RefPtr<FrameNode>& frameNode, const RefPtr<CanvasPattern>& pattern)
{
    auto manager = std::make_shared<MockImageAnalyzerManager>(frameNode, ImageAnalyzerHolder::CANVAS);
    manager->SetSupportImageAnalyzerFeature(true);
    pattern->imageAnalyzerManager_ = manager;
    pattern->isEnableAnalyzer_ = true;
}

// Wires paintMethod_, contentModifier_ and a live recording canvas.
void SetupRecordingPaintMethod(const RefPtr<FrameNode>& frameNode, const RefPtr<CanvasPattern>& pattern)
{
    auto contentModifier = AceType::MakeRefPtr<CanvasModifier>();
    pattern->contentModifier_ = contentModifier;
    pattern->paintMethod_ = AceType::MakeRefPtr<CanvasPaintMethod>(contentModifier, frameNode);
    pattern->paintMethod_->UpdateRecordingCanvas(RECORDING_CANVAS_WIDTH, RECORDING_CANVAS_HEIGHT);
}

void ExpectFillRectDraw(Testing::MockCanvas& mockCanvas)
{
    EXPECT_CALL(mockCanvas, AttachBrush(_)).WillOnce(ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DrawRect(_)).Times(1);
    EXPECT_CALL(mockCanvas, DetachBrush()).WillOnce(ReturnRef(mockCanvas));
}
} // namespace

class CustomPaintArcGradientAnalyzerTddTestNg : public testing::Test {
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
 * @tc.name: CustomPaintGradientRadialConicalBattery001
 * @tc.desc: Test the function 'UpdatePaintShader' of the class 'CustomPaintPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintGradientRadialConicalBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters with an HDR radial gradient of a positive inner radius and
     *             draw a rect with it.
     * @tc.expected: the gradient is valid with a headroom color and the rect draw completes.
     */
    {
        auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
        ASSERT_NE(paintMethod, nullptr);
        std::shared_ptr<Testing::MockCanvas> mockCanvas;
        BindMockCanvas(paintMethod, mockCanvas);
        auto gradient = MakeRadialGradient(INNER_RADIUS_POSITIVE, true);
        ASSERT_TRUE(gradient.IsValid());
        EXPECT_DOUBLE_EQ(gradient.GetInnerRadius(), INNER_RADIUS_POSITIVE);
        EXPECT_TRUE(gradient.GetColors().front().GetColor().GetHeadRoomColor().has_value());

        paintMethod->state_.fillState.SetGradient(gradient);
        ExpectFillRectDraw(*mockCanvas);
        paintMethod->FillRect(Rect(RECT_LEFT, RECT_TOP, RECT_WIDTH, RECT_HEIGHT));

        /**
         * @tc.steps2: call the function UpdatePaintShader with the HDR gradient and a recording brush.
         * @tc.expected: a non-null two-point conical shader is attached.
         */
        RecordingBrush recordingBrush;
        paintMethod->UpdatePaintShader(nullptr, &recordingBrush, gradient);
        EXPECT_EQ(recordingBrush.shaderSetCount_, 1);
        EXPECT_NE(recordingBrush.lastShader_, nullptr);
    }

    /**
     * @tc.steps3: call the function UpdatePaintShader with an SDR gradient of a positive inner radius.
     * @tc.expected: a non-null two-point conical shader is attached.
     */
    {
        auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
        ASSERT_NE(paintMethod, nullptr);
        auto gradient = MakeRadialGradient(INNER_RADIUS_POSITIVE, false);
        ASSERT_TRUE(gradient.IsValid());
        EXPECT_FALSE(gradient.GetColors().front().GetColor().GetHeadRoomColor().has_value());

        RecordingBrush recordingBrush;
        paintMethod->UpdatePaintShader(nullptr, &recordingBrush, gradient);
        EXPECT_EQ(recordingBrush.shaderSetCount_, 1);
        EXPECT_NE(recordingBrush.lastShader_, nullptr);
    }

    /**
     * @tc.steps4: call the function UpdatePaintShader with a zero inner radius gradient where the
     *             begin point equals the end point.
     * @tc.expected: the call completes without crash and a non-null shader is attached.
     */
    {
        auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
        ASSERT_NE(paintMethod, nullptr);
        auto gradient = MakeRadialGradient(0.0, true);
        ASSERT_TRUE(gradient.IsValid());
        RecordingBrush recordingBrush;
        paintMethod->UpdatePaintShader(nullptr, &recordingBrush, gradient);
        EXPECT_EQ(recordingBrush.shaderSetCount_, 1);
        EXPECT_NE(recordingBrush.lastShader_, nullptr);
    }
}

/**
 * @tc.name: CustomPaintSmoothingHighQualityBattery001
 * @tc.desc: Test the function 'FillRect' of the class 'CustomPaintPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintSmoothingHighQualityBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters and enable smoothing with high quality.
     * @tc.expected: the smoothing flags are set as expected.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    std::shared_ptr<Testing::MockCanvas> mockCanvas;
    BindMockCanvas(paintMethod, mockCanvas);

    paintMethod->SetSmoothingEnabled(true);
    paintMethod->SetSmoothingQuality("high");
    EXPECT_TRUE(paintMethod->smoothingEnabled_);
    EXPECT_EQ(paintMethod->smoothingQuality_, SmoothingQuality::HIGH);

    /**
     * @tc.steps2: call the function FillRect with high smoothing quality.
     * @tc.expected: the rect is drawn once.
     */
    ExpectFillRectDraw(*mockCanvas);
    paintMethod->FillRect(Rect(RECT_LEFT, RECT_TOP, RECT_WIDTH, RECT_HEIGHT));

    /**
     * @tc.steps3: call the function FillRect with low smoothing quality.
     * @tc.expected: the rect is drawn once.
     */
    paintMethod->SetSmoothingQuality("low");
    EXPECT_EQ(paintMethod->smoothingQuality_, SmoothingQuality::LOW);
    ExpectFillRectDraw(*mockCanvas);
    paintMethod->FillRect(Rect(RECT_LEFT, RECT_TOP, RECT_WIDTH, RECT_HEIGHT));
}

/**
 * @tc.name: CustomPaintDrawImageShadowTernary001
 * @tc.desc: Test the function 'DrawImageInternal' of the class 'CustomPaintPaintMethod' with a
 *           shadow and the SOURCE_ATOP composite operation.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintDrawImageShadowTernary001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters with a shadow and the SOURCE_ATOP composite operation.
     * @tc.expected: All pointer is non-null.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    std::shared_ptr<Testing::MockCanvas> mockCanvas;
    BindMockCanvas(paintMethod, mockCanvas);
    paintMethod->SetShadowBlur(SHADOW_BLUR_RADIUS);
    paintMethod->SetShadowOffsetX(SHADOW_OFFSET_X);
    paintMethod->SetShadowOffsetY(SHADOW_OFFSET_Y);
    paintMethod->state_.globalState.SetType(CompositeOperation::SOURCE_ATOP);

    /**
     * @tc.steps2: call the function DrawImageInternal with the three-param form.
     * @tc.expected: the image dimensions are read once and the layer ops run.
     */
    auto image = std::make_shared<RecordingImage>();
    Ace::CanvasImage canvasImage;
    canvasImage.flag = CustomPaintPaintMethod::DrawImageType::THREE_PARAMS;
    canvasImage.dx = IMAGE_DX;
    canvasImage.dy = IMAGE_DY;
    EXPECT_CALL(*mockCanvas, SaveLayer(_)).Times(1);
    EXPECT_CALL(*mockCanvas, AttachBrush(_)).WillOnce(ReturnRef(*mockCanvas));
    EXPECT_CALL(*mockCanvas, DrawImage(_, _, _, _)).Times(1);
    EXPECT_CALL(*mockCanvas, DetachBrush()).WillOnce(ReturnRef(*mockCanvas));
    EXPECT_CALL(*mockCanvas, Restore()).Times(1);
    paintMethod->DrawImageInternal(canvasImage, image);
    EXPECT_EQ(image->widthCallCount_, 1);
    EXPECT_EQ(image->heightCallCount_, 1);
}

/**
 * @tc.name: CustomPaintDrawImageShadowTernary002
 * @tc.desc: Test the function 'DrawImageInternal' of the class 'CustomPaintPaintMethod' with the
 *           three-param form and the SOURCE_OVER composite operation.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintDrawImageShadowTernary002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters with a shadow and the SOURCE_OVER composite operation.
     * @tc.expected: All pointer is non-null.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    std::shared_ptr<Testing::MockCanvas> mockCanvas;
    BindMockCanvas(paintMethod, mockCanvas);
    paintMethod->SetShadowBlur(SHADOW_BLUR_RADIUS);
    paintMethod->SetShadowOffsetX(SHADOW_OFFSET_X);
    paintMethod->SetShadowOffsetY(SHADOW_OFFSET_Y);
    paintMethod->state_.globalState.SetType(CompositeOperation::SOURCE_OVER);

    /**
     * @tc.steps2: call the function DrawImageInternal with the three-param form.
     * @tc.expected: the layer ops are skipped and the image dimensions are read once.
     */
    auto image = std::make_shared<RecordingImage>();
    Ace::CanvasImage canvasImage;
    canvasImage.flag = CustomPaintPaintMethod::DrawImageType::THREE_PARAMS;
    canvasImage.dx = IMAGE_DX;
    canvasImage.dy = IMAGE_DY;
    EXPECT_CALL(*mockCanvas, SaveLayer(_)).Times(0);
    EXPECT_CALL(*mockCanvas, AttachBrush(_)).WillOnce(ReturnRef(*mockCanvas));
    EXPECT_CALL(*mockCanvas, DrawImage(_, _, _, _)).Times(1);
    EXPECT_CALL(*mockCanvas, DetachBrush()).WillOnce(ReturnRef(*mockCanvas));
    EXPECT_CALL(*mockCanvas, Restore()).Times(0);
    paintMethod->DrawImageInternal(canvasImage, image);
    EXPECT_EQ(image->widthCallCount_, 1);
    EXPECT_EQ(image->heightCallCount_, 1);
}

/**
 * @tc.name: CustomPaintDrawImageShadowTernary003
 * @tc.desc: Test the function 'DrawImageInternal' of the class 'CustomPaintPaintMethod' with the
 *           five-param form.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintDrawImageShadowTernary003, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters with a shadow and the SOURCE_OVER composite operation.
     * @tc.expected: All pointer is non-null.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    std::shared_ptr<Testing::MockCanvas> mockCanvas;
    BindMockCanvas(paintMethod, mockCanvas);
    paintMethod->SetShadowBlur(SHADOW_BLUR_RADIUS);
    paintMethod->SetShadowOffsetX(SHADOW_OFFSET_X);
    paintMethod->SetShadowOffsetY(SHADOW_OFFSET_Y);
    paintMethod->state_.globalState.SetType(CompositeOperation::SOURCE_OVER);

    /**
     * @tc.steps2: call the function DrawImageInternal with the five-param form.
     * @tc.expected: the image dimensions are not read and DrawImageRect is used.
     */
    auto image = std::make_shared<RecordingImage>();
    Ace::CanvasImage canvasImage;
    canvasImage.flag = CustomPaintPaintMethod::DrawImageType::FIVE_PARAMS;
    canvasImage.dx = IMAGE_DX;
    canvasImage.dy = IMAGE_DY;
    canvasImage.dWidth = IMAGE_DWIDTH;
    canvasImage.dHeight = IMAGE_DHEIGHT;
    EXPECT_CALL(*mockCanvas, AttachBrush(_)).WillOnce(ReturnRef(*mockCanvas));
    EXPECT_CALL(*mockCanvas, DrawImageRect(_, _, _)).Times(1);
    EXPECT_CALL(*mockCanvas, DetachBrush()).WillOnce(ReturnRef(*mockCanvas));
    paintMethod->DrawImageInternal(canvasImage, image);
    EXPECT_EQ(image->widthCallCount_, 0);
    EXPECT_EQ(image->heightCallCount_, 0);
}

/**
 * @tc.name: CustomPaintFillRuleEvenOddBattery001
 * @tc.desc: Test the functions 'SetFillRuleForPath/SetFillRuleForPath2D' of the class
 *           'CustomPaintPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintFillRuleEvenOddBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    std::shared_ptr<Testing::MockCanvas> mockCanvas;
    BindMockCanvas(paintMethod, mockCanvas);

    /**
     * @tc.steps2: call the function SetFillRuleForPath with EVENODD and call the function Fill.
     * @tc.expected: the path is drawn once.
     */
    paintMethod->SetFillRuleForPath(CanvasFillRule::EVENODD);
    EXPECT_CALL(*mockCanvas, AttachBrush(_)).WillOnce(ReturnRef(*mockCanvas));
    EXPECT_CALL(*mockCanvas, DrawPath(_)).Times(1);
    EXPECT_CALL(*mockCanvas, DetachBrush()).WillOnce(ReturnRef(*mockCanvas));
    paintMethod->Fill();
    paintMethod->SetFillRuleForPath(CanvasFillRule::NONZERO);

    /**
     * @tc.steps3: call the function SetFillRuleForPath2D with EVENODD and call the function Fill
     *             with the path2d.
     * @tc.expected: the path is drawn once.
     */
    paintMethod->SetFillRuleForPath2D(CanvasFillRule::EVENODD);
    auto path2d = AceType::MakeRefPtr<CanvasPath2D>();
    ASSERT_NE(path2d, nullptr);
    path2d->LineTo(PATH2D_LINE_X, PATH2D_LINE_Y);
    EXPECT_CALL(*mockCanvas, AttachBrush(_)).WillOnce(ReturnRef(*mockCanvas));
    EXPECT_CALL(*mockCanvas, DrawPath(_)).Times(1);
    EXPECT_CALL(*mockCanvas, DetachBrush()).WillOnce(ReturnRef(*mockCanvas));
    paintMethod->Fill(path2d);
    paintMethod->SetFillRuleForPath2D(CanvasFillRule::NONZERO);
}

/**
 * @tc.name: CustomPaintArcEllipseAngle001
 * @tc.desc: Test the function 'Arc' of the class 'CustomPaintPaintMethod' with anticlockwise and
 *           clockwise sweeps.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintArcEllipseAngle001, TestSize.Level1)
{
    /**
     * @tc.steps1: set the api version to eighteen and create a paint method.
     * @tc.expected: the pointer is non-null.
     */
    ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);

    /**
     * @tc.steps2: call the function Arc with anticlockwise and clockwise sweeps.
     * @tc.expected: the path changed flag is set after each call.
     */
    ArcParam anticlockwiseArc = { ARC_CENTER_X, ARC_CENTER_Y, ARC_RADIUS, ANGLE_ZERO, ANGLE_PI, true };
    paintMethod->BeginPath();
    ASSERT_FALSE(paintMethod->isPathChanged_);
    paintMethod->Arc(anticlockwiseArc);
    EXPECT_TRUE(paintMethod->isPathChanged_);

    ArcParam clockwiseArc = { ARC_CENTER_X, ARC_CENTER_Y, ARC_RADIUS, ANGLE_PI, ANGLE_ZERO, false };
    paintMethod->BeginPath();
    ASSERT_FALSE(paintMethod->isPathChanged_);
    paintMethod->Arc(clockwiseArc);
    EXPECT_TRUE(paintMethod->isPathChanged_);
}

/**
 * @tc.name: CustomPaintArcEllipseAngle002
 * @tc.desc: Test the function 'Arc' of the class 'CustomPaintPaintMethod' with full circle
 *           sweeps in both directions.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintArcEllipseAngle002, TestSize.Level1)
{
    /**
     * @tc.steps1: set the api version to eighteen and create a paint method.
     * @tc.expected: the pointer is non-null.
     */
    ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);

    /**
     * @tc.steps2: call the function Arc with full circle sweeps in both directions.
     * @tc.expected: the path changed flag is set after each call.
     */
    ArcParam fullCircleArc = { ARC_CENTER_X, ARC_CENTER_Y, ARC_RADIUS, ANGLE_ZERO, ANGLE_TWO_PI, false };
    paintMethod->BeginPath();
    ASSERT_FALSE(paintMethod->isPathChanged_);
    paintMethod->Arc(fullCircleArc);
    EXPECT_TRUE(paintMethod->isPathChanged_);
    ArcParam fullCircleAnticlockwise = { ARC_CENTER_X, ARC_CENTER_Y, ARC_RADIUS, ANGLE_ZERO, ANGLE_TWO_PI, true };
    paintMethod->BeginPath();
    paintMethod->Arc(fullCircleAnticlockwise);
    EXPECT_TRUE(paintMethod->isPathChanged_);
}

/**
 * @tc.name: CustomPaintArcEllipseAngle003
 * @tc.desc: Test the function 'Ellipse' of the class 'CustomPaintPaintMethod' with
 *           anticlockwise, clockwise, full circle and over-full-circle sweeps.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintArcEllipseAngle003, TestSize.Level1)
{
    /**
     * @tc.steps1: set the api version to eighteen and create a paint method.
     * @tc.expected: the pointer is non-null.
     */
    ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);

    /**
     * @tc.steps2: call the function Ellipse with anticlockwise, clockwise, full circle and
     *             over-full-circle sweeps.
     * @tc.expected: the path changed flag is set after each call.
     */
    EllipseParam anticlockwiseEllipse = { ARC_CENTER_X, ARC_CENTER_Y, ARC_RADIUS_X, ARC_RADIUS_Y, ANGLE_ZERO,
        ANGLE_ZERO, ANGLE_PI, true };
    paintMethod->BeginPath();
    ASSERT_FALSE(paintMethod->isPathChanged_);
    paintMethod->Ellipse(anticlockwiseEllipse);
    EXPECT_TRUE(paintMethod->isPathChanged_);

    EllipseParam clockwiseEllipse = { ARC_CENTER_X, ARC_CENTER_Y, ARC_RADIUS_X, ARC_RADIUS_Y, ANGLE_ZERO, ANGLE_PI,
        ANGLE_ZERO, false };
    paintMethod->BeginPath();
    ASSERT_FALSE(paintMethod->isPathChanged_);
    paintMethod->Ellipse(clockwiseEllipse);
    EXPECT_TRUE(paintMethod->isPathChanged_);

    EllipseParam fullCircleEllipse = { ARC_CENTER_X, ARC_CENTER_Y, ARC_RADIUS_X, ARC_RADIUS_Y, ANGLE_ZERO, ANGLE_ZERO,
        ANGLE_TWO_PI, false };
    paintMethod->BeginPath();
    ASSERT_FALSE(paintMethod->isPathChanged_);
    paintMethod->Ellipse(fullCircleEllipse);
    EXPECT_TRUE(paintMethod->isPathChanged_);

    EllipseParam overFullEllipse = { ARC_CENTER_X, ARC_CENTER_Y, ARC_RADIUS_X, ARC_RADIUS_Y, ANGLE_ZERO, ANGLE_ZERO,
        ANGLE_OVER_FULL, false };
    paintMethod->BeginPath();
    ASSERT_FALSE(paintMethod->isPathChanged_);
    paintMethod->Ellipse(overFullEllipse);
    EXPECT_TRUE(paintMethod->isPathChanged_);
}

/**
 * @tc.name: CustomPaintArcEllipseAngle004
 * @tc.desc: Test the function 'Ellipse' of the class 'CustomPaintPaintMethod' with equal start
 *           and end angles.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintArcEllipseAngle004, TestSize.Level1)
{
    /**
     * @tc.steps1: set the api version to eighteen and create a paint method.
     * @tc.expected: the pointer is non-null.
     */
    ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);

    /**
     * @tc.steps2: call the function Ellipse with equal start and end angles.
     * @tc.expected: the function returns early and the path changed flag stays false.
     */
    EllipseParam sameAngleEllipse = { ARC_CENTER_X, ARC_CENTER_Y, ARC_RADIUS_X, ARC_RADIUS_Y, ANGLE_ZERO, ANGLE_HALF_PI,
        ANGLE_HALF_PI, false };
    paintMethod->BeginPath();
    ASSERT_FALSE(paintMethod->isPathChanged_);
    paintMethod->Ellipse(sameAngleEllipse);
    EXPECT_FALSE(paintMethod->isPathChanged_);
}

/**
 * @tc.name: CustomPaintPath2dParseCommand001
 * @tc.desc: Test the function 'ParsePath2D' of the class 'CustomPaintPaintMethod' with a path2d
 *           carrying a LineTo command.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintPath2dParseCommand001, TestSize.Level1)
{
    ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));

    /**
     * @tc.steps1: call the function ParsePath2D with a path2d carrying a LineTo command.
     * @tc.expected: the path2d changed flag is set.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>(OFFSCREEN_WIDTH, OFFSCREEN_HEIGHT);
    ASSERT_NE(paintMethod, nullptr);
    ASSERT_FALSE(paintMethod->isPath2dChanged_);
    auto path2d = AceType::MakeRefPtr<CanvasPath2D>();
    ASSERT_NE(path2d, nullptr);
    path2d->LineTo(PATH2D_LINE_X, PATH2D_LINE_Y);
    paintMethod->ParsePath2D(path2d);
    EXPECT_TRUE(paintMethod->isPath2dChanged_);
}

/**
 * @tc.name: CustomPaintPath2dParseCommand002
 * @tc.desc: Test the function 'ParsePath2D' of the class 'CustomPaintPaintMethod' with a path2d
 *           carrying an ArcTo command.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintPath2dParseCommand002, TestSize.Level1)
{
    ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));

    /**
     * @tc.steps1: call the function ParsePath2D with a path2d carrying an ArcTo command.
     * @tc.expected: the path2d changed flag is set.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>(OFFSCREEN_WIDTH, OFFSCREEN_HEIGHT);
    ASSERT_NE(paintMethod, nullptr);
    ASSERT_FALSE(paintMethod->isPath2dChanged_);
    auto path2d = AceType::MakeRefPtr<CanvasPath2D>();
    ASSERT_NE(path2d, nullptr);
    path2d->ArcTo(PATH2D_POINT_X1, PATH2D_POINT_Y1, PATH2D_POINT_X2, PATH2D_POINT_Y2, PATH2D_RADIUS);
    paintMethod->ParsePath2D(path2d);
    EXPECT_TRUE(paintMethod->isPath2dChanged_);
}

/**
 * @tc.name: CustomPaintPath2dParseCommand003
 * @tc.desc: Test the function 'ParsePath2D' of the class 'CustomPaintPaintMethod' with a path2d
 *           carrying a BezierCurveTo command.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintPath2dParseCommand003, TestSize.Level1)
{
    ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));

    /**
     * @tc.steps1: call the function ParsePath2D with a path2d carrying a BezierCurveTo command.
     * @tc.expected: the path2d changed flag is set.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>(OFFSCREEN_WIDTH, OFFSCREEN_HEIGHT);
    ASSERT_NE(paintMethod, nullptr);
    ASSERT_FALSE(paintMethod->isPath2dChanged_);
    auto path2d = AceType::MakeRefPtr<CanvasPath2D>();
    ASSERT_NE(path2d, nullptr);
    path2d->BezierCurveTo(PATH2D_CP_X, PATH2D_CP_Y, PATH2D_POINT_X1, PATH2D_POINT_Y1, PATH2D_END_X, PATH2D_END_Y);
    paintMethod->ParsePath2D(path2d);
    EXPECT_TRUE(paintMethod->isPath2dChanged_);
}

/**
 * @tc.name: CustomPaintPath2dParseCommand004
 * @tc.desc: Test the function 'ParsePath2D' of the class 'CustomPaintPaintMethod' with a path2d
 *           carrying a QuadraticCurveTo command.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintPath2dParseCommand004, TestSize.Level1)
{
    ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));

    /**
     * @tc.steps1: call the function ParsePath2D with a path2d carrying a QuadraticCurveTo command.
     * @tc.expected: the path2d changed flag is set.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>(OFFSCREEN_WIDTH, OFFSCREEN_HEIGHT);
    ASSERT_NE(paintMethod, nullptr);
    ASSERT_FALSE(paintMethod->isPath2dChanged_);
    auto path2d = AceType::MakeRefPtr<CanvasPath2D>();
    ASSERT_NE(path2d, nullptr);
    path2d->QuadraticCurveTo(PATH2D_CP_X, PATH2D_CP_Y, PATH2D_END_X, PATH2D_END_Y);
    paintMethod->ParsePath2D(path2d);
    EXPECT_TRUE(paintMethod->isPath2dChanged_);
}

/**
 * @tc.name: CustomPaintPath2dParseCommand005
 * @tc.desc: Test the function 'ParsePath2D' of the class 'CustomPaintPaintMethod' with a path2d
 *           carrying MoveTo and ClosePath commands.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintPath2dParseCommand005, TestSize.Level1)
{
    ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));

    /**
     * @tc.steps1: call the function ParsePath2D with a path2d carrying MoveTo and ClosePath
     *             commands.
     * @tc.expected: the command caches are kept and the path2d changed flag is set.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>(OFFSCREEN_WIDTH, OFFSCREEN_HEIGHT);
    ASSERT_NE(paintMethod, nullptr);
    ASSERT_FALSE(paintMethod->isPath2dChanged_);
    auto path2d = AceType::MakeRefPtr<CanvasPath2D>();
    ASSERT_NE(path2d, nullptr);
    path2d->MoveTo(PATH2D_LINE_X, PATH2D_LINE_Y);
    path2d->ClosePath();
    EXPECT_EQ(path2d->GetCaches().size(), 2u);
    paintMethod->ParsePath2D(path2d);
    EXPECT_TRUE(paintMethod->isPath2dChanged_);
}

/**
 * @tc.name: CustomPaintPath2dArcEllipseAngle001
 * @tc.desc: Test the function 'ParsePath2D' of the class 'CustomPaintPaintMethod' with a path2d
 *           arc of an anticlockwise sweep.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintPath2dArcEllipseAngle001, TestSize.Level1)
{
    ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));

    /**
     * @tc.steps1: call the function ParsePath2D with a path2d arc of an anticlockwise sweep.
     * @tc.expected: the path2d changed flag is set.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>(OFFSCREEN_WIDTH, OFFSCREEN_HEIGHT);
    ASSERT_NE(paintMethod, nullptr);
    ASSERT_FALSE(paintMethod->isPath2dChanged_);
    auto path2d = AceType::MakeRefPtr<CanvasPath2D>();
    ASSERT_NE(path2d, nullptr);
    path2d->Arc(ARC_CENTER_X, ARC_CENTER_Y, ARC_RADIUS, ANGLE_ZERO, ANGLE_PI, 1.0);
    paintMethod->ParsePath2D(path2d);
    EXPECT_TRUE(paintMethod->isPath2dChanged_);
}

/**
 * @tc.name: CustomPaintPath2dArcEllipseAngle002
 * @tc.desc: Test the function 'ParsePath2D' of the class 'CustomPaintPaintMethod' with a path2d
 *           arc of a full circle sweep.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintPath2dArcEllipseAngle002, TestSize.Level1)
{
    ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));

    /**
     * @tc.steps1: call the function ParsePath2D with a path2d arc of a full circle sweep.
     * @tc.expected: the path2d changed flag is set.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>(OFFSCREEN_WIDTH, OFFSCREEN_HEIGHT);
    ASSERT_NE(paintMethod, nullptr);
    ASSERT_FALSE(paintMethod->isPath2dChanged_);
    auto path2d = AceType::MakeRefPtr<CanvasPath2D>();
    ASSERT_NE(path2d, nullptr);
    path2d->Arc(ARC_CENTER_X, ARC_CENTER_Y, ARC_RADIUS, ANGLE_ZERO, ANGLE_TWO_PI, 0.0);
    paintMethod->ParsePath2D(path2d);
    EXPECT_TRUE(paintMethod->isPath2dChanged_);
}

/**
 * @tc.name: CustomPaintPath2dArcEllipseAngle003
 * @tc.desc: Test the function 'ParsePath2D' of the class 'CustomPaintPaintMethod' with a path2d
 *           ellipse of an anticlockwise sweep.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintPath2dArcEllipseAngle003, TestSize.Level1)
{
    ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));

    /**
     * @tc.steps1: call the function ParsePath2D with a path2d ellipse of an anticlockwise sweep.
     * @tc.expected: the path2d changed flag is set.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>(OFFSCREEN_WIDTH, OFFSCREEN_HEIGHT);
    ASSERT_NE(paintMethod, nullptr);
    ASSERT_FALSE(paintMethod->isPath2dChanged_);
    auto path2d = AceType::MakeRefPtr<CanvasPath2D>();
    ASSERT_NE(path2d, nullptr);
    path2d->Ellipse(ARC_CENTER_X, ARC_CENTER_Y, ARC_RADIUS_X, ARC_RADIUS_Y, ANGLE_ZERO, ANGLE_ZERO, ANGLE_PI, 1.0);
    paintMethod->ParsePath2D(path2d);
    EXPECT_TRUE(paintMethod->isPath2dChanged_);
}

/**
 * @tc.name: CustomPaintPath2dArcEllipseAngle004
 * @tc.desc: Test the function 'ParsePath2D' of the class 'CustomPaintPaintMethod' with a path2d
 *           ellipse of a clockwise sweep.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintPath2dArcEllipseAngle004, TestSize.Level1)
{
    ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));

    /**
     * @tc.steps1: call the function ParsePath2D with a path2d ellipse of a clockwise sweep.
     * @tc.expected: the path2d changed flag is set.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>(OFFSCREEN_WIDTH, OFFSCREEN_HEIGHT);
    ASSERT_NE(paintMethod, nullptr);
    ASSERT_FALSE(paintMethod->isPath2dChanged_);
    auto path2d = AceType::MakeRefPtr<CanvasPath2D>();
    ASSERT_NE(path2d, nullptr);
    path2d->Ellipse(ARC_CENTER_X, ARC_CENTER_Y, ARC_RADIUS_X, ARC_RADIUS_Y, ANGLE_ZERO, ANGLE_PI, ANGLE_ZERO, 0.0);
    paintMethod->ParsePath2D(path2d);
    EXPECT_TRUE(paintMethod->isPath2dChanged_);
}

/**
 * @tc.name: CustomPaintPath2dArcEllipseAngle005
 * @tc.desc: Test the function 'ParsePath2D' of the class 'CustomPaintPaintMethod' with a path2d
 *           ellipse of a full circle sweep.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintPath2dArcEllipseAngle005, TestSize.Level1)
{
    ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));

    /**
     * @tc.steps1: call the function ParsePath2D with a path2d ellipse of a full circle sweep.
     * @tc.expected: the path2d changed flag is set.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>(OFFSCREEN_WIDTH, OFFSCREEN_HEIGHT);
    ASSERT_NE(paintMethod, nullptr);
    ASSERT_FALSE(paintMethod->isPath2dChanged_);
    auto path2d = AceType::MakeRefPtr<CanvasPath2D>();
    ASSERT_NE(path2d, nullptr);
    path2d->Ellipse(ARC_CENTER_X, ARC_CENTER_Y, ARC_RADIUS_X, ARC_RADIUS_Y, ANGLE_ZERO, ANGLE_ZERO, ANGLE_TWO_PI, 0.0);
    paintMethod->ParsePath2D(path2d);
    EXPECT_TRUE(paintMethod->isPath2dChanged_);
}

/**
 * @tc.name: CustomPaintPath2dArcEllipseAngle006
 * @tc.desc: Test the function 'ParsePath2D' of the class 'CustomPaintPaintMethod' with a path2d
 *           ellipse of an over-full-circle sweep.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintPath2dArcEllipseAngle006, TestSize.Level1)
{
    ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));

    /**
     * @tc.steps1: call the function ParsePath2D with a path2d ellipse of an over-full-circle
     *             sweep.
     * @tc.expected: the path2d changed flag is set.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>(OFFSCREEN_WIDTH, OFFSCREEN_HEIGHT);
    ASSERT_NE(paintMethod, nullptr);
    ASSERT_FALSE(paintMethod->isPath2dChanged_);
    auto path2d = AceType::MakeRefPtr<CanvasPath2D>();
    ASSERT_NE(path2d, nullptr);
    path2d->Ellipse(
        ARC_CENTER_X, ARC_CENTER_Y, ARC_RADIUS_X, ARC_RADIUS_Y, ANGLE_ZERO, ANGLE_ZERO, ANGLE_OVER_FULL, 0.0);
    paintMethod->ParsePath2D(path2d);
    EXPECT_TRUE(paintMethod->isPath2dChanged_);
}

/**
 * @tc.name: CustomPaintPath2dArcEllipseAngle007
 * @tc.desc: Test the function 'ParsePath2D' of the class 'CustomPaintPaintMethod' with a path2d
 *           ellipse of equal start and end angles.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintPath2dArcEllipseAngle007, TestSize.Level1)
{
    ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));

    /**
     * @tc.steps1: call the function ParsePath2D with a path2d ellipse of equal start and end
     *             angles.
     * @tc.expected: the function returns early and the path2d changed flag stays false.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>(OFFSCREEN_WIDTH, OFFSCREEN_HEIGHT);
    ASSERT_NE(paintMethod, nullptr);
    ASSERT_FALSE(paintMethod->isPath2dChanged_);
    auto path2d = AceType::MakeRefPtr<CanvasPath2D>();
    ASSERT_NE(path2d, nullptr);
    path2d->Ellipse(
        ARC_CENTER_X, ARC_CENTER_Y, ARC_RADIUS_X, ARC_RADIUS_Y, ANGLE_ZERO, ANGLE_HALF_PI, ANGLE_HALF_PI, 0.0);
    paintMethod->ParsePath2D(path2d);
    EXPECT_FALSE(paintMethod->isPath2dChanged_);
}

/**
 * @tc.name: CustomPaintResetStatesApiGate001
 * @tc.desc: Test the function 'Reset' of the class 'OffscreenCanvasPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CustomPaintResetStatesApiGate001, TestSize.Level1)
{
    /**
     * @tc.steps1: set the api version to eighteen, dirty both path flags and call the function Reset.
     * @tc.expected: both path changed flags are cleared.
     */
    {
        ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));
        auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>(OFFSCREEN_WIDTH, OFFSCREEN_HEIGHT);
        ASSERT_NE(paintMethod, nullptr);
        paintMethod->LineTo(PATH2D_LINE_X, PATH2D_LINE_Y);
        auto path2d = AceType::MakeRefPtr<CanvasPath2D>();
        path2d->LineTo(PATH2D_LINE_X, PATH2D_LINE_Y);
        paintMethod->ParsePath2D(path2d);
        ASSERT_TRUE(paintMethod->isPathChanged_);
        ASSERT_TRUE(paintMethod->isPath2dChanged_);
        paintMethod->Reset();
        EXPECT_FALSE(paintMethod->isPathChanged_);
        EXPECT_FALSE(paintMethod->isPath2dChanged_);
    }

    /**
     * @tc.steps2: set the api version to ten and call the function Reset with both flags set.
     * @tc.expected: both path changed flags are kept.
     */
    {
        ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_TEN));
        auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>(OFFSCREEN_WIDTH, OFFSCREEN_HEIGHT);
        ASSERT_NE(paintMethod, nullptr);
        ASSERT_TRUE(paintMethod->isPathChanged_);
        ASSERT_TRUE(paintMethod->isPath2dChanged_);
        paintMethod->Reset();
        EXPECT_TRUE(paintMethod->isPathChanged_);
        EXPECT_TRUE(paintMethod->isPath2dChanged_);
    }
}

/**
 * @tc.name: CanvasPatternAnalyzerFeatureBattery001
 * @tc.desc: Test the functions 'StartImageAnalyzer/UpdateAnalyzerOverlay/ReleaseImageAnalyzer' of
 *           the class 'CanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CanvasPatternAnalyzerFeatureBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters and inject the mock analyzer manager.
     * @tc.expected: the analyzer feature is supported and the manager is non-null.
     */
    AnalyzerFeatureGuard featureGuard;
    auto frameNode = CreateCanvasNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CanvasPattern>();
    ASSERT_NE(pattern, nullptr);
    InjectMockAnalyzer(frameNode, pattern);

    EXPECT_TRUE(pattern->IsSupportImageAnalyzerFeature());
    EXPECT_NE(pattern->imageAnalyzerManager_, nullptr);

    /**
     * @tc.steps2: call the function StartImageAnalyzer with a null pixel map and a callback.
     * @tc.expected: the unsupported state is not reported.
     */
    bool unsupportedInvoked = false;
    OnAnalyzedCallback onAnalyzed;
    onAnalyzed = [&unsupportedInvoked](
                     ImageAnalyzerState state) { unsupportedInvoked = (state == ImageAnalyzerState::UNSUPPORTED); };
    pattern->StartImageAnalyzer(nullptr, onAnalyzed);
    EXPECT_FALSE(unsupportedInvoked);

    /**
     * @tc.steps3: attach a thumbnail pixel map and call the functions UpdateAnalyzerOverlay and
     *             ReleaseImageAnalyzer.
     * @tc.expected: the calls complete without crash.
     */
    auto thumbnailContext = AceType::MakeRefPtr<ThumbnailRenderContext>();
    ASSERT_NE(thumbnailContext, nullptr);
    thumbnailContext->thumbnail_ = AceType::MakeRefPtr<MockPixelMap>();
    frameNode->renderContext_ = thumbnailContext;
    pattern->UpdateAnalyzerOverlay();

    pattern->ReleaseImageAnalyzer();

    /**
     * @tc.steps4: call the function StartImageAnalyzer on a pattern without the analyzer manager.
     * @tc.expected: the unsupported state is reported.
     */
    auto plainFrameNode = CreateCanvasNode();
    ASSERT_NE(plainFrameNode, nullptr);
    auto plainPattern = plainFrameNode->GetPattern<CanvasPattern>();
    ASSERT_NE(plainPattern, nullptr);
    bool plainUnsupported = false;
    OnAnalyzedCallback plainCallback;
    plainCallback = [&plainUnsupported](
                        ImageAnalyzerState state) { plainUnsupported = (state == ImageAnalyzerState::UNSUPPORTED); };
    plainPattern->StartImageAnalyzer(nullptr, plainCallback);
    EXPECT_TRUE(plainUnsupported);
}

/**
 * @tc.name: CanvasPatternOnSizeChangedAnalyzer001
 * @tc.desc: Test the function 'OnSizeChanged' of the class 'CanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CanvasPatternOnSizeChangedAnalyzer001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters with a recording paint method and the mock analyzer injected.
     * @tc.expected: the analyzer feature is supported and the baseline canvas is non-null.
     */
    AnalyzerFeatureGuard featureGuard;
    auto frameNode = CreateCanvasNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CanvasPattern>();
    ASSERT_NE(pattern, nullptr);
    SetupRecordingPaintMethod(frameNode, pattern);
    auto canvasBaseline = pattern->paintMethod_->rsCanvas_;
    ASSERT_NE(canvasBaseline, nullptr);
    InjectMockAnalyzer(frameNode, pattern);
    EXPECT_TRUE(pattern->IsSupportImageAnalyzerFeature());

    /**
     * @tc.steps2: call the function OnSizeChanged with a frame size change and a pixel grid change.
     * @tc.expected: the surface is reset and the recording canvas is re-created.
     */
    DirtySwapConfig config;
    config.frameSizeChange = true;
    config.contentSizeChange = false;
    frameNode->GetGeometryNode()->SetPixelGridRoundSize(SizeF(PIXEL_GRID_WIDTH, PIXEL_GRID_HEIGHT));
    pattern->dirtyPixelGridRoundSize_ = SizeF(-1.0f, -1.0f);

    pattern->OnSizeChanged(config, true);
    EXPECT_TRUE(pattern->contentModifier_->needResetSurface_);
    EXPECT_NE(pattern->paintMethod_->rsCanvas_, canvasBaseline);
}

/**
 * @tc.name: CanvasPatternDestructorReleaseAnalyzer001
 * @tc.desc: Test the destructor of the class 'CanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintArcGradientAnalyzerTddTestNg, CanvasPatternDestructorReleaseAnalyzer001, TestSize.Level1)
{
    /**
     * @tc.steps1: create a canvas pattern with the mock analyzer injected and keep a weak reference.
     * @tc.expected: the analyzer feature is supported and the weak reference is valid.
     */
    AnalyzerFeatureGuard featureGuard;
    WeakPtr<CanvasPattern> weakPattern;
    {
        auto frameNode = CreateCanvasNode();
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<CanvasPattern>();
        ASSERT_NE(pattern, nullptr);
        InjectMockAnalyzer(frameNode, pattern);
        EXPECT_TRUE(pattern->IsSupportImageAnalyzerFeature());
        weakPattern = AceType::WeakClaim(AceType::RawPtr(pattern));
    }
    /**
     * @tc.steps2: destroy the frame node and the pattern by leaving the scope.
     * @tc.expected: the weak reference is invalidated and the analyzer is released.
     */
    EXPECT_TRUE(weakPattern.Invalid());
}
} // namespace OHOS::Ace::NG
