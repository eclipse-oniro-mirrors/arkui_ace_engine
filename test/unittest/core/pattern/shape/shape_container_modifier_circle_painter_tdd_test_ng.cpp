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
#include "test/mock/frameworks/base/image/mock_pixel_map.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"
#include "test/mock/frameworks/core/rosen/testing_brush.h"
#include "test/mock/frameworks/core/rosen/testing_color_space.h"
#include "test/mock/frameworks/core/rosen/testing_pen.h"

#include "base/geometry/dimension.h"
#include "base/geometry/ng/size_t.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components/common/properties/color.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/geometry_node.h"
#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/shape/circle_model_ng.h"
#include "core/components_ng/pattern/shape/circle_pattern.h"
#include "core/components_ng/pattern/shape/shape_container_modifier.h"
#include "core/components_ng/pattern/shape/shape_container_paint_property.h"
#include "core/components_ng/pattern/shape/shape_container_pattern.h"
#include "core/components_ng/pattern/shape/shape_model_ng.h"
#include "core/components_ng/pattern/shape/shape_paint_property.h"
#include "core/components_ng/render/paint_wrapper.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr float CIRCLE_WIDTH = 200.0f;
constexpr float CIRCLE_HEIGHT = 300.0f;
constexpr int32_t MESH_COLUMN = 2;
constexpr int32_t MESH_ROW = 3;
constexpr int32_t SHORT_MESH_COLUMN = 1;
constexpr int32_t SHORT_MESH_ROW = 1;
constexpr int32_t MESH_FALLBACK_WIDTH = 200;
constexpr int32_t MESH_FALLBACK_HEIGHT = 300;
constexpr double STROKE_OPACITY_VALUE = 0.5;
constexpr double FILL_OPACITY_VALUE = 0.5;
constexpr float STROKE_HEADROOM = 3.0f;
constexpr float FILL_HEADROOM = 2.0f;
const std::vector<float> MATCHED_MESH = { 1, 2, 4, 6, 4, 2, 1, 3, 5, 1, 3, 5, 6, 3, 2, 2, 4, 5, 5, 3, 2, 2, 2, 4 };
const std::vector<float> SHORT_MESH = { 1, 2, 4, 6 };

RefPtr<ShapeContainerModifier> BuildShapeContainerModifier(
    const std::vector<float>& mesh, int32_t column, int32_t row, const RefPtr<PixelMap>& pixelMap)
{
    ShapeModelNG shapeModel;
    shapeModel.Create();
    shapeModel.SetBitmapMesh(mesh, column, row);
    if (pixelMap) {
        shapeModel.InitBox(pixelMap);
    }
    RefPtr<UINode> uiNode = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(uiNode);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return nullptr;
    }
    auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return nullptr;
    }
    auto paintMethod = pattern->CreateNodePaintMethod();
    EXPECT_NE(paintMethod, nullptr);
    if (!paintMethod) {
        return nullptr;
    }
    auto paintProperty = frameNode->GetPaintProperty<ShapeContainerPaintProperty>();
    EXPECT_NE(paintProperty, nullptr);
    PaintWrapper paintWrapper(frameNode->GetRenderContext(), frameNode->GetGeometryNode(), paintProperty);
    paintMethod->UpdateContentModifier(&paintWrapper);
    return AceType::DynamicCast<ShapeContainerModifier>(paintMethod->GetContentModifier(&paintWrapper));
}

RefPtr<FrameNode> CreateCircleNode()
{
    CircleModelNG().Create();
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    EXPECT_NE(frameNode, nullptr);
    return frameNode;
}

