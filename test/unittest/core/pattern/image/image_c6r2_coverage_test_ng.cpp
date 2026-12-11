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
#include <unordered_map>
#include <vector>

#define private public // NOLINT
#define protected public // NOLINT
#include "base/log/dump_log.h"
#include "core/drawable/animated_drawable_descriptor.h"
#undef private
#undef protected

#include "image_base.h"

#include "base/image/controlled_animator.h"
#include "base/image/drawing_lattice.h"
#include "base/json/json_util.h"
#include "core/components_ng/event/drag_event.h"
#include "core/components_ng/pattern/image/image_render_property.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/render/canvas_image.h"
#include "test/mock/frameworks/base/image/mock_pixel_map.h"
#include "test/mock/frameworks/core/common/mock_clipboard.h"
#include "test/mock/frameworks/core/common/mock_image_analyzer_manager.h"
#include "test/mock/frameworks/core/common/mock_udmf.h"
#include "interfaces/inner_api/ace/ai/image_analyzer.h"

namespace OHOS::Ace::NG {
namespace {
const std::string C6R2_SRC = "file://data/test/c6r2.png";
const std::string C6R2_ALT = "file://data/test/c6r2_alt.png";
const std::string C6R2_ERR_PNG = "file://data/test/c6r2_err.png";
const std::string C6R2_ERR_SVG = "file://data/test/c6r2_err.svg";
const std::string C6R2_PIXMAP_SRC = "file://data/test/c6r2_pixmap.png";

RefPtr<ImageLoadingContext> MakeC6r2Ctx(const std::string& src)
{
    ImageSourceInfo sourceInfo(src);
    LoadNotifier loadNotifier(nullptr, nullptr, nullptr);
    return AceType::MakeRefPtr<ImageLoadingContext>(sourceInfo, std::move(loadNotifier));
}

class C6r2ImageObject : public ImageObject {
    DECLARE_ACE_TYPE(C6r2ImageObject, ImageObject);

public:
    C6r2ImageObject(const ImageSourceInfo& sourceInfo, const SizeF& imageSize)
        : ImageObject(sourceInfo, imageSize, nullptr)
    {}
    ~C6r2ImageObject() override = default;

    RefPtr<ImageObject> Clone() override
    {
        return nullptr;
    }
    void MakeCanvasImage(const WeakPtr<ImageLoadingContext>&, const SizeF&, bool, bool) override {}
};

RefPtr<ImageObject> MakeC6r2SizedObj(const std::string& src, double w, double h)
{
    return AceType::MakeRefPtr<C6r2ImageObject>(ImageSourceInfo(src), SizeF(w, h));
}

class C6r2Lattice : public DrawingLattice {
    DECLARE_ACE_TYPE(C6r2Lattice, DrawingLattice);

public:
    std::string DumpToString() override
    {
        return "c6r2";
    }
};

namespace {
constexpr int32_t MOCK_IMAGE_WIDTH = 100;
constexpr int32_t MOCK_IMAGE_HEIGHT = 100;
}

class C6r2CanvasImage : public CanvasImage {
    DECLARE_ACE_TYPE(C6r2CanvasImage, CanvasImage);

public:
    void DrawToRSCanvas(RSCanvas&, const RSRect&, const RSRect&, const BorderRadiusArray&) override {}
    void DrawRect(RSCanvas&, const RSRect&, const RSRect&) override {}
    int32_t GetWidth() const override
    {
        return MOCK_IMAGE_WIDTH;
    }
    int32_t GetHeight() const override
    {
        return MOCK_IMAGE_HEIGHT;
    }
    RefPtr<PixelMap> GetPixelMap() const override
    {
        getPixelMapCalls_++;
        return pixelMap_;
    }

