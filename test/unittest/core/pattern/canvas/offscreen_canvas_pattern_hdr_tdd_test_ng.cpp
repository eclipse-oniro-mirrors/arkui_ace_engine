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
#include "core/components/common/properties/color.h"
#include "core/components/common/properties/gradient.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/canvas/canvas_model_ng.h"
#include "core/components_ng/pattern/canvas/canvas_paint_method.h"
#include "core/components_ng/pattern/canvas/canvas_pattern.h"
#include "core/components_ng/pattern/canvas/offscreen_canvas_paint_method.h"
#include "core/components_ng/pattern/canvas/offscreen_canvas_pattern.h"
#include "core/components_ng/render/render_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t OFFSCREEN_WIDTH = 10;
constexpr int32_t OFFSCREEN_HEIGHT = 10;
constexpr float FILL_HEADROOM_A = 2.0f;
constexpr float FILL_HEADROOM_B = 3.5f;
constexpr float GRADIENT_HEADROOM_A = 2.2f;
constexpr float GRADIENT_HEADROOM_B = 3.3f;

class CanvasHdrCacheTestRenderContext final : public RenderContext {
    DECLARE_ACE_TYPE(CanvasHdrCacheTestRenderContext, RenderContext);

public:
    void SetHDRColorHeadRoom(float headRoom) override
    {
        ++hdrHeadRoomCallCount_;
        lastHdrHeadRoom_ = headRoom;
    }

    int32_t hdrHeadRoomCallCount_ = 0;
    float lastHdrHeadRoom_ = 0.0f;
};

RefPtr<FrameNode> CreateCanvasNode()
{
    CanvasModelNG canvasModelNG;
    canvasModelNG.Create();
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    EXPECT_NE(frameNode, nullptr);
    return frameNode;
}

// Offscreen has no FrameNode by design; the OffscreenCanvasRenderingContext2DModelNG factory is not
// compiled into the host test link, so the pattern is constructed directly with width and height.
RefPtr<OffscreenCanvasPattern> CreateOffscreenPattern()
{
    auto pattern = AceType::MakeRefPtr<OffscreenCanvasPattern>(OFFSCREEN_WIDTH, OFFSCREEN_HEIGHT);
    EXPECT_NE(pattern, nullptr);
    return pattern;
}

std::shared_ptr<Ace::Gradient> MakeGradient(float headRoom)
{
    auto gradient = std::make_shared<Ace::Gradient>();
    Ace::GradientColor stop;
    stop.SetColor(Color::FromFloat(1.0f, 0.2f, 0.4f, 1.0f, headRoom));
    gradient->AddColor(stop);
    return gradient;
}
} // namespace

class OffscreenCanvasPatternHdrTddTestNg : public testing::Test {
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
 * @tc.name: OffscreenCanvasPaintMethodCtorApiEighteen001
 * @tc.desc: Test the constructor of the class 'OffscreenCanvasPaintMethod' when api target version
 *           is eighteen.
 * @tc.type: FUNC
 */
HWTEST_F(OffscreenCanvasPatternHdrTddTestNg, OffscreenCanvasPaintMethodCtorApiEighteen001, TestSize.Level1)
{
    /**
     * @tc.steps1: set the api target version to eighteen and create an offscreen pattern.
     * @tc.expected: All pointer is non-null.
     */
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    auto backupApiVersion = container->GetApiTargetVersion();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));

    auto pattern = CreateOffscreenPattern();
    ASSERT_NE(pattern, nullptr);
    ASSERT_NE(pattern->offscreenPaintMethod_, nullptr);
    /**
     * @tc.steps2: check the path changed flags of the paint method.
     * @tc.expected: both flags are reset to false.
     */
    EXPECT_FALSE(pattern->offscreenPaintMethod_->isPathChanged_);
    EXPECT_FALSE(pattern->offscreenPaintMethod_->isPath2dChanged_);

    container->SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: OffscreenCanvasGetImageDataZeroSize001
 * @tc.desc: Test the function 'GetImageData' of the class 'OffscreenCanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(OffscreenCanvasPatternHdrTddTestNg, OffscreenCanvasGetImageDataZeroSize001, TestSize.Level1)
{
    /**
     * @tc.steps1: create an offscreen pattern.
     * @tc.expected: the pointer is non-null.
     */
    auto pattern = CreateOffscreenPattern();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps2: call the function GetImageData with a zero dirty rect.
     * @tc.expected: empty image data is returned without crash.
     */
    auto imageData = pattern->GetImageData(0.0, 0.0, 0.0, 0.0);
    ASSERT_NE(imageData, nullptr);
    EXPECT_EQ(imageData->dirtyWidth, 0);
    EXPECT_EQ(imageData->dirtyHeight, 0);
    EXPECT_TRUE(imageData->data.empty());
}

