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
#include <cmath>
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
#include "base/memory/referenced.h"
#include "core/components_ng/image_provider/svg_dom_base.h"
#include "core/components_ng/pattern/canvas/custom_paint_paint_method.h"
#include "core/components_ng/pattern/canvas/offscreen_canvas_paint_method.h"
#include "core/components_ng/render/drawing.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr double LINE_TO_X = 1.0;
constexpr double LINE_TO_Y = 2.0;
constexpr double COMMAND_SECOND_X = 3.0;
constexpr double COMMAND_SECOND_Y = 4.0;
constexpr double ARC_TO_RADIUS = 5.0;
constexpr double BEZIER_CP2_X = 3.0;
constexpr double BEZIER_CP2_Y = 4.0;
constexpr double BEZIER_END_X = 5.0;
constexpr double BEZIER_END_Y = 6.0;
constexpr double QUAD_CP_X = 1.0;
constexpr double QUAD_CP_Y = 2.0;
constexpr double QUAD_END_X = 5.0;
constexpr double QUAD_END_Y = 6.0;
constexpr uint32_t MOCK_SAVE_COUNT = 2;
constexpr float SVG_CONTAINER_WIDTH = 10.0f;
constexpr float SVG_CONTAINER_HEIGHT = 10.0f;
constexpr double SVG_DX = 3.0;
constexpr double SVG_DY = 4.0;
constexpr double SVG_DWIDTH = 5.0;
constexpr double SVG_DHEIGHT = 6.0;
constexpr double SVG_SX = 1.0;
constexpr double SVG_SY = 2.0;
constexpr double SVG_SWIDTH = 2.0;
constexpr double SVG_SHEIGHT = 2.0;
constexpr int32_t INVALID_IMAGE_FLAG = 99;
constexpr float SHADOW_TEXT_WIDTH = 1.0f;

// Restores the MockContainer api target version on scope exit (apiVersion_ is a construction snapshot).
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

// Injects GetSaveCount for the Restore chain in-file.
class SaveCountCanvas final : public Testing::MockCanvas {
public:
    SaveCountCanvas() = default;
    ~SaveCountCanvas() override = default;
    uint32_t GetSaveCount() const override
    {
        return saveCount_;
    }
    uint32_t saveCount_ = 0;
};

// Records Layout and Paint calls so PaintStrokeTextShadow api gates are observable in-test.
class ShadowLayoutTypography final : public Testing::TestingTypography {
public:
    ShadowLayoutTypography() = default;
    ~ShadowLayoutTypography() override = default;
    void Layout(double width) override
    {
        ++layoutCallCount_;
        lastLayoutWidth_ = width;
    }
    void Paint(Testing::TestingCanvas* canvas, double x, double y) override
    {
        ++paintCallCount_;
    }
    int32_t layoutCallCount_ = 0;
    int32_t paintCallCount_ = 0;
    double lastLayoutWidth_ = 0.0;
};

// In-file SvgDomBase stub: DrawImage is recorded in-test.
class TestSvgDom final : public SvgDomBase {
    DECLARE_ACE_TYPE(TestSvgDom, SvgDomBase);
public:
    TestSvgDom() = default;
    ~TestSvgDom() override = default;
    SizeF GetContainerSize() const override
    {
        return containerSize_;
    }
    void SetContainerSize(const SizeF& containerSize) override {}
    void DrawImage(RSCanvas& canvas, const ImageFit& imageFit, const Size& layout) override
    {
        ++drawImageCallCount_;
        lastCanvas_ = &canvas;
        lastLayout_ = layout;
    }
    SizeF containerSize_ = SizeF(SVG_CONTAINER_WIDTH, SVG_CONTAINER_HEIGHT);
    int32_t drawImageCallCount_ = 0;
    RSCanvas* lastCanvas_ = nullptr;
    Size lastLayout_;
};

void BindMockCanvas(
    const RefPtr<OffscreenCanvasPaintMethod>& paintMethod, std::shared_ptr<Testing::MockCanvas>& mockCanvas)
{
    mockCanvas = std::make_shared<Testing::MockCanvas>();
    paintMethod->rsCanvas_ = mockCanvas;
}
} // namespace

