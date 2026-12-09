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

#include "base/image/drawing_lattice.h"
#include "core/components_ng/pattern/image/image_render_property.h"

namespace OHOS::Ace::NG {
namespace {
const std::string C3R1_SRC = "file://data/test/c3r1.png";
const std::string C3R1_ALT = "file://data/test/c3r1_alt.png";
const std::string C3R1_ERR = "file://data/test/c3r1_err.png";
const std::string C3R1_CHILD = "file://data/test/c3r1_child.png";

RefPtr<ImageLoadingContext> MakePlainCtx(const std::string& src)
{
    ImageSourceInfo sourceInfo(src);
    LoadNotifier loadNotifier(nullptr, nullptr, nullptr);
    return AceType::MakeRefPtr<ImageLoadingContext>(sourceInfo, std::move(loadNotifier));
}

class C3r1ImageObject : public ImageObject {
    DECLARE_ACE_TYPE(C3r1ImageObject, ImageObject);

public:
    C3r1ImageObject(const ImageSourceInfo& sourceInfo, const SizeF& imageSize)
        : ImageObject(sourceInfo, imageSize, nullptr)
    {}
    ~C3r1ImageObject() override = default;

    RefPtr<ImageObject> Clone() override
    {
        return nullptr;
    }
    void MakeCanvasImage(const WeakPtr<ImageLoadingContext>&, const SizeF&, bool, bool) override {}
};

RefPtr<ImageObject> MakeSizedObj(const std::string& src, double w, double h)
{
    return AceType::MakeRefPtr<C3r1ImageObject>(ImageSourceInfo(src), SizeF(w, h));
}

class C3r1Lattice : public DrawingLattice {
    DECLARE_ACE_TYPE(C3r1Lattice, DrawingLattice);

public:
    std::string DumpToString() override
    {
        return "c3r1";
    }
};

class ConfigChangePerformScope {
public:
    explicit ConfigChangePerformScope(bool value) : saved_(g_isConfigChangePerform)
    {
        g_isConfigChangePerform = value;
    }
    ~ConfigChangePerformScope()
    {
        g_isConfigChangePerform = saved_;
    }

private:
    bool saved_ = false;
};

class ThemeManagerScope {
public:
    explicit ThemeManagerScope(const RefPtr<ImageTheme>& theme)
    {
        pipeline_ = MockPipelineContext::GetCurrent();
        if (pipeline_) {
            saved_ = pipeline_->GetThemeManager();
            manager_ = AceType::MakeRefPtr<MockThemeManager>();
            EXPECT_CALL(*manager_, GetTheme(_)).WillRepeatedly(::testing::Return(theme));
            pipeline_->SetThemeManager(manager_);
        }
    }
    ~ThemeManagerScope()
    {
        if (pipeline_) {
            pipeline_->SetThemeManager(saved_);
        }
    }

private:
    RefPtr<MockPipelineContext> pipeline_;
    RefPtr<MockThemeManager> manager_;
    RefPtr<ThemeManager> saved_;
};

class ApiVersionScope {
public:
    explicit ApiVersionScope(int32_t version)
    {
        container_ = MockContainer::Current();
        if (container_) {
            saved_ = container_->GetApiTargetVersion();
            container_->SetApiTargetVersion(version);
        }
    }
    ~ApiVersionScope()
    {
        if (container_) {
            container_->SetApiTargetVersion(saved_);
        }
    }

private:
    RefPtr<MockContainer> container_;
    int32_t saved_ = 0;
};

class SystemColorChangeScope {
public:
    explicit SystemColorChangeScope(bool value)
    {
        pipeline_ = MockPipelineContext::GetCurrent();
        if (pipeline_) {
            saved_ = pipeline_->IsSystemColorChange();
            pipeline_->SetIsSystemColorChange(value);
        }
    }
    ~SystemColorChangeScope()
    {
        if (pipeline_) {
            pipeline_->SetIsSystemColorChange(saved_);
        }
    }

private:
    RefPtr<MockPipelineContext> pipeline_;
    bool saved_ = false;
};

class ImageAutoResizePropScope {
public:
    explicit ImageAutoResizePropScope(bool value) : saved_(SystemProperties::autoResizeEnabled_)
    {
        SystemProperties::autoResizeEnabled_ = value;
    }
    ~ImageAutoResizePropScope()
    {
        SystemProperties::autoResizeEnabled_ = saved_;
    }

private:
    bool saved_ = false;
};

namespace {
constexpr float RESIZABLE_SLICE_LEFT = 10.0f;
}

ImageResizableSlice MakeSlice()
{
    ImageResizableSlice slice;
    slice.SetResizableLeft(Dimension(RESIZABLE_SLICE_LEFT));
    return slice;
}

RefPtr<FrameNode> CreateChildImageNode()
{
    ImageModelNG model;
    ImageInfoConfig config;
    config.src = std::make_shared<std::string>(C3R1_CHILD);
    config.bundleName = BUNDLE_NAME;
    config.moduleName = MODULE_NAME;
    model.Create(config);
    return AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
}
} // namespace

class ImagePatternCoverageC3r1TestNg : public ImageBases {};

/**
 * @tc.name: StartDecodingLargePixelForcesCap001
 * @tc.desc: StartDecoding with a resizable slice and an origin above the pixel threshold sets forcePixelCap.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC3r1TestNg, StartDecodingLargePixelForcesCap001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C3R1_SRC, C3R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    auto renderProp = frameNode->GetPaintProperty<ImageRenderProperty>();
    EXPECT_NE(renderProp, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!pattern || !renderProp || !layoutProperty || !pattern->loadingCtx_) {
        return;
    }
    renderProp->UpdateImageResizableSlice(MakeSlice());
    EXPECT_TRUE(renderProp->HasImageResizableSlice());
    EXPECT_FALSE(layoutProperty->GetAutoResize().has_value());
    frameNode->GetGeometryNode()->SetContentSize(SizeF(100, 100));
    pattern->loadingCtx_->src_.SetDimension(Dimension(8000), Dimension(8000));
    pattern->loadingCtx_->forcePixelCap_ = false;

    pattern->StartDecoding(SizeF(100, 100));

    EXPECT_TRUE(pattern->loadingCtx_->forcePixelCap_);
}

/**
 * @tc.name: StartDecodingSubThresholdKeepsCap001
 * @tc.desc: StartDecoding with a positive origin below the pixel threshold clears the pre-seeded cap.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC3r1TestNg, StartDecodingSubThresholdKeepsCap001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C3R1_SRC, C3R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!pattern || !layoutProperty || !pattern->loadingCtx_) {
        return;
    }
    EXPECT_FALSE(layoutProperty->GetAutoResize().has_value());
    frameNode->GetGeometryNode()->SetContentSize(SizeF(100, 100));
    pattern->loadingCtx_->src_.SetDimension(Dimension(100), Dimension(100));
    pattern->loadingCtx_->forcePixelCap_ = true;

    pattern->StartDecoding(SizeF(100, 100));

    EXPECT_FALSE(pattern->loadingCtx_->forcePixelCap_);
}

/**
 * @tc.name: GetAutoResizeDefaultOrientationSide001
 * @tc.desc: Orientation operand true side returns false before the seeded-true system property is consulted.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC3r1TestNg, GetAutoResizeDefaultOrientationSide001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C3R1_SRC, C3R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    auto renderProp = frameNode->GetPaintProperty<ImageRenderProperty>();
    EXPECT_NE(renderProp, nullptr);
    if (!pattern || !renderProp) {
        return;
    }
    pattern->autoResizeDefault_ = false;
    EXPECT_FALSE(renderProp->HasImageResizableSlice());
    EXPECT_FALSE(renderProp->HasImageResizableLattice());
    pattern->selfOrientation_ = ImageRotateOrientation::LEFT;
    ImageAutoResizePropScope propScope(true);

    EXPECT_FALSE(pattern->GetAutoResizeDefaultBeforeDecode());
}

/**
 * @tc.name: GetAutoResizeForCtxPixelCapMatrix001
 * @tc.desc: GetAutoResizeForCtx size/threshold matrix with autoResize both directions.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC3r1TestNg, GetAutoResizeForCtxPixelCapMatrix001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C3R1_SRC, C3R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    auto bigCtx = MakePlainCtx(C3R1_SRC);
    bigCtx->src_.SetDimension(Dimension(8000), Dimension(8000));
    auto smallCtx = MakePlainCtx(C3R1_SRC);
    smallCtx->src_.SetDimension(Dimension(100), Dimension(100));

    EXPECT_TRUE(pattern->GetAutoResizeForCtx(false, false, bigCtx));

    EXPECT_TRUE(pattern->GetAutoResizeForCtx(true, false, bigCtx));

    EXPECT_FALSE(pattern->GetAutoResizeForCtx(false, false, smallCtx));
}

/**
 * @tc.name: LoadingContextMainCtxResizablePaint001
 * @tc.desc: LoadingContext runs the resizable paint body for loadingCtx_ with slice,
 *  with lattice, and skips it without resizable data.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC3r1TestNg, LoadingContextMainCtxResizablePaint001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C3R1_SRC, C3R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    auto renderProp = frameNode->GetPaintProperty<ImageRenderProperty>();
    EXPECT_NE(renderProp, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!pattern || !renderProp || !layoutProperty || !pattern->loadingCtx_) {
        return;
    }
    layoutProperty->UpdateImageFit(ImageFit::CONTAIN);
    pattern->loadingCtx_->imageObj_ = MakeSizedObj(C3R1_SRC, 100.0, 100.0);
    pattern->loadingCtx_->dstSize_ = SizeF(100.0, 100.0);

    renderProp->UpdateImageResizableSlice(MakeSlice());
    auto canvasA = AceType::MakeRefPtr<MockCanvasImage>();
    pattern->image_ = canvasA;
    pattern->LoadingContext();
    EXPECT_EQ(canvasA->GetPaintConfig().imageFit_, ImageFit::CONTAIN);

    renderProp->ResetImageResizableSlice();
    renderProp->UpdateImageResizableLattice(AceType::MakeRefPtr<C3r1Lattice>());
    EXPECT_TRUE(renderProp->HasImageResizableLattice());
    auto canvasB = AceType::MakeRefPtr<MockCanvasImage>();
    pattern->image_ = canvasB;
    pattern->LoadingContext();
    EXPECT_EQ(canvasB->GetPaintConfig().imageFit_, ImageFit::CONTAIN);

    renderProp->ResetImageResizableLattice();
    auto canvasC = AceType::MakeRefPtr<MockCanvasImage>();
    pattern->image_ = canvasC;
    pattern->LoadingContext();
    EXPECT_EQ(canvasC->GetPaintConfig().imageFit_, ImageFit::COVER);
}

/**
 * @tc.name: LoadingContextAltErrorCtxResizablePaint001
 * @tc.desc: LoadingContext runs the resizable paint body for altErrorCtx_ with a lattice
 *  and skips it without resizable data.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC3r1TestNg, LoadingContextAltErrorCtxResizablePaint001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C3R1_SRC, C3R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    auto renderProp = frameNode->GetPaintProperty<ImageRenderProperty>();
    EXPECT_NE(renderProp, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!pattern || !renderProp || !layoutProperty) {
        return;
    }
    layoutProperty->UpdateImageFit(ImageFit::CONTAIN);
    auto ctx = MakePlainCtx(C3R1_ERR);
    ctx->imageObj_ = MakeSizedObj(C3R1_ERR, 100.0, 100.0);
    ctx->dstSize_ = SizeF(100.0, 100.0);
    pattern->altErrorCtx_ = ctx;

    renderProp->UpdateImageResizableLattice(AceType::MakeRefPtr<C3r1Lattice>());
    auto canvasA = AceType::MakeRefPtr<MockCanvasImage>();
    pattern->altErrorImage_ = canvasA;
    pattern->LoadingContext();
    EXPECT_EQ(canvasA->GetPaintConfig().imageFit_, ImageFit::CONTAIN);

    renderProp->ResetImageResizableLattice();
    auto canvasB = AceType::MakeRefPtr<MockCanvasImage>();
    pattern->altErrorImage_ = canvasB;
    pattern->LoadingContext();
    EXPECT_EQ(canvasB->GetPaintConfig().imageFit_, ImageFit::COVER);
}

/**
 * @tc.name: LoadingContextAltLoadingCtxResizablePaint001
 * @tc.desc: LoadingContext runs the resizable paint body for altLoadingCtx_ with a slice
 *  and skips it without resizable data.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC3r1TestNg, LoadingContextAltLoadingCtxResizablePaint001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C3R1_SRC, C3R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    auto renderProp = frameNode->GetPaintProperty<ImageRenderProperty>();
    EXPECT_NE(renderProp, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!pattern || !renderProp || !layoutProperty) {
        return;
    }
    layoutProperty->UpdateImageFit(ImageFit::CONTAIN);
    auto ctx = MakePlainCtx(C3R1_ALT);
    ctx->imageObj_ = MakeSizedObj(C3R1_ALT, 100.0, 100.0);
    ctx->dstSize_ = SizeF(100.0, 100.0);
    pattern->altLoadingCtx_ = ctx;

    renderProp->UpdateImageResizableSlice(MakeSlice());
    auto canvasA = AceType::MakeRefPtr<MockCanvasImage>();
    pattern->altImage_ = canvasA;
    pattern->LoadingContext();
    EXPECT_EQ(canvasA->GetPaintConfig().imageFit_, ImageFit::CONTAIN);

    renderProp->ResetImageResizableSlice();
    auto canvasB = AceType::MakeRefPtr<MockCanvasImage>();
    pattern->altImage_ = canvasB;
    pattern->LoadingContext();
    EXPECT_EQ(canvasB->GetPaintConfig().imageFit_, ImageFit::COVER);
}

/**
 * @tc.name: OnColorConfigUserFillReloadsThemeFill001
 * @tc.desc: Full OnColorConfigurationUpdate body applies the theme fill for a user-set fill at API version ELEVEN.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC3r1TestNg, OnColorConfigUserFillReloadsThemeFill001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C3R1_SRC, C3R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    auto renderProp = frameNode->GetPaintProperty<ImageRenderProperty>();
    EXPECT_NE(renderProp, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!pattern || !renderProp || !layoutProperty) {
        return;
    }
    auto theme = AceType::MakeRefPtr<ImageTheme>();
    theme->fillColor_ = Color::GREEN;
    ConfigChangePerformScope hook(true);
    ThemeManagerScope themeScope(theme);
    ApiVersionScope apiScope(static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN));
    SystemColorChangeScope sysColorScope(true);
    layoutProperty->UpdateImageFillSetByUser(true);
    EXPECT_FALSE(renderProp->HasSvgFillColor());

    pattern->OnColorConfigurationUpdate();

    EXPECT_TRUE(renderProp->HasSvgFillColor());
    EXPECT_EQ(renderProp->GetSvgFillColorValue(Color::BLACK), Color::GREEN);
}

/**
 * @tc.name: OnColorConfigBelowApiElevenEarlyReturn001
 * @tc.desc: A user-set fill below API target version ELEVEN returns before the theme fill is applied.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC3r1TestNg, OnColorConfigBelowApiElevenEarlyReturn001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C3R1_SRC, C3R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    auto renderProp = frameNode->GetPaintProperty<ImageRenderProperty>();
    EXPECT_NE(renderProp, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!pattern || !renderProp || !layoutProperty) {
        return;
    }
    auto theme = AceType::MakeRefPtr<ImageTheme>();
    theme->fillColor_ = Color::GREEN;
    ConfigChangePerformScope hook(true);
    ThemeManagerScope themeScope(theme);
    ApiVersionScope apiScope(static_cast<int32_t>(PlatformVersion::VERSION_TEN));
    SystemColorChangeScope sysColorScope(true);
    layoutProperty->UpdateImageFillSetByUser(true);
    EXPECT_TRUE(Container::LessThanAPITargetVersion(PlatformVersion::VERSION_ELEVEN));

    pattern->OnColorConfigurationUpdate();

    EXPECT_FALSE(renderProp->HasSvgFillColor());
}

/**
 * @tc.name: OnColorConfigNoUserFillNoReload001
 * @tc.desc: Without a user-set image fill the reload branch is skipped at a modern API version.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC3r1TestNg, OnColorConfigNoUserFillNoReload001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C3R1_SRC, C3R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    auto renderProp = frameNode->GetPaintProperty<ImageRenderProperty>();
    EXPECT_NE(renderProp, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!pattern || !renderProp || !layoutProperty) {
        return;
    }
    auto theme = AceType::MakeRefPtr<ImageTheme>();
    theme->fillColor_ = Color::GREEN;
    ConfigChangePerformScope hook(true);
    ThemeManagerScope themeScope(theme);
    ApiVersionScope apiScope(static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN));
    SystemColorChangeScope sysColorScope(true);
    EXPECT_FALSE(layoutProperty->GetImageFillSetByUserValue(false));

    pattern->OnColorConfigurationUpdate();

    EXPECT_FALSE(renderProp->HasSvgFillColor());
}

/**
 * @tc.name: OnConfigUpdateGoneSkipsForceLayout001
 * @tc.desc: OnConfigurationUpdate with a pending layout flag and GONE visibility routes LoadImage to FinishMeasure.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC3r1TestNg, OnConfigUpdateGoneSkipsForceLayout001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C3R1_SRC, C3R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!pattern || !layoutProperty) {
        return;
    }
    layoutProperty->UpdatePropertyChangeFlag(PROPERTY_UPDATE_LAYOUT);
    layoutProperty->UpdateVisibility(VisibleType::GONE);
    EXPECT_TRUE(frameNode->CheckNeedForceMeasureAndLayout());

    pattern->OnConfigurationUpdate();

    EXPECT_NE(pattern->loadingCtx_, nullptr);
    EXPECT_TRUE(pattern->loadingCtx_->measureFinish_);
}

/**
 * @tc.name: OnConfigUpdateAltChainLoadsAlt001
 * @tc.desc: OnConfigurationUpdate with a fresh context and an alt source sets isLoadAlt_ and creates the alt context.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC3r1TestNg, OnConfigUpdateAltChainLoadsAlt001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C3R1_SRC, C3R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!pattern || !layoutProperty) {
        return;
    }
    pattern->isLoadAlt_ = false;
    EXPECT_FALSE(pattern->isLoadAlt_);
    EXPECT_FALSE(layoutProperty->GetAltPlaceholder().has_value());
    EXPECT_TRUE(layoutProperty->GetAlt().has_value());

    pattern->OnConfigurationUpdate();

    EXPECT_TRUE(pattern->isLoadAlt_);
    EXPECT_NE(pattern->altLoadingCtx_, nullptr);
}

/**
 * @tc.name: OnConfigUpdateAltErrorSameSrcResets001
 * @tc.desc: OnConfigurationUpdate resets a pre-existing altErrorCtx_ with the same source, then rebuilds it.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC3r1TestNg, OnConfigUpdateAltErrorSameSrcResets001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C3R1_SRC, C3R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!pattern || !layoutProperty) {
        return;
    }
    layoutProperty->UpdateAltError(ImageSourceInfo(C3R1_ERR));
    auto preCtx = MakePlainCtx(C3R1_ERR);
    pattern->altErrorCtx_ = preCtx;

    pattern->OnConfigurationUpdate();

    EXPECT_NE(pattern->altErrorCtx_, nullptr);
    EXPECT_NE(pattern->altErrorCtx_, preCtx);
    EXPECT_TRUE(pattern->altErrorCtx_->measureFinish_);
}

/**
 * @tc.name: TriggerVisibleAreaChildCallback001
 * @tc.desc: TriggerVisibleAreaChangeForChild invokes the child FrameNode visible area callback with the call arguments.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC3r1TestNg, TriggerVisibleAreaChildCallback001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C3R1_SRC, C3R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    auto child = CreateChildImageNode();
    EXPECT_NE(child, nullptr);
    if (!child) {
        return;
    }
    bool called = false;
    bool gotVisible = false;
    double gotRatio = 0.0;
    auto callback = [&called, &gotVisible, &gotRatio](bool visible, double ratio) {
        called = true;
        gotVisible = visible;
        gotRatio = ratio;
    };
    child->GetEventHub<EventHub>()->GetVisibleAreaCallback(true).callback = callback;
    frameNode->AddChild(child);

    pattern->TriggerVisibleAreaChangeForChild(frameNode, true, 0.5);

    EXPECT_TRUE(called);
    EXPECT_TRUE(gotVisible);
    EXPECT_DOUBLE_EQ(gotRatio, 0.5);
}
} // namespace OHOS::Ace::NG
