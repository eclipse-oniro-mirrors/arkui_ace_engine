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

#include "base/json/json_util.h"
#include "base/log/dump_log.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components/common/properties/color.h"
#include "core/components/common/properties/gradient.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/geometry_node.h"
#include "core/components_ng/base/inspector_dump_options.h"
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
#include "core/components_ng/pattern/canvas/offscreen_canvas_pattern.h"
#include "core/components_ng/render/render_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t OFFSCREEN_WIDTH = 10;
constexpr int32_t OFFSCREEN_HEIGHT = 10;
constexpr float RECORDING_CANVAS_WIDTH = 10.0f;
constexpr float RECORDING_CANVAS_HEIGHT = 10.0f;
constexpr float PIXEL_GRID_ROUND_WIDTH = 5.0f;
constexpr float PIXEL_GRID_ROUND_HEIGHT = 5.0f;
constexpr float PIXEL_GRID_DIRTY_WIDTH = 3.0f;
constexpr float PIXEL_GRID_DIRTY_HEIGHT = 3.0f;
constexpr float PIXEL_GRID_VISIBILITY_NONE_WIDTH = 1.0f;
constexpr float PIXEL_GRID_VISIBILITY_NONE_HEIGHT = 1.0f;
constexpr float FILL_HEADROOM_A = 2.0f;
constexpr float FILL_HEADROOM_B = 3.5f;
constexpr float GRADIENT_HEADROOM_A = 2.2f;
constexpr float GRADIENT_HEADROOM_B = 3.3f;

// Restores the MockContainer api target version even when an ASSERT aborts the case body,
// so no version value leaks into later suites.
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

// Injectable render context counting SetHDRColorHeadRoom calls (in-file subclass so no shared mock
// header is touched).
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

