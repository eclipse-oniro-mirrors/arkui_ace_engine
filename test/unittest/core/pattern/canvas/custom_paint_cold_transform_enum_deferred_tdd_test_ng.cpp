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
#include <memory>
#include <optional>
#include <vector>

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"

#include "base/geometry/rect.h"
#include "base/geometry/size.h"
#include "core/components_ng/pattern/canvas/canvas_paint_method.h"
#include "core/components_ng/pattern/canvas/canvas_render_context_deferred.h"
#include "core/components_ng/pattern/canvas/custom_paint_paint_method.h"
#include "core/components_ng/render/drawing.h"
#include "core/pipeline/base/constants.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t API_VERSION_TEN = 10;
constexpr int32_t INVALID_ENUM_VALUE = 99;
constexpr float SCALE_X = 2.0f;
constexpr float SCALE_Y = 3.0f;
constexpr float TRANSLATE_X = 4.0f;
constexpr float TRANSLATE_Y = 5.0f;
constexpr double ROTATE_ANGLE = 30.0;
constexpr double CLEAR_RECT_X = 1.0;
constexpr double CLEAR_RECT_Y = 2.0;
constexpr double CLEAR_RECT_WIDTH = 3.0;
constexpr double CLEAR_RECT_HEIGHT = 4.0;
constexpr uint32_t DEFERRED_TASK_OVERFLOW_SIZE = 100000;
const Rect CLEAR_RECT(CLEAR_RECT_X, CLEAR_RECT_Y, CLEAR_RECT_WIDTH, CLEAR_RECT_HEIGHT);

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

// Records SetBlendMode so the ConvertEnumToDrawingEnum default side is observable in-test.
class RecordingBlendBrush final : public RSBrush {
public:
    RecordingBlendBrush() = default;
    ~RecordingBlendBrush() = default;
    void SetBlendMode(RSBlendMode mode) override
    {
        ++blendSetCount_;
        lastBlendMode_ = mode;
    }
    int32_t blendSetCount_ = 0;
    RSBlendMode lastBlendMode_ = RSBlendMode::MODULATE;
};

// Records join, cap and blend setters so the pen style conversions are observable in-test.
class RecordingStylePen final : public RSPen {
public:
    RecordingStylePen() = default;
    ~RecordingStylePen() = default;
    void SetJoinStyle(RSPen::JoinStyle js) override
    {
        ++joinSetCount_;
        lastJoinStyle_ = js;
    }
    void SetCapStyle(RSPen::CapStyle cs) override
    {
        ++capSetCount_;
        lastCapStyle_ = cs;
    }
    void SetBlendMode(RSBlendMode mode) override
    {
        ++blendSetCount_;
        lastBlendMode_ = mode;
    }
    int32_t joinSetCount_ = 0;
    int32_t capSetCount_ = 0;
    int32_t blendSetCount_ = 0;
    RSPen::JoinStyle lastJoinStyle_ = RSPen::JoinStyle::ROUND_JOIN;
    RSPen::CapStyle lastCapStyle_ = RSPen::CapStyle::SQUARE_CAP;
    RSBlendMode lastBlendMode_ = RSBlendMode::MODULATE;
};

// Counts ConcatMatrix so the Transform canvas delegate is observable in-test; SetMatrix and
// ResetMatrix are non-virtual no-ops in the host mock, those calls are only observed for no crash.
class RecordingMatrixCanvas final : public Testing::MockCanvas {
public:
    RecordingMatrixCanvas() = default;
    ~RecordingMatrixCanvas() override = default;
    void ConcatMatrix(const RSMatrix& matrix) override
    {
        ++concatMatrixCount_;
    }
    int32_t concatMatrixCount_ = 0;
};

void BindMockCanvas(const RefPtr<CanvasPaintMethod>& paintMethod, std::shared_ptr<Testing::MockCanvas>& mockCanvas)
{
    mockCanvas = std::make_shared<Testing::MockCanvas>();
    paintMethod->rsCanvas_ = mockCanvas;
}