    mutable int32_t getPixelMapCalls_ = 0;
    RefPtr<PixelMap> pixelMap_ = nullptr;
};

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

template <typename T>
class RefMemberScope {
public:
    RefMemberScope(const RefPtr<ImagePattern>& pattern, RefPtr<T> ImagePattern::*member, const RefPtr<T>& value)
        : pattern_(pattern), member_(member), saved_((*pattern).*member_)
    {
        (*pattern).*member_ = value;
    }
    ~RefMemberScope()
    {
        (*pattern_).*member_ = saved_;
    }

private:
    RefPtr<ImagePattern> pattern_;
    RefPtr<T> ImagePattern::*member_ = nullptr;
    RefPtr<T> saved_ = nullptr;
};

class BoolMemberScope {
public:
    BoolMemberScope(const RefPtr<ImagePattern>& pattern, bool ImagePattern::*member, bool value)
        : pattern_(pattern), member_(member), saved_((*pattern).*member_)
    {
        (*pattern).*member_ = value;
    }
    ~BoolMemberScope()
    {
        (*pattern_).*member_ = saved_;
    }

private:
    RefPtr<ImagePattern> pattern_;
    bool ImagePattern::*member_ = nullptr;
    bool saved_ = false;
};

class AutoResizePropScope {
public:
    explicit AutoResizePropScope(bool value) : saved_(SystemProperties::autoResizeEnabled_)
    {
        SystemProperties::autoResizeEnabled_ = value;
    }
    ~AutoResizePropScope()
    {
        SystemProperties::autoResizeEnabled_ = saved_;
    }

private:
    bool saved_ = false;
};

class C6r2EventHublessHolder : public Pattern {
    DECLARE_ACE_TYPE(C6r2EventHublessHolder, Pattern);

public:
    explicit C6r2EventHublessHolder(bool) {}
    RefPtr<EventHub> CreateEventHub() override
    {
        return nullptr;
    }
};

class C6r2LayoutOnlyImageHolder : public Pattern {
    DECLARE_ACE_TYPE(C6r2LayoutOnlyImageHolder, Pattern);

public:
    explicit C6r2LayoutOnlyImageHolder(bool) {}
    RefPtr<LayoutProperty> CreateLayoutProperty() override
    {
        return MakeRefPtr<ImageLayoutProperty>();
    }
};

} // namespace

class ImageC6r2CoverageTestNg : public ImageBases {};

/**
 * @tc.name: AnalyzerGateBattery001
 * @tc.desc: Analyzer gate chain on a live context: the manager-present side of
 *  SetImageAIOptions and both sides of the IsSupportImageAnalyzerFeature tail
 *  conjunct. Manager, enable flag, image_ and the mock process globals are
 *  restored in the same case.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, AnalyzerGateBattery001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    frameNode->MarkModifyDone();
    ASSERT_NE(pattern->loadingCtx_, nullptr);
    auto manager = std::make_shared<MockImageAnalyzerManager>(frameNode, ImageAnalyzerHolder::IMAGE);
    ASSERT_NE(manager, nullptr);
    auto canvas = AceType::MakeRefPtr<C6r2CanvasImage>();
    auto pixelMap = AceType::MakeRefPtr<::testing::NiceMock<MockPixelMap>>();
    canvas->pixelMap_ = pixelMap;

    {
        AnalyzerOverlayScope analyzerScope(pattern, manager);
        pattern->SetImageAIOptions(nullptr);
        EXPECT_EQ(pattern->imageAnalyzerManager_, manager);
        EXPECT_NE(pattern->imageAnalyzerManager_.get(), static_cast<ImageAnalyzerManager*>(nullptr));
    }
    EXPECT_EQ(pattern->imageAnalyzerManager_, nullptr);

    {
        AnalyzerOverlayScope analyzerScope(pattern, manager);
        pattern->image_ = canvas;
        manager->SetSupportImageAnalyzerFeature(true);
        EXPECT_TRUE(pattern->IsSupportImageAnalyzerFeature());
        manager->SetSupportImageAnalyzerFeature(false);
        EXPECT_FALSE(pattern->IsSupportImageAnalyzerFeature());
        manager->SetSupportImageAnalyzerFeature(true);
        EXPECT_TRUE(pattern->IsSupportImageAnalyzerFeature());
        pattern->image_ = nullptr;
    }
    EXPECT_EQ(pattern->imageAnalyzerManager_, nullptr);
    EXPECT_FALSE(pattern->isEnableAnalyzer_);
}

/**
 * @tc.name: AnalyzerGateBattery002
 * @tc.desc: Analyzer gate chain on a live context: the overlay-created early
 *  return of CreateAnalyzerOverlay and the pass-through guard of
 *  UpdateAnalyzerOverlay. Manager, enable flag, image_ and the mock process
 *  globals are restored in the same case.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, AnalyzerGateBattery002, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    frameNode->MarkModifyDone();
    ASSERT_NE(pattern->loadingCtx_, nullptr);
    auto manager = std::make_shared<MockImageAnalyzerManager>(frameNode, ImageAnalyzerHolder::IMAGE);
    ASSERT_NE(manager, nullptr);
    auto canvas = AceType::MakeRefPtr<C6r2CanvasImage>();
    auto pixelMap = AceType::MakeRefPtr<::testing::NiceMock<MockPixelMap>>();
    canvas->pixelMap_ = pixelMap;

    {
        AnalyzerOverlayScope analyzerScope(pattern, manager);
        pattern->image_ = canvas;
        canvas->getPixelMapCalls_ = 0;
        EXPECT_TRUE(manager->IsOverlayCreated());
        pattern->CreateAnalyzerOverlay();
        EXPECT_EQ(canvas->getPixelMapCalls_, 0);
        manager->SetOverlayCreated(false);
        pattern->CreateAnalyzerOverlay();
        EXPECT_EQ(canvas->getPixelMapCalls_, 1);
        pattern->image_ = nullptr;
    }

    {
        AnalyzerOverlayScope analyzerScope(pattern, manager);
        pattern->image_ = canvas;
        canvas->getPixelMapCalls_ = 0;
        ASSERT_TRUE(pattern->IsSupportImageAnalyzerFeature());
        ASSERT_TRUE(manager->IsOverlayCreated());
        pattern->UpdateAnalyzerOverlay();
        EXPECT_EQ(canvas->getPixelMapCalls_, 1);
        manager->SetOverlayCreated(false);
        pattern->UpdateAnalyzerOverlay();
        EXPECT_EQ(canvas->getPixelMapCalls_, 1);
        pattern->image_ = nullptr;
    }
    EXPECT_EQ(pattern->imageAnalyzerManager_, nullptr);
    EXPECT_FALSE(pattern->isEnableAnalyzer_);
}

/**
 * @tc.name: AnalyzerSwapAndLoadSide001
 * @tc.desc: OnDirtyLayoutWrapperSwap with the analyzer gate pinned true takes
 *  the IsSupportImageAnalyzerFeature true leg; the swap runs to completion and
 *  leaves the manager and feature flag intact. The linked UpdateAnalyzerUIConfig
 *  is an empty replacement, so the leg is established by the pinned input, not
 *  by a config observable.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, AnalyzerSwapAndLoadSide001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    frameNode->MarkModifyDone();
    ASSERT_NE(pattern->loadingCtx_, nullptr);
    auto manager = std::make_shared<MockImageAnalyzerManager>(frameNode, ImageAnalyzerHolder::IMAGE);
    ASSERT_NE(manager, nullptr);
    auto layoutPropForSwap = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutPropForSwap, nullptr);
    auto canvas = AceType::MakeRefPtr<C6r2CanvasImage>();
    canvas->pixelMap_ = AceType::MakeRefPtr<::testing::NiceMock<MockPixelMap>>();


    {
        auto geometryNode = frameNode->GetGeometryNode();
        ASSERT_NE(geometryNode, nullptr);
        geometryNode->SetContentSize(SizeF(100.0f, 100.0f));
        auto dirty = AceType::MakeRefPtr<LayoutWrapperNode>(frameNode, geometryNode, layoutPropForSwap);
        ASSERT_NE(dirty, nullptr);
        dirty->SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(nullptr));
        dirty->skipMeasureContent_ = false;
        DirtySwapConfig config;
        config.skipMeasure = false;
        AnalyzerOverlayScope analyzerScope(pattern, manager);
        pattern->image_ = canvas;
        ASSERT_TRUE(pattern->IsSupportImageAnalyzerFeature());
        pattern->OnDirtyLayoutWrapperSwap(dirty, config);
        EXPECT_NE(pattern->imageAnalyzerManager_, nullptr);
        EXPECT_TRUE(pattern->IsSupportImageAnalyzerFeature());
        pattern->image_ = nullptr;
    }
    EXPECT_EQ(pattern->imageAnalyzerManager_, nullptr);
}

/**
 * @tc.name: AnalyzerKeyEventSvgSide001
 * @tc.desc: OnKeyEvent with an analyzer manager and an svg source skips the
 *  key-event forwarding; the same fixture with a png source forwards it.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, AnalyzerKeyEventSvgSide001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProp = pattern->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    auto manager = std::make_shared<MockImageAnalyzerManager>(frameNode, ImageAnalyzerHolder::IMAGE);
    ASSERT_NE(manager, nullptr);
    auto savedSrc = layoutProp->GetImageSourceInfo();
    KeyEvent event;
    event.action = KeyAction::DOWN;

    {
        AnalyzerOverlayScope analyzerScope(pattern, manager);
        layoutProp->UpdateImageSourceInfo(ImageSourceInfo(C6R2_ERR_SVG));
        ASSERT_TRUE(layoutProp->GetImageSourceInfo().value_or(ImageSourceInfo("")).IsSvg());
        EXPECT_CALL(*manager, UpdateKeyEvent(::testing::_)).Times(0);
        pattern->OnKeyEvent(event);
        testing::Mock::VerifyAndClearExpectations(manager.get());
        layoutProp->UpdateImageSourceInfo(ImageSourceInfo(C6R2_SRC));
        EXPECT_CALL(*manager, UpdateKeyEvent(::testing::_)).Times(1);
        pattern->OnKeyEvent(event);
        testing::Mock::VerifyAndClearExpectations(manager.get());
    }
    layoutProp->UpdateImageSourceInfo(savedSrc.has_value() ? savedSrc.value() : ImageSourceInfo(C6R2_SRC));
    EXPECT_EQ(pattern->imageAnalyzerManager_, nullptr);
}

/**
 * @tc.name: AltErrorChainBattery001
 * @tc.desc: LoadAltErrorImage rebuilds an existing context for an svg source.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, AltErrorChainBattery001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProp = pattern->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    auto savedAltError = pattern->altErrorCtx_;

    ImageSourceInfo svgSrc(C6R2_ERR_SVG);
    ASSERT_TRUE(svgSrc.IsSvg());
    pattern->LoadAltErrorImage(svgSrc);
    auto firstCtx = pattern->altErrorCtx_;
    ASSERT_NE(firstCtx, nullptr);
    EXPECT_EQ(firstCtx->GetSourceInfo(), svgSrc);
    pattern->LoadAltErrorImage(svgSrc);
    EXPECT_NE(pattern->altErrorCtx_, firstCtx);

    pattern->altErrorCtx_ = savedAltError;
    layoutProp->ResetAltError();
}

/**
 * @tc.name: AltErrorChainBattery002
 * @tc.desc: The alt-error data-ready task returns on an inactive host and
 *  reaches MakeCanvasImageIfNeed on an active host with content.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, AltErrorChainBattery002, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProp = pattern->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    auto savedAltError = pattern->altErrorCtx_;
    ImageSourceInfo svgSrc(C6R2_ERR_SVG);

    pattern->LoadAltErrorImage(svgSrc);
    ASSERT_NE(pattern->altErrorCtx_, nullptr);

    auto task = pattern->CreateDataReadyCallbackForAltError();
    ASSERT_TRUE(static_cast<bool>(task));
    layoutProp->UpdateAltError(svgSrc);
    auto geometryNode = frameNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentSize(SizeF(120.0f, 160.0f));
    auto savedActive = frameNode->IsActive();
    frameNode->SetActive(false);
    auto measureBefore = frameNode->GetLayoutProperty()->GetPropertyChangeFlag();
    ASSERT_NE(pattern->altErrorCtx_, nullptr);
    auto dstBeforeInactive = pattern->altErrorCtx_->GetDstSize();
    task(svgSrc);
    EXPECT_EQ(frameNode->GetLayoutProperty()->GetPropertyChangeFlag(), measureBefore);
    EXPECT_EQ(pattern->altErrorCtx_->GetDstSize(), dstBeforeInactive);
    frameNode->SetActive(savedActive);

    auto altErrorCtx = pattern->altErrorCtx_;
    ASSERT_NE(altErrorCtx, nullptr);
    auto dstSizeBefore = altErrorCtx->GetDstSize();
    frameNode->SetActive(true);
    task(svgSrc);
    EXPECT_NE(altErrorCtx->GetDstSize(), dstSizeBefore);
    EXPECT_FLOAT_EQ(altErrorCtx->GetDstSize().Width(), 120.0f);

    pattern->altErrorCtx_ = savedAltError;
    layoutProp->ResetAltError();
}

/**
 * @tc.name: NodePaintAltErrorShortCircuitBattery001
 * @tc.desc: CreateNodePaintMethod with no main image short-circuits the alt-error
 *  chain on the destination rect and on the source rect; neither side installs
 *  the draw-complete callback on the alt-error image.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, NodePaintAltErrorShortCircuitBattery001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    frameNode->MarkModifyDone();
    auto savedImage = pattern->image_;
    auto savedAltErrorImage = pattern->altErrorImage_;
    auto savedAltErrorDst = std::move(pattern->altErrorDstRect_);
    auto savedAltErrorSrc = std::move(pattern->altErrorSrcRect_);
    auto altErrorImage = AceType::MakeRefPtr<C6r2CanvasImage>();

    {
        RefMemberScope<CanvasImage> imageScope(pattern, &ImagePattern::image_, nullptr);
        RefMemberScope<CanvasImage> altErrorImageScope(pattern, &ImagePattern::altErrorImage_, altErrorImage);
        pattern->altErrorDstRect_ = nullptr;
        pattern->altErrorSrcRect_ = std::make_unique<RectF>(0.0f, 0.0f, 10.0f, 10.0f);
        pattern->CreateNodePaintMethod();
        EXPECT_EQ(altErrorImage->drawCompleteCallback_, nullptr);
    }

    {
        RefMemberScope<CanvasImage> imageScope(pattern, &ImagePattern::image_, nullptr);
        RefMemberScope<CanvasImage> altErrorImageScope(pattern, &ImagePattern::altErrorImage_, altErrorImage);
        pattern->altErrorDstRect_ = std::make_unique<RectF>(0.0f, 0.0f, 20.0f, 20.0f);
        pattern->altErrorSrcRect_ = nullptr;
        altErrorImage->drawCompleteCallback_ = nullptr;
        pattern->CreateNodePaintMethod();
        EXPECT_EQ(altErrorImage->drawCompleteCallback_, nullptr);
    }

    pattern->image_ = savedImage;
    pattern->altErrorImage_ = savedAltErrorImage;
    pattern->altErrorDstRect_ = std::move(savedAltErrorDst);
    pattern->altErrorSrcRect_ = std::move(savedAltErrorSrc);
}

/**
 * @tc.name: NodePaintAltErrorShortCircuitBattery002
 * @tc.desc: CreateNodePaintMethod with both operands present runs the body and
 *  installs the draw-complete callback on the alt-error image.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, NodePaintAltErrorShortCircuitBattery002, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    frameNode->MarkModifyDone();
    auto savedImage = pattern->image_;
    auto savedAltErrorImage = pattern->altErrorImage_;
    auto savedAltErrorDst = std::move(pattern->altErrorDstRect_);
    auto savedAltErrorSrc = std::move(pattern->altErrorSrcRect_);
    auto altErrorImage = AceType::MakeRefPtr<C6r2CanvasImage>();

    {
        RefMemberScope<CanvasImage> imageScope(pattern, &ImagePattern::image_, nullptr);
        RefMemberScope<CanvasImage> altErrorImageScope(pattern, &ImagePattern::altErrorImage_, altErrorImage);
        pattern->altErrorDstRect_ = std::make_unique<RectF>(0.0f, 0.0f, 20.0f, 20.0f);
        pattern->altErrorSrcRect_ = std::make_unique<RectF>(0.0f, 0.0f, 10.0f, 10.0f);
        altErrorImage->drawCompleteCallback_ = nullptr;
        pattern->CreateNodePaintMethod();
        EXPECT_NE(altErrorImage->drawCompleteCallback_, nullptr);
    }

    pattern->image_ = savedImage;
    pattern->altErrorImage_ = savedAltErrorImage;
    pattern->altErrorDstRect_ = std::move(savedAltErrorDst);
    pattern->altErrorSrcRect_ = std::move(savedAltErrorSrc);
}

/**
 * @tc.name: PixelMapMemoryNamePixmapSide001
 * @tc.desc: SetPixelMapMemoryName with a pixel-map backed source skips the
 *  memory-name write, while a url source on the same node writes it.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, PixelMapMemoryNamePixmapSide001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    frameNode->MarkModifyDone();
    auto layoutProp = pattern->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    auto savedCtx = pattern->loadingCtx_;
    auto savedNameFlag = pattern->hasSetPixelMapMemoryName_;
    auto pixelMap = AceType::MakeRefPtr<::testing::NiceMock<MockPixelMap>>();

    {
        frameNode->UpdateInspectorId("");
        layoutProp->UpdateImageSourceInfo(ImageSourceInfo(pixelMap));
        EXPECT_CALL(*pixelMap, SetMemoryName(::testing::_)).Times(0);
        RefPtr<PixelMap> pmForCall = pixelMap;
        pattern->SetPixelMapMemoryName(pmForCall);
        testing::Mock::VerifyAndClearExpectations(AceType::RawPtr(pixelMap));
    }
    {
        auto urlMap = AceType::MakeRefPtr<::testing::NiceMock<MockPixelMap>>();
        layoutProp->UpdateImageSourceInfo(ImageSourceInfo(C6R2_PIXMAP_SRC));
        EXPECT_CALL(*urlMap, SetMemoryName(::testing::_)).Times(1);
        RefPtr<PixelMap> urlForCall = urlMap;
        pattern->SetPixelMapMemoryName(urlForCall);
        testing::Mock::VerifyAndClearExpectations(AceType::RawPtr(urlMap));
    }

    pattern->loadingCtx_ = savedCtx;
    pattern->hasSetPixelMapMemoryName_ = savedNameFlag;
}

/**
 * @tc.name: HandleCopyPixmapSide001
 * @tc.desc: HandleCopy with a canvas image carrying a pixel map routes the copy
 *  through SetPixelMapData; without a pixel map it falls back to the source url.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, HandleCopyPixmapSide001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    frameNode->MarkModifyDone();
    auto savedImage = pattern->image_;
    auto savedClipboard = pattern->clipboard_;

    auto canvas = AceType::MakeRefPtr<C6r2CanvasImage>();
    canvas->pixelMap_ = AceType::MakeRefPtr<::testing::NiceMock<MockPixelMap>>();
    pattern->image_ = canvas;
    pattern->HandleCopy();
    auto clipboard = AceType::DynamicCast<MockClipBoard>(pattern->clipboard_);
    ASSERT_NE(clipboard, nullptr);
    {
        EXPECT_CALL(*clipboard, SetPixelMapData(::testing::_, ::testing::_)).Times(1);
        pattern->HandleCopy();
        testing::Mock::VerifyAndClearExpectations(AceType::RawPtr(clipboard));
    }
    auto emptyCanvas = AceType::MakeRefPtr<C6r2CanvasImage>();
    pattern->image_ = emptyCanvas;
    {
        EXPECT_CALL(*clipboard, SetPixelMapData(::testing::_, ::testing::_)).Times(0);
        pattern->HandleCopy();
        testing::Mock::VerifyAndClearExpectations(AceType::RawPtr(clipboard));
    }
    EXPECT_EQ(emptyCanvas->getPixelMapCalls_, 1);

    pattern->image_ = savedImage;
    pattern->clipboard_ = savedClipboard;
}

/**
 * @tc.name: ResizableDecodeBattery001
 * @tc.desc: GetAutoResizeDefaultBeforeDecode reports false for a resizable source
 *  on the render-prop host and falls through to the system property on the
 *  null-renderProp side.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, ResizableDecodeBattery001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderProp = frameNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(renderProp, nullptr);
    auto geometryNode = frameNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentSize(SizeF(100.0f, 100.0f));
    frameNode->MarkModifyDone();
    ASSERT_NE(pattern->loadingCtx_, nullptr);
    auto savedCtx = pattern->loadingCtx_;
    auto savedAutoResizeDefault = pattern->autoResizeDefault_;

    {
        AutoResizePropScope propScope(true);
        renderProp->UpdateImageResizableLattice(AceType::MakeRefPtr<C6r2Lattice>());
        pattern->autoResizeDefault_ = false;
        EXPECT_FALSE(pattern->GetAutoResizeDefaultBeforeDecode());
        renderProp->ResetImageResizableLattice();
        EXPECT_TRUE(pattern->GetAutoResizeDefaultBeforeDecode());
        renderProp->UpdateImageResizableLattice(AceType::MakeRefPtr<C6r2Lattice>());
        auto bareNode = FrameNode::CreateFrameNode(V2::STACK_ETS_TAG, -1,
            AceType::MakeRefPtr<LinearLayoutPattern>(true));
        ASSERT_NE(bareNode, nullptr);
        ASSERT_EQ(bareNode->GetPaintProperty<ImageRenderProperty>(), nullptr);
        auto savedHost = pattern->frameNode_;
        pattern->frameNode_ = bareNode;
        EXPECT_TRUE(pattern->GetAutoResizeDefaultBeforeDecode());
        pattern->frameNode_ = savedHost;
        EXPECT_FALSE(pattern->GetAutoResizeDefaultBeforeDecode());
    }

    pattern->loadingCtx_ = savedCtx;
    pattern->autoResizeDefault_ = savedAutoResizeDefault;
    renderProp->ResetImageResizableLattice();
}

/**
 * @tc.name: ResizableDecodeBattery002
 * @tc.desc: StartDecoding evaluates the HDR operand on the render-prop host
 *  and short-circuits it on a host without an ImageRenderProperty.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, ResizableDecodeBattery002, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderProp = frameNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(renderProp, nullptr);
    auto geometryNode = frameNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentSize(SizeF(100.0f, 100.0f));
    frameNode->MarkModifyDone();
    ASSERT_NE(pattern->loadingCtx_, nullptr);
    auto savedCtx = pattern->loadingCtx_;

    {
        auto ctx = MakeC6r2Ctx(C6R2_SRC);
        RefMemberScope<ImageLoadingContext> ctxScope(pattern, &ImagePattern::loadingCtx_, ctx);
        EXPECT_FALSE(ctx->GetIsHdrDecoderNeed());
        renderProp->ResetImageResizableSlice();
        renderProp->UpdateImageResizableLattice(AceType::MakeRefPtr<C6r2Lattice>());
        renderProp->UpdateHdrBrightness(1.5f);
        pattern->StartDecoding(SizeF(100.0f, 100.0f));
        EXPECT_TRUE(ctx->GetIsHdrDecoderNeed());

        auto nullPropHost = FrameNode::CreateFrameNode(V2::STACK_ETS_TAG, -1,
            AceType::MakeRefPtr<C6r2LayoutOnlyImageHolder>(true));
        ASSERT_NE(nullPropHost, nullptr);
        auto nullHostGeometry = nullPropHost->GetGeometryNode();
        ASSERT_NE(nullHostGeometry, nullptr);
        nullHostGeometry->SetContentSize(SizeF(100.0f, 100.0f));
        ASSERT_NE(AceType::DynamicCast<ImageLayoutProperty>(nullPropHost->GetLayoutProperty()), nullptr);
        ASSERT_EQ(nullPropHost->GetPaintProperty<ImageRenderProperty>(), nullptr);
        ctx->SetIsHdrDecoderNeed(true);
        auto savedHost = pattern->frameNode_;
        pattern->frameNode_ = nullPropHost;
        pattern->StartDecoding(SizeF(100.0f, 100.0f));
        EXPECT_FALSE(ctx->GetIsHdrDecoderNeed());
        pattern->frameNode_ = savedHost;
        renderProp->ResetHdrBrightness();
    }

    pattern->loadingCtx_ = savedCtx;
    renderProp->ResetImageResizableLattice();
    renderProp->ResetHdrBrightness();
}

/**
 * @tc.name: PaintConfigSizedCtxBattery001
 * @tc.desc: SetImagePaintConfig applies the image fit once the context size is
 *  positive and the node has content.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, PaintConfigSizedCtxBattery001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    frameNode->MarkModifyDone();
    auto geometryNode = frameNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentSize(SizeF(100.0f, 100.0f));
    geometryNode->SetContentOffset(OffsetF(0.0f, 0.0f));
    ASSERT_NE(geometryNode->GetContent(), nullptr);
    ASSERT_NE(pattern->loadingCtx_, nullptr);
    auto savedCtx = pattern->loadingCtx_;
    auto savedJoinOrientation = pattern->joinOrientation_;

    {
        auto ctx = MakeC6r2Ctx(C6R2_SRC);
        ctx->src_.sourceWidth_ = Dimension(100.0);
        ctx->src_.sourceHeight_ = Dimension(100.0);
        pattern->joinOrientation_ = ImageRotateOrientation::LEFT;
        auto canvas = AceType::MakeRefPtr<C6r2CanvasImage>();
        pattern->SetImagePaintConfig(canvas, ctx);
        auto& config = canvas->GetPaintConfig();
        EXPECT_GT(config.dstRect_.Width(), 0.0f);
        EXPECT_GT(config.dstRect_.Height(), 0.0f);
        EXPECT_GT(config.srcRect_.Width(), 0.0f);
        EXPECT_GT(config.srcRect_.Height(), 0.0f);
    }

    pattern->loadingCtx_ = savedCtx;
    pattern->joinOrientation_ = savedJoinOrientation;
}

/**
 * @tc.name: PaintConfigSizedCtxBattery002
 * @tc.desc: SetImagePaintConfig returns at the layout-property guard for
 *  non-image hosts without content.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, PaintConfigSizedCtxBattery002, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    frameNode->MarkModifyDone();
    auto geometryNode = frameNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentSize(SizeF(100.0f, 100.0f));
    geometryNode->SetContentOffset(OffsetF(0.0f, 0.0f));
    ASSERT_NE(geometryNode->GetContent(), nullptr);
    ASSERT_NE(pattern->loadingCtx_, nullptr);
    auto savedCtx = pattern->loadingCtx_;
    auto savedJoinOrientation = pattern->joinOrientation_;

    {
        auto ctx = MakeC6r2Ctx(C6R2_SRC);
        ctx->src_.sourceWidth_ = Dimension(100.0);
        ctx->src_.sourceHeight_ = Dimension(100.0);
        auto bareNode = FrameNode::CreateFrameNode(
            V2::STACK_ETS_TAG, -1, AceType::MakeRefPtr<LinearLayoutPattern>(true));
        ASSERT_NE(bareNode, nullptr);
        auto bareGeometry = bareNode->GetGeometryNode();
        ASSERT_NE(bareGeometry, nullptr);
        EXPECT_EQ(bareGeometry->GetContent(), nullptr);
        auto canvas = AceType::MakeRefPtr<C6r2CanvasImage>();
        auto savedHost = pattern->frameNode_;
        pattern->frameNode_ = bareNode;
        pattern->SetImagePaintConfig(canvas, ctx);
        auto& config = canvas->GetPaintConfig();
        EXPECT_FLOAT_EQ(config.dstRect_.Width(), 0.0f);
        pattern->frameNode_ = savedHost;
    }

    pattern->loadingCtx_ = savedCtx;
    pattern->joinOrientation_ = savedJoinOrientation;
}

/**
 * @tc.name: PaintConfigSizedCtxBattery003
 * @tc.desc: SetImagePaintConfig skips the fit on a content-null host that passes
 *  the ImageLayoutProperty guard.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, PaintConfigSizedCtxBattery003, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    frameNode->MarkModifyDone();
    auto geometryNode = frameNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentSize(SizeF(100.0f, 100.0f));
    geometryNode->SetContentOffset(OffsetF(0.0f, 0.0f));
    ASSERT_NE(geometryNode->GetContent(), nullptr);
    ASSERT_NE(pattern->loadingCtx_, nullptr);
    auto savedCtx = pattern->loadingCtx_;
    auto savedJoinOrientation = pattern->joinOrientation_;

    {
        auto ctx = MakeC6r2Ctx(C6R2_SRC);
        ctx->src_.sourceWidth_ = Dimension(100.0);
        ctx->src_.sourceHeight_ = Dimension(100.0);
        auto noContentHost = FrameNode::CreateFrameNode(V2::STACK_ETS_TAG, -1,
            AceType::MakeRefPtr<C6r2LayoutOnlyImageHolder>(true));
        ASSERT_NE(noContentHost, nullptr);
        auto holderGeometry = noContentHost->GetGeometryNode();
        ASSERT_NE(holderGeometry, nullptr);
        EXPECT_EQ(holderGeometry->GetContent(), nullptr);
        EXPECT_FLOAT_EQ(holderGeometry->GetContentSize().Width(), 0.0f);
        auto canvas = AceType::MakeRefPtr<C6r2CanvasImage>();
        auto savedHost = pattern->frameNode_;
        pattern->frameNode_ = noContentHost;
        pattern->SetImagePaintConfig(canvas, ctx);
        pattern->frameNode_ = savedHost;
        auto& config = canvas->GetPaintConfig();
        EXPECT_FLOAT_EQ(config.srcRect_.Width(), 0.0f);
        EXPECT_FLOAT_EQ(config.srcRect_.Height(), 0.0f);
        EXPECT_FLOAT_EQ(config.dstRect_.Width(), 0.0f);
        EXPECT_FLOAT_EQ(config.dstRect_.Height(), 0.0f);
    }

    pattern->loadingCtx_ = savedCtx;
    pattern->joinOrientation_ = savedJoinOrientation;
}

/**
 * @tc.name: PaintConfigSizedCtxBattery004
 * @tc.desc: SetImagePaintConfig skips the fit when the context size is zero
 *  even with content present.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, PaintConfigSizedCtxBattery004, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    frameNode->MarkModifyDone();
    auto geometryNode = frameNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentSize(SizeF(100.0f, 100.0f));
    geometryNode->SetContentOffset(OffsetF(0.0f, 0.0f));
    ASSERT_NE(geometryNode->GetContent(), nullptr);
    ASSERT_NE(pattern->loadingCtx_, nullptr);
    auto savedCtx = pattern->loadingCtx_;
    auto savedJoinOrientation = pattern->joinOrientation_;

    {
        auto ctx = MakeC6r2Ctx(C6R2_SRC);
        ctx->src_.sourceWidth_ = Dimension(0.0);
        ctx->src_.sourceHeight_ = Dimension(0.0);
        auto canvas = AceType::MakeRefPtr<C6r2CanvasImage>();
        pattern->SetImagePaintConfig(canvas, ctx);
        auto& config = canvas->GetPaintConfig();
        EXPECT_FLOAT_EQ(config.srcRect_.Width(), 0.0f);
        EXPECT_FLOAT_EQ(config.dstRect_.Width(), 0.0f);
        EXPECT_FLOAT_EQ(config.dstRect_.Height(), 0.0f);
    }

    pattern->loadingCtx_ = savedCtx;
    pattern->joinOrientation_ = savedJoinOrientation;
}

/**
 * @tc.name: DragPixmapChainBattery001
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, DragPixmapChainBattery001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    frameNode->MarkModifyDone();
    ASSERT_NE(pattern->loadingCtx_, nullptr);
    auto savedCtx = pattern->loadingCtx_;
    auto savedImage = pattern->image_;
    auto* udmf = static_cast<MockUdmfClient*>(UdmfClient::GetInstance());
    ASSERT_NE(udmf, nullptr);

    auto ctx = MakeC6r2Ctx(C6R2_SRC);
    auto pixelMap = AceType::MakeRefPtr<::testing::NiceMock<MockPixelMap>>();
    ctx->src_ = ImageSourceInfo(pixelMap);
    ASSERT_TRUE(ctx->GetSourceInfo().IsPixmap());
    auto canvas = AceType::MakeRefPtr<C6r2CanvasImage>();
    canvas->pixelMap_ = pixelMap;
    RefMemberScope<ImageLoadingContext> ctxScope(pattern, &ImagePattern::loadingCtx_, ctx);
    RefMemberScope<CanvasImage> imageScope(pattern, &ImagePattern::image_, canvas);
    auto dragEvent = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    ASSERT_NE(dragEvent, nullptr);

    {
        EXPECT_CALL(*pixelMap, GetPixelsVec(::testing::_)).WillOnce(::testing::Return(false));
        EXPECT_CALL(*udmf, AddPixelMapRecord(::testing::_, ::testing::_, ::testing::_)).Times(0);
        EXPECT_CALL(*udmf, AddImageRecord(::testing::_, ::testing::_)).Times(0);
        pattern->UpdateDragEvent(dragEvent);
        testing::Mock::VerifyAndClearExpectations(udmf);
        testing::Mock::VerifyAndClearExpectations(AceType::RawPtr(pixelMap));
    }
    {
        EXPECT_CALL(*pixelMap, GetPixelsVec(::testing::_)).WillOnce(::testing::Return(true));
        EXPECT_CALL(*udmf, AddPixelMapRecord(::testing::_, ::testing::_, ::testing::_)).Times(1);
        EXPECT_CALL(*udmf, AddImageRecord(::testing::_, ::testing::_)).Times(0);
        pattern->UpdateDragEvent(dragEvent);
        testing::Mock::VerifyAndClearExpectations(udmf);
        testing::Mock::VerifyAndClearExpectations(AceType::RawPtr(pixelMap));
    }

    pattern->loadingCtx_ = savedCtx;
    pattern->image_ = savedImage;
}

/**
 * @tc.name: VisibleAreaChildBattery001
 * @tc.desc: TriggerVisibleAreaChangeForChild skips a child frame node without an
 *  event hub and invokes the callback of a child that has one.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, VisibleAreaChildBattery001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    int32_t calledCount = 0;
    double calledRatio = 0.0;

    auto bareChild = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, -1, AceType::MakeRefPtr<C6r2EventHublessHolder>(true));
    ASSERT_NE(bareChild, nullptr);
    ASSERT_EQ(bareChild->GetEventHub<EventHub>(), nullptr);
    frameNode->AddChild(bareChild);
    pattern->TriggerVisibleAreaChangeForChild(frameNode, true, 0.25);
    EXPECT_EQ(calledCount, 0);
    EXPECT_DOUBLE_EQ(calledRatio, 0.0);

    auto liveChild =
        FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, -1, AceType::MakeRefPtr<LinearLayoutPattern>(true));
    ASSERT_NE(liveChild, nullptr);
    auto childEventHub = liveChild->GetEventHub<EventHub>();
    ASSERT_NE(childEventHub, nullptr);
    childEventHub->GetVisibleAreaCallback(true).callback = [&calledCount, &calledRatio](bool, double ratio) {
        calledCount++;
        calledRatio = ratio;
    };
    frameNode->AddChild(liveChild);
    pattern->TriggerVisibleAreaChangeForChild(frameNode, true, 0.75);
    EXPECT_EQ(calledCount, 1);
    EXPECT_DOUBLE_EQ(calledRatio, 0.75);
}

/**
 * @tc.name: AllowVisibleAreaCheckBattery001
 * @tc.desc: AllowVisibleAreaCheck returns true for an overlay ancestor and false
 *  for a plain ancestor or no ancestor at all; a null-layoutProperty ancestor
 *  short-circuits the guard and the walk continues to the next ancestor.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, AllowVisibleAreaCheckBattery001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    EXPECT_FALSE(pattern->AllowVisibleAreaCheck());

    auto plainParent =
        FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, -1, AceType::MakeRefPtr<LinearLayoutPattern>(true));
    ASSERT_NE(plainParent, nullptr);
    auto plainLayout = plainParent->GetLayoutProperty();
    ASSERT_NE(plainLayout, nullptr);
    ASSERT_FALSE(plainLayout->IsOverlayNode());
    frameNode->SetParent(plainParent);
    EXPECT_FALSE(pattern->AllowVisibleAreaCheck());
    frameNode->SetParent(nullptr);

    auto overlayParent =
        FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, -1, AceType::MakeRefPtr<LinearLayoutPattern>(true));
    ASSERT_NE(overlayParent, nullptr);
    auto overlayLayout = overlayParent->GetLayoutProperty();
    ASSERT_NE(overlayLayout, nullptr);
    overlayLayout->SetIsOverlayNode(true);
    frameNode->SetParent(overlayParent);
    EXPECT_TRUE(pattern->AllowVisibleAreaCheck());
    frameNode->SetParent(nullptr);

    auto nullPropParent =
        FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, -1, AceType::MakeRefPtr<LinearLayoutPattern>(true));
    ASSERT_NE(nullPropParent, nullptr);
    nullPropParent->SetParent(overlayParent);
    frameNode->SetParent(nullPropParent);
    auto savedNullLayout = nullPropParent->layoutProperty_;
    nullPropParent->layoutProperty_ = nullptr;
    ASSERT_EQ(nullPropParent->GetLayoutProperty(), nullptr);
    EXPECT_TRUE(pattern->AllowVisibleAreaCheck());
    nullPropParent->layoutProperty_ = savedNullLayout;
    frameNode->SetParent(nullptr);
    nullPropParent->SetParent(nullptr);
}

/**
 * @tc.name: KeyEventInitRegistrationBattery001
 * @tc.desc: InitOnKeyEvent with an API target of 18 and no stored callback runs
 *  the registration, and a second call short-circuits on the existing callback.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, KeyEventInitRegistrationBattery001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto eventHub = frameNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    auto savedCallback = pattern->keyEventCallback_;
    pattern->keyEventCallback_ = nullptr;
    auto preFocusHub = eventHub->GetFocusHub();
    const bool hadHandler = preFocusHub && preFocusHub->FindContextMenuOnKeyEvent(OnKeyEventType::DEFAULT);

    {
        ContainerApiScope apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));
        ASSERT_FALSE(Container::LessThanAPITargetVersion(PlatformVersion::VERSION_FOURTEEN));
        ASSERT_FALSE(hadHandler);
        pattern->InitOnKeyEvent();
        auto focusHub = eventHub->GetFocusHub();
        ASSERT_NE(focusHub, nullptr);
        EXPECT_TRUE(focusHub->FindContextMenuOnKeyEvent(OnKeyEventType::DEFAULT));
        pattern->keyEventCallback_ = [](const KeyEvent&) -> bool { return true; };
        pattern->InitOnKeyEvent();
    }
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    EXPECT_NE(container->GetApiTargetVersion(), static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));
    pattern->keyEventCallback_ = savedCallback;
}

/**
 * @tc.name: AnimatedDrawableChainBattery001
 * @tc.desc: AnimatedDrawableControllAnimation with an animated drawable type
 *  evaluates the drawable operand and drives the registered update callback,
 *  while a base drawable type returns on the first operand.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, AnimatedDrawableChainBattery001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto savedType = pattern->imageType_;
    auto savedDrawable = pattern->drawable_;
    auto savedVisibility = pattern->previousVisibility_;
    const int32_t nodeId = frameNode->GetId();

    auto animated = AceType::MakeRefPtr<AnimatedDrawableDescriptor>();
    ASSERT_NE(animated, nullptr);
    auto animator = AceType::MakeRefPtr<ControlledAnimator>();
    ASSERT_NE(animator, nullptr);
    animated->animators_[nodeId] = animator;
    auto pixelMap = AceType::MakeRefPtr<::testing::NiceMock<MockPixelMap>>();
    animated->SetPixelMapList({pixelMap});
    int32_t flushCount = 0;
    animated->updateCallbacks_[nodeId] = [&flushCount](const RefPtr<PixelMap>&) { flushCount++; };
    animated->SetAutoPlay(false);

    pattern->imageType_ = ImageType::BASE;
    pattern->drawable_ = animated;
    pattern->previousVisibility_ = true;
    pattern->AnimatedDrawableControllAnimation(nodeId);
    EXPECT_EQ(flushCount, 0);

    pattern->imageType_ = ImageType::ANIMATED_DRAWABLE;
    pattern->AnimatedDrawableControllAnimation(nodeId);
    EXPECT_EQ(flushCount, 1);

    pattern->drawable_ = nullptr;
    pattern->AnimatedDrawableControllAnimation(nodeId);
    EXPECT_EQ(flushCount, 1);

    pattern->imageType_ = savedType;
    pattern->drawable_ = savedDrawable;
    pattern->previousVisibility_ = savedVisibility;
}

/**
 * @tc.name: ImageSizeForMeasureAltCtx001
 * @tc.desc: GetImageSizeForMeasure falls through to the alt-loading context when
 *  the main context is gone, and returns nothing when the alt chain is empty.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, ImageSizeForMeasureAltCtx001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    frameNode->MarkModifyDone();
    auto savedCtx = pattern->loadingCtx_;
    auto savedAltCtx = pattern->altLoadingCtx_;
    auto savedAltErrorCtx = pattern->altErrorCtx_;

    auto altCtx = MakeC6r2Ctx(C6R2_ALT);
    altCtx->src_.sourceWidth_ = Dimension(60.0);
    altCtx->src_.sourceHeight_ = Dimension(80.0);
    auto altErrorCtx = MakeC6r2Ctx(C6R2_ERR_PNG);
    altErrorCtx->src_.sourceWidth_ = Dimension(30.0);
    altErrorCtx->src_.sourceHeight_ = Dimension(40.0);

    ASSERT_TRUE(altCtx->GetImageSize().IsPositive());
    ASSERT_TRUE(altErrorCtx->GetImageSize().IsPositive());

    {
        LoadingCtxNullScope ctxScope(pattern);
        pattern->altErrorCtx_ = altErrorCtx;
        pattern->altLoadingCtx_ = altCtx;
        auto size = pattern->GetImageSizeForMeasure();
        ASSERT_TRUE(size.has_value());
        EXPECT_FLOAT_EQ(size.value().Width(), 30.0f);
        EXPECT_FLOAT_EQ(size.value().Height(), 40.0f);
    }
    {
        LoadingCtxNullScope ctxScope(pattern);
        pattern->altErrorCtx_ = nullptr;
        pattern->altLoadingCtx_ = altCtx;
        auto size = pattern->GetImageSizeForMeasure();
        ASSERT_TRUE(size.has_value());
        EXPECT_FLOAT_EQ(size.value().Width(), 60.0f);
        EXPECT_FLOAT_EQ(size.value().Height(), 80.0f);
    }

    pattern->loadingCtx_ = savedCtx;
    pattern->altLoadingCtx_ = savedAltCtx;
    pattern->altErrorCtx_ = savedAltErrorCtx;
}

/**
 * @tc.name: GoneVisibilityForceLayoutBattery001
 * @tc.desc: The needLayout conjunction evaluates its visibility operand for a
 *  pending layout flag, and GONE visibility routes the load to FinishMeasure in
 *  LoadImageDataIfNeed.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, GoneVisibilityForceLayoutBattery001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProp = pattern->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    auto savedCtx = pattern->loadingCtx_;
    auto savedReload = pattern->isImageReloadNeeded_;
    auto savedVisibility = layoutProp->GetVisibility();
    auto savedFlag = layoutProp->GetPropertyChangeFlag();

    {
        layoutProp->UpdatePropertyChangeFlag(PROPERTY_UPDATE_LAYOUT);
        layoutProp->UpdateVisibility(VisibleType::GONE);
        ASSERT_TRUE(frameNode->CheckNeedForceMeasureAndLayout());
        ASSERT_EQ(layoutProp->GetVisibility().value_or(VisibleType::VISIBLE), VisibleType::GONE);
        pattern->isImageReloadNeeded_ = true;
        pattern->LoadImageDataIfNeed();
        ASSERT_NE(pattern->loadingCtx_, nullptr);
        EXPECT_TRUE(pattern->loadingCtx_->measureFinish_);
    }
    {
        layoutProp->UpdatePropertyChangeFlag(PROPERTY_UPDATE_LAYOUT);
        layoutProp->UpdateVisibility(VisibleType::VISIBLE);
        pattern->isImageReloadNeeded_ = true;
        pattern->LoadImageDataIfNeed();
        ASSERT_NE(pattern->loadingCtx_, nullptr);
        EXPECT_FALSE(pattern->loadingCtx_->measureFinish_);
    }

    pattern->loadingCtx_ = savedCtx;
    pattern->isImageReloadNeeded_ = savedReload;
    if (savedVisibility.has_value()) {
        layoutProp->UpdateVisibility(savedVisibility.value());
    } else {
        layoutProp->ResetVisibility();
    }
    layoutProp->UpdatePropertyChangeFlag(savedFlag);
}

/**
 * @tc.name: GoneVisibilityForceLayoutBattery002
 * @tc.desc: GONE visibility routes the load to FinishMeasure in
 *  OnConfigurationUpdate.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, GoneVisibilityForceLayoutBattery002, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProp = pattern->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    auto savedCtx = pattern->loadingCtx_;
    auto savedReload = pattern->isImageReloadNeeded_;
    auto savedVisibility = layoutProp->GetVisibility();
    auto savedFlag = layoutProp->GetPropertyChangeFlag();

    {
        auto ctx = MakeC6r2Ctx(C6R2_SRC);
        RefMemberScope<ImageLoadingContext> ctxScope(pattern, &ImagePattern::loadingCtx_, ctx);
        layoutProp->UpdatePropertyChangeFlag(PROPERTY_UPDATE_LAYOUT);
        layoutProp->UpdateVisibility(VisibleType::GONE);
        ASSERT_TRUE(frameNode->CheckNeedForceMeasureAndLayout());
        pattern->OnConfigurationUpdate();
        ASSERT_NE(pattern->loadingCtx_, nullptr);
        EXPECT_TRUE(pattern->loadingCtx_->measureFinish_);
    }
    {
        auto ctx = MakeC6r2Ctx(C6R2_SRC);
        RefMemberScope<ImageLoadingContext> ctxScope(pattern, &ImagePattern::loadingCtx_, ctx);
        layoutProp->UpdatePropertyChangeFlag(PROPERTY_UPDATE_LAYOUT);
        layoutProp->UpdateVisibility(VisibleType::VISIBLE);
        ASSERT_TRUE(frameNode->CheckNeedForceMeasureAndLayout());
        pattern->OnConfigurationUpdate();
        ASSERT_NE(pattern->loadingCtx_, nullptr);
        EXPECT_FALSE(pattern->loadingCtx_->measureFinish_);
    }

    pattern->loadingCtx_ = savedCtx;
    pattern->isImageReloadNeeded_ = savedReload;
    if (savedVisibility.has_value()) {
        layoutProp->UpdateVisibility(savedVisibility.value());
    } else {
        layoutProp->ResetVisibility();
    }
    layoutProp->UpdatePropertyChangeFlag(savedFlag);
}

/**
 * @tc.name: ThemeScopeNoSourceSide001
 * @tc.desc: OnThemeScopeUpdate without an image source in the layout property
 *  returns false, while a node carrying a source returns true.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, ThemeScopeNoSourceSide001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProp = pattern->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    auto savedSrc = layoutProp->GetImageSourceInfo();
    auto savedInit = pattern->isFullyInitializedFromTheme_;
    auto savedCtx = pattern->loadingCtx_;

    {
        auto ctx = MakeC6r2Ctx(C6R2_SRC);
        RefMemberScope<ImageLoadingContext> ctxScope(pattern, &ImagePattern::loadingCtx_, ctx);
        layoutProp->ResetImageSourceInfo();
        ASSERT_FALSE(layoutProp->GetImageSourceInfo().has_value());
        pattern->isFullyInitializedFromTheme_ = true;
        EXPECT_FALSE(pattern->OnThemeScopeUpdate(1));
        EXPECT_EQ(pattern->loadingCtx_, ctx);
    }
    {
        auto ctx = MakeC6r2Ctx(C6R2_SRC);
        RefMemberScope<ImageLoadingContext> ctxScope(pattern, &ImagePattern::loadingCtx_, ctx);
        layoutProp->UpdateImageSourceInfo(ImageSourceInfo(C6R2_ALT));
        pattern->isFullyInitializedFromTheme_ = true;
        EXPECT_TRUE(pattern->OnThemeScopeUpdate(1));
        EXPECT_NE(pattern->loadingCtx_, ctx);
    }

    if (savedSrc.has_value()) {
        layoutProp->UpdateImageSourceInfo(savedSrc.value());
    } else {
        layoutProp->ResetImageSourceInfo();
    }
    pattern->isFullyInitializedFromTheme_ = savedInit;
    pattern->loadingCtx_ = savedCtx;
}

/**
 * @tc.name: DumpAdvanceSourceUrlBattery001
 * @tc.desc: DumpAdvanceSourceInfo writes no url entry for a file source with an
 *  empty src string and writes the url when the source string is present.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, DumpAdvanceSourceUrlBattery001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProp = pattern->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    auto savedSrc = layoutProp->GetImageSourceInfo();
    DumpLogScope dumpScope;

    {
        ImageSourceInfo emptyFileSrc("");
        emptyFileSrc.srcType_ = SrcType::FILE;
        ASSERT_TRUE(emptyFileSrc.GetSrc().empty());
        layoutProp->UpdateImageSourceInfo(emptyFileSrc);
        auto json = JsonUtil::Create();
        ASSERT_NE(json, nullptr);
        ParamConfig config;
        pattern->DumpAdvanceSourceInfo(json, config);
        EXPECT_EQ(json->GetString("url", "ABSENT"), "ABSENT");
    }
    {
        ImageSourceInfo fileSrc(C6R2_SRC);
        ASSERT_FALSE(fileSrc.GetSrc().empty());
        layoutProp->UpdateImageSourceInfo(fileSrc);
        auto json = JsonUtil::Create();
        ASSERT_NE(json, nullptr);
        ParamConfig config;
        pattern->DumpAdvanceSourceInfo(json, config);
        EXPECT_EQ(json->GetString("url", "ABSENT"), C6R2_SRC);
    }

    if (savedSrc.has_value()) {
        layoutProp->UpdateImageSourceInfo(savedSrc.value());
    } else {
        layoutProp->ResetImageSourceInfo();
    }
}

/**
 * @tc.name: ObscuredImageNoCtxSide001
 * @tc.desc: CreateObscuredImage builds the obscured image without a loading
 *  context and leaves its paint config unset; with a context the config is filled.
 * @tc.type: FUNC
 */
HWTEST_F(ImageC6r2CoverageTestNg, ObscuredImageNoCtxSide001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R2_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProp = pattern->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    LayoutConstraintF layoutConstraint;
    layoutConstraint.selfIdealSize = OptionalSizeF(10.0f, 10.0f);
    layoutProp->UpdateLayoutConstraint(layoutConstraint);
    ASSERT_TRUE(layoutProp->GetLayoutConstraint()->selfIdealSize.IsValid());
    std::vector<ObscuredReasons> reasons;
    reasons.emplace_back(ObscuredReasons::PLACEHOLDER);
    auto renderCtx = frameNode->GetRenderContext();
    ASSERT_NE(renderCtx, nullptr);
    renderCtx->UpdateObscured(reasons);
    auto savedCtx = pattern->loadingCtx_;
    auto savedObscured = pattern->obscuredImage_;

    {
        LoadingCtxNullScope ctxScope(pattern);
        pattern->obscuredImage_ = nullptr;
        pattern->CreateObscuredImage();
        ASSERT_NE(pattern->obscuredImage_, nullptr);
        EXPECT_EQ(pattern->obscuredImage_->paintConfig_, nullptr);
    }
    {
        auto ctx = MakeC6r2Ctx(C6R2_SRC);
        ctx->imageObj_ = MakeC6r2SizedObj(C6R2_SRC, 50.0, 50.0);
        RefMemberScope<ImageLoadingContext> ctxScope(pattern, &ImagePattern::loadingCtx_, ctx);
        pattern->obscuredImage_ = nullptr;
        pattern->CreateObscuredImage();
        ASSERT_NE(pattern->obscuredImage_, nullptr);
        EXPECT_NE(pattern->obscuredImage_->paintConfig_, nullptr);
    }

    pattern->loadingCtx_ = savedCtx;
    pattern->obscuredImage_ = savedObscured;
}
} // namespace OHOS::Ace::NG