// Wires paintMethod_, contentModifier_ and a live recording canvas so UpdateRecordingCanvas calls
// are observable via rsCanvas_ identity.
void SetupRecordingPaintMethod(const RefPtr<FrameNode>& frameNode, const RefPtr<CanvasPattern>& pattern)
{
    auto contentModifier = AceType::MakeRefPtr<CanvasModifier>();
    pattern->contentModifier_ = contentModifier;
    pattern->paintMethod_ = AceType::MakeRefPtr<CanvasPaintMethod>(contentModifier, frameNode);
    pattern->paintMethod_->UpdateRecordingCanvas(RECORDING_CANVAS_WIDTH, RECORDING_CANVAS_HEIGHT);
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

class CanvasPatternDirtyDumpLpxTddTestNg : public testing::Test {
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
 * @tc.name: CanvasPatternOnDirtyLayoutWrapperSwap001
 * @tc.desc: Test the function 'OnDirtyLayoutWrapperSwap' of the class 'CanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(CanvasPatternDirtyDumpLpxTddTestNg, CanvasPatternOnDirtyLayoutWrapperSwap001, TestSize.Level1)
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

    /**
     * @tc.steps2: call the function OnDirtyLayoutWrapperSwap with skipMeasure as true.
     * @tc.expected: return value is true.
     */
    DirtySwapConfig configSkipMeasure;
    configSkipMeasure.skipMeasure = true;
    EXPECT_TRUE(pattern->OnDirtyLayoutWrapperSwap(layoutWrapper, configSkipMeasure));

    /**
     * @tc.steps3: call the function OnDirtyLayoutWrapperSwap with skipMeasure as false.
     * @tc.expected: return value is true and the dirty pixel grid round size is reset.
     */
    DirtySwapConfig configMeasure;
    configMeasure.skipMeasure = false;
    EXPECT_TRUE(pattern->OnDirtyLayoutWrapperSwap(layoutWrapper, configMeasure));
    EXPECT_EQ(pattern->dirtyPixelGridRoundSize_, SizeF(0.0f, 0.0f));

    /**
     * @tc.steps4: call the function OnDirtyLayoutWrapperSwap with skipMeasureContent set.
     * @tc.expected: return value is true.
     */
    layoutWrapper->skipMeasureContent_ = std::make_optional<bool>(true);
    EXPECT_TRUE(pattern->OnDirtyLayoutWrapperSwap(layoutWrapper, configMeasure));
}

/**
 * @tc.name: CanvasPatternOnSizeChangedPixelGrid001
 * @tc.desc: Test the function 'OnSizeChanged' of the class 'CanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(CanvasPatternDirtyDumpLpxTddTestNg, CanvasPatternOnSizeChangedPixelGrid001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters with a recording paint method.
     * @tc.expected: All pointer is non-null and the baseline canvas is captured.
     */
    auto frameNode = CreateCanvasNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CanvasPattern>();
    ASSERT_NE(pattern, nullptr);
    SetupRecordingPaintMethod(frameNode, pattern);
    auto canvasBaseline = pattern->paintMethod_->rsCanvas_;
    ASSERT_NE(canvasBaseline, nullptr);

    /**
     * @tc.steps2: call the function OnSizeChanged with a non-zero pixel grid round size.
     * @tc.expected: the dirty value is consumed, the recording canvas is kept and the surface is
     *               not reset.
     */
    frameNode->GetGeometryNode()->SetPixelGridRoundSize(SizeF(PIXEL_GRID_ROUND_WIDTH, PIXEL_GRID_ROUND_HEIGHT));
    pattern->dirtyPixelGridRoundSize_ = SizeF(PIXEL_GRID_DIRTY_WIDTH, PIXEL_GRID_DIRTY_HEIGHT);
    DirtySwapConfig config;
    pattern->OnSizeChanged(config, false);
    EXPECT_EQ(pattern->lastDirtyPixelGridRoundSize_, SizeF(PIXEL_GRID_DIRTY_WIDTH, PIXEL_GRID_DIRTY_HEIGHT));
    EXPECT_EQ(pattern->dirtyPixelGridRoundSize_, SizeF(PIXEL_GRID_ROUND_WIDTH, PIXEL_GRID_ROUND_HEIGHT));
    EXPECT_EQ(pattern->paintMethod_->rsCanvas_, canvasBaseline);
    EXPECT_FALSE(pattern->contentModifier_->needResetSurface_);

    /**
     * @tc.steps3: call the function OnSizeChanged with a zero pixel grid round size and a consumed
     *             last dirty value.
     * @tc.expected: the recording canvas is re-created and the surface is not reset.
     */
    frameNode->GetGeometryNode()->SetPixelGridRoundSize(SizeF(0.0f, 0.0f));
    pattern->dirtyPixelGridRoundSize_ = SizeF(PIXEL_GRID_VISIBILITY_NONE_WIDTH, PIXEL_GRID_VISIBILITY_NONE_HEIGHT);
    pattern->OnSizeChanged(config, false);
    EXPECT_NE(pattern->paintMethod_->rsCanvas_, canvasBaseline);
    EXPECT_FALSE(pattern->contentModifier_->needResetSurface_);
}