void ExpectLayerCanvasCalls(Testing::MockCanvas& mockCanvas)
{
    EXPECT_CALL(mockCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(_)).WillRepeatedly(ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(ReturnRef(mockCanvas));
}
} // namespace

class CustomPaintColdTransformEnumDeferredTddTestNg : public testing::Test {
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
 * @tc.name: CustomPaintColdTransformDirectCall001
 * @tc.desc: Test the functions 'Scale/Rotate/Translate' of the class 'CustomPaintPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintColdTransformEnumDeferredTddTestNg, CustomPaintColdTransformDirectCall001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters with a recording matrix canvas.
     * @tc.expected: All pointer is non-null.
     */
    ApiVersionGuard apiGuard(API_VERSION_TEN);
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    auto matrixCanvas = std::make_shared<RecordingMatrixCanvas>();
    paintMethod->rsCanvas_ = matrixCanvas;

    /**
     * @tc.steps2: call the functions Scale, Rotate and Translate.
     * @tc.expected: the parameters are forwarded to the canvas and the rotate angle is converted
     *               to degrees.
     */
    float savedScaleX = 0.0f;
    float savedScaleY = 0.0f;
    EXPECT_CALL(*matrixCanvas, Scale(_, _))
        .WillOnce(DoAll(SaveArg<0>(&savedScaleX), SaveArg<1>(&savedScaleY), Return()));
    paintMethod->Scale(SCALE_X, SCALE_Y);
    EXPECT_FLOAT_EQ(savedScaleX, SCALE_X);
    EXPECT_FLOAT_EQ(savedScaleY, SCALE_Y);

    float savedRotateDeg = 0.0f;
    EXPECT_CALL(*matrixCanvas, Rotate(_)).WillOnce(DoAll(SaveArg<0>(&savedRotateDeg), Return()));
    paintMethod->Rotate(ROTATE_ANGLE);
    EXPECT_FLOAT_EQ(savedRotateDeg, static_cast<float>(ROTATE_ANGLE * 180 / ACE_PI));

    float savedTranslateX = 0.0f;
    float savedTranslateY = 0.0f;
    EXPECT_CALL(*matrixCanvas, Translate(_, _))
        .WillOnce(DoAll(SaveArg<0>(&savedTranslateX), SaveArg<1>(&savedTranslateY), Return()));
    paintMethod->Translate(TRANSLATE_X, TRANSLATE_Y);
    EXPECT_FLOAT_EQ(savedTranslateX, TRANSLATE_X);
    EXPECT_FLOAT_EQ(savedTranslateY, TRANSLATE_Y);
}

/**
 * @tc.name: CustomPaintColdTransformDirectCall002
 * @tc.desc: Test the functions 'Transform/ResetTransform/SetTransform' of the class
 *           'CustomPaintPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintColdTransformEnumDeferredTddTestNg, CustomPaintColdTransformDirectCall002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters with a recording matrix canvas.
     * @tc.expected: All pointer is non-null.
     */
    ApiVersionGuard apiGuard(API_VERSION_TEN);
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    auto matrixCanvas = std::make_shared<RecordingMatrixCanvas>();
    paintMethod->rsCanvas_ = matrixCanvas;

    /**
     * @tc.steps2: call the functions Transform, ResetTransform and SetTransform.
     * @tc.expected: the matrix is concatenated once for Transform and the other calls complete
     *               without crash.
     */
    TransformParam transformParam;
    transformParam.scaleX = SCALE_X;
    transformParam.scaleY = SCALE_Y;
    transformParam.translateX = TRANSLATE_X;
    transformParam.translateY = TRANSLATE_Y;
    EXPECT_EQ(matrixCanvas->concatMatrixCount_, 0);
    paintMethod->Transform(transformParam);
    EXPECT_EQ(matrixCanvas->concatMatrixCount_, 1);

    paintMethod->ResetTransform();
    EXPECT_EQ(matrixCanvas->concatMatrixCount_, 1);

    TransformParam setTransformParam;
    setTransformParam.scaleX = SCALE_X;
    setTransformParam.skewX = 1.0;
    setTransformParam.translateX = TRANSLATE_X;
    setTransformParam.skewY = 2.0;
    setTransformParam.scaleY = SCALE_Y;
    setTransformParam.translateY = TRANSLATE_Y;
    paintMethod->SetTransform(setTransformParam);
    EXPECT_EQ(matrixCanvas->concatMatrixCount_, 1);
}