/**
 * @tc.name: OffscreenCanvasGetImageDataSubsetFail001
 * @tc.desc: Test the function 'GetImageData' of the class 'OffscreenCanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(OffscreenCanvasPatternHdrTddTestNg, OffscreenCanvasGetImageDataSubsetFail001, TestSize.Level1)
{
    /**
     * @tc.steps1: create an offscreen pattern and a zero-size image data.
     * @tc.expected: the pointer is non-null.
     */
    auto pattern = CreateOffscreenPattern();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps2: call the function GetImageData with the shared image data.
     * @tc.expected: the function returns early and the image data stays empty.
     */
    auto imageData = std::make_shared<Ace::ImageData>();
    imageData->dirtyX = 0;
    imageData->dirtyY = 0;
    imageData->dirtyWidth = 0;
    imageData->dirtyHeight = 0;
    pattern->GetImageData(imageData);
    EXPECT_EQ(imageData->dirtyWidth, 0);
    EXPECT_EQ(imageData->dirtyHeight, 0);
    EXPECT_TRUE(imageData->data.empty());
}

/**
 * @tc.name: CanvasPatternNotifyColorHDRHeadRoomCache001
 * @tc.desc: Test the functions 'UpdateFillColor/NotifyColorHDRColorHeadRoom' of the class
 *           'CanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(OffscreenCanvasPatternHdrTddTestNg, CanvasPatternNotifyColorHDRHeadRoomCache001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters with a counting render context.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateCanvasNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CanvasPattern>();
    ASSERT_NE(pattern, nullptr);
    auto testRenderContext = AceType::MakeRefPtr<CanvasHdrCacheTestRenderContext>();
    frameNode->renderContext_ = testRenderContext;
    pattern->paintMethod_ = AceType::MakeRefPtr<CanvasPaintMethod>();

    /**
     * @tc.steps2: call the function UpdateFillColor with a color carrying headroom A.
     * @tc.expected: the render headroom is set once with the value.
     */
    auto colorA = Color::FromFloat(0.9f, 0.6f, 0.3f, 1.0f, FILL_HEADROOM_A);
    pattern->UpdateFillColor(colorA);
    EXPECT_EQ(testRenderContext->hdrHeadRoomCallCount_, 1);
    EXPECT_FLOAT_EQ(testRenderContext->lastHdrHeadRoom_, FILL_HEADROOM_A);

    /**
     * @tc.steps3: call the function UpdateFillColor with the same headroom again.
     * @tc.expected: the render update is skipped.
     */
    pattern->UpdateFillColor(colorA);
    EXPECT_EQ(testRenderContext->hdrHeadRoomCallCount_, 1);

    /**
     * @tc.steps4: call the function UpdateFillColor with headroom B.
     * @tc.expected: the render headroom is set again with the new value.
     */
    auto colorB = Color::FromFloat(0.2f, 0.4f, 0.8f, 1.0f, FILL_HEADROOM_B);
    pattern->UpdateFillColor(colorB);
    EXPECT_EQ(testRenderContext->hdrHeadRoomCallCount_, 2);
    EXPECT_FLOAT_EQ(testRenderContext->lastHdrHeadRoom_, FILL_HEADROOM_B);
}

/**
 * @tc.name: CanvasPatternNotifyGradientHDRHeadRoomCache001
 * @tc.desc: Test the functions 'SetFillGradient/NotifyGradientHDRColorHeadRoom' of the class
 *           'CanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(OffscreenCanvasPatternHdrTddTestNg, CanvasPatternNotifyGradientHDRHeadRoomCache001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters with a counting render context.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateCanvasNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CanvasPattern>();
    ASSERT_NE(pattern, nullptr);
    auto testRenderContext = AceType::MakeRefPtr<CanvasHdrCacheTestRenderContext>();
    frameNode->renderContext_ = testRenderContext;
    pattern->paintMethod_ = AceType::MakeRefPtr<CanvasPaintMethod>();

    /**
     * @tc.steps2: call the function SetFillGradient with a gradient carrying headroom A.
     * @tc.expected: the render headroom is set with the value.
     */
    pattern->SetFillGradient(MakeGradient(GRADIENT_HEADROOM_A));
    EXPECT_EQ(testRenderContext->hdrHeadRoomCallCount_, 1);
    EXPECT_FLOAT_EQ(testRenderContext->lastHdrHeadRoom_, GRADIENT_HEADROOM_A);

    /**
     * @tc.steps3: call the function SetFillGradient with a gradient carrying headroom B.
     * @tc.expected: the render headroom is set again with the new value.
     */
    pattern->SetFillGradient(MakeGradient(GRADIENT_HEADROOM_B));
    EXPECT_EQ(testRenderContext->hdrHeadRoomCallCount_, 2);
    EXPECT_FLOAT_EQ(testRenderContext->lastHdrHeadRoom_, GRADIENT_HEADROOM_B);

    /**
     * @tc.steps4: call the function SetFillGradient with the same headroom B again.
     * @tc.expected: the render update is skipped.
     */
    pattern->SetFillGradient(MakeGradient(GRADIENT_HEADROOM_B));
    EXPECT_EQ(testRenderContext->hdrHeadRoomCallCount_, 2);
}
} // namespace OHOS::Ace::NG
