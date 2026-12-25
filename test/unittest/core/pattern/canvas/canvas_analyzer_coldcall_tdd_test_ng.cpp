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

#include "gtest/gtest.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components/common/properties/paint_state.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/geometry_node.h"
#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/layout/layout_algorithm.h"
#include "core/components_ng/layout/layout_property.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/canvas/canvas_model_ng.h"
#include "core/components_ng/pattern/canvas/canvas_modifier.h"
#include "core/components_ng/pattern/canvas/canvas_paint_method.h"
#include "core/components_ng/pattern/canvas/canvas_pattern.h"
#include "core/components_ng/pattern/canvas/canvas_render_context_deferred.h"
#include "core/components_ng/pattern/canvas/offscreen_canvas_paint_method.h"
#include "core/components_ng/render/paint_wrapper.h"
#include "core/components_ng/render/render_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr float RECORDING_CANVAS_WIDTH = 10.0f;
constexpr float RECORDING_CANVAS_HEIGHT = 10.0f;
constexpr int32_t OFFSCREEN_WIDTH = 10;
constexpr int32_t OFFSCREEN_HEIGHT = 10;
// TestingMatrix::Get returns 1.0f for every index, so a GetTransform that passed the rsCanvas_
// guard reports 1.0 fields, while the guard-fires side returns the 0.0 field defaults.
constexpr double MOCK_MATRIX_GET_VALUE = 1.0;
constexpr float FONT_WEIGHT_SCALE_PROBE = 1.5f;

RefPtr<FrameNode> CreateCanvasNode()
{
    CanvasModelNG canvasModelNG;
    canvasModelNG.Create();
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    EXPECT_NE(frameNode, nullptr);
    return frameNode;
}

void SetupRecordingPaintMethod(const RefPtr<FrameNode>& frameNode, const RefPtr<CanvasPattern>& pattern)
{
    auto contentModifier = AceType::MakeRefPtr<CanvasModifier>();
    pattern->contentModifier_ = contentModifier;
    pattern->paintMethod_ = AceType::MakeRefPtr<CanvasPaintMethod>(contentModifier, frameNode);
    pattern->paintMethod_->UpdateRecordingCanvas(RECORDING_CANVAS_WIDTH, RECORDING_CANVAS_HEIGHT);
}

// Nulls the current mock pipeline so UINode::GetContext() resolves to null for unattached nodes;
// restores it on scope exit even when an EXPECT aborts the case body.
class NullCurrentPipelineGuard {
public:
    NullCurrentPipelineGuard() : backup_(MockPipelineContext::pipeline_)
    {
        MockPipelineContext::pipeline_ = nullptr;
    }
    ~NullCurrentPipelineGuard()
    {
        MockPipelineContext::pipeline_ = backup_;
    }
    NullCurrentPipelineGuard(const NullCurrentPipelineGuard&) = delete;
    NullCurrentPipelineGuard& operator=(const NullCurrentPipelineGuard&) = delete;

private:
    RefPtr<MockPipelineContext> backup_;
};
} // namespace

class CanvasAnalyzerColdCallTddTestNg : public testing::Test {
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
 * @tc.name: CanvasPatternEnableAnalyzerManagerExists001
 * @tc.desc: Test the function 'EnableAnalyzer' of the class 'CanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(CanvasAnalyzerColdCallTddTestNg, CanvasPatternEnableAnalyzerManagerExists001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateCanvasNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CanvasPattern>();
    ASSERT_NE(pattern, nullptr);
    SetupRecordingPaintMethod(frameNode, pattern);

    /**
     * @tc.steps2: call the function EnableAnalyzer with enable as true.
     * @tc.expected: the analyzer flag is enabled and the analyzer manager is created.
     */
    pattern->EnableAnalyzer(true);
    EXPECT_TRUE(pattern->isEnableAnalyzer_);
    ASSERT_NE(pattern->imageAnalyzerManager_, nullptr);
    auto managerBefore = pattern->imageAnalyzerManager_;

    /**
     * @tc.steps3: call the function EnableAnalyzer with enable as true again.
     * @tc.expected: the analyzer manager instance is kept without re-creating.
     */
    pattern->EnableAnalyzer(true);
    EXPECT_TRUE(pattern->isEnableAnalyzer_);
    EXPECT_EQ(pattern->imageAnalyzerManager_, managerBefore);
}

/**
 * @tc.name: CanvasPatternEnableAnalyzerModifierFuncFire001
 * @tc.desc: Test the function 'EnableAnalyzer' of the class 'CanvasPattern' and the function
 *           'UpdateContentModifier' of the class 'CustomPaintPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CanvasAnalyzerColdCallTddTestNg, CanvasPatternEnableAnalyzerModifierFuncFire001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters and push a deferred task that holds the font weight scale.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateCanvasNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CanvasPattern>();
    ASSERT_NE(pattern, nullptr);
    SetupRecordingPaintMethod(frameNode, pattern);
    auto canvasRenderContext = AceType::MakeRefPtr<CanvasRenderContextDeferred>();
    pattern->paintMethod_->SetCanvasRenderContext(canvasRenderContext);
    canvasRenderContext->PushTask([](CanvasPaintMethod& method) {});
    pattern->paintMethod_->fontWeightScale_ = FONT_WEIGHT_SCALE_PROBE;

    /**
     * @tc.steps2: call the function EnableAnalyzer with enable as true.
     * @tc.expected: the analyzer flag is enabled and the analyzer manager is created.
     */
    pattern->EnableAnalyzer(true);
    EXPECT_TRUE(pattern->isEnableAnalyzer_);
    ASSERT_NE(pattern->imageAnalyzerManager_, nullptr);
    const RefPtr<CanvasPaintMethod>& paintMethod = pattern->paintMethod_;
    ASSERT_NE(paintMethod, nullptr);

    /**
     * @tc.steps3: call the function UpdateContentModifier with a paint wrapper.
     * @tc.expected: the pushed task runs with the pattern alive and the font weight scale is cleared.
     */
    PaintWrapper paintWrapper(
        frameNode->GetRenderContext(), frameNode->GetGeometryNode(), frameNode->GetPaintProperty<PaintProperty>());
    paintMethod->UpdateContentModifier(&paintWrapper);
    EXPECT_TRUE(pattern->isEnableAnalyzer_);
    EXPECT_NE(pattern->imageAnalyzerManager_, nullptr);
    EXPECT_FALSE(paintMethod->fontWeightScale_.has_value());
}