/**
 * @tc.name: CustomPaintColdTransformDirectCall003
 * @tc.desc: Test the function 'ClearRect' of the class 'CustomPaintPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintColdTransformEnumDeferredTddTestNg, CustomPaintColdTransformDirectCall003, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters with a recording matrix canvas.
     * @tc.expected: All pointer is non-null.
     */
    ApiVersionGuard apiGuard(API_VERSION_TEN);
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    auto matrixCanvas = std::make_shared<RecordingMatrixCanvas>();
    paintMethod->rsCanvas_ = matrixCanvas;

    /**
     * @tc.steps2: call the function ClearRect.
     * @tc.expected: the rect is forwarded to the canvas.
     */
    Testing::TestingRect savedClearRect;
    ExpectLayerCanvasCalls(*matrixCanvas);
    EXPECT_CALL(*matrixCanvas, DrawRect(_)).WillOnce(DoAll(SaveArg<0>(&savedClearRect), Return()));
    paintMethod->ClearRect(CLEAR_RECT);
    EXPECT_FLOAT_EQ(savedClearRect.GetLeft(), CLEAR_RECT_X);
    EXPECT_FLOAT_EQ(savedClearRect.GetTop(), CLEAR_RECT_Y);
    EXPECT_FLOAT_EQ(savedClearRect.GetRight(), CLEAR_RECT_X + CLEAR_RECT_WIDTH);
    EXPECT_FLOAT_EQ(savedClearRect.GetBottom(), CLEAR_RECT_Y + CLEAR_RECT_HEIGHT);
}

/**
 * @tc.name: CustomPaintColdTransformDirectCall004
 * @tc.desc: Test the function 'Clip' of the class 'CustomPaintPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintColdTransformEnumDeferredTddTestNg, CustomPaintColdTransformDirectCall004, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters with a recording matrix canvas.
     * @tc.expected: All pointer is non-null.
     */
    ApiVersionGuard apiGuard(API_VERSION_TEN);
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    auto matrixCanvas = std::make_shared<RecordingMatrixCanvas>();
    paintMethod->rsCanvas_ = matrixCanvas;

    /**
     * @tc.steps2: call the function Clip.
     * @tc.expected: the clip anti-alias is false.
     */
    bool savedClipAntiAlias = true;
    EXPECT_CALL(*matrixCanvas, ClipPath(_, RSClipOp::INTERSECT, _))
        .WillOnce(DoAll(SaveArg<2>(&savedClipAntiAlias), Return()));
    paintMethod->Clip();
    EXPECT_FALSE(savedClipAntiAlias);
}

/**
 * @tc.name: CustomPaintColdTransformDirectCall005
 * @tc.desc: Test the functions 'SaveLayer/RestoreLayer' of the class 'CustomPaintPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintColdTransformEnumDeferredTddTestNg, CustomPaintColdTransformDirectCall005, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters with a recording matrix canvas.
     * @tc.expected: All pointer is non-null.
     */
    ApiVersionGuard apiGuard(API_VERSION_TEN);
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    auto matrixCanvas = std::make_shared<RecordingMatrixCanvas>();
    paintMethod->rsCanvas_ = matrixCanvas;

    /**
     * @tc.steps2: call the functions SaveLayer and RestoreLayer.
     * @tc.expected: both are forwarded to the canvas.
     */
    EXPECT_CALL(*matrixCanvas, SaveLayer(_)).Times(1).WillOnce(Return());
    paintMethod->SaveLayer();

    EXPECT_CALL(*matrixCanvas, Restore()).Times(1).WillOnce(Return());
    paintMethod->RestoreLayer();
}

