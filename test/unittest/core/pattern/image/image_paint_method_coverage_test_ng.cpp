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

#include "image_base.h"

#include "core/components/common/layout/constants.h"
#include "core/components_ng/pattern/image/image_paint_method.h"

namespace OHOS::Ace::NG {

class ImagePaintMethodCoverageTestNg : public ImageBases {};

namespace {
constexpr unsigned int TOP_LEFT = 0;
constexpr unsigned int TOP_RIGHT = 1;
constexpr unsigned int BOTTOM_LEFT = 2;
constexpr unsigned int BOTTOM_RIGHT = 3;

class CoveragePlainCanvasImage : public MockCanvasImage {
    DECLARE_ACE_TYPE(CoveragePlainCanvasImage, MockCanvasImage);
public:
    bool IsHdrPixelMap() override
    {
        return false;
    }
};

class CoverageDrawingColorFilter : public DrawingColorFilter {
    DECLARE_ACE_TYPE(CoverageDrawingColorFilter, DrawingColorFilter);
public:
    void* GetDrawingColorFilterSptrAddr() override
    {
        return &marker_;
    }
    napi_value GetDrawingColorFilterNapiValue(NativeEngine* nativeEngine) override
    {
        return nullptr;
    }

private:
    int32_t marker_ = 7;
};
} // namespace

/**
 * @tc.name: ImagePaintMethodNormalizeRadiusBattery001
 * @tc.desc: G1 battery. NormalizeRadius corner clamp, both sides of the X and Y compare
 *  arms, with UpdateBorderRadius proceeding past the optional guard.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePaintMethodCoverageTestNg, ImagePaintMethodNormalizeRadiusBattery001, TestSize.Level1)
{
    auto frameNode = ImagePaintMethodCoverageTestNg::CreateImageNode(IMAGE_SRC_URL, ALT_SRC_URL);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto canvasImage = AceType::MakeRefPtr<MockCanvasImage>();
    canvasImage->SetPaintConfig(ImagePaintConfig());
    ImagePaintMethodConfig paintMethodConfig;
    paintMethodConfig.selected = true;
    auto paintMethod = AceType::MakeRefPtr<ImagePaintMethod>(canvasImage, paintMethodConfig);
    ASSERT_NE(paintMethod, nullptr);
    auto geometryNode = frameNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentSize(SizeF(100.0f, 100.0f));
    auto paintWrapper = frameNode->CreatePaintWrapper();
    ASSERT_NE(paintWrapper, nullptr);
    PaintWrapper* paintWrapperRaw = AceType::RawPtr(paintWrapper);
    auto& config = canvasImage->GetPaintConfig();

    BorderRadiusProperty smallRadius(Dimension(10.0));
    frameNode->GetRenderContext()->UpdateBorderRadius(smallRadius);
    paintMethod->UpdateBorderRadius(paintWrapperRaw);
    ASSERT_NE(config.borderRadiusXY_, nullptr);
    for (const auto& corner : *config.borderRadiusXY_) {
        EXPECT_FLOAT_EQ(corner.GetX(), 10.0f);
        EXPECT_FLOAT_EQ(corner.GetY(), 10.0f);
    }

    BorderRadiusProperty hugeRadius(Dimension(500.0));
    frameNode->GetRenderContext()->UpdateBorderRadius(hugeRadius);
    paintMethod->UpdateBorderRadius(paintWrapperRaw);
    ASSERT_NE(config.borderRadiusXY_, nullptr);
    for (const auto& corner : *config.borderRadiusXY_) {
        EXPECT_FLOAT_EQ(corner.GetX(), 50.0f);
        EXPECT_FLOAT_EQ(corner.GetY(), 50.0f);
    }
}

/**
 * @tc.name: ImagePaintMethodBorderWidthRadiusBattery001
 * @tc.desc: G1 battery. UpdateBorderRadius concentric adjustment per border side,
 *  both sides of the width presence guard and of each per-dimen guard.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePaintMethodCoverageTestNg, ImagePaintMethodBorderWidthRadiusBattery001, TestSize.Level1)
{
    auto frameNode = ImagePaintMethodCoverageTestNg::CreateImageNode(IMAGE_SRC_URL, ALT_SRC_URL);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto canvasImage = AceType::MakeRefPtr<MockCanvasImage>();
    canvasImage->SetPaintConfig(ImagePaintConfig());
    ImagePaintMethodConfig paintMethodConfig;
    paintMethodConfig.selected = true;
    auto paintMethod = AceType::MakeRefPtr<ImagePaintMethod>(canvasImage, paintMethodConfig);
    ASSERT_NE(paintMethod, nullptr);
    auto geometryNode = frameNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentSize(SizeF(1000.0f, 1000.0f));
    auto paintWrapper = frameNode->CreatePaintWrapper();
    ASSERT_NE(paintWrapper, nullptr);
    PaintWrapper* paintWrapperRaw = AceType::RawPtr(paintWrapper);
    auto& config = canvasImage->GetPaintConfig();

    BorderRadiusProperty baseRadius(Dimension(60.0));
    frameNode->GetRenderContext()->UpdateBorderRadius(baseRadius);
    paintMethod->UpdateBorderRadius(paintWrapperRaw);
    ASSERT_NE(config.borderRadiusXY_, nullptr);
    for (const auto& corner : *config.borderRadiusXY_) {
        EXPECT_FLOAT_EQ(corner.GetX(), 60.0f);
        EXPECT_FLOAT_EQ(corner.GetY(), 60.0f);
    }

    BorderRadiusProperty allSideRadius(Dimension(90.0));
    frameNode->GetRenderContext()->UpdateBorderRadius(allSideRadius);
    BorderWidthProperty allWidth;
    allWidth.leftDimen = Dimension(5.0);
    allWidth.rightDimen = Dimension(6.0);
    allWidth.topDimen = Dimension(7.0);
    allWidth.bottomDimen = Dimension(8.0);
    frameNode->GetRenderContext()->UpdateBorderWidth(allWidth);
    paintMethod->UpdateBorderRadius(paintWrapperRaw);
    ASSERT_NE(config.borderRadiusXY_, nullptr);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[TOP_LEFT].GetX(), 85.0f);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[BOTTOM_LEFT].GetX(), 85.0f);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[TOP_RIGHT].GetX(), 84.0f);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[BOTTOM_RIGHT].GetX(), 84.0f);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[TOP_LEFT].GetY(), 83.0f);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[TOP_RIGHT].GetY(), 83.0f);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[BOTTOM_LEFT].GetY(), 82.0f);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[BOTTOM_RIGHT].GetY(), 82.0f);
}

/**
 * @tc.name: ImagePaintMethodBorderWidthRadiusBattery002
 * @tc.desc: G1 battery. UpdateBorderRadius concentric adjustment per border side,
 *  both sides of the width presence guard and of each per-dimen guard.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePaintMethodCoverageTestNg, ImagePaintMethodBorderWidthRadiusBattery002, TestSize.Level1)
{
    auto frameNode = ImagePaintMethodCoverageTestNg::CreateImageNode(IMAGE_SRC_URL, ALT_SRC_URL);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto canvasImage = AceType::MakeRefPtr<MockCanvasImage>();
    canvasImage->SetPaintConfig(ImagePaintConfig());
    ImagePaintMethodConfig paintMethodConfig;
    paintMethodConfig.selected = true;
    auto paintMethod = AceType::MakeRefPtr<ImagePaintMethod>(canvasImage, paintMethodConfig);
    ASSERT_NE(paintMethod, nullptr);
    auto geometryNode = frameNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentSize(SizeF(1000.0f, 1000.0f));
    auto paintWrapper = frameNode->CreatePaintWrapper();
    ASSERT_NE(paintWrapper, nullptr);
    PaintWrapper* paintWrapperRaw = AceType::RawPtr(paintWrapper);
    auto& config = canvasImage->GetPaintConfig();
    BorderRadiusProperty partialRadius(Dimension(70.0));
    frameNode->GetRenderContext()->UpdateBorderRadius(partialRadius);
    BorderWidthProperty bottomOnlyWidth;
    bottomOnlyWidth.bottomDimen = Dimension(9.0);
    frameNode->GetRenderContext()->UpdateBorderWidth(bottomOnlyWidth);
    paintMethod->UpdateBorderRadius(paintWrapperRaw);
    ASSERT_NE(config.borderRadiusXY_, nullptr);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[TOP_LEFT].GetX(), 70.0f);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[TOP_LEFT].GetY(), 70.0f);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[TOP_RIGHT].GetX(), 70.0f);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[TOP_RIGHT].GetY(), 70.0f);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[BOTTOM_LEFT].GetX(), 70.0f);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[BOTTOM_RIGHT].GetX(), 70.0f);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[BOTTOM_LEFT].GetY(), 61.0f);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[BOTTOM_RIGHT].GetY(), 61.0f);
    BorderWidthProperty leftOnlyWidth;
    leftOnlyWidth.leftDimen = Dimension(10.0);
    frameNode->GetRenderContext()->UpdateBorderWidth(leftOnlyWidth);
    paintMethod->UpdateBorderRadius(paintWrapperRaw);
    ASSERT_NE(config.borderRadiusXY_, nullptr);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[TOP_LEFT].GetX(), 60.0f);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[BOTTOM_LEFT].GetX(), 60.0f);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[TOP_RIGHT].GetX(), 70.0f);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[BOTTOM_RIGHT].GetX(), 70.0f);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[TOP_LEFT].GetY(), 70.0f);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[TOP_RIGHT].GetY(), 70.0f);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[BOTTOM_LEFT].GetY(), 70.0f);
    EXPECT_FLOAT_EQ((*config.borderRadiusXY_)[BOTTOM_RIGHT].GetY(), 70.0f);
}

/**
 * @tc.name: ImagePaintMethodPaintConfigFiltersBattery001
 * @tc.desc: G1 battery. UpdatePaintConfig takes the has-value sides of the color filter
 *  matrix and drawing filter guards and copies both into the paint config.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePaintMethodCoverageTestNg, ImagePaintMethodPaintConfigFiltersBattery001, TestSize.Level1)
{
    auto frameNode = ImagePaintMethodCoverageTestNg::CreateImageNode(IMAGE_SRC_URL, ALT_SRC_URL);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto canvasImage = AceType::MakeRefPtr<MockCanvasImage>();
    canvasImage->SetPaintConfig(ImagePaintConfig());
    ImagePaintMethodConfig paintMethodConfig;
    auto paintMethod = AceType::MakeRefPtr<ImagePaintMethod>(canvasImage, paintMethodConfig);
    ASSERT_NE(paintMethod, nullptr);
    auto renderProps = frameNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(renderProps, nullptr);
    std::vector<float> matrix20 { 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f,
        11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f, 17.0f, 18.0f, 19.0f, 20.0f };
    auto drawingFilter = AceType::MakeRefPtr<CoverageDrawingColorFilter>();
    renderProps->UpdateColorFilter(matrix20);
    renderProps->UpdateDrawingColorFilter(drawingFilter);
    auto geometryNode = frameNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentSize(SizeF(400.0f, 500.0f));
    auto paintWrapper = frameNode->CreatePaintWrapper();
    ASSERT_NE(paintWrapper, nullptr);

    paintMethod->UpdatePaintConfig(AceType::RawPtr(paintWrapper));
    auto& config = canvasImage->GetPaintConfig();
    ASSERT_NE(config.colorFilter_.colorFilterMatrix_, nullptr);
    EXPECT_EQ(config.colorFilter_.colorFilterMatrix_->size(), matrix20.size());
    EXPECT_FLOAT_EQ(config.colorFilter_.colorFilterMatrix_->at(0), 1.0f);
    EXPECT_FLOAT_EQ(config.colorFilter_.colorFilterMatrix_->at(19), 20.0f);
    EXPECT_NE(config.colorFilter_.colorFilterDrawing_.GetRawPtr(), nullptr);
    EXPECT_EQ(config.colorFilter_.colorFilterDrawing_, drawingFilter);
}

/**
 * @tc.name: ImagePaintMethodPaintConfigNoCtxBattery001
 * @tc.desc: G1 battery. UpdatePaintConfig with a paint wrapper without render context:
 *  obscured reasons keep their previous value and the HDR condition short-circuits on
 *  the null context side; the same setup with a context clears them again.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePaintMethodCoverageTestNg, ImagePaintMethodPaintConfigNoCtxBattery001, TestSize.Level1)
{
    auto frameNode = ImagePaintMethodCoverageTestNg::CreateImageNode(IMAGE_SRC_URL, ALT_SRC_URL);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto canvasImage = AceType::MakeRefPtr<MockCanvasImage>();
    ImagePaintConfig initialConfig;
    initialConfig.obscuredReasons_ = { ObscuredReasons::PLACEHOLDER };
    canvasImage->SetPaintConfig(initialConfig);
    ImagePaintMethodConfig paintMethodConfig;
    auto paintMethod = AceType::MakeRefPtr<ImagePaintMethod>(canvasImage, paintMethodConfig);
    ASSERT_NE(paintMethod, nullptr);
    auto renderProps = frameNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(renderProps, nullptr);
    renderProps->UpdateHdrBrightness(1.2f);
    renderProps->UpdateNeedBorderRadius(false);
    auto geometryNode = frameNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentSize(SizeF(400.0f, 500.0f));
    auto& config = canvasImage->GetPaintConfig();

    auto noCtxWrapper = AceType::MakeRefPtr<PaintWrapper>(nullptr, geometryNode, renderProps);
    ASSERT_NE(noCtxWrapper, nullptr);
    paintMethod->UpdatePaintConfig(AceType::RawPtr(noCtxWrapper));
    EXPECT_EQ(config.obscuredReasons_.size(), 1u);
    EXPECT_EQ(config.obscuredReasons_.at(0), ObscuredReasons::PLACEHOLDER);
    EXPECT_EQ(config.dynamicMode, DynamicRangeMode::STANDARD);

    auto withCtxWrapper = frameNode->CreatePaintWrapper();
    ASSERT_NE(withCtxWrapper, nullptr);
    paintMethod->UpdatePaintConfig(AceType::RawPtr(withCtxWrapper));
    EXPECT_EQ(config.obscuredReasons_.size(), 0u);
}

/**
 * @tc.name: ImagePaintMethodPaintConfigHdrBattery001
 * @tc.desc: G1 battery. HDR brightness is set but the canvas image is not an HDR pixel
 *  map, so the HDR condition short-circuits on the pixel-map side.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePaintMethodCoverageTestNg, ImagePaintMethodPaintConfigHdrBattery001, TestSize.Level1)
{
    auto frameNode = ImagePaintMethodCoverageTestNg::CreateImageNode(IMAGE_SRC_URL, ALT_SRC_URL);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto plainCanvas = AceType::MakeRefPtr<CoveragePlainCanvasImage>();
    plainCanvas->SetPaintConfig(ImagePaintConfig());
    ImagePaintMethodConfig paintMethodConfig;
    auto paintMethod = AceType::MakeRefPtr<ImagePaintMethod>(plainCanvas, paintMethodConfig);
    ASSERT_NE(paintMethod, nullptr);
    auto renderProps = frameNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(renderProps, nullptr);
    renderProps->UpdateHdrBrightness(0.5f);
    EXPECT_TRUE(renderProps->HasHdrBrightness());
    auto geometryNode = frameNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentSize(SizeF(400.0f, 500.0f));
    auto paintWrapper = frameNode->CreatePaintWrapper();
    ASSERT_NE(paintWrapper, nullptr);

    paintMethod->UpdatePaintConfig(AceType::RawPtr(paintWrapper));
    auto& config = plainCanvas->GetPaintConfig();
    EXPECT_EQ(config.dynamicMode, DynamicRangeMode::STANDARD);
    EXPECT_FLOAT_EQ(renderProps->GetHdrBrightnessValue(0.0f), 0.5f);
}

/**
 * @tc.name: ImagePaintMethodPaintConfigMatrixBattery001
 * @tc.desc: G1 battery. UpdatePaintConfig with ImageFit MATRIX copies the configured
 *  image matrix and runs the default-value diagonal loop.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePaintMethodCoverageTestNg, ImagePaintMethodPaintConfigMatrixBattery001, TestSize.Level1)
{
    auto frameNode = ImagePaintMethodCoverageTestNg::CreateImageNode(IMAGE_SRC_URL, ALT_SRC_URL);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto canvasImage = AceType::MakeRefPtr<MockCanvasImage>();
    canvasImage->SetPaintConfig(ImagePaintConfig());
    ImagePaintMethodConfig paintMethodConfig;
    auto paintMethod = AceType::MakeRefPtr<ImagePaintMethod>(canvasImage, paintMethodConfig);
    ASSERT_NE(paintMethod, nullptr);
    auto renderProps = frameNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(renderProps, nullptr);
    Matrix4 customMatrix(2.0, 0.0, 0.0, 0.0, 0.0, 3.0, 0.0, 0.0, 0.0, 0.0, 4.0, 0.0, 0.0, 0.0, 0.0, 5.0);
    renderProps->UpdateImageFit(ImageFit::MATRIX);
    renderProps->UpdateImageMatrix(customMatrix);
    auto geometryNode = frameNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentSize(SizeF(400.0f, 500.0f));
    auto paintWrapper = frameNode->CreatePaintWrapper();
    ASSERT_NE(paintWrapper, nullptr);

    paintMethod->UpdatePaintConfig(AceType::RawPtr(paintWrapper));
    auto& config = canvasImage->GetPaintConfig();
    EXPECT_EQ(config.imageMatrix_, customMatrix);
    renderProps->ResetImageMatrix();
    auto postResetWrapper = frameNode->CreatePaintWrapper();
    ASSERT_NE(postResetWrapper, nullptr);
    paintMethod->UpdatePaintConfig(AceType::RawPtr(postResetWrapper));
    EXPECT_EQ(config.imageMatrix_, Matrix4());
}

/**
 * @tc.name: ImagePaintMethodCanvasImageTransitionBattery001
 * @tc.desc: G1 battery. UpdatePaintMethod with a non-identity transition drives
 *  UpdateCanvasImage through the svg, frame-count, first-attach and source-change sides.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePaintMethodCoverageTestNg, ImagePaintMethodCanvasImageTransitionBattery001, TestSize.Level1)
{
    auto paintMethod = AceType::MakeRefPtr<ImagePaintMethod>(nullptr);
    ASSERT_NE(paintMethod, nullptr);
    ImagePaintMethodConfig transitionConfig;
    transitionConfig.contentTransitionType = ContentTransitionType::OPACITY;

    auto makeImage = [](const std::string& src, bool isSvg, int32_t frameCount) {
        auto canvasImage = AceType::MakeRefPtr<MockCanvasImage>();
        ImagePaintConfig imageConfig;
        imageConfig.isSvg_ = isSvg;
        imageConfig.frameCount_ = frameCount;
        canvasImage->SetPaintConfig(imageConfig);
        canvasImage->SetImageSourceInfo(ImageSourceInfo(src));
        return canvasImage;
    };

    auto firstImage = makeImage(IMAGE_SRC_URL, false, 1);
    EXPECT_CALL(*firstImage, IsStatic()).WillRepeatedly(::testing::Return(true));
    paintMethod->UpdatePaintMethod(firstImage, transitionConfig);
    EXPECT_EQ(paintMethod->NeedsContentTransition(), true);
    EXPECT_EQ(paintMethod->canvasImage_, firstImage);

    auto sameSrcImage = makeImage(IMAGE_SRC_URL, false, 1);
    EXPECT_CALL(*sameSrcImage, IsStatic()).WillRepeatedly(::testing::Return(true));
    paintMethod->UpdatePaintMethod(sameSrcImage, transitionConfig);
    EXPECT_EQ(paintMethod->NeedsContentTransition(), false);

    auto newSrcImage = makeImage(ALT_SRC_URL, false, 1);
    EXPECT_CALL(*newSrcImage, IsStatic()).WillRepeatedly(::testing::Return(true));
    paintMethod->UpdatePaintMethod(newSrcImage, transitionConfig);
    EXPECT_EQ(paintMethod->NeedsContentTransition(), true);
}

/**
 * @tc.name: ImagePaintMethodCanvasImageTransitionBattery002
 * @tc.desc: G1 battery. UpdatePaintMethod with a non-identity transition drives
 *  UpdateCanvasImage through the svg, frame-count, first-attach and source-change sides.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePaintMethodCoverageTestNg, ImagePaintMethodCanvasImageTransitionBattery002, TestSize.Level1)
{
    auto paintMethod = AceType::MakeRefPtr<ImagePaintMethod>(nullptr);
    ASSERT_NE(paintMethod, nullptr);
    ImagePaintMethodConfig transitionConfig;
    transitionConfig.contentTransitionType = ContentTransitionType::OPACITY;

    auto makeImage = [](const std::string& src, bool isSvg, int32_t frameCount) {
        auto canvasImage = AceType::MakeRefPtr<MockCanvasImage>();
        ImagePaintConfig imageConfig;
        imageConfig.isSvg_ = isSvg;
        imageConfig.frameCount_ = frameCount;
        canvasImage->SetPaintConfig(imageConfig);
        canvasImage->SetImageSourceInfo(ImageSourceInfo(src));
        return canvasImage;
    };

    paintMethod->UpdatePaintMethod(nullptr, transitionConfig);
    EXPECT_EQ(paintMethod->NeedsContentTransition(), false);
    EXPECT_EQ(paintMethod->canvasImage_, nullptr);

    auto animatedImage = makeImage(IMAGE_SRC_URL, false, 2);
    paintMethod->UpdatePaintMethod(animatedImage, transitionConfig);
    EXPECT_EQ(paintMethod->NeedsContentTransition(), false);
    EXPECT_EQ(paintMethod->canvasImage_, animatedImage);

    auto dynamicSvgImage = makeImage(IMAGE_SRC_URL, true, 1);
    EXPECT_CALL(*dynamicSvgImage, IsStatic()).WillRepeatedly(::testing::Return(false));
    paintMethod->UpdatePaintMethod(dynamicSvgImage, transitionConfig);
    EXPECT_EQ(paintMethod->NeedsContentTransition(), false);

    auto staticSvgImage = makeImage(IMAGE_SRC_URL, true, 1);
    EXPECT_CALL(*staticSvgImage, IsStatic()).WillRepeatedly(::testing::Return(true));
    paintMethod->UpdatePaintMethod(staticSvgImage, transitionConfig);
    EXPECT_EQ(paintMethod->NeedsContentTransition(), false);
    EXPECT_EQ(paintMethod->canvasImage_, staticSvgImage);
}

} // namespace OHOS::Ace::NG