/**
 * @tc.name: CanvasPatternCreateAnalyzerOverlayColdCall001
 * @tc.desc: Test the function 'CreateAnalyzerOverlay' of the class 'CanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(CanvasAnalyzerColdCallTddTestNg, CanvasPatternCreateAnalyzerOverlayColdCall001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters and attach an overlay node to the canvas node.
     * @tc.expected: All pointer is non-null and the overlay node is attached.
     */
    auto frameNode = CreateCanvasNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CanvasPattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    auto overlayNode = CreateCanvasNode();
    ASSERT_NE(overlayNode, nullptr);
    frameNode->SetOverlayNode(overlayNode);
    ASSERT_NE(frameNode->GetOverlayNode(), nullptr);

    /**
     * @tc.steps2: call the function CreateAnalyzerOverlay without a thumbnail pixel map.
     * @tc.expected: the overlay node is detached and no analyzer manager is created.
     */
    pattern->CreateAnalyzerOverlay();
    EXPECT_EQ(frameNode->GetOverlayNode(), nullptr);
    EXPECT_EQ(pattern->imageAnalyzerManager_, nullptr);
}

/**
 * @tc.name: CanvasPatternOnDirtyLayoutWrapperSwapNullContext001
 * @tc.desc: Test the function 'OnDirtyLayoutWrapperSwap' of the class 'CanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(CanvasAnalyzerColdCallTddTestNg, CanvasPatternOnDirtyLayoutWrapperSwapNullContext001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateCanvasNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CanvasPattern>();
    ASSERT_NE(pattern, nullptr);
    RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    RefPtr<LayoutWrapperNode> layoutWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(frameNode, geometryNode, frameNode->GetLayoutProperty());
    layoutWrapper->SetLayoutAlgorithm(
        AceType::MakeRefPtr<LayoutAlgorithmWrapper>(AceType::MakeRefPtr<LayoutAlgorithm>(), false));

    DirtySwapConfig config;
    config.skipMeasure = false;
    /**
     * @tc.steps2: call the function OnDirtyLayoutWrapperSwap when the host resolves no pipeline context.
     * @tc.expected: return value is false.
     */
    {
        NullCurrentPipelineGuard guard;
        EXPECT_FALSE(pattern->OnDirtyLayoutWrapperSwap(layoutWrapper, config));
    }
    /**
     * @tc.steps3: call the function OnDirtyLayoutWrapperSwap after the context is restored.
     * @tc.expected: return value is true.
     */
    EXPECT_TRUE(pattern->OnDirtyLayoutWrapperSwap(layoutWrapper, config));
}

/**
 * @tc.name: OffscreenCanvasPaintMethodGetTransformColdCall001
 * @tc.desc: Test the function 'GetTransform' of the class 'OffscreenCanvasPaintMethod'.
 * @tc.type: FUNC
 */
HWTEST_F(CanvasAnalyzerColdCallTddTestNg, OffscreenCanvasPaintMethodGetTransformColdCall001, TestSize.Level1)
{
    /**
     * @tc.steps1: construct a paint method without a recording canvas.
     * @tc.expected: the pointer is non-null and the recording canvas is null.
     */
    auto paintMethod = AceType::MakeRefPtr<OffscreenCanvasPaintMethod>(OFFSCREEN_WIDTH, OFFSCREEN_HEIGHT);
    ASSERT_NE(paintMethod, nullptr);
    EXPECT_EQ(paintMethod->rsCanvas_, nullptr);

    /**
     * @tc.steps2: call the function GetTransform without a recording canvas.
     * @tc.expected: the transform fields return the zero defaults.
     */
    auto freshParam = paintMethod->GetTransform();
    EXPECT_DOUBLE_EQ(freshParam.scaleX, 0.0);
    EXPECT_DOUBLE_EQ(freshParam.translateY, 0.0);

    /**
     * @tc.steps3: attach a recording canvas and call the function GetTransform.
     * @tc.expected: all transform fields are populated from the matrix.
     */
    paintMethod->rsCanvas_ = std::make_shared<RSCanvas>();
    ASSERT_NE(paintMethod->rsCanvas_, nullptr);
    auto param = paintMethod->GetTransform();
    EXPECT_DOUBLE_EQ(param.scaleX, MOCK_MATRIX_GET_VALUE);
    EXPECT_DOUBLE_EQ(param.skewX, MOCK_MATRIX_GET_VALUE);
    EXPECT_DOUBLE_EQ(param.skewY, MOCK_MATRIX_GET_VALUE);
    EXPECT_DOUBLE_EQ(param.scaleY, MOCK_MATRIX_GET_VALUE);
    EXPECT_DOUBLE_EQ(param.translateX, MOCK_MATRIX_GET_VALUE);
    EXPECT_DOUBLE_EQ(param.translateY, MOCK_MATRIX_GET_VALUE);
}
} // namespace OHOS::Ace::NG