void BuildCircleContentDraw(const RefPtr<FrameNode>& frameNode, Testing::MockCanvas& rsCanvas, bool expectAttachPen,
    Testing::TestingPen* capturedPen = nullptr, Testing::TestingBrush* capturedBrush = nullptr)
{
    auto pattern = frameNode->GetPattern<CirclePattern>();
    ASSERT_NE(pattern, nullptr);
    frameNode->GetGeometryNode()->SetContentSize(SizeF(CIRCLE_WIDTH, CIRCLE_HEIGHT));
    auto paintMethod = pattern->CreateNodePaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    auto paintWrapper = AceType::MakeRefPtr<PaintWrapper>(frameNode->GetRenderContext(),
        frameNode->GetGeometryNode()->Clone(), frameNode->GetPaintProperty<ShapePaintProperty>());
    auto contentDraw = paintMethod->GetContentDrawFunction(AceType::RawPtr(paintWrapper));
    ASSERT_NE(contentDraw, nullptr);
    if (expectAttachPen) {
        if (capturedPen != nullptr) {
            EXPECT_CALL(rsCanvas, AttachPen(_)).WillOnce(DoAll(SaveArg<0>(capturedPen), ReturnRef(rsCanvas)));
        } else {
            EXPECT_CALL(rsCanvas, AttachPen(_)).WillOnce(ReturnRef(rsCanvas));
        }
    } else {
        EXPECT_CALL(rsCanvas, AttachPen(_)).Times(0);
    }
    if (capturedBrush != nullptr) {
        EXPECT_CALL(rsCanvas, AttachBrush(_)).WillOnce(DoAll(SaveArg<0>(capturedBrush), ReturnRef(rsCanvas)));
    } else {
        EXPECT_CALL(rsCanvas, AttachBrush(_)).WillOnce(ReturnRef(rsCanvas));
    }
    EXPECT_CALL(rsCanvas, DrawCircle(_, _)).WillOnce(Return());
    EXPECT_CALL(rsCanvas, DetachPen()).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillOnce(ReturnRef(rsCanvas));
    contentDraw(rsCanvas);
}
} // namespace