class CustomPaintPath2dSaveRestoreTddTestNg : public testing::Test {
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
 * @tc.name: CustomPaintPath2dApiGateBattery001
 * @tc.desc: Test the functions 'Fill/Stroke/Clip' of the class 'CustomPaintPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintPath2dSaveRestoreTddTestNg, CustomPaintPath2dApiGateBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: set the api version to eighteen and initialize parameters with a path2d.
     * @tc.expected: All pointer is non-null and the path2d changed flag is true.
     */
    {
        ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));
        auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
        ASSERT_NE(paintMethod, nullptr);
        std::shared_ptr<Testing::MockCanvas> mockCanvas;
        BindMockCanvas(paintMethod, mockCanvas);
        auto path2d = AceType::MakeRefPtr<CanvasPath2D>();
        ASSERT_NE(path2d, nullptr);
        EXPECT_TRUE(paintMethod->isPath2dChanged_);

        /**
         * @tc.steps2: call the functions Fill, Stroke and Clip with the path2d.
         * @tc.expected: each call flushes the path and resets the path2d changed flag.
         */
        EXPECT_CALL(*mockCanvas, AttachBrush(_)).WillOnce(ReturnRef(*mockCanvas));
        EXPECT_CALL(*mockCanvas, DrawPath(_)).Times(1);
        EXPECT_CALL(*mockCanvas, DetachBrush()).WillOnce(ReturnRef(*mockCanvas));
        paintMethod->Fill(path2d);
        EXPECT_FALSE(paintMethod->isPath2dChanged_);

        EXPECT_CALL(*mockCanvas, AttachPen(_)).WillOnce(ReturnRef(*mockCanvas));
        EXPECT_CALL(*mockCanvas, DrawPath(_)).Times(1);
        EXPECT_CALL(*mockCanvas, DetachPen()).WillOnce(ReturnRef(*mockCanvas));
        paintMethod->Stroke(path2d);
        EXPECT_FALSE(paintMethod->isPath2dChanged_);

        EXPECT_CALL(*mockCanvas, ClipPath(_, _, _)).Times(1);
        paintMethod->Clip(path2d);
        EXPECT_FALSE(paintMethod->isPath2dChanged_);
    }

    /**
     * @tc.steps3: set the api version to ten and repeat the calls.
     * @tc.expected: the path2d changed flag stays true after each call.
     */
    {
        ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_TEN));
        auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
        ASSERT_NE(paintMethod, nullptr);
        std::shared_ptr<Testing::MockCanvas> mockCanvas;
        BindMockCanvas(paintMethod, mockCanvas);
        auto path2d = AceType::MakeRefPtr<CanvasPath2D>();
        ASSERT_NE(path2d, nullptr);
        EXPECT_TRUE(paintMethod->isPath2dChanged_);

        EXPECT_CALL(*mockCanvas, AttachBrush(_)).WillOnce(ReturnRef(*mockCanvas));
        EXPECT_CALL(*mockCanvas, DrawPath(_)).Times(1);
        EXPECT_CALL(*mockCanvas, DetachBrush()).WillOnce(ReturnRef(*mockCanvas));
        paintMethod->Fill(path2d);
        EXPECT_TRUE(paintMethod->isPath2dChanged_);

        EXPECT_CALL(*mockCanvas, AttachPen(_)).WillOnce(ReturnRef(*mockCanvas));
        EXPECT_CALL(*mockCanvas, DrawPath(_)).Times(1);
        EXPECT_CALL(*mockCanvas, DetachPen()).WillOnce(ReturnRef(*mockCanvas));
        paintMethod->Stroke(path2d);
        EXPECT_TRUE(paintMethod->isPath2dChanged_);

        EXPECT_CALL(*mockCanvas, ClipPath(_, _, _)).Times(1);
        paintMethod->Clip(path2d);
        EXPECT_TRUE(paintMethod->isPath2dChanged_);
    }
}

/**
 * @tc.name: CustomPaintBeginPathApiGate001
 * @tc.desc: Test the function 'BeginPath' of the class 'CustomPaintPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintPath2dSaveRestoreTddTestNg, CustomPaintBeginPathApiGate001, TestSize.Level1)
{
    /**
     * @tc.steps1: set the api version to eighteen and call the function BeginPath.
     * @tc.expected: the path changed flag is reset.
     */
    {
        ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));
        auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
        ASSERT_NE(paintMethod, nullptr);
        EXPECT_TRUE(paintMethod->isPathChanged_);
        paintMethod->BeginPath();
        EXPECT_FALSE(paintMethod->isPathChanged_);
    }

    /**
     * @tc.steps2: set the api version to ten and call the function BeginPath.
     * @tc.expected: the path changed flag is kept.
     */
    {
        ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_TEN));
        auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
        ASSERT_NE(paintMethod, nullptr);
        EXPECT_TRUE(paintMethod->isPathChanged_);
        paintMethod->BeginPath();
        EXPECT_TRUE(paintMethod->isPathChanged_);
    }
}