/**
 * @tc.name: CustomPaintConvertEnumDefault001
 * @tc.desc: Test the function 'InitPaintBlend' of the class 'CustomPaintPaintMethod' with an
 *           invalid composite type and the XOR composite type.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintColdTransformEnumDeferredTddTestNg, CustomPaintConvertEnumDefault001, TestSize.Level1)
{
    ApiVersionGuard apiGuard(API_VERSION_TEN);

    /**
     * @tc.steps1: set an invalid composite type and call the function InitPaintBlend.
     * @tc.expected: the default source over blend mode is applied.
     */
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    paintMethod->SetCompositeType(static_cast<CompositeOperation>(INVALID_ENUM_VALUE));
    RecordingBlendBrush missBrush;
    paintMethod->InitPaintBlend(missBrush);
    EXPECT_EQ(missBrush.blendSetCount_, 1);
    EXPECT_EQ(missBrush.lastBlendMode_, RSBlendMode::SRC_OVER);
    /**
     * @tc.steps2: set the XOR composite type, call the function InitPaintBlend again and call
     *             the function FillRect.
     * @tc.expected: the table blend mode is applied and the rect draw completes without crash.
     */
    paintMethod->SetCompositeType(CompositeOperation::XOR);
    RecordingBlendBrush hitBrush;
    paintMethod->InitPaintBlend(hitBrush);
    EXPECT_EQ(hitBrush.lastBlendMode_, RSBlendMode::XOR);
    std::shared_ptr<Testing::MockCanvas> mockCanvas;
    BindMockCanvas(paintMethod, mockCanvas);
    ExpectLayerCanvasCalls(*mockCanvas);
    EXPECT_CALL(*mockCanvas, SaveLayer(_)).Times(1).WillOnce(Return());
    EXPECT_CALL(*mockCanvas, DrawRect(_)).Times(1).WillOnce(Return());
    EXPECT_CALL(*mockCanvas, Restore()).Times(1).WillOnce(Return());
    paintMethod->FillRect(CLEAR_RECT);
}

/**
 * @tc.name: CustomPaintConvertEnumDefault002
 * @tc.desc: Test the function 'GetStrokePaint' of the class 'CustomPaintPaintMethod' with an
 *           invalid line join and the BEVEL line join.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintColdTransformEnumDeferredTddTestNg, CustomPaintConvertEnumDefault002, TestSize.Level1)
{
    ApiVersionGuard apiGuard(API_VERSION_TEN);

    /**
     * @tc.steps1: set an invalid line join and call the function GetStrokePaint.
     * @tc.expected: the default miter join is applied.
     */
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    paintMethod->SetLineJoin(static_cast<LineJoinStyle>(INVALID_ENUM_VALUE));
    RecordingStylePen missPen;
    RSSamplingOptions options;
    paintMethod->GetStrokePaint(missPen, options);
    EXPECT_EQ(missPen.joinSetCount_, 1);
    EXPECT_EQ(missPen.lastJoinStyle_, RSPen::JoinStyle::MITER_JOIN);
    /**
     * @tc.steps2: set the BEVEL line join and call the function GetStrokePaint again.
     * @tc.expected: the table join is applied.
     */
    paintMethod->SetLineJoin(LineJoinStyle::BEVEL);
    RecordingStylePen hitPen;
    paintMethod->GetStrokePaint(hitPen, options);
    EXPECT_EQ(hitPen.lastJoinStyle_, RSPen::JoinStyle::BEVEL_JOIN);
}