class ShapeContainerModifierCirclePainterTddTestNg : public testing::Test {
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
 * @tc.name: ShapeContainerModifierOnDrawMeshMatched001
 * @tc.desc: Test the function 'onDraw' of the class 'ShapeContainerModifier' when the mesh
 *           size matches the row and column product.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerModifierCirclePainterTddTestNg, ShapeContainerModifierOnDrawMeshMatched001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the container, the api target version and the content modifier
     *             with a matched bitmap mesh.
     * @tc.expected: All pointer is non-null.
     */
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    auto backupApiVersion = container->GetApiTargetVersion();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));

    auto mockPixelMap = AceType::MakeRefPtr<NiceMock<MockPixelMap>>();
    EXPECT_CALL(*mockPixelMap, GetWidth()).Times(0);
    EXPECT_CALL(*mockPixelMap, GetHeight()).Times(0);
    auto contentModifier = BuildShapeContainerModifier(MATCHED_MESH, MESH_COLUMN, MESH_ROW, mockPixelMap);
    ASSERT_NE(contentModifier, nullptr);
    ASSERT_NE(contentModifier->pixelMap_, nullptr);

    /**
     * @tc.steps2: When the mesh size matches, call the function onDraw with the drawing
     *             context.
     * @tc.expected: The brush is attached and detached once and the pixel map size is not
     *               read.
     */
    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillOnce(ReturnRef(rsCanvas));
    DrawingContext context = { rsCanvas, 1.f, 1.f };
    contentModifier->onDraw(context);

    container->SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: ShapeContainerModifierOnDrawMeshFallback001
 * @tc.desc: Test the function 'onDraw' of the class 'ShapeContainerModifier' when the mesh
 *           size mismatches the row and column product.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerModifierCirclePainterTddTestNg, ShapeContainerModifierOnDrawMeshFallback001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the container, the api target version and the content modifier
     *             with a short bitmap mesh.
     * @tc.expected: All pointer is non-null.
     */
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    auto backupApiVersion = container->GetApiTargetVersion();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));

    auto mockPixelMap = AceType::MakeRefPtr<NiceMock<MockPixelMap>>();
    EXPECT_CALL(*mockPixelMap, GetWidth()).Times(1).WillOnce(Return(MESH_FALLBACK_WIDTH));
    EXPECT_CALL(*mockPixelMap, GetHeight()).Times(1).WillOnce(Return(MESH_FALLBACK_HEIGHT));
    auto contentModifier = BuildShapeContainerModifier(SHORT_MESH, SHORT_MESH_COLUMN, SHORT_MESH_ROW, mockPixelMap);
    ASSERT_NE(contentModifier, nullptr);
    ASSERT_NE(contentModifier->pixelMap_, nullptr);

    /**
     * @tc.steps2: When the mesh size mismatches, call the function onDraw with the drawing
     *             context.
     * @tc.expected: The mesh falls back to the pixel map width and height and the brush is
     *               attached and detached once.
     */
    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillOnce(ReturnRef(rsCanvas));
    DrawingContext context = { rsCanvas, 1.f, 1.f };
    contentModifier->onDraw(context);

    container->SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: ShapeContainerModifierUpdatePixelMapFlagFlip001
 * @tc.desc: Test the function 'UpdatePixelMap' of the class 'ShapeContainerModifier' when the
 *           pixel map changes or is reset to null.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerModifierCirclePainterTddTestNg, ShapeContainerModifierUpdatePixelMapFlagFlip001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the content modifier without a pixel map.
     * @tc.expected: All pointer is non-null and the flag is false.
     */
    auto contentModifier = BuildShapeContainerModifier(SHORT_MESH, SHORT_MESH_COLUMN, SHORT_MESH_ROW, nullptr);
    ASSERT_NE(contentModifier, nullptr);
    ASSERT_NE(contentModifier->flag_, nullptr);
    EXPECT_EQ(contentModifier->pixelMap_, nullptr);
    EXPECT_FALSE(contentModifier->flag_->Get());

    /**
     * @tc.steps2: initialize two mock pixel maps with different pixel buffers and call the
     *             function UpdatePixelMap with the first one.
     * @tc.expected: The flag flips to true.
     */
    uint8_t pixelBufferA = 0;
    uint8_t pixelBufferB = 0;
    auto mockPixelMapA = AceType::MakeRefPtr<NiceMock<MockPixelMap>>();
    auto mockPixelMapB = AceType::MakeRefPtr<NiceMock<MockPixelMap>>();
    ON_CALL(*mockPixelMapA, GetPixels()).WillByDefault(Return(&pixelBufferA));
    ON_CALL(*mockPixelMapB, GetPixels()).WillByDefault(Return(&pixelBufferB));

    contentModifier->UpdatePixelMap(mockPixelMapA);
    EXPECT_TRUE(contentModifier->flag_->Get());

    /**
     * @tc.steps3: When the same pixel map is set again, call the function UpdatePixelMap.
     * @tc.expected: The flag stays true.
     */
    contentModifier->UpdatePixelMap(mockPixelMapA);
    EXPECT_TRUE(contentModifier->flag_->Get());

    /**
     * @tc.steps4: When a pixel map with different pixels is set, call the function
     *             UpdatePixelMap.
     * @tc.expected: The flag flips to false.
     */
    contentModifier->UpdatePixelMap(mockPixelMapB);
    EXPECT_FALSE(contentModifier->flag_->Get());

    /**
     * @tc.steps5: When the pixel map is reset to null, call the function UpdatePixelMap.
     * @tc.expected: The flag flips to true.
     */
    contentModifier->UpdatePixelMap(nullptr);
    EXPECT_TRUE(contentModifier->flag_->Get());
}