/**
 * @tc.name: CanvasPatternOnSizeChangedApiTenL172Left001
 * @tc.desc: Test the function 'OnSizeChanged' of the class 'CanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(CanvasPatternDirtyDumpLpxTddTestNg, CanvasPatternOnSizeChangedApiTenL172Left001, TestSize.Level1)
{
    /**
     * @tc.steps1: set the api target version to twelve and initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));

    auto frameNode = CreateCanvasNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CanvasPattern>();
    ASSERT_NE(pattern, nullptr);
    SetupRecordingPaintMethod(frameNode, pattern);
    auto canvasBaseline = pattern->paintMethod_->rsCanvas_;
    ASSERT_NE(canvasBaseline, nullptr);

    /**
     * @tc.steps2: call the function OnSizeChanged without any size change.
     * @tc.expected: the surface is not reset and the recording canvas is kept.
     */
    DirtySwapConfig config;
    config.frameSizeChange = false;
    config.contentSizeChange = false;
    pattern->OnSizeChanged(config, true);
    EXPECT_FALSE(pattern->contentModifier_->needResetSurface_);
    EXPECT_EQ(pattern->paintMethod_->rsCanvas_, canvasBaseline);

    /**
     * @tc.steps3: call the function OnSizeChanged with only the frame offset changed.
     * @tc.expected: the surface is not reset and the recording canvas is kept.
     */
    DirtySwapConfig configOffset;
    configOffset.frameOffsetChange = true;
    pattern->OnSizeChanged(configOffset, true);
    EXPECT_FALSE(pattern->contentModifier_->needResetSurface_);
    EXPECT_EQ(pattern->paintMethod_->rsCanvas_, canvasBaseline);
}

/**
 * @tc.name: CanvasPatternOnSizeChangedPixelGridChange001
 * @tc.desc: Test the function 'OnSizeChanged' of the class 'CanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(CanvasPatternDirtyDumpLpxTddTestNg, CanvasPatternOnSizeChangedPixelGridChange001, TestSize.Level1)
{
    /**
     * @tc.steps1: set the api target version to twelve and initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));

    auto frameNode = CreateCanvasNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CanvasPattern>();
    ASSERT_NE(pattern, nullptr);
    SetupRecordingPaintMethod(frameNode, pattern);
    auto canvasBaseline = pattern->paintMethod_->rsCanvas_;
    ASSERT_NE(canvasBaseline, nullptr);

    /**
     * @tc.steps2: call the function OnSizeChanged with an unchanged pixel grid round size.
     * @tc.expected: the surface is not reset and the recording canvas is kept.
     */
    DirtySwapConfig config;
    config.frameSizeChange = true;
    config.contentSizeChange = false;

    frameNode->GetGeometryNode()->SetPixelGridRoundSize(SizeF(0.0f, 0.0f));
    pattern->dirtyPixelGridRoundSize_ = SizeF(0.0f, 0.0f);
    pattern->OnSizeChanged(config, true);
    EXPECT_FALSE(pattern->contentModifier_->needResetSurface_);
    EXPECT_EQ(pattern->paintMethod_->rsCanvas_, canvasBaseline);

    /**
     * @tc.steps3: call the function OnSizeChanged with a changed pixel grid round size.
     * @tc.expected: the surface is reset and the recording canvas is re-created.
     */
    pattern->dirtyPixelGridRoundSize_ = SizeF(-1.0f, -1.0f);
    pattern->OnSizeChanged(config, true);
    EXPECT_TRUE(pattern->contentModifier_->needResetSurface_);
    EXPECT_NE(pattern->paintMethod_->rsCanvas_, canvasBaseline);
}

/**
 * @tc.name: CanvasPatternOnSizeChangedOffsetChange001
 * @tc.desc: Test the function 'OnSizeChanged' of the class 'CanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(CanvasPatternDirtyDumpLpxTddTestNg, CanvasPatternOnSizeChangedOffsetChange001, TestSize.Level1)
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
    auto canvasBaseline = pattern->paintMethod_->rsCanvas_;
    ASSERT_NE(canvasBaseline, nullptr);

    /**
     * @tc.steps2: call the function OnSizeChanged without any change.
     * @tc.expected: the surface is not reset and the recording canvas is kept.
     */
    DirtySwapConfig config;
    config.frameSizeChange = false;
    config.contentSizeChange = false;
    pattern->OnSizeChanged(config, true);
    EXPECT_FALSE(pattern->contentModifier_->needResetSurface_);
    EXPECT_EQ(pattern->paintMethod_->rsCanvas_, canvasBaseline);

    /**
     * @tc.steps3: call the function OnSizeChanged with the frame offset changed.
     * @tc.expected: the surface is reset and the recording canvas is re-created.
     */
    DirtySwapConfig configFrameOffset;
    configFrameOffset.frameOffsetChange = true;
    pattern->OnSizeChanged(configFrameOffset, true);
    EXPECT_TRUE(pattern->contentModifier_->needResetSurface_);
    EXPECT_NE(pattern->paintMethod_->rsCanvas_, canvasBaseline);

    /**
     * @tc.steps4: call the function OnSizeChanged with the content offset changed on a fresh
     *             baseline canvas.
     * @tc.expected: the surface is reset and the recording canvas is re-created.
     */
    auto canvasSecond = pattern->paintMethod_->rsCanvas_;
    ASSERT_NE(canvasSecond, nullptr);
    DirtySwapConfig configContentOffset;
    configContentOffset.contentOffsetChange = true;
    pattern->OnSizeChanged(configContentOffset, true);
    EXPECT_TRUE(pattern->contentModifier_->needResetSurface_);
    EXPECT_NE(pattern->paintMethod_->rsCanvas_, canvasSecond);
}