/**
 * @tc.name: CustomPaintPathCommandGateBattery001
 * @tc.desc: Test the functions 'LineTo/ArcTo/BezierCurveTo/QuadraticCurveTo' of the class
 *           'CustomPaintPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintPath2dSaveRestoreTddTestNg, CustomPaintPathCommandGateBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: set the api version to eighteen and create a paint method.
     * @tc.expected: the pointer is non-null.
     */
    ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);

    /**
     * @tc.steps2: call the function LineTo twice on an unchanged path.
     * @tc.expected: the path changed flag is set after each call.
     */
    paintMethod->BeginPath();
    ASSERT_FALSE(paintMethod->isPathChanged_);
    paintMethod->LineTo(LINE_TO_X, LINE_TO_Y);
    EXPECT_TRUE(paintMethod->isPathChanged_);
    paintMethod->LineTo(COMMAND_SECOND_X, COMMAND_SECOND_Y);
    EXPECT_TRUE(paintMethod->isPathChanged_);

    /**
     * @tc.steps3: call the function ArcTo twice on an unchanged path.
     * @tc.expected: the path changed flag is set after each call.
     */
    ArcToParam arcToParam = { LINE_TO_X, LINE_TO_Y, COMMAND_SECOND_X, COMMAND_SECOND_Y, ARC_TO_RADIUS };
    paintMethod->BeginPath();
    ASSERT_FALSE(paintMethod->isPathChanged_);
    paintMethod->ArcTo(arcToParam);
    EXPECT_TRUE(paintMethod->isPathChanged_);
    paintMethod->ArcTo(arcToParam);
    EXPECT_TRUE(paintMethod->isPathChanged_);

    /**
     * @tc.steps4: call the function BezierCurveTo twice on an unchanged path.
     * @tc.expected: the path changed flag is set after each call.
     */
    BezierCurveParam bezierParam = { LINE_TO_X, LINE_TO_Y, BEZIER_CP2_X, BEZIER_CP2_Y, BEZIER_END_X, BEZIER_END_Y };
    paintMethod->BeginPath();
    ASSERT_FALSE(paintMethod->isPathChanged_);
    paintMethod->BezierCurveTo(bezierParam);
    EXPECT_TRUE(paintMethod->isPathChanged_);
    paintMethod->BezierCurveTo(bezierParam);
    EXPECT_TRUE(paintMethod->isPathChanged_);

    /**
     * @tc.steps5: call the function QuadraticCurveTo twice on an unchanged path.
     * @tc.expected: the path changed flag is set after each call.
     */
    QuadraticCurveParam quadParam = { QUAD_CP_X, QUAD_CP_Y, QUAD_END_X, QUAD_END_Y };
    paintMethod->BeginPath();
    ASSERT_FALSE(paintMethod->isPathChanged_);
    paintMethod->QuadraticCurveTo(quadParam);
    EXPECT_TRUE(paintMethod->isPathChanged_);
    paintMethod->QuadraticCurveTo(quadParam);
    EXPECT_TRUE(paintMethod->isPathChanged_);
}

/**
 * @tc.name: CustomPaintSaveRestoreStack001
 * @tc.desc: Test the functions 'Save/Restore' of the class 'CustomPaintPaintMethod' with all
 *           four state stacks.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintPath2dSaveRestoreTddTestNg, CustomPaintSaveRestoreStack001, TestSize.Level1)
{
    /**
     * @tc.steps1: call the function Save with all four state stacks empty.
     * @tc.expected: the canvas save runs and all four state stacks grow to one entry.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    auto saveCanvas = std::make_shared<SaveCountCanvas>();
    paintMethod->rsCanvas_ = saveCanvas;
    paintMethod->SetAntialiasExt(true);
    paintMethod->state_.globalState.SetType(CompositeOperation::SOURCE_OVER);
    EXPECT_CALL(*saveCanvas, Save()).Times(1);
    paintMethod->Save();
    EXPECT_EQ(paintMethod->saveAntiAliasStates_.size(), 1u);
    EXPECT_EQ(paintMethod->saveStates_.size(), 1u);
    EXPECT_EQ(paintMethod->saveColorFilter_.size(), 1u);
    EXPECT_EQ(paintMethod->saveBlurFilter_.size(), 1u);

    /**
     * @tc.steps2: call the function Restore with every stack non-empty.
     * @tc.expected: the states are rolled back, the canvas restore runs and the stacks are
     *               cleared.
     */
    saveCanvas->saveCount_ = MOCK_SAVE_COUNT;
    paintMethod->SetAntialiasExt(false);
    paintMethod->state_.globalState.SetType(CompositeOperation::SOURCE_ATOP);
    paintMethod->colorFilter_ = nullptr;
    paintMethod->blurFilter_ = nullptr;
    EXPECT_CALL(*saveCanvas, Restore()).Times(1);
    paintMethod->Restore();
    EXPECT_TRUE(paintMethod->antiAlias_);
    EXPECT_TRUE(paintMethod->fontAntiAlias_.value_or(false));
    EXPECT_EQ(paintMethod->state_.globalState.GetType(), CompositeOperation::SOURCE_OVER);
    EXPECT_NE(paintMethod->colorFilter_, nullptr);
    EXPECT_NE(paintMethod->blurFilter_, nullptr);
    EXPECT_EQ(paintMethod->saveAntiAliasStates_.size(), 0u);
    EXPECT_EQ(paintMethod->saveStates_.size(), 0u);
    EXPECT_EQ(paintMethod->saveColorFilter_.size(), 0u);
    EXPECT_EQ(paintMethod->saveBlurFilter_.size(), 0u);
}

