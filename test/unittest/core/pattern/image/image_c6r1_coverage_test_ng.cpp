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

#include <memory>
#include <string>
#include <vector>

#define private public // NOLINT
#define protected public // NOLINT
#include "base/log/dump_log.h"
#undef private
#undef protected

#include "image_base.h"

#include "base/image/image_resizable_slice.h"
#include "base/json/json_util.h"
#include "core/components_ng/image_provider/svg_dom_base.h"
#include "core/components_ng/pattern/image/image_content_modifier.h"
#include "core/components_ng/pattern/image/image_overlay_modifier.h"
#include "core/components_ng/pattern/image/image_render_property.h"
#include "core/components_ng/render/adapter/svg_canvas_image.h"
#include "test/mock/frameworks/core/common/mock_image_analyzer_manager.h"
#include "interfaces/inner_api/ace/ai/image_analyzer.h"
#include "core/components_ng/manager/memory/memory_manager.h"

namespace OHOS::Ace::NG {
const RefPtr<SvgDomBase>& SvgCanvasImage::GetSVGDom() const
{
    static const RefPtr<SvgDomBase> empty;
    return empty;
}

void SvgCanvasImage::DrawToRSCanvas(RSCanvas&, const RSRect&, const RSRect&, const BorderRadiusArray&) {}

void SvgCanvasImage::DrawRect(RSCanvas&, const RSRect&, const RSRect&) {}

bool SvgCanvasImage::IsStatic()
{
    return true;
}

void SvgCanvasImage::SetRedrawCallback(std::function<void()>&&) {}

void SvgCanvasImage::SetOnFinishCallback(std::function<void()>&&) {}

void SvgCanvasImage::ControlAnimation(bool) {}

namespace {
const std::string C6R1_SRC = "file://data/test/c6r1.png";

bool C6r1DescContains(const std::string& needle)
{
    for (const auto& line : DumpLog::GetInstance().description_) {
        if (line.find(needle) != std::string::npos) {
            return true;
        }
    }
    return false;
}

class DumpLogScope {
public:
    DumpLogScope() : saved_(DumpLog::GetInstance().description_)
    {
        DumpLog::GetInstance().description_.clear();
    }
    ~DumpLogScope()
    {
        DumpLog::GetInstance().description_ = saved_;
    }

private:
    std::vector<std::string> saved_;
};

class ContainerApiScope {
public:
    explicit ContainerApiScope(int32_t version)
    {
        auto container = MockContainer::Current();
        if (container) {
            saved_ = container->GetApiTargetVersion();
            container->SetApiTargetVersion(version);
        }
    }
    ~ContainerApiScope()
    {
        auto container = MockContainer::Current();
        if (container) {
            container->SetApiTargetVersion(saved_);
        }
    }

private:
    int32_t saved_ = 0;
};

class NodePipelineScope {
public:
    NodePipelineScope()
    {
        auto container = MockContainer::Current();
        if (container) {
            saved_ = container->pipelineContext_;
            container->pipelineContext_ = MockPipelineContext::GetCurrent();
        }
    }
    ~NodePipelineScope()
    {
        auto container = MockContainer::Current();
        if (container) {
            container->pipelineContext_ = saved_;
        }
    }

private:
    RefPtr<PipelineBase> saved_ = nullptr;
};

class MemoryManagerNullScope {
public:
    explicit MemoryManagerNullScope(PipelineContext* pipeline) : pipeline_(pipeline)
    {
        if (pipeline_) {
            saved_ = pipeline_->memoryMgr_;
            pipeline_->memoryMgr_ = nullptr;
        }
    }
    ~MemoryManagerNullScope()
    {
        if (pipeline_) {
            pipeline_->memoryMgr_ = saved_;
        }
    }

private:
    PipelineContext* pipeline_ = nullptr;
    RefPtr<MemoryManager> saved_ = nullptr;
};

class AnalyzerOverlayScope {
public:
    AnalyzerOverlayScope(const RefPtr<ImagePattern>& pattern, const std::shared_ptr<MockImageAnalyzerManager>& manager)
        : pattern_(pattern), savedManager_(pattern->imageAnalyzerManager_), savedEnable_(pattern->isEnableAnalyzer_)
    {
        MockImageAnalyzerManager::SetUp();
        pattern_->imageAnalyzerManager_ = manager;
        pattern_->isEnableAnalyzer_ = true;
        manager->SetSupportImageAnalyzerFeature(true);
        manager->SetOverlayCreated(true);
    }
    ~AnalyzerOverlayScope()
    {
        MockImageAnalyzerManager::SetUp();
        pattern_->imageAnalyzerManager_ = savedManager_;
        pattern_->isEnableAnalyzer_ = savedEnable_;
    }

private:
    RefPtr<ImagePattern> pattern_;
    std::shared_ptr<ImageAnalyzerManager> savedManager_;
    bool savedEnable_ = false;
};

class LoadingCtxNullScope {
public:
    explicit LoadingCtxNullScope(const RefPtr<ImagePattern>& pattern)
        : pattern_(pattern), saved_(pattern->loadingCtx_)
    {
        pattern_->loadingCtx_ = nullptr;
    }
    ~LoadingCtxNullScope()
    {
        pattern_->loadingCtx_ = saved_;
    }

private:
    RefPtr<ImagePattern> pattern_;
    RefPtr<ImageLoadingContext> saved_ = nullptr;
};

class CopyOptionScope {
public:
    CopyOptionScope(const RefPtr<ImagePattern>& pattern, CopyOptions value)
        : pattern_(pattern), saved_(pattern->copyOption_)
    {
        pattern_->copyOption_ = value;
    }
    ~CopyOptionScope()
    {
        pattern_->copyOption_ = saved_;
    }

private:
    RefPtr<ImagePattern> pattern_;
    CopyOptions saved_ = CopyOptions::None;
};

class C6r1SvgDom : public SvgDomBase {
    DECLARE_ACE_TYPE(C6r1SvgDom, SvgDomBase);
public:
    SizeF GetContainerSize() const override
    {
        return SizeF(10.0f, 10.0f);
    }
    void SetContainerSize(const SizeF&) override {}
    void DrawImage(RSCanvas&, const ImageFit&, const Size&) override {}
    void SetFillColor(const std::optional<Color>&) override
    {
        fillColorCalls_++;
    }
    void SetSmoothEdge(float) override
    {
        smoothEdgeCalls_++;
    }
    void SetColorFilter(const std::optional<ImageColorFilter>& colorFilter) override
    {
        colorFilterCalls_++;
        lastFilterHasValue_ = colorFilter.has_value();
    }