/**
 * @tc.name: CirclePainterDrawStrokeBt2020001
 * @tc.desc: Test the function 'DrawCircle' of the class 'CirclePainter' with a BT2020 stroke
 *           color without headroom.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerModifierCirclePainterTddTestNg, CirclePainterDrawStrokeBt2020001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a circle node and update the stroke color with the BT2020 color
     *             space.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateCircleNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<ShapePaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    Color strokeColor(0xFF112233);
    strokeColor.SetColorSpace(ColorSpace::BT2020);
    paintProperty->UpdateStroke(strokeColor);

    Testing::TestingPen capturedPen;
    Testing::MockCanvas rsCanvas;
    BuildCircleContentDraw(frameNode, rsCanvas, true, &capturedPen);
    /**
     * @tc.steps2: When the stroke color uses the BT2020 color space without headroom, call
     *             the content draw function.
     * @tc.expected: The pen color uses the SetColor path with the REC2020 matrix and the
     *               normalized color components.
     */
    EXPECT_EQ(capturedPen.GetUIColorSetCount(), 0);
    ASSERT_EQ(capturedPen.GetColor4fSetCount(), 1);
    ASSERT_NE(capturedPen.GetLastColorSpace(), nullptr);
    EXPECT_EQ(capturedPen.GetLastColorSpace()->GetTransferFuncType(), Testing::TestingCMSTransferFuncType::SRGB);
    EXPECT_EQ(capturedPen.GetLastColorSpace()->GetMatrixType(), Testing::TestingCMSMatrixType::REC2020);
    EXPECT_FLOAT_EQ(capturedPen.GetLastColor4f().redF_, strokeColor.GetRed() / 255.0f);
    EXPECT_FLOAT_EQ(capturedPen.GetLastColor4f().greenF_, strokeColor.GetGreen() / 255.0f);
    EXPECT_FLOAT_EQ(capturedPen.GetLastColor4f().blueF_, strokeColor.GetBlue() / 255.0f);
    EXPECT_FLOAT_EQ(capturedPen.GetLastColor4f().alphaF_, strokeColor.GetAlpha() / 255.0f);
}

/**
 * @tc.name: CirclePainterDrawStrokeHeadroom001
 * @tc.desc: Test the function 'DrawCircle' of the class 'CirclePainter' with a stroke color
 *           with headroom.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerModifierCirclePainterTddTestNg, CirclePainterDrawStrokeHeadroom001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a circle node and update the stroke color with headroom and the
     *             stroke opacity.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateCircleNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<ShapePaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateStroke(Color::FromFloat(1.0, 0.0, 0.0, 1.0, STROKE_HEADROOM));
    paintProperty->UpdateStrokeOpacity(STROKE_OPACITY_VALUE);

    Testing::TestingPen capturedPen;
    Testing::MockCanvas rsCanvas;
    BuildCircleContentDraw(frameNode, rsCanvas, true, &capturedPen);
    /**
     * @tc.steps2: When the stroke color has headroom, call the content draw function.
     * @tc.expected: The pen color uses the SetUIColor path with the SRGB matrix, the stroke
     *               opacity and the headroom.
     */
    EXPECT_EQ(capturedPen.GetColor4fSetCount(), 0);
    ASSERT_EQ(capturedPen.GetUIColorSetCount(), 1);
    ASSERT_NE(capturedPen.GetLastColorSpace(), nullptr);
    EXPECT_EQ(capturedPen.GetLastColorSpace()->GetTransferFuncType(), Testing::TestingCMSTransferFuncType::SRGB);
    EXPECT_EQ(capturedPen.GetLastColorSpace()->GetMatrixType(), Testing::TestingCMSMatrixType::SRGB);
    EXPECT_FLOAT_EQ(capturedPen.GetLastUIColor().GetRed(), 1.0 * STROKE_OPACITY_VALUE);
    EXPECT_FLOAT_EQ(capturedPen.GetLastUIColor().GetGreen(), 0.0);
    EXPECT_FLOAT_EQ(capturedPen.GetLastUIColor().GetBlue(), 0.0);
    EXPECT_FLOAT_EQ(capturedPen.GetLastUIColor().GetAlpha(), 1.0 * STROKE_OPACITY_VALUE);
    EXPECT_FLOAT_EQ(capturedPen.GetLastUIColor().GetHeadRoom(), STROKE_HEADROOM);
}