/**
 * @tc.name: CanvasPatternSetTextDirectionAuto001
 * @tc.desc: Test the function 'SetTextDirection' of the class 'CanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(CanvasPatternDirtyDumpLpxTddTestNg, CanvasPatternSetTextDirectionAuto001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateCanvasNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CanvasPattern>();
    ASSERT_NE(pattern, nullptr);
    auto contentModifier = AceType::MakeRefPtr<CanvasModifier>();
    pattern->contentModifier_ = contentModifier;
    pattern->paintMethod_ = AceType::MakeRefPtr<CanvasPaintMethod>(contentModifier, frameNode);
    pattern->SetImmediateRender(false);

    /**
     * @tc.steps2: set the layout direction to LTR and call the function SetTextDirection with RTL.
     * @tc.expected: the off text direction is pushed through unchanged as RTL.
     */
    frameNode->GetLayoutProperty<LayoutProperty>()->UpdateLayoutDirection(TextDirection::LTR);
    pattern->SetTextDirection(TextDirection::RTL);
    pattern->paintMethod_->FlushTask();
    EXPECT_EQ(pattern->paintMethod_->state_.fillState.GetOffTextDirection(), TextDirection::RTL);

    /**
     * @tc.steps3: set the layout direction to AUTO and call the function SetTextDirection with INHERIT.
     * @tc.expected: the off text direction resolves to LTR.
     */
    frameNode->GetLayoutProperty<LayoutProperty>()->UpdateLayoutDirection(TextDirection::AUTO);
    pattern->SetTextDirection(TextDirection::INHERIT);
    pattern->paintMethod_->FlushTask();
    EXPECT_EQ(pattern->paintMethod_->state_.fillState.GetOffTextDirection(), TextDirection::LTR);
}

/**
 * @tc.name: CanvasPatternDumpInfoCanvasPaints001
 * @tc.desc: Test the function 'DumpInfo' of the class 'CanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(CanvasPatternDirtyDumpLpxTddTestNg, CanvasPatternDumpInfoCanvasPaints001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters with a recording paint method.
     * @tc.expected: All pointer is non-null and the dump info contains one paint record.
     */
    auto frameNode = CreateCanvasNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CanvasPattern>();
    ASSERT_NE(pattern, nullptr);
    SetupRecordingPaintMethod(frameNode, pattern);
    ASSERT_EQ(pattern->paintMethod_->GetDumpInfo().size(), 1u);

    /**
     * @tc.steps2: call the function DumpInfo.
     * @tc.expected: three description entries are pushed, one for the pattern info, one for the
     *               canvas paint and one for the canvas modifier.
     */
    size_t before = DumpLog::GetInstance().description_.size();
    pattern->DumpInfo();
    size_t after = DumpLog::GetInstance().description_.size();
    EXPECT_EQ(after, before + 3);
}