    int32_t fillColorCalls_ = 0;
    int32_t smoothEdgeCalls_ = 0;
    int32_t colorFilterCalls_ = 0;
    bool lastFilterHasValue_ = false;
};

class C6r1DrawingColorFilter : public DrawingColorFilter {
    DECLARE_ACE_TYPE(C6r1DrawingColorFilter, DrawingColorFilter);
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
    int32_t marker_ = 11;
};
} // namespace

class ImageC6r1CoverageTestNg : public ImageBases {};

/**
 * @tc.name: OverlayModifierBattery001
 * @tc.desc: ImageOverlayModifier setter first coverage: first runs of the
 *  three setter null-guard pairs (SetIsSelected, SetSize, SetOffset).
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r1CoverageTestNg, OverlayModifierBattery001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    Color selectedColor(0xFF112233);
    auto overlay = AceType::MakeRefPtr<ImageOverlayModifier>(selectedColor);
    ASSERT_NE(overlay, nullptr);

    overlay->SetIsSelected(true);
    EXPECT_TRUE(overlay->isSelected_->Get());
    overlay->SetIsSelected(false);
    EXPECT_FALSE(overlay->isSelected_->Get());

    overlay->SetSize(SizeF(120.0f, 240.0f));
    EXPECT_FLOAT_EQ(overlay->size_->Get().Width(), 120.0f);
    EXPECT_FLOAT_EQ(overlay->size_->Get().Height(), 240.0f);

    overlay->SetOffset(OffsetF(30.0f, 40.0f));
    EXPECT_FLOAT_EQ(overlay->offset_->Get().GetX(), 30.0f);
    EXPECT_FLOAT_EQ(overlay->offset_->Get().GetY(), 40.0f);
}

/**
 * @tc.name: OverlayModifierBattery002
 * @tc.desc: ImageOverlayModifier onDraw selected guard: both sides of the
 *  onDraw selected guard (early return when the flag is false, rect draw when
 *  true).
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r1CoverageTestNg, OverlayModifierBattery002, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    Color selectedColor(0xFF112233);
    auto overlay = AceType::MakeRefPtr<ImageOverlayModifier>(selectedColor);
    ASSERT_NE(overlay, nullptr);

    {
        NiceMock<Testing::MockCanvas> canvas;
        ON_CALL(canvas, AttachBrush(_)).WillByDefault(::testing::ReturnRef(canvas));
        ON_CALL(canvas, DetachBrush()).WillByDefault(::testing::ReturnRef(canvas));
        EXPECT_CALL(canvas, DrawRect(_)).Times(0);
        DrawingContext context { canvas, WIDTH, HEIGHT };
        overlay->onDraw(context);
        EXPECT_FALSE(overlay->isSelected_->Get());
    }
    {
        NiceMock<Testing::MockCanvas> canvas;
        ON_CALL(canvas, AttachBrush(_)).WillByDefault(::testing::ReturnRef(canvas));
        ON_CALL(canvas, DetachBrush()).WillByDefault(::testing::ReturnRef(canvas));
        EXPECT_CALL(canvas, DrawRect(_)).Times(1);
        DrawingContext context { canvas, WIDTH, HEIGHT };
        overlay->SetIsSelected(true);
        overlay->onDraw(context);
        EXPECT_TRUE(overlay->isSelected_->Get());
    }
}

/**
 * @tc.name: ContentSvgColorFilterBattery001
 * @tc.desc: ImageContentModifier::UpdateSvgColorFilter on an SvgCanvasImage:
 *  the svg-cast true side, the API-12 gate false side (below API 12 the filter
 *  sync block is skipped), recorded through a local SvgDomBase recorder.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r1CoverageTestNg, ContentSvgColorFilterBattery001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto contentModifier = AceType::MakeRefPtr<ImageContentModifier>(WeakPtr(pattern));
    ASSERT_NE(contentModifier, nullptr);
    auto svgDom = AceType::MakeRefPtr<C6r1SvgDom>();
    auto svgImage = AceType::MakeRefPtr<SvgCanvasImage>(svgDom);
    ASSERT_NE(svgImage, nullptr);

    {
        OHOS::Ace::APIVersionGuard lowVersion(static_cast<int32_t>(PlatformVersion::VERSION_FIVE));
        ImagePaintConfig config;
        config.colorFilter_.colorFilterMatrix_ = std::make_shared<std::vector<float>>(20, 1.0f);
        svgImage->SetPaintConfig(config);
        contentModifier->UpdateSvgColorFilter(svgImage);
        EXPECT_EQ(svgDom->colorFilterCalls_, 0);
    }
}

/**
 * @tc.name: ContentSvgColorFilterBattery002
 * @tc.desc: ImageContentModifier::UpdateSvgColorFilter on an SvgCanvasImage:
 *  the svg-cast true side, the API-12 gate true side, and all short-circuit
 *  outcomes of the color-filter matrix / drawing choice, recorded through a
 *  local SvgDomBase recorder.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r1CoverageTestNg, ContentSvgColorFilterBattery002, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto contentModifier = AceType::MakeRefPtr<ImageContentModifier>(WeakPtr(pattern));
    ASSERT_NE(contentModifier, nullptr);
    auto svgDom = AceType::MakeRefPtr<C6r1SvgDom>();
    auto svgImage = AceType::MakeRefPtr<SvgCanvasImage>(svgDom);
    ASSERT_NE(svgImage, nullptr);

    {
        OHOS::Ace::APIVersionGuard highVersion(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));
        ImagePaintConfig matrixConfig;
        matrixConfig.svgFillColor_ = Color(0xFF00FF00);
        matrixConfig.smoothEdge_ = 1.0f;
        matrixConfig.colorFilter_.colorFilterMatrix_ = std::make_shared<std::vector<float>>(20, 2.0f);
        svgImage->SetPaintConfig(matrixConfig);
        contentModifier->UpdateSvgColorFilter(svgImage);
        EXPECT_EQ(svgDom->fillColorCalls_, 1);
        EXPECT_EQ(svgDom->smoothEdgeCalls_, 1);
        EXPECT_EQ(svgDom->colorFilterCalls_, 1);
        EXPECT_TRUE(svgDom->lastFilterHasValue_);

        ImagePaintConfig drawingConfig;
        drawingConfig.colorFilter_.colorFilterDrawing_ = AceType::MakeRefPtr<C6r1DrawingColorFilter>();
        svgImage->SetPaintConfig(drawingConfig);
        contentModifier->UpdateSvgColorFilter(svgImage);
        EXPECT_EQ(svgDom->colorFilterCalls_, 2);
        EXPECT_TRUE(svgDom->lastFilterHasValue_);

        ImagePaintConfig emptyConfig;
        svgImage->SetPaintConfig(emptyConfig);
        contentModifier->UpdateSvgColorFilter(svgImage);
        EXPECT_EQ(svgDom->colorFilterCalls_, 3);
        EXPECT_FALSE(svgDom->lastFilterHasValue_);
    }
}

/**
 * @tc.name: ContentSetterBattery001
 * @tc.desc: ImageContentModifier SetSensitive and SetSize cold first runs:
 *  both members exist after construction so each guard pair takes its
 *  continue side and the stored values read back.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r1CoverageTestNg, ContentSetterBattery001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto contentModifier = AceType::MakeRefPtr<ImageContentModifier>(WeakPtr(pattern));
    ASSERT_NE(contentModifier, nullptr);

    contentModifier->SetSensitive(true);
    EXPECT_TRUE(contentModifier->sensitive_->Get());
    contentModifier->SetSensitive(false);
    EXPECT_FALSE(contentModifier->sensitive_->Get());

    contentModifier->SetSize(SizeF(60.0f, 80.0f));
    EXPECT_FLOAT_EQ(contentModifier->size_->Get().Width(), 60.0f);
    EXPECT_FLOAT_EQ(contentModifier->size_->Get().Height(), 80.0f);
}

/**
 * @tc.name: PaintBorderRadiusApi18Gate001
 * @tc.desc: ImagePaintMethod::UpdateBorderRadius with the container API target
 *  version raised to 18 takes the paint-rect conversion side of the gate; the
 *  version is restored in the same case (C5-C).
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r1CoverageTestNg, PaintBorderRadiusApi18Gate001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1_SRC, "", nullptr);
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

    {
        ContainerApiScope apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));
        auto renderCtx = frameNode->GetRenderContext();
        ASSERT_NE(renderCtx, nullptr);
        renderCtx->UpdatePaintRect(RectF(0.0f, 0.0f, 100.0f, 100.0f));
        const double paintRectWidth = renderCtx->GetPaintRectWithoutTransform().Width();
        ASSERT_GT(paintRectWidth, 0.0);
        BorderRadiusProperty radius(Dimension(0.2, DimensionUnit::PERCENT));
        renderCtx->UpdateBorderRadius(radius);
        paintMethod->UpdateBorderRadius(paintWrapperRaw);
        ASSERT_NE(config.borderRadiusXY_, nullptr);
        const float expected = static_cast<float>(0.2 * paintRectWidth);
        EXPECT_GT(expected, 0.0f);
        for (const auto& corner : *config.borderRadiusXY_) {
            EXPECT_FLOAT_EQ(corner.GetX(), expected);
            EXPECT_FLOAT_EQ(corner.GetY(), expected);
        }
    }
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    EXPECT_NE(container->GetApiTargetVersion(), static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));
}

/**
 * @tc.name: PaintModifierPipelineBattery001
 * @tc.desc: ImagePaintMethod UpdateOverlayModifier cold first coverage:
 *  null wrapper guard returns before the three setters.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r1CoverageTestNg, PaintModifierPipelineBattery001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    Color selectedColor(0xFF223344);
    auto overlay = AceType::MakeRefPtr<ImageOverlayModifier>(selectedColor);
    auto content = AceType::MakeRefPtr<ImageContentModifier>(WeakPtr(pattern));
    ASSERT_NE(overlay, nullptr);
    ASSERT_NE(content, nullptr);
    auto canvasImage = AceType::MakeRefPtr<MockCanvasImage>();
    canvasImage->SetPaintConfig(ImagePaintConfig());
    ImagePaintMethodConfig fullConfig;
    fullConfig.selected = true;
    fullConfig.sensitive = true;
    fullConfig.imageOverlayModifier = overlay;
    fullConfig.imageContentModifier = content;
    auto paintMethod = AceType::MakeRefPtr<ImagePaintMethod>(canvasImage, fullConfig);
    ASSERT_NE(paintMethod, nullptr);
    auto geometryNode = frameNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentSize(SizeF(400.0f, 500.0f));
    geometryNode->SetContentOffset(OffsetF(50.0f, 60.0f));
    auto paintWrapper = frameNode->CreatePaintWrapper();
    ASSERT_NE(paintWrapper, nullptr);

    paintMethod->UpdateOverlayModifier(nullptr);
    EXPECT_FLOAT_EQ(overlay->size_->Get().Width(), 0.0f);
}

/**
 * @tc.name: PaintModifierPipelineBattery002
 * @tc.desc: ImagePaintMethod UpdateOverlayModifier live wrapper: size, offset,
 *  selected forwarded; and overlay absent guard returns before the three setters.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r1CoverageTestNg, PaintModifierPipelineBattery002, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    Color selectedColor(0xFF223344);
    auto overlay = AceType::MakeRefPtr<ImageOverlayModifier>(selectedColor);
    auto content = AceType::MakeRefPtr<ImageContentModifier>(WeakPtr(pattern));
    ASSERT_NE(overlay, nullptr);
    ASSERT_NE(content, nullptr);
    auto canvasImage = AceType::MakeRefPtr<MockCanvasImage>();
    canvasImage->SetPaintConfig(ImagePaintConfig());
    ImagePaintMethodConfig fullConfig;
    fullConfig.selected = true;
    fullConfig.sensitive = true;
    fullConfig.imageOverlayModifier = overlay;
    fullConfig.imageContentModifier = content;
    auto paintMethod = AceType::MakeRefPtr<ImagePaintMethod>(canvasImage, fullConfig);
    ASSERT_NE(paintMethod, nullptr);
    auto geometryNode = frameNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentSize(SizeF(400.0f, 500.0f));
    geometryNode->SetContentOffset(OffsetF(50.0f, 60.0f));
    auto paintWrapper = frameNode->CreatePaintWrapper();
    ASSERT_NE(paintWrapper, nullptr);
    PaintWrapper* paintWrapperRaw = AceType::RawPtr(paintWrapper);
    paintMethod->UpdateOverlayModifier(paintWrapperRaw);
    EXPECT_FLOAT_EQ(overlay->size_->Get().Width(), 400.0f);
    EXPECT_FLOAT_EQ(overlay->size_->Get().Height(), 500.0f);
    EXPECT_FLOAT_EQ(overlay->offset_->Get().GetX(), 50.0f);
    EXPECT_TRUE(overlay->isSelected_->Get());

    auto freshOverlay = AceType::MakeRefPtr<ImageOverlayModifier>(selectedColor);
    ASSERT_NE(freshOverlay, nullptr);
    overlay->SetSize(SizeF(1.0f, 2.0f));
    auto noOverlayMethod = AceType::MakeRefPtr<ImagePaintMethod>(canvasImage, ImagePaintMethodConfig());
    ASSERT_NE(noOverlayMethod, nullptr);
    noOverlayMethod->UpdateOverlayModifier(paintWrapperRaw);
    EXPECT_FLOAT_EQ(freshOverlay->size_->Get().Width(), 0.0f);
    EXPECT_FLOAT_EQ(freshOverlay->size_->Get().Height(), 0.0f);
    EXPECT_FLOAT_EQ(freshOverlay->offset_->Get().GetX(), 0.0f);
    EXPECT_FALSE(freshOverlay->isSelected_->Get());
    EXPECT_FLOAT_EQ(overlay->size_->Get().Width(), 1.0f);
}

/**
 * @tc.name: PaintModifierPipelineBattery003
 * @tc.desc: ImagePaintMethod UpdateContentModifier cold first coverage:
 *  null and live sides of every guard, with the live side asserting the
 *  forwarded size, sensitive and canvasImageWrapper values.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r1CoverageTestNg, PaintModifierPipelineBattery003, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto content = AceType::MakeRefPtr<ImageContentModifier>(WeakPtr(pattern));
    ASSERT_NE(content, nullptr);
    auto canvasImage = AceType::MakeRefPtr<MockCanvasImage>();
    canvasImage->SetPaintConfig(ImagePaintConfig());
    ImagePaintMethodConfig fullConfig;
    fullConfig.sensitive = true;
    fullConfig.imageContentModifier = content;
    auto paintMethod = AceType::MakeRefPtr<ImagePaintMethod>(canvasImage, fullConfig);
    ASSERT_NE(paintMethod, nullptr);
    auto geometryNode = frameNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentSize(SizeF(400.0f, 500.0f));
    auto paintWrapper = frameNode->CreatePaintWrapper();
    ASSERT_NE(paintWrapper, nullptr);
    PaintWrapper* paintWrapperRaw = AceType::RawPtr(paintWrapper);
    paintMethod->UpdateContentModifier(nullptr);
    EXPECT_FLOAT_EQ(content->size_->Get().Width(), 0.0f);
    ImagePaintMethodConfig contentOnlyConfig;
    contentOnlyConfig.imageContentModifier = content;
    auto noCanvasMethod = AceType::MakeRefPtr<ImagePaintMethod>(nullptr, contentOnlyConfig);
    ASSERT_NE(noCanvasMethod, nullptr);
    noCanvasMethod->UpdateContentModifier(paintWrapperRaw);
    EXPECT_FLOAT_EQ(content->size_->Get().Width(), 0.0f);
    ImagePaintMethodConfig overlayOnlyConfig;
    auto noContentMethod = AceType::MakeRefPtr<ImagePaintMethod>(canvasImage, overlayOnlyConfig);
    ASSERT_NE(noContentMethod, nullptr);
    noContentMethod->UpdateContentModifier(paintWrapperRaw);
    EXPECT_FLOAT_EQ(content->size_->Get().Width(), 0.0f);
    paintMethod->UpdateContentModifier(paintWrapperRaw);
    EXPECT_FLOAT_EQ(content->size_->Get().Width(), 400.0f);
    EXPECT_TRUE(content->sensitive_->Get());
    EXPECT_NE(content->canvasImageWrapper_->Get().GetCanvasImage(), nullptr);
}

/**
 * @tc.name: RemoveAreaChangeInnerBothSides001
 * @tc.desc: RemoveAreaChangeInner with no area listener takes the removal
 *  side, and with a registered listener takes the early-return side that
 *  keeps the callback.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r1CoverageTestNg, RemoveAreaChangeInnerBothSides001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto eventHub = frameNode->GetEventHub<ImageEventHub>();
    ASSERT_NE(eventHub, nullptr);
    NodePipelineScope pipelineScope;
    ASSERT_NE(frameNode->GetContext(), nullptr);

    EXPECT_FALSE(eventHub->HasOnAreaChanged());
    pattern->RemoveAreaChangeInner();
    EXPECT_FALSE(eventHub->HasOnAreaChanged());

    eventHub->SetOnAreaChanged([](const RectF&, const OffsetF&, const RectF&, const OffsetF&) {});
    EXPECT_TRUE(eventHub->HasOnAreaChanged());
    pattern->RemoveAreaChangeInner();
    EXPECT_TRUE(eventHub->HasOnAreaChanged());
}

/**
 * @tc.name: CreateModifierOverlayCold001
 * @tc.desc: CreateModifier with a non-None copy option and no overlay builds
 *  the overlay modifier (member direct-write recipe, the c5r1 OnModifyDone
 *  timing miss fix); the option is restored in the same case.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r1CoverageTestNg, CreateModifierOverlayCold001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(pattern->overlayMod_, nullptr);

    {
        CopyOptionScope copyScope(pattern, CopyOptions::InApp);
        pattern->CreateModifier();
        EXPECT_NE(pattern->overlayMod_, nullptr);
        EXPECT_NE(pattern->contentMod_, nullptr);
        EXPECT_NE(pattern->imagePaintMethod_, nullptr);
        pattern->CreateModifier();
        EXPECT_NE(pattern->overlayMod_, nullptr);
        pattern->overlayMod_ = nullptr;
    }
    EXPECT_EQ(pattern->copyOption_, CopyOptions::None);
}

/**
 * @tc.name: LoadImageDataIfNeedReloadKey001
 * @tc.desc: LoadImageDataIfNeed after SetReloadKey on the same url: the
 *  reload-key-changed side marks the source skip-cache-read before the reload.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r1CoverageTestNg, LoadImageDataIfNeedReloadKey001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    frameNode->MarkModifyDone();
    ASSERT_NE(pattern->loadingCtx_, nullptr);
    EXPECT_TRUE(pattern->decodeCacheActive_);
    EXPECT_FALSE(pattern->loadingCtx_->GetSourceInfo().IsSkipCacheRead());

    ImageModelNG::SetReloadKey(AceType::RawPtr(frameNode), "c6r1-reload-key");
    pattern->LoadImageDataIfNeed();
    ASSERT_NE(pattern->loadingCtx_, nullptr);
    EXPECT_TRUE(pattern->loadingCtx_->GetSourceInfo().IsSkipCacheRead());
    EXPECT_TRUE(pattern->loadingCtx_->GetSourceInfo().GetReloadKey().has_value());
}

/**
 * @tc.name: AnalyzerOverlayUpdateSide001
 * @tc.desc: UpdateOffsetForImageAnalyzerOverlay with the analyzer feature on
 *  and an overlay present takes the layout-update side instead of the
 *  destroy side; manager, enable flag and both mock globals are restored in
 *  the same case.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r1CoverageTestNg, AnalyzerOverlayUpdateSide001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    frameNode->MarkModifyDone();
    ASSERT_NE(pattern->loadingCtx_, nullptr);
    auto mockImage = AceType::MakeRefPtr<MockCanvasImage>();
    pattern->image_ = mockImage;
    auto manager = std::make_shared<MockImageAnalyzerManager>(frameNode, ImageAnalyzerHolder::IMAGE);

    {
        AnalyzerOverlayScope analyzerScope(pattern, manager);
        ASSERT_TRUE(pattern->IsSupportImageAnalyzerFeature());
        pattern->UpdateOffsetForImageAnalyzerOverlay();
        EXPECT_NE(pattern->imageAnalyzerManager_, nullptr);
        EXPECT_TRUE(manager->IsOverlayCreated());
        EXPECT_TRUE(pattern->IsSupportImageAnalyzerFeature());
    }
    EXPECT_FALSE(pattern->IsSupportImageAnalyzerFeature());
    EXPECT_EQ(pattern->imageAnalyzerManager_, nullptr);
    EXPECT_FALSE(pattern->isEnableAnalyzer_);
}

/**
 * @tc.name: NavDestRecycleSkipAndNullMgr001
 * @tc.desc: ExecuteNavDestRecycle with an unregistered node id takes the
 *  skip-recycle true side, and with the memory manager nulled the short
 *  circuit runs the recycle; the manager is restored in the same case.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r1CoverageTestNg, NavDestRecycleSkipAndNullMgr001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateImageSourceInfo(ImageSourceInfo(C6R1_SRC));
    frameNode->MarkModifyDone();
    NodePipelineScope pipelineScope;
    auto* pipeline = frameNode->GetContext();
    ASSERT_NE(pipeline, nullptr);
    ASSERT_NE(pipeline->GetMemoryManager(), nullptr);
    EXPECT_FALSE(pattern->isRecycledImage_);

    {
        LoadingCtxNullScope ctxScope(pattern);
        pattern->ExecuteNavDestRecycle();
        EXPECT_FALSE(pattern->isRecycledImage_);
        EXPECT_EQ(pattern->navDestRecycleCallback_, nullptr);

        {
            MemoryManagerNullScope nullMgrScope(pipeline);
            EXPECT_EQ(pipeline->GetMemoryManager(), nullptr);
            pattern->ExecuteNavDestRecycle();
            EXPECT_TRUE(pattern->isRecycledImage_);
        }
        EXPECT_NE(pipeline->GetMemoryManager(), nullptr);
    }
    pattern->isRecycledImage_ = false;
}

/**
 * @tc.name: ToJsonValueImageMatrix001
 * @tc.desc: ToJsonValue with a configured image matrix takes the ternary true
 *  side and serializes the matrix value.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r1CoverageTestNg, ToJsonValueImageMatrix001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderProp = frameNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(renderProp, nullptr);
    Matrix4 matrix = Matrix4::CreateTranslate(10.0, 20.0, 30.0);
    renderProp->UpdateImageMatrix(matrix);
    ASSERT_TRUE(renderProp->HasImageMatrix());
    const std::string identityStr = Matrix4::CreateIdentity().ToString();

    auto json = JsonUtil::Create(true);
    ASSERT_NE(json, nullptr);
    InspectorFilter filter;
    pattern->ToJsonValue(json, filter);
    EXPECT_EQ(json->GetString("imageMatrix"), matrix.ToString());
    EXPECT_NE(json->GetString("imageMatrix"), identityStr);
}

/**
 * @tc.name: DumpImageSourceColorMode001
 * @tc.desc: DumpImageSourceInfo with a defined local color mode takes the
 *  ternary true side; the DumpLog singleton is restored in the same case.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r1CoverageTestNg, DumpImageSourceColorMode001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProp = pattern->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    ImageSourceInfo cmSrc("resource://c6r1_local_color.png");
    cmSrc.localColorMode_ = ColorMode::DARK;
    layoutProp->UpdateImageSourceInfo(cmSrc);
    ASSERT_TRUE(layoutProp->GetImageSourceInfo().value_or(ImageSourceInfo("")).GetLocalColorMode() !=
        ColorMode::COLOR_MODE_UNDEFINED);

    DumpLogScope dumpScope;
    pattern->DumpImageSourceInfo(layoutProp);
    EXPECT_TRUE(C6r1DescContains("LocalColorMode: 1"));
    EXPECT_TRUE(C6r1DescContains("effectiveColorMode: 1"));
}

/**
 * @tc.name: DumpBorderRadiusTrueSide001
 * @tc.desc: DumpBorderRadiusProperties with a render-context border radius
 *  set takes the has-value side and dumps the property string; the DumpLog
 *  singleton is restored in the same case.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r1CoverageTestNg, DumpBorderRadiusTrueSide001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderProp = frameNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(renderProp, nullptr);
    BorderRadiusProperty radius(Dimension(10.0));
    frameNode->GetRenderContext()->UpdateBorderRadius(radius);
    ASSERT_TRUE(frameNode->GetRenderContext()->HasBorderRadius());

    DumpLogScope dumpScope;
    pattern->DumpBorderRadiusProperties(renderProp);
    EXPECT_TRUE(C6r1DescContains("borderRadius:radiusTopLeft:"));
    EXPECT_FALSE(C6r1DescContains("borderRadius: null"));
}

/**
 * @tc.name: DumpOtherInfoImage001
 * @tc.desc: DumpOtherInfo with a canvas image present takes the image_ true
 *  side and dumps the pixel sampling line; the DumpLog singleton is restored
 *  in the same case.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r1CoverageTestNg, DumpOtherInfoImage001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto imageBefore = pattern->image_;
    pattern->image_ = AceType::MakeRefPtr<MockCanvasImage>();
    auto debugEnabled = SystemProperties::debugEnabled_;
    SystemProperties::debugEnabled_ = true;
    {
        DumpLogScope dumpScope;
        pattern->DumpInfo();
        EXPECT_TRUE(C6r1DescContains("PixelSamplingDump:"));
    }
    SystemProperties::debugEnabled_ = debugEnabled;
    pattern->image_ = imageBefore;
}

/**
 * @tc.name: DumpOtherInfoImage002
 * @tc.desc: DumpOtherInfo with a canvas image present takes the image_ true
 *  side but not dump; the DumpLog singleton is restored
 *  in the same case.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r1CoverageTestNg, DumpOtherInfoImage002, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto imageBefore = pattern->image_;
    pattern->image_ = AceType::MakeRefPtr<MockCanvasImage>();
    auto debugEnabled = SystemProperties::debugEnabled_;
    SystemProperties::debugEnabled_ = false;
    {
        DumpLogScope dumpScope;
        pattern->DumpInfo();
        EXPECT_FALSE(C6r1DescContains("PixelSamplingDump:"));
    }
    SystemProperties::debugEnabled_ = debugEnabled;
    pattern->image_ = imageBefore;
}

} // namespace OHOS::Ace::NG