/**
 * @tc.name: CustomPaintSaveRestoreStack002
 * @tc.desc: Test the function 'Restore' of the class 'CustomPaintPaintMethod' with the
 *           anti-alias stack emptied.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintPath2dSaveRestoreTddTestNg, CustomPaintSaveRestoreStack002, TestSize.Level1)
{
    /**
     * @tc.steps1: call the function Restore with the anti-alias stack emptied.
     * @tc.expected: the canvas restore is skipped and the remaining stacks are untouched.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    auto saveCanvas = std::make_shared<SaveCountCanvas>();
    paintMethod->rsCanvas_ = saveCanvas;
    paintMethod->SetAntialiasExt(true);
    paintMethod->Save();
    saveCanvas->saveCount_ = MOCK_SAVE_COUNT;
    paintMethod->SetAntialiasExt(false);
    paintMethod->saveAntiAliasStates_.clear();
    EXPECT_CALL(*saveCanvas, Restore()).Times(0);
    paintMethod->Restore();
    EXPECT_FALSE(paintMethod->antiAlias_);
    EXPECT_EQ(paintMethod->saveAntiAliasStates_.size(), 0u);
    EXPECT_EQ(paintMethod->saveStates_.size(), 1u);
    EXPECT_EQ(paintMethod->saveColorFilter_.size(), 1u);
    EXPECT_EQ(paintMethod->saveBlurFilter_.size(), 1u);
}

/**
 * @tc.name: CustomPaintSaveRestoreStack003
 * @tc.desc: Test the function 'Restore' of the class 'CustomPaintPaintMethod' with the global
 *           state stack emptied.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintPath2dSaveRestoreTddTestNg, CustomPaintSaveRestoreStack003, TestSize.Level1)
{
    /**
     * @tc.steps1: call the function Restore with the global state stack emptied.
     * @tc.expected: the canvas restore is skipped and the remaining stacks are untouched.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    auto saveCanvas = std::make_shared<SaveCountCanvas>();
    paintMethod->rsCanvas_ = saveCanvas;
    paintMethod->SetAntialiasExt(true);
    paintMethod->Save();
    saveCanvas->saveCount_ = MOCK_SAVE_COUNT;
    paintMethod->SetAntialiasExt(false);
    paintMethod->saveStates_.clear();
    EXPECT_CALL(*saveCanvas, Restore()).Times(0);
    paintMethod->Restore();
    EXPECT_FALSE(paintMethod->antiAlias_);
    EXPECT_EQ(paintMethod->saveAntiAliasStates_.size(), 1u);
    EXPECT_EQ(paintMethod->saveStates_.size(), 0u);
    EXPECT_EQ(paintMethod->saveColorFilter_.size(), 1u);
    EXPECT_EQ(paintMethod->saveBlurFilter_.size(), 1u);
}

/**
 * @tc.name: CustomPaintSaveRestoreStack004
 * @tc.desc: Test the function 'Restore' of the class 'CustomPaintPaintMethod' with the color
 *           filter stack emptied.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintPath2dSaveRestoreTddTestNg, CustomPaintSaveRestoreStack004, TestSize.Level1)
{
    /**
     * @tc.steps1: call the function Restore with the color filter stack emptied.
     * @tc.expected: the canvas restore is skipped and the remaining stacks are untouched.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    auto saveCanvas = std::make_shared<SaveCountCanvas>();
    paintMethod->rsCanvas_ = saveCanvas;
    paintMethod->SetAntialiasExt(true);
    paintMethod->Save();
    saveCanvas->saveCount_ = MOCK_SAVE_COUNT;
    paintMethod->SetAntialiasExt(false);
    paintMethod->colorFilter_ = nullptr;
    paintMethod->saveColorFilter_.clear();
    EXPECT_CALL(*saveCanvas, Restore()).Times(0);
    paintMethod->Restore();
    EXPECT_FALSE(paintMethod->antiAlias_);
    EXPECT_EQ(paintMethod->colorFilter_, nullptr);
    EXPECT_EQ(paintMethod->saveAntiAliasStates_.size(), 1u);
    EXPECT_EQ(paintMethod->saveStates_.size(), 1u);
    EXPECT_EQ(paintMethod->saveColorFilter_.size(), 0u);
    EXPECT_EQ(paintMethod->saveBlurFilter_.size(), 1u);
}

/**
 * @tc.name: CustomPaintSaveRestoreStack005
 * @tc.desc: Test the function 'Restore' of the class 'CustomPaintPaintMethod' with the blur
 *           filter stack emptied.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintPath2dSaveRestoreTddTestNg, CustomPaintSaveRestoreStack005, TestSize.Level1)
{
    /**
     * @tc.steps1: call the function Restore with the blur filter stack emptied.
     * @tc.expected: the canvas restore is skipped and the remaining stacks are untouched.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    auto saveCanvas = std::make_shared<SaveCountCanvas>();
    paintMethod->rsCanvas_ = saveCanvas;
    paintMethod->SetAntialiasExt(true);
    paintMethod->Save();
    saveCanvas->saveCount_ = MOCK_SAVE_COUNT;
    paintMethod->SetAntialiasExt(false);
    paintMethod->blurFilter_ = nullptr;
    paintMethod->saveBlurFilter_.clear();
    EXPECT_CALL(*saveCanvas, Restore()).Times(0);
    paintMethod->Restore();
    EXPECT_FALSE(paintMethod->antiAlias_);
    EXPECT_EQ(paintMethod->blurFilter_, nullptr);
    EXPECT_EQ(paintMethod->saveAntiAliasStates_.size(), 1u);
    EXPECT_EQ(paintMethod->saveStates_.size(), 1u);
    EXPECT_EQ(paintMethod->saveColorFilter_.size(), 1u);
    EXPECT_EQ(paintMethod->saveBlurFilter_.size(), 0u);
}

/**
 * @tc.name: CustomPaintDrawSvgImageRect001
 * @tc.desc: Test the function 'DrawSvgImage' of the class 'CustomPaintPaintMethod' with flag
 *           zero, the src-only form.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintPath2dSaveRestoreTddTestNg, CustomPaintDrawSvgImageRect001, TestSize.Level1)
{
    // TestingRect width is left minus right, so captured rects follow that convention.
    /**
     * @tc.steps1: call the function DrawSvgImage with flag zero, the src-only form.
     * @tc.expected: the clip rect uses the full container at the offset, the scale is one and the
     *               svg is drawn.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    std::shared_ptr<Testing::MockCanvas> mockCanvas;
    BindMockCanvas(paintMethod, mockCanvas);
    auto svgDom = AceType::MakeRefPtr<TestSvgDom>();
    ASSERT_NE(svgDom, nullptr);
    Ace::CanvasImage canvasImage;
    canvasImage.flag = 0;
    canvasImage.dx = SVG_DX;
    canvasImage.dy = SVG_DY;
    Testing::TestingRect capturedDstRect;
    Testing::ClipOp capturedClipOp = Testing::ClipOp::DIFFERENCE;
    float translateX = 0.0f;
    float translateY = 0.0f;
    float scaleX = 0.0f;
    float scaleY = 0.0f;
    EXPECT_CALL(*mockCanvas, Save()).Times(1);
    EXPECT_CALL(*mockCanvas, ClipRect(_, _, _))
        .WillOnce(DoAll(SaveArg<0>(&capturedDstRect), SaveArg<1>(&capturedClipOp), Return()));
    EXPECT_CALL(*mockCanvas, Translate(_, _))
        .WillOnce(DoAll(SaveArg<0>(&translateX), SaveArg<1>(&translateY), Return()));
    EXPECT_CALL(*mockCanvas, Scale(_, _)).WillOnce(DoAll(SaveArg<0>(&scaleX), SaveArg<1>(&scaleY), Return()));
    EXPECT_CALL(*mockCanvas, Restore()).Times(1);
    paintMethod->DrawSvgImage(svgDom, canvasImage, ImageFit::NONE);
    EXPECT_FLOAT_EQ(capturedDstRect.GetLeft(), SVG_DX);
    EXPECT_FLOAT_EQ(capturedDstRect.GetTop(), SVG_DY);
    EXPECT_FLOAT_EQ(capturedDstRect.GetRight(), SVG_CONTAINER_WIDTH + SVG_DX);
    EXPECT_FLOAT_EQ(capturedDstRect.GetBottom(), SVG_CONTAINER_HEIGHT + SVG_DY);
    EXPECT_EQ(capturedClipOp, Testing::ClipOp::INTERSECT);
    EXPECT_FLOAT_EQ(translateX, SVG_DX);
    EXPECT_FLOAT_EQ(translateY, SVG_DY);
    EXPECT_FLOAT_EQ(scaleX, 1.0f);
    EXPECT_FLOAT_EQ(scaleY, 1.0f);
    EXPECT_EQ(svgDom->drawImageCallCount_, 1);
    EXPECT_EQ(svgDom->lastCanvas_, mockCanvas.get());
    EXPECT_DOUBLE_EQ(svgDom->lastLayout_.Width(), -SVG_CONTAINER_WIDTH);
    EXPECT_DOUBLE_EQ(svgDom->lastLayout_.Height(), SVG_CONTAINER_HEIGHT);
}

/**
 * @tc.name: CustomPaintDrawSvgImageRect002
 * @tc.desc: Test the function 'DrawSvgImage' of the class 'CustomPaintPaintMethod' with flag
 *           one, the destination size form.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintPath2dSaveRestoreTddTestNg, CustomPaintDrawSvgImageRect002, TestSize.Level1)
{
    // TestingRect width is left minus right, so captured rects follow that convention.
    /**
     * @tc.steps1: call the function DrawSvgImage with flag one, the destination size form.
     * @tc.expected: the clip rect and the scale use the destination size.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    std::shared_ptr<Testing::MockCanvas> mockCanvas;
    BindMockCanvas(paintMethod, mockCanvas);
    auto svgDom = AceType::MakeRefPtr<TestSvgDom>();
    ASSERT_NE(svgDom, nullptr);
    Ace::CanvasImage canvasImage;
    canvasImage.flag = 1;
    canvasImage.dx = SVG_DX;
    canvasImage.dy = SVG_DY;
    canvasImage.dWidth = SVG_DWIDTH;
    canvasImage.dHeight = SVG_DHEIGHT;
    Testing::TestingRect capturedDstRect;
    float translateX = 0.0f;
    float translateY = 0.0f;
    float scaleX = 0.0f;
    float scaleY = 0.0f;
    EXPECT_CALL(*mockCanvas, Save()).Times(1);
    EXPECT_CALL(*mockCanvas, ClipRect(_, _, _)).WillOnce(DoAll(SaveArg<0>(&capturedDstRect), Return()));
    EXPECT_CALL(*mockCanvas, Translate(_, _))
        .WillOnce(DoAll(SaveArg<0>(&translateX), SaveArg<1>(&translateY), Return()));
    EXPECT_CALL(*mockCanvas, Scale(_, _)).WillOnce(DoAll(SaveArg<0>(&scaleX), SaveArg<1>(&scaleY), Return()));
    EXPECT_CALL(*mockCanvas, Restore()).Times(1);
    paintMethod->DrawSvgImage(svgDom, canvasImage, ImageFit::NONE);
    EXPECT_FLOAT_EQ(capturedDstRect.GetLeft(), SVG_DX);
    EXPECT_FLOAT_EQ(capturedDstRect.GetTop(), SVG_DY);
    EXPECT_FLOAT_EQ(capturedDstRect.GetRight(), SVG_DWIDTH + SVG_DX);
    EXPECT_FLOAT_EQ(capturedDstRect.GetBottom(), SVG_DHEIGHT + SVG_DY);
    EXPECT_FLOAT_EQ(translateX, SVG_DX);
    EXPECT_FLOAT_EQ(translateY, SVG_DY);
    EXPECT_FLOAT_EQ(scaleX, SVG_DWIDTH / SVG_CONTAINER_WIDTH);
    EXPECT_FLOAT_EQ(scaleY, SVG_DHEIGHT / SVG_CONTAINER_HEIGHT);
    EXPECT_EQ(svgDom->drawImageCallCount_, 1);
    EXPECT_EQ(svgDom->lastCanvas_, mockCanvas.get());
    EXPECT_DOUBLE_EQ(svgDom->lastLayout_.Width(), -SVG_CONTAINER_WIDTH);
    EXPECT_DOUBLE_EQ(svgDom->lastLayout_.Height(), SVG_CONTAINER_HEIGHT);
}

/**
 * @tc.name: CustomPaintDrawSvgImageRect003
 * @tc.desc: Test the function 'DrawSvgImage' of the class 'CustomPaintPaintMethod' with flag
 *           two, the source and destination form.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintPath2dSaveRestoreTddTestNg, CustomPaintDrawSvgImageRect003, TestSize.Level1)
{
    // TestingRect width is left minus right, so captured rects follow that convention.
    /**
     * @tc.steps1: call the function DrawSvgImage with flag two, the source and destination form.
     * @tc.expected: the clip rect and the scale follow the source-destination ratio.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    std::shared_ptr<Testing::MockCanvas> mockCanvas;
    BindMockCanvas(paintMethod, mockCanvas);
    auto svgDom = AceType::MakeRefPtr<TestSvgDom>();
    ASSERT_NE(svgDom, nullptr);
    Ace::CanvasImage canvasImage;
    canvasImage.flag = 2;
    canvasImage.sx = SVG_SX;
    canvasImage.sy = SVG_SY;
    canvasImage.sWidth = SVG_SWIDTH;
    canvasImage.sHeight = SVG_SHEIGHT;
    canvasImage.dx = SVG_DX;
    canvasImage.dy = SVG_DY;
    canvasImage.dWidth = SVG_DWIDTH;
    canvasImage.dHeight = SVG_DHEIGHT;
    Testing::TestingRect capturedDstRect;
    float translateX = 0.0f;
    float translateY = 0.0f;
    float scaleX = 0.0f;
    float scaleY = 0.0f;
    EXPECT_CALL(*mockCanvas, Save()).Times(1);
    EXPECT_CALL(*mockCanvas, ClipRect(_, _, _)).WillOnce(DoAll(SaveArg<0>(&capturedDstRect), Return()));
    EXPECT_CALL(*mockCanvas, Translate(_, _))
        .WillOnce(DoAll(SaveArg<0>(&translateX), SaveArg<1>(&translateY), Return()));
    EXPECT_CALL(*mockCanvas, Scale(_, _)).WillOnce(DoAll(SaveArg<0>(&scaleX), SaveArg<1>(&scaleY), Return()));
    EXPECT_CALL(*mockCanvas, Restore()).Times(1);
    paintMethod->DrawSvgImage(svgDom, canvasImage, ImageFit::NONE);
    EXPECT_FLOAT_EQ(capturedDstRect.GetLeft(), SVG_DX);
    EXPECT_FLOAT_EQ(capturedDstRect.GetTop(), SVG_DY);
    EXPECT_FLOAT_EQ(capturedDstRect.GetRight(), SVG_DWIDTH + SVG_DX);
    EXPECT_FLOAT_EQ(capturedDstRect.GetBottom(), SVG_DHEIGHT + SVG_DY);
    EXPECT_FLOAT_EQ(translateX, SVG_DX - SVG_SX * (SVG_DWIDTH / SVG_SWIDTH));
    EXPECT_FLOAT_EQ(translateY, SVG_DY - SVG_SY * (SVG_DHEIGHT / SVG_SHEIGHT));
    EXPECT_FLOAT_EQ(scaleX, SVG_DWIDTH / SVG_SWIDTH);
    EXPECT_FLOAT_EQ(scaleY, SVG_DHEIGHT / SVG_SHEIGHT);
    EXPECT_EQ(svgDom->drawImageCallCount_, 1);
    EXPECT_EQ(svgDom->lastCanvas_, mockCanvas.get());
    EXPECT_DOUBLE_EQ(svgDom->lastLayout_.Width(), -SVG_SWIDTH);
    EXPECT_DOUBLE_EQ(svgDom->lastLayout_.Height(), SVG_SHEIGHT);
}

/**
 * @tc.name: CustomPaintDrawSvgImageRect004
 * @tc.desc: Test the function 'DrawSvgImage' of the class 'CustomPaintPaintMethod' with an
 *           out-of-range flag.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintPath2dSaveRestoreTddTestNg, CustomPaintDrawSvgImageRect004, TestSize.Level1)
{
    // TestingRect width is left minus right, so captured rects follow that convention.
    /**
     * @tc.steps1: call the function DrawSvgImage with an out-of-range flag.
     * @tc.expected: the rects are zero, the translate and scale are NaN and the svg is drawn with
     *               a zero layout.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    std::shared_ptr<Testing::MockCanvas> mockCanvas;
    BindMockCanvas(paintMethod, mockCanvas);
    auto svgDom = AceType::MakeRefPtr<TestSvgDom>();
    ASSERT_NE(svgDom, nullptr);
    Ace::CanvasImage canvasImage;
    canvasImage.flag = INVALID_IMAGE_FLAG;
    canvasImage.dx = SVG_DX;
    canvasImage.dy = SVG_DY;
    Testing::TestingRect capturedDstRect;
    float translateX = 0.0f;
    float translateY = 0.0f;
    float scaleX = 0.0f;
    float scaleY = 0.0f;
    EXPECT_CALL(*mockCanvas, Save()).Times(1);
    EXPECT_CALL(*mockCanvas, ClipRect(_, _, _)).WillOnce(DoAll(SaveArg<0>(&capturedDstRect), Return()));
    EXPECT_CALL(*mockCanvas, Translate(_, _))
        .WillOnce(DoAll(SaveArg<0>(&translateX), SaveArg<1>(&translateY), Return()));
    EXPECT_CALL(*mockCanvas, Scale(_, _)).WillOnce(DoAll(SaveArg<0>(&scaleX), SaveArg<1>(&scaleY), Return()));
    EXPECT_CALL(*mockCanvas, Restore()).Times(1);
    paintMethod->DrawSvgImage(svgDom, canvasImage, ImageFit::NONE);
    EXPECT_FLOAT_EQ(capturedDstRect.GetLeft(), 0.0f);
    EXPECT_FLOAT_EQ(capturedDstRect.GetTop(), 0.0f);
    EXPECT_FLOAT_EQ(capturedDstRect.GetRight(), 0.0f);
    EXPECT_FLOAT_EQ(capturedDstRect.GetBottom(), 0.0f);
    EXPECT_TRUE(std::isnan(translateX));
    EXPECT_TRUE(std::isnan(translateY));
    EXPECT_TRUE(std::isnan(scaleX));
    EXPECT_TRUE(std::isnan(scaleY));
    EXPECT_EQ(svgDom->drawImageCallCount_, 1);
    EXPECT_EQ(svgDom->lastCanvas_, mockCanvas.get());
    EXPECT_DOUBLE_EQ(svgDom->lastLayout_.Width(), 0.0);
    EXPECT_DOUBLE_EQ(svgDom->lastLayout_.Height(), 0.0);
}

/**
 * @tc.name: CustomPaintStrokeTextShadowApiGate001
 * @tc.desc: Test the function 'PaintStrokeTextShadow' of the class 'CustomPaintPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintPath2dSaveRestoreTddTestNg, CustomPaintStrokeTextShadowApiGate001, TestSize.Level1)
{
    /**
     * @tc.steps1: set the api version to thirteen with a non-source-over composite and call the
     *             function PaintStrokeTextShadow.
     * @tc.expected: a layer is saved, the layout runs at FLT_MAX and the shadow is painted.
     */
    {
        ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_THIRTEEN));
        auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
        ASSERT_NE(paintMethod, nullptr);
        std::shared_ptr<Testing::MockCanvas> mockCanvas;
        BindMockCanvas(paintMethod, mockCanvas);
        auto* shadowTypography = new ShadowLayoutTypography();
        paintMethod->shadowParagraph_.reset(shadowTypography);
        paintMethod->state_.globalState.SetType(CompositeOperation::SOURCE_ATOP);
        EXPECT_CALL(*mockCanvas, SaveLayer(_)).Times(1);
        EXPECT_CALL(*mockCanvas, Save()).Times(1);
        EXPECT_CALL(*mockCanvas, Restore()).Times(2);
        EXPECT_CALL(*mockCanvas, Scale(_, _)).Times(0);
        RSSaveLayerOps slo(nullptr, nullptr);
        paintMethod->PaintStrokeTextShadow(SHADOW_TEXT_WIDTH, 0.0, 0.0, std::nullopt, &slo);
        EXPECT_EQ(shadowTypography->layoutCallCount_, 1);
        EXPECT_DOUBLE_EQ(shadowTypography->lastLayoutWidth_, FLT_MAX);
        EXPECT_EQ(shadowTypography->paintCallCount_, 1);
    }

    /**
     * @tc.steps2: set the api version to twelve and call the function PaintStrokeTextShadow.
     * @tc.expected: no layer is saved and the shadow paragraph is still laid out and painted.
     */
    {
        ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
        auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>();
        ASSERT_NE(paintMethod, nullptr);
        std::shared_ptr<Testing::MockCanvas> mockCanvas;
        BindMockCanvas(paintMethod, mockCanvas);
        auto* shadowTypography = new ShadowLayoutTypography();
        paintMethod->shadowParagraph_.reset(shadowTypography);
        paintMethod->state_.globalState.SetType(CompositeOperation::SOURCE_ATOP);
        EXPECT_CALL(*mockCanvas, SaveLayer(_)).Times(0);
        EXPECT_CALL(*mockCanvas, Save()).Times(1);
        EXPECT_CALL(*mockCanvas, Restore()).Times(1);
        EXPECT_CALL(*mockCanvas, Scale(_, _)).Times(0);
        RSSaveLayerOps slo(nullptr, nullptr);
        paintMethod->PaintStrokeTextShadow(SHADOW_TEXT_WIDTH, 0.0, 0.0, std::nullopt, &slo);
        EXPECT_EQ(shadowTypography->layoutCallCount_, 1);
        EXPECT_DOUBLE_EQ(shadowTypography->lastLayoutWidth_, FLT_MAX);
        EXPECT_EQ(shadowTypography->paintCallCount_, 1);
    }
}
} // namespace OHOS::Ace::NG