/**
 * @tc.name: CirclePainterDrawStrokeDisplayP3001
 * @tc.desc: Test the function 'DrawCircle' of the class 'CirclePainter' with a DISPLAY_P3
 *           stroke color without headroom.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerModifierCirclePainterTddTestNg, CirclePainterDrawStrokeDisplayP3001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a circle node and update the stroke color with the DISPLAY_P3
     *             color space.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateCircleNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<ShapePaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    Color strokeColor(0xFF112233);
    strokeColor.SetColorSpace(ColorSpace::DISPLAY_P3);
    paintProperty->UpdateStroke(strokeColor);

    Testing::TestingPen capturedPen;
    Testing::MockCanvas rsCanvas;
    BuildCircleContentDraw(frameNode, rsCanvas, true, &capturedPen);
    /**
     * @tc.steps2: When the stroke color uses the DISPLAY_P3 color space, call the content
     *             draw function.
     * @tc.expected: The pen color uses the SetColor path with the DCIP3 matrix and the
     *               normalized color components.
     */
    EXPECT_EQ(capturedPen.GetUIColorSetCount(), 0);
    ASSERT_EQ(capturedPen.GetColor4fSetCount(), 1);
    ASSERT_NE(capturedPen.GetLastColorSpace(), nullptr);
    EXPECT_EQ(capturedPen.GetLastColorSpace()->GetTransferFuncType(), Testing::TestingCMSTransferFuncType::SRGB);
    EXPECT_EQ(capturedPen.GetLastColorSpace()->GetMatrixType(), Testing::TestingCMSMatrixType::DCIP3);
    EXPECT_FLOAT_EQ(capturedPen.GetLastColor4f().redF_, strokeColor.GetRed() / 255.0f);
    EXPECT_FLOAT_EQ(capturedPen.GetLastColor4f().greenF_, strokeColor.GetGreen() / 255.0f);
    EXPECT_FLOAT_EQ(capturedPen.GetLastColor4f().blueF_, strokeColor.GetBlue() / 255.0f);
    EXPECT_FLOAT_EQ(capturedPen.GetLastColor4f().alphaF_, strokeColor.GetAlpha() / 255.0f);
}

/**
 * @tc.name: CirclePainterDrawFillBt2020001
 * @tc.desc: Test the function 'DrawCircle' of the class 'CirclePainter' with a BT2020 fill
 *           color without headroom.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerModifierCirclePainterTddTestNg, CirclePainterDrawFillBt2020001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a circle node and update the fill color with the BT2020 color
     *             space and the fill opacity.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateCircleNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<ShapePaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    Color fillColor(0xFF445566);
    fillColor.SetColorSpace(ColorSpace::BT2020);
    paintProperty->UpdateFill(fillColor);
    paintProperty->UpdateFillOpacity(FILL_OPACITY_VALUE);

    Testing::TestingBrush capturedBrush;
    Testing::MockCanvas rsCanvas;
    BuildCircleContentDraw(frameNode, rsCanvas, true, nullptr, &capturedBrush);
    /**
     * @tc.steps2: When the fill color uses the BT2020 color space without headroom, call the
     *             content draw function.
     * @tc.expected: The brush color uses the SetColor path with the REC2020 matrix and the
     *               fill opacity.
     */
    EXPECT_EQ(capturedBrush.GetUIColorSetCount(), 0);
    ASSERT_EQ(capturedBrush.GetColor4fSetCount(), 1);
    ASSERT_NE(capturedBrush.GetLastColorSpace(), nullptr);
    EXPECT_EQ(capturedBrush.GetLastColorSpace()->GetTransferFuncType(), Testing::TestingCMSTransferFuncType::SRGB);
    EXPECT_EQ(capturedBrush.GetLastColorSpace()->GetMatrixType(), Testing::TestingCMSMatrixType::REC2020);
    EXPECT_FLOAT_EQ(capturedBrush.GetLastColor4f().redF_, fillColor.GetRed() / 255.0 * FILL_OPACITY_VALUE);
    EXPECT_FLOAT_EQ(capturedBrush.GetLastColor4f().greenF_, fillColor.GetGreen() / 255.0 * FILL_OPACITY_VALUE);
    EXPECT_FLOAT_EQ(capturedBrush.GetLastColor4f().blueF_, fillColor.GetBlue() / 255.0 * FILL_OPACITY_VALUE);
    EXPECT_FLOAT_EQ(capturedBrush.GetLastColor4f().alphaF_, fillColor.GetAlpha() / 255.0 * FILL_OPACITY_VALUE);
}