/**
 * @tc.name: CanvasPatternDumpInfoJsonCanvasPaints001
 * @tc.desc: Test the function 'DumpInfo' of the class 'CanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(CanvasPatternDirtyDumpLpxTddTestNg, CanvasPatternDumpInfoJsonCanvasPaints001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters with a recording paint method.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateCanvasNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CanvasPattern>();
    ASSERT_NE(pattern, nullptr);
    SetupRecordingPaintMethod(frameNode, pattern);

    /**
     * @tc.steps2: call the function DumpInfo with a json value.
     * @tc.expected: the CanvasPaint array carries one entry with a non-empty text.
     */
    auto json = JsonUtil::Create();
    pattern->DumpInfo(json);
    EXPECT_TRUE(json->Contains("CanvasPattern"));
    EXPECT_TRUE(json->Contains("CanvasPaint"));
    auto canvasPaintArray = json->GetValue("CanvasPaint");
    ASSERT_NE(canvasPaintArray, nullptr);
    EXPECT_EQ(canvasPaintArray->GetArraySize(), 1);
    auto item = canvasPaintArray->GetArrayItem(0);
    ASSERT_NE(item, nullptr);
    EXPECT_FALSE(item->GetValue("text")->GetString().empty());

    /**
     * @tc.steps3: call the function DumpInfo without a recording canvas.
     * @tc.expected: the CanvasPaint array is omitted.
     */
    auto bareNode = CreateCanvasNode();
    ASSERT_NE(bareNode, nullptr);
    auto barePattern = bareNode->GetPattern<CanvasPattern>();
    ASSERT_NE(barePattern, nullptr);
    auto bareModifier = AceType::MakeRefPtr<CanvasModifier>();
    barePattern->contentModifier_ = bareModifier;
    barePattern->paintMethod_ = AceType::MakeRefPtr<CanvasPaintMethod>(bareModifier, bareNode);
    auto bareJson = JsonUtil::Create();
    barePattern->DumpInfo(bareJson);
    EXPECT_TRUE(bareJson->Contains("CanvasPattern"));
    EXPECT_FALSE(bareJson->Contains("CanvasPaint"));
}

/**
 * @tc.name: CanvasPatternDumpSimplifyInfoOptions001
 * @tc.desc: Test the function 'DumpSimplifyInfo' of the class 'CanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(CanvasPatternDirtyDumpLpxTddTestNg, CanvasPatternDumpSimplifyInfoOptions001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters with a recording paint method.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateCanvasNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CanvasPattern>();
    ASSERT_NE(pattern, nullptr);
    SetupRecordingPaintMethod(frameNode, pattern);

    /**
     * @tc.steps2: call the function DumpSimplifyInfo with includeDiagnostic set.
     * @tc.expected: the CanvasPattern subtree reports the deferred rendering mode.
     */
    InspectorDumpOptions optionsWithDiagnostic;
    optionsWithDiagnostic.includeDiagnostic = true;
    auto jsonWith = JsonUtil::CreateSharedPtrJson();
    pattern->DumpSimplifyInfo(jsonWith, optionsWithDiagnostic);
    EXPECT_TRUE(jsonWith->Contains("CanvasPattern"));
    auto canvasPatternJson = jsonWith->GetValue("CanvasPattern");
    ASSERT_NE(canvasPatternJson, nullptr);
    EXPECT_TRUE(canvasPatternJson->Contains("RenderingMode"));
    EXPECT_EQ(canvasPatternJson->GetValue("RenderingMode")->GetString(), "deferred");

    /**
     * @tc.steps3: call the function DumpSimplifyInfo without includeDiagnostic.
     * @tc.expected: the CanvasPattern subtree is omitted.
     */
    InspectorDumpOptions optionsWithoutDiagnostic;
    optionsWithoutDiagnostic.includeDiagnostic = false;
    auto jsonWithout = JsonUtil::CreateSharedPtrJson();
    pattern->DumpSimplifyInfo(jsonWithout, optionsWithoutDiagnostic);
    EXPECT_FALSE(jsonWithout->Contains("CanvasPattern"));
}

