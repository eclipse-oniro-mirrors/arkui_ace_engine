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

#include "core/components_ng/pattern/image/image_render_property.h"

namespace OHOS::Ace::NG {
namespace {
const std::string C2R1_SRC = "file://data/test/c2r1.png";
const std::string C2R1_ALT = "file://data/test/c2r1_alt.png";

RefPtr<ImageLoadingContext> MakePlainCtx(const std::string& src)
{
    ImageSourceInfo sourceInfo(src);
    LoadNotifier loadNotifier(nullptr, nullptr, nullptr);
    return AceType::MakeRefPtr<ImageLoadingContext>(sourceInfo, std::move(loadNotifier));
}

class CountingPixelMapCanvas : public MockCanvasImage {
    DECLARE_ACE_TYPE(CountingPixelMapCanvas, MockCanvasImage);

public:
    RefPtr<PixelMap> GetPixelMap() const override
    {
        ++callCount_;
        return MockCanvasImage::GetPixelMap();
    }
    mutable int32_t callCount_ = 0;
};

class DelayExecutorScope {
public:
    explicit DelayExecutorScope(const RefPtr<MockTaskExecutor>& executor)
    {
        auto pipeline = MockPipelineContext::GetCurrent();
        saved_ = pipeline->GetTaskExecutor();
        pipeline->SetTaskExecutor(executor);
    }
    ~DelayExecutorScope()
    {
        MockPipelineContext::GetCurrent()->SetTaskExecutor(saved_);
    }

private:
    RefPtr<TaskExecutor> saved_;
};
} // namespace

class ImagePatternCoverageC2r1TestNg : public ImageBases {};

/**
 * @tc.name: SetDecodeCacheActiveSameValueEarlyReturn001
 * @tc.desc: SetDecodeCacheActive(true) on a node already active takes the equality
 *  early-return, no state change.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC2r1TestNg, SetDecodeCacheActiveSameValueEarlyReturn001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C2R1_SRC, C2R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    auto ctxBefore = pattern->loadingCtx_;
    pattern->SetDecodeCacheActive(true);
    EXPECT_TRUE(pattern->decodeCacheActive_);
    EXPECT_EQ(pattern->loadingCtx_, ctxBefore);
    EXPECT_FALSE(pattern->isRecycledImage_);
}

/**
 * @tc.name: SetDecodeCacheActiveDeactivateResetsAllCtx001
 * @tc.desc: Deactivating with loadingCtx_, altLoadingCtx_ and altErrorCtx_ all set resets
 *  each context and recycles image data.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC2r1TestNg, SetDecodeCacheActiveDeactivateResetsAllCtx001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C2R1_SRC, C2R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    frameNode->GetGeometryNode()->SetContentSize(SizeF(100.0f, 100.0f));
    pattern->loadingCtx_ = MakePlainCtx(C2R1_SRC);
    pattern->altLoadingCtx_ = MakePlainCtx(C2R1_ALT);
    pattern->altErrorCtx_ = MakePlainCtx(C2R1_ALT);
    pattern->SetDecodeCacheActive(false);
    EXPECT_FALSE(pattern->decodeCacheActive_);
    EXPECT_EQ(pattern->loadingCtx_, nullptr);
    EXPECT_EQ(pattern->altLoadingCtx_, nullptr);
    EXPECT_EQ(pattern->altErrorCtx_, nullptr);
    EXPECT_TRUE(pattern->isRecycledImage_);
}

/**
 * @tc.name: SetDecodeCacheActiveDeactivateWithoutCtx001
 * @tc.desc: Deactivating with all three contexts null takes every null side and still
 *  recycles without crashing.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC2r1TestNg, SetDecodeCacheActiveDeactivateWithoutCtx001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C2R1_SRC, C2R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    pattern->loadingCtx_ = nullptr;
    pattern->altLoadingCtx_ = nullptr;
    pattern->altErrorCtx_ = nullptr;
    pattern->image_ = nullptr;
    pattern->SetDecodeCacheActive(false);
    EXPECT_FALSE(pattern->decodeCacheActive_);
    EXPECT_TRUE(pattern->isRecycledImage_);
    EXPECT_EQ(pattern->loadingCtx_, nullptr);
}

/**
 * @tc.name: SetDecodeCacheActiveReactivateReloadsPendingCtx001
 * @tc.desc: Reactivating with loadingCtx_ set and image_ null marks the reload flag and
 *  LoadImageDataIfNeed reloads, replacing the stale context.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC2r1TestNg, SetDecodeCacheActiveReactivateReloadsPendingCtx001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C2R1_SRC, C2R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    frameNode->GetGeometryNode()->SetContentSize(SizeF(100.0f, 100.0f));
    pattern->SetDecodeCacheActive(false);
    EXPECT_EQ(pattern->loadingCtx_, nullptr);
    auto plainCtx = MakePlainCtx(C2R1_SRC);
    pattern->loadingCtx_ = plainCtx;
    pattern->image_ = nullptr;
    pattern->SetDecodeCacheActive(true);
    EXPECT_TRUE(pattern->decodeCacheActive_);
    EXPECT_FALSE(pattern->isRecycledImage_);
    EXPECT_NE(pattern->loadingCtx_, nullptr);
    EXPECT_NE(pattern->loadingCtx_, plainCtx);
    EXPECT_FALSE(pattern->isImageReloadNeeded_);
}

/**
 * @tc.name: SetDecodeCacheActiveReactivateWithoutCtx001
 * @tc.desc: Reactivating with loadingCtx_ null takes the left false side of the reload
 *  guard and LoadImageDataIfNeed creates a fresh context.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC2r1TestNg, SetDecodeCacheActiveReactivateWithoutCtx001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C2R1_SRC, C2R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    frameNode->GetGeometryNode()->SetContentSize(SizeF(100.0f, 100.0f));
    pattern->SetDecodeCacheActive(false);
    EXPECT_EQ(pattern->loadingCtx_, nullptr);
    pattern->SetDecodeCacheActive(true);
    EXPECT_NE(pattern->loadingCtx_, nullptr);
    EXPECT_FALSE(pattern->isImageReloadNeeded_);
}

/**
 * @tc.name: SetDecodeCacheActiveReactivateImageKept001
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC2r1TestNg, SetDecodeCacheActiveReactivateImageKept001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C2R1_SRC, C2R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    auto layoutProperty = pattern->GetLayoutProperty<ImageLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!layoutProperty) {
        return;
    }
    pattern->SetDecodeCacheActive(false);
    auto src = layoutProperty->GetImageSourceInfo().value_or(ImageSourceInfo(""));
    LoadNotifier loadNotifier(nullptr, nullptr, nullptr);
    auto keptCtx = AceType::MakeRefPtr<ImageLoadingContext>(src, std::move(loadNotifier));
    pattern->loadingCtx_ = keptCtx;
    auto canvas = AceType::MakeRefPtr<MockCanvasImage>();
    pattern->image_ = canvas;
    pattern->SetDecodeCacheActive(true);
    EXPECT_EQ(pattern->loadingCtx_, keptCtx);
    EXPECT_NE(pattern->loadingCtx_, nullptr);
    EXPECT_EQ(pattern->image_, canvas);
    EXPECT_FALSE(pattern->isRecycledImage_);
    EXPECT_FALSE(pattern->isImageReloadNeeded_);
}

/**
 * @tc.name: OnImageLoadSuccessDecodeCacheInactiveDiscards001
 * @tc.desc: OnImageLoadSuccess with decodeCacheActive_ false returns before consuming
 *  the loading context; the ctx carries a movable canvas, so image_ staying null and
 *  the canvas staying in the ctx discriminate the discard from the taken path.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC2r1TestNg, OnImageLoadSuccessDecodeCacheInactiveDiscards001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C2R1_SRC, C2R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    auto plainCtx = MakePlainCtx(C2R1_SRC);
    plainCtx->canvasImage_ = AceType::MakeRefPtr<MockCanvasImage>();
    pattern->loadingCtx_ = plainCtx;
    pattern->decodeCacheActive_ = false;
    pattern->OnImageLoadSuccess();
    EXPECT_EQ(pattern->image_, nullptr);
    EXPECT_NE(plainCtx->canvasImage_, nullptr);
    EXPECT_EQ(pattern->loadingCtx_, plainCtx);
}

/**
 * @tc.name: ReportImageSuccessInfoSrcPixelMapCombos001
 * @tc.desc: ReportImageSuccessInfo on an explicit-id host walks the srcType/pixelMap
 *  operand grid: NETWORK short-circuits before GetPixelMap, non-NETWORK with pixelmap
 *  passes, non-NETWORK without pixelmap returns.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC2r1TestNg, ReportImageSuccessInfoSrcPixelMapCombos001, TestSize.Level1)
{
    RefPtr<PixelMap> pixMap = nullptr;
    auto frameNode = ImageModelNG::CreateFrameNode(90001, C2R1_SRC, pixMap, BUNDLE_NAME, MODULE_NAME);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    auto image = AceType::MakeRefPtr<CountingPixelMapCanvas>();
    pattern->image_ = image;

    pattern->imageDfxConfig_.srcType_ = static_cast<int32_t>(SrcType::NETWORK);
    image->needPixelMap = false;
    pattern->ReportImageSuccessInfo(frameNode);
    EXPECT_EQ(image->callCount_, 0);

    pattern->imageDfxConfig_.srcType_ = static_cast<int32_t>(SrcType::FILE);
    image->needPixelMap = true;
    pattern->ReportImageSuccessInfo(frameNode);
    EXPECT_EQ(image->callCount_, 1);

    image->needPixelMap = false;
    pattern->ReportImageSuccessInfo(frameNode);
    EXPECT_EQ(image->callCount_, 2);
    EXPECT_NE(pattern->image_, nullptr);
}

/**
 * @tc.name: ReportImageSuccessInfoAnimationReturns001
 * @tc.desc: ReportImageSuccessInfo with an animated image type returns at the id or
 *  animation guard before the pixelmap condition is evaluated.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC2r1TestNg, ReportImageSuccessInfoAnimationReturns001, TestSize.Level1)
{
    RefPtr<PixelMap> pixMap = nullptr;
    auto frameNode = ImageModelNG::CreateFrameNode(90002, C2R1_SRC, pixMap, BUNDLE_NAME, MODULE_NAME);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    pattern->SetImageType(ImageType::ANIMATED_DRAWABLE);
    auto image = AceType::MakeRefPtr<CountingPixelMapCanvas>();
    image->needPixelMap = true;
    pattern->image_ = image;
    pattern->ReportImageSuccessInfo(frameNode);
    EXPECT_TRUE(pattern->GetIsAnimation());
    EXPECT_EQ(image->callCount_, 0);
}

/**
 * @tc.name: OnNavDestinationHiddenChangeShownReloadsRecycled001
 * @tc.desc: Nav destination shown with isRecycledImage_ true cancels the pending task
 *  and reloads image data.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC2r1TestNg, OnNavDestinationHiddenChangeShownReloadsRecycled001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C2R1_SRC, C2R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    pattern->loadingCtx_ = nullptr;
    pattern->isRecycledImage_ = true;
    pattern->OnNavDestinationHiddenChange(true);
    EXPECT_NE(pattern->loadingCtx_, nullptr);
}

/**
 * @tc.name: OnNavDestinationHiddenChangeShownNoReloadWhenNotRecycled001
 * @tc.desc: Nav destination shown with isRecycledImage_ false skips the reload path;
 *  no loading context is created.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC2r1TestNg, OnNavDestinationHiddenChangeShownNoReloadWhenNotRecycled001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C2R1_SRC, C2R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    pattern->loadingCtx_ = nullptr;
    pattern->isRecycledImage_ = false;
    pattern->OnNavDestinationHiddenChange(true);
    EXPECT_EQ(pattern->loadingCtx_, nullptr);
}

/**
 * @tc.name: OnNavDestinationHiddenChangeHiddenPostsTask001
 * @tc.desc: Nav destination hidden with isRecycledImage_ false posts the delayed
 *  recycle task; under the delay executor the callback stays pending.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC2r1TestNg, OnNavDestinationHiddenChangeHiddenPostsTask001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C2R1_SRC, C2R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    pattern->isRecycledImage_ = false;
    DelayExecutorScope scope(AceType::MakeRefPtr<MockTaskExecutor>(true));
    pattern->OnNavDestinationHiddenChange(false);
    EXPECT_NE(pattern->navDestRecycleCallback_, nullptr);
}

/**
 * @tc.name: OnNavDestinationHiddenChangeHiddenSkipWhenRecycled001
 * @tc.desc: Nav destination hidden with isRecycledImage_ true returns early without
 *  posting a recycle task; the delay executor keeps a spurious post observable as a
 *  pending non-null callback instead of an inline-executed reset.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC2r1TestNg, OnNavDestinationHiddenChangeHiddenSkipWhenRecycled001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C2R1_SRC, C2R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    pattern->isRecycledImage_ = true;
    pattern->navDestRecycleCallback_.reset();
    DelayExecutorScope scope(AceType::MakeRefPtr<MockTaskExecutor>(true));
    pattern->OnNavDestinationHiddenChange(false);
    EXPECT_EQ(pattern->navDestRecycleCallback_, nullptr);
}

/**
 * @tc.name: CancelNavDestRecycleTaskPending001
 * @tc.desc: Cancelling with a pending recycle callback takes the true side and clears
 *  the callback.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC2r1TestNg, CancelNavDestRecycleTaskPending001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C2R1_SRC, C2R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    pattern->isRecycledImage_ = false;
    {
        DelayExecutorScope scope(AceType::MakeRefPtr<MockTaskExecutor>(true));
        pattern->OnNavDestinationHiddenChange(false);
        EXPECT_NE(pattern->navDestRecycleCallback_, nullptr);
        pattern->CancelNavDestRecycleTask();
        EXPECT_EQ(pattern->navDestRecycleCallback_, nullptr);
    }
}

/**
 * @tc.name: ExecuteNavDestRecycleSkipsUnregistered001
 * @tc.desc: ExecuteNavDestRecycle on a node without nav-destination registration hits
 *  the memory-manager skip side and keeps image data intact.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC2r1TestNg, ExecuteNavDestRecycleSkipsUnregistered001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C2R1_SRC, C2R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    EXPECT_NE(pattern->loadingCtx_, nullptr);
    pattern->ExecuteNavDestRecycle();
    EXPECT_FALSE(pattern->isRecycledImage_);
    EXPECT_NE(pattern->loadingCtx_, nullptr);
    EXPECT_EQ(pattern->navDestRecycleCallback_, nullptr);
}

/**
 * @tc.name: GetAutoResizeDefaultBeforeDecodeFlagTrue001
 * @tc.desc: GetAutoResizeDefaultBeforeDecode returns true directly when the cached
 *  autoResize default flag is set.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC2r1TestNg, GetAutoResizeDefaultBeforeDecodeFlagTrue001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C2R1_SRC, C2R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    EXPECT_TRUE(pattern->GetAutoResizeDefaultBeforeDecode());
}

/**
 * @tc.name: GetAutoResizeDefaultBeforeDecodeResizable001
 * @tc.desc: With the flag cleared, a resizable slice on the render property makes
 *  GetAutoResizeDefaultBeforeDecode return false.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC2r1TestNg, GetAutoResizeDefaultBeforeDecodeResizable001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C2R1_SRC, C2R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    auto renderProp = frameNode->GetPaintProperty<ImageRenderProperty>();
    EXPECT_NE(renderProp, nullptr);
    if (!renderProp) {
        return;
    }
    pattern->autoResizeDefault_ = false;
    ImageResizableSlice slice;
    slice.SetResizableLeft(Dimension(10.0));
    renderProp->UpdateImageResizableSlice(slice);
    EXPECT_TRUE(renderProp->HasImageResizableSlice());
    EXPECT_FALSE(pattern->GetAutoResizeDefaultBeforeDecode());
}

/**
 * @tc.name: GetAutoResizeDefaultBeforeDecodeNoResizable001
 * @tc.desc: With the flag cleared and no resizable data the lattice operand is
 *  evaluated and the system property decides the result.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC2r1TestNg, GetAutoResizeDefaultBeforeDecodeNoResizable001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C2R1_SRC, C2R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    auto renderProp = frameNode->GetPaintProperty<ImageRenderProperty>();
    EXPECT_NE(renderProp, nullptr);
    if (!renderProp) {
        return;
    }
    pattern->autoResizeDefault_ = false;
    EXPECT_FALSE(renderProp->HasImageResizableSlice());
    auto expected = SystemProperties::GetImageAutoResizeEnabled();
    EXPECT_EQ(pattern->GetAutoResizeDefaultBeforeDecode(), expected);
}
} // namespace OHOS::Ace::NG