/**
 * @tc.name: CirclePainterDrawFillHeadroom001
 * @tc.desc: Test the function 'DrawCircle' of the class 'CirclePainter' with a fill color
 *           with headroom.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerModifierCirclePainterTddTestNg, CirclePainterDrawFillHeadroom001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a circle node and update the fill color with headroom.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateCircleNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<ShapePaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateFill(Color::FromFloat(0.8, 0.6, 0.4, 1.0, FILL_HEADROOM));

    Testing::TestingBrush capturedBrush;
    Testing::MockCanvas rsCanvas;
    BuildCircleContentDraw(frameNode, rsCanvas, true, nullptr, &capturedBrush);
    /**
     * @tc.steps2: When the fill color has headroom, call the content draw function.
     * @tc.expected: The brush color uses the SetUIColor path with the SRGB matrix and the
     *               headroom.
     */
    EXPECT_EQ(capturedBrush.GetColor4fSetCount(), 0);
    ASSERT_EQ(capturedBrush.GetUIColorSetCount(), 1);
    ASSERT_NE(capturedBrush.GetLastColorSpace(), nullptr);
    EXPECT_EQ(capturedBrush.GetLastColorSpace()->GetTransferFuncType(), Testing::TestingCMSTransferFuncType::SRGB);
    EXPECT_EQ(capturedBrush.GetLastColorSpace()->GetMatrixType(), Testing::TestingCMSMatrixType::SRGB);
    EXPECT_FLOAT_EQ(capturedBrush.GetLastUIColor().GetRed(), 0.8);
    EXPECT_FLOAT_EQ(capturedBrush.GetLastUIColor().GetGreen(), 0.6);
    EXPECT_FLOAT_EQ(capturedBrush.GetLastUIColor().GetBlue(), 0.4);
    EXPECT_FLOAT_EQ(capturedBrush.GetLastUIColor().GetAlpha(), 1.0);
    EXPECT_FLOAT_EQ(capturedBrush.GetLastUIColor().GetHeadRoom(), FILL_HEADROOM);
}

/**
 * @tc.name: CirclePainterDrawZeroStrokeWidth001
 * @tc.desc: Test the function 'DrawCircle' of the class 'CirclePainter' with a zero stroke
 *           width.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerModifierCirclePainterTddTestNg, CirclePainterDrawZeroStrokeWidth001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a circle node and update the stroke color with a zero stroke
     *             width.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateCircleNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<ShapePaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateStroke(Color::FromFloat(1.0, 0.2, 0.4, 1.0, STROKE_HEADROOM));
    paintProperty->UpdateStrokeWidth(Dimension(0));
    paintProperty->UpdateFill(Color::FromFloat(0.8, 0.6, 0.4, 1.0, FILL_HEADROOM));

    /**
     * @tc.steps2: When the stroke width is zero, call the content draw function.
     * @tc.expected: The pen is not attached to the canvas.
     */
    Testing::MockCanvas rsCanvas;
    BuildCircleContentDraw(frameNode, rsCanvas, false);
}
} // namespace OHOS::Ace::NG