/**
 * @tc.name: CanvasPatternSetImageAIOptionsIdempotent001
 * @tc.desc: Test the function 'SetImageAIOptions' of the class 'CanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(CanvasPatternDirtyDumpLpxTddTestNg, CanvasPatternSetImageAIOptionsIdempotent001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateCanvasNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CanvasPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps2: call the function SetImageAIOptions with null options.
     * @tc.expected: the analyzer manager is created.
     */
    pattern->imageAnalyzerManager_ = nullptr;
    pattern->SetImageAIOptions(nullptr);
    ASSERT_NE(pattern->imageAnalyzerManager_, nullptr);
    auto* firstManager = pattern->imageAnalyzerManager_.get();

    /**
     * @tc.steps3: call the function SetImageAIOptions again.
     * @tc.expected: the analyzer manager instance is kept.
     */
    pattern->SetImageAIOptions(nullptr);
    EXPECT_EQ(pattern->imageAnalyzerManager_.get(), firstManager);
}

/**
 * @tc.name: CanvasPatternNotifyColorHDRHeadRoomGuard001
 * @tc.desc: Test the functions 'UpdateFillColor/NotifyColorHDRColorHeadRoom' of the class
 *           'CanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(CanvasPatternDirtyDumpLpxTddTestNg, CanvasPatternNotifyColorHDRHeadRoomGuard001, TestSize.Level1)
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
 * @tc.name: CanvasPatternNotifyGradientHDRHeadRoomGuard001
 * @tc.desc: Test the functions 'SetFillGradient/NotifyGradientHDRColorHeadRoom' of the class
 *           'CanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(CanvasPatternDirtyDumpLpxTddTestNg, CanvasPatternNotifyGradientHDRHeadRoomGuard001, TestSize.Level1)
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

/**
 * @tc.name: OffscreenCanvasPaintMethodCtorApiEighteenGuard001
 * @tc.desc: Test the constructor of the class 'OffscreenCanvasPaintMethod' when api target version
 *           is eighteen.
 * @tc.type: FUNC
 */
HWTEST_F(CanvasPatternDirtyDumpLpxTddTestNg, OffscreenCanvasPaintMethodCtorApiEighteenGuard001, TestSize.Level1)
{
    /**
     * @tc.steps1: set the api target version to eighteen and create an offscreen pattern.
     * @tc.expected: All pointer is non-null.
     */
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));

    auto pattern = CreateOffscreenPattern();
    ASSERT_NE(pattern, nullptr);
    ASSERT_NE(pattern->offscreenPaintMethod_, nullptr);
    /**
     * @tc.steps2: check the path changed flags of the paint method.
     * @tc.expected: both flags are reset to false.
     */
    EXPECT_FALSE(pattern->offscreenPaintMethod_->isPathChanged_);
    EXPECT_FALSE(pattern->offscreenPaintMethod_->isPath2dChanged_);
}

/**
 * @tc.name: OffscreenCanvasGetImageDataZeroSizeGuard001
 * @tc.desc: Test the function 'GetImageData' of the class 'OffscreenCanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(CanvasPatternDirtyDumpLpxTddTestNg, OffscreenCanvasGetImageDataZeroSizeGuard001, TestSize.Level1)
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
 * @tc.name: OffscreenCanvasGetImageDataSubsetFailGuard001
 * @tc.desc: Test the function 'GetImageData' of the class 'OffscreenCanvasPattern'.
 * @tc.type: FUNC
 */
HWTEST_F(CanvasPatternDirtyDumpLpxTddTestNg, OffscreenCanvasGetImageDataSubsetFailGuard001, TestSize.Level1)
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
} // namespace OHOS::Ace::NG