/**
 * @tc.name: CustomPaintConvertEnumDefault003
 * @tc.desc: Test the function 'GetStrokePaint' of the class 'CustomPaintPaintMethod' with an
 *           invalid line cap and the ROUND line cap.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintColdTransformEnumDeferredTddTestNg, CustomPaintConvertEnumDefault003, TestSize.Level1)
{
    ApiVersionGuard apiGuard(API_VERSION_TEN);

    /**
     * @tc.steps1: set an invalid line cap and call the function GetStrokePaint.
     * @tc.expected: the default flat cap is applied.
     */
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    paintMethod->SetLineCap(static_cast<LineCapStyle>(INVALID_ENUM_VALUE));
    RecordingStylePen missPen;
    RSSamplingOptions options;
    paintMethod->GetStrokePaint(missPen, options);
    EXPECT_EQ(missPen.capSetCount_, 1);
    EXPECT_EQ(missPen.lastCapStyle_, RSPen::CapStyle::FLAT_CAP);
    /**
     * @tc.steps2: set the ROUND line cap and call the functions GetStrokePaint and StrokeRect.
     * @tc.expected: the table cap is applied and the rect stroke completes without crash.
     */
    paintMethod->SetLineCap(LineCapStyle::ROUND);
    paintMethod->SetCompositeType(static_cast<CompositeOperation>(INVALID_ENUM_VALUE));
    RecordingStylePen hitPen;
    paintMethod->GetStrokePaint(hitPen, options);
    EXPECT_EQ(hitPen.lastCapStyle_, RSPen::CapStyle::ROUND_CAP);
    std::shared_ptr<Testing::MockCanvas> mockCanvas;
    BindMockCanvas(paintMethod, mockCanvas);
    ExpectLayerCanvasCalls(*mockCanvas);
    EXPECT_CALL(*mockCanvas, SaveLayer(_)).Times(1).WillOnce(Return());
    EXPECT_CALL(*mockCanvas, DrawRect(_)).Times(1).WillOnce(Return());
    EXPECT_CALL(*mockCanvas, Restore()).Times(1).WillOnce(Return());
    paintMethod->StrokeRect(CLEAR_RECT);
}

/**
 * @tc.name: CanvasRenderContextDeferredPushTaskOverflow001
 * @tc.desc: Test the function 'PushTask' of the class 'CanvasRenderContextDeferred'.
 * @tc.type: FUNC
 */
HWTEST_F(CustomPaintColdTransformEnumDeferredTddTestNg, CanvasRenderContextDeferredPushTaskOverflow001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters and bind the deferred context.
     * @tc.expected: All pointer is non-null and no render is needed.
     */
    auto paintMethod = AceType::MakeRefPtr<CanvasPaintMethod>();
    ASSERT_NE(paintMethod, nullptr);
    auto deferredContext = AceType::MakeRefPtr<CanvasRenderContextDeferred>();
    ASSERT_NE(deferredContext, nullptr);
    deferredContext->SetPaintMethod(AceType::RawPtr(paintMethod));
    EXPECT_FALSE(deferredContext->NeedRender());

    /**
     * @tc.steps2: push tasks into the deferred context until one hundred thousand tasks are held.
     * @tc.expected: the need render flag becomes true without crash.
     */
    int32_t ranTaskCount = 0;
    for (uint32_t i = 0; i < DEFERRED_TASK_OVERFLOW_SIZE; i++) {
        deferredContext->PushTask([&ranTaskCount](CanvasPaintMethod&) { ++ranTaskCount; });
    }
    EXPECT_TRUE(deferredContext->NeedRender());

    /**
     * @tc.steps3: push one more task and call the function FlushTask.
     * @tc.expected: all tasks run in order and the need render flag is cleared.
     */
    deferredContext->PushTask([&ranTaskCount](CanvasPaintMethod&) { ++ranTaskCount; });
    EXPECT_TRUE(deferredContext->NeedRender());

    deferredContext->FlushTask();
    EXPECT_EQ(ranTaskCount, static_cast<int32_t>(DEFERRED_TASK_OVERFLOW_SIZE) + 1);
    EXPECT_FALSE(deferredContext->NeedRender());
}
} // namespace OHOS::Ace::NG
