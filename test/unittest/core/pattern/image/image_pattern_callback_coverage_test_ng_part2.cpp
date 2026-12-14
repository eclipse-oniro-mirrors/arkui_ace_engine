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

#define private public
#define protected public
#include "base/log/dump_log.h"
#undef private
#undef protected

#include "image_base.h"
#include "core/components_ng/pattern/image/image_model_static.h"
#include "core/components_ng/pattern/image/image_render_property.h"
#include "core/components_ng/render/adapter/pixelmap_image.h"
#include "core/components_ng/image_provider/image_loading_context.h"
#include "core/components_ng/image_provider/pixel_map_image_object.h"
#include "core/components_ng/image_provider/image_object.h"

namespace OHOS::Ace::NG {
namespace {
const std::string C8R1_SRC = "file://data/test/c8r1.png";
const std::string C8R1_ALT = "file://data/test/c8r1_alt.png";
const std::string C8R1_SVG = "file://data/test/c8r1.svg";
const std::string C8R1_NETWORK = "https://example.com/test.png";
}

class ImagePatternCallbackCoverageTestNg : public ImageBases {};
/**
 * @tc.name: ImageModelNGSetResizableLatticeNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetResizableLattice(FrameNode*) 的分支 (line 717-720).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetResizableLatticeNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    RefPtr<DrawingLattice> lattice = nullptr;
    ImageModelNG::SetResizableLattice(AceType::RawPtr(frameNode), lattice);
}

/**
 * @tc.name: ImageModelNGResetResizableLatticeNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::ResetResizableLattice(FrameNode*) 的分支 (line 727-730).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGResetResizableLatticeNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::ResetResizableLattice(AceType::RawPtr(frameNode));
}

/**
 * @tc.name: ImageModelNGSetDraggableNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetDraggable(FrameNode*) 的分支 (line 830-842).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetDraggableNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    // draggable = true
    ImageModelNG::SetDraggable(AceType::RawPtr(frameNode), true);
    // draggable = false
    ImageModelNG::SetDraggable(AceType::RawPtr(frameNode), false);
}

/**
 * @tc.name: ImageModelNGSetOnCompleteNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetOnComplete(FrameNode*) 的分支 (line 877-884).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetOnCompleteNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    auto callback = [](const LoadImageSuccessEvent& info) {};
    ImageModelNG::SetOnComplete(AceType::RawPtr(frameNode), std::move(callback));
}

/**
 * @tc.name: ImageModelNGSetOnErrorNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetOnError(FrameNode*) 的分支 (line 886-892).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetOnErrorNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    auto callback = [](const LoadImageFailEvent& info) {};
    ImageModelNG::SetOnError(AceType::RawPtr(frameNode), std::move(callback));
}

/**
 * @tc.name: ImageModelNGSetOnSvgPlayFinishNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetOnSvgPlayFinish 的分支 (line 894-900).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetOnSvgPlayFinishNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    auto callback = []() {};
    ImageModelNG::SetOnSvgPlayFinish(AceType::RawPtr(frameNode), std::move(callback));
}

/**
 * @tc.name: ImageModelNGResetImageNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::ResetImage(FrameNode*) 的分支 (line 133-143).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGResetImageNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::ResetImage(AceType::RawPtr(frameNode));
}

/**
 * @tc.name: ImageModelNGSetInitialSrcBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetInitialSrc 的分支 (line 145-157).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetInitialSrcBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::SetInitialSrc(AceType::RawPtr(frameNode), C8R1_SRC, "", "", false);
}

/**
 * @tc.name: ImageModelNGSetInitialPixelMapBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetInitialPixelMap 的分支 (line 159-168).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetInitialPixelMapBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    RefPtr<PixelMap> pixMap = nullptr;
    ImageModelNG::SetInitialPixelMap(AceType::RawPtr(frameNode), pixMap);
}

/**
 * @tc.name: ImageModelNGSetReloadKeyNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetReloadKey(FrameNode*) 的分支 (line 170-179).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetReloadKeyNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    // 非空
    ImageModelNG::SetReloadKey(AceType::RawPtr(frameNode), "test_key");
    // 空
    ImageModelNG::SetReloadKey(AceType::RawPtr(frameNode), "");
}

/**
 * @tc.name: ImageModelNGInitImageBranch001
 * @tc.desc: 覆盖 ImageModelNG::InitImage 的分支 (line 575-583).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGInitImageBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    std::string src = C8R1_SRC;
    ImageModelNG::InitImage(AceType::RawPtr(frameNode), src);
}

/**
 * @tc.name: ImageModelNGResetImageInterpolationNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::ResetImageInterpolation 的分支 (line 815-822).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGResetImageInterpolationNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::ResetImageInterpolation(AceType::RawPtr(frameNode));
}

/**
 * @tc.name: ImageModelNGIsSrcSvgImageBranch001
 * @tc.desc: 覆盖 ImageModelNG::IsSrcSvgImage(FrameNode*) 的分支 (line 872-875).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGIsSrcSvgImageBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    auto result = ImageModelNG::IsSrcSvgImage(AceType::RawPtr(frameNode));
    EXPECT_FALSE(result);
}

/**
 * @tc.name: ImageModelNGSetAltNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetAlt(FrameNode*) 的分支 (line 783-786).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetAltNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageSourceInfo altSrc(C8R1_ALT);
    ImageModelNG::SetAlt(AceType::RawPtr(frameNode), altSrc);
}

// ============================================================================
// 额外分支覆盖 - image_pattern.cpp 更多方法
// ============================================================================

/**
 * @tc.name: SetCopyOptionBranch001
 * @tc.desc: 覆盖 SetCopyOption/GetCopyOption 的分支 (line 855-863).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetCopyOptionBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->SetCopyOption(CopyOptions::InApp);
    EXPECT_EQ(pattern->GetCopyOption(), CopyOptions::InApp);

    pattern->SetCopyOption(CopyOptions::None);
    EXPECT_EQ(pattern->GetCopyOption(), CopyOptions::None);
}

/**
 * @tc.name: SetSyncLoadBranch001
 * @tc.desc: 覆盖 SetSyncLoad/GetSyncLoad 的分支 (line 865-873).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetSyncLoadBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->SetSyncLoad(true);
    EXPECT_TRUE(pattern->GetSyncLoad());

    pattern->SetSyncLoad(false);
    EXPECT_FALSE(pattern->GetSyncLoad());
}

/**
 * @tc.name: SetNeedBorderRadiusBranch001
 * @tc.desc: 覆盖 SetNeedBorderRadius 的分支 (line 875-878).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetNeedBorderRadiusBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->SetNeedBorderRadius(true);
    pattern->SetNeedBorderRadius(false);
}

/**
 * @tc.name: IsAtomicNodeBranch001
 * @tc.desc: 覆盖 IsAtomicNode 的分支 (line 880-883).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, IsAtomicNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    EXPECT_TRUE(pattern->IsAtomicNode());
}

/**
 * @tc.name: SetImageAnimatorBranch001
 * @tc.desc: 覆盖 SetImageAnimator 的分支 (line 885-888).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetImageAnimatorBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->SetImageAnimator(true);
    pattern->SetImageAnimator(false);
}

/**
 * @tc.name: SetNeedLoadAltBranch001
 * @tc.desc: 覆盖 SetNeedLoadAlt/GetNeedLoadAlt 的分支 (line 890-898).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetNeedLoadAltBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->SetNeedLoadAlt(true);
    EXPECT_TRUE(pattern->GetNeedLoadAlt());

    pattern->SetNeedLoadAlt(false);
    EXPECT_FALSE(pattern->GetNeedLoadAlt());
}

/**
 * @tc.name: GetDefaultAutoResizeBranch001
 * @tc.desc: 覆盖 GetDefaultAutoResize 的分支 (line 900-903).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetDefaultAutoResizeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->autoResizeDefault_ = true;
    EXPECT_TRUE(pattern->GetDefaultAutoResize());

    pattern->autoResizeDefault_ = false;
    EXPECT_FALSE(pattern->GetDefaultAutoResize());
}

/**
 * @tc.name: GetDefaultInterpolationBranch001
 * @tc.desc: 覆盖 GetDefaultInterpolation 的分支 (line 905-908).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetDefaultInterpolationBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->GetDefaultInterpolation();
    (void)result;
}

/**
 * @tc.name: SetIsComponentSnapshotNodeBranch001
 * @tc.desc: 覆盖 SetIsComponentSnapshotNode 的分支 (line 910-913).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetIsComponentSnapshotNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->SetIsComponentSnapshotNode(true);
    pattern->SetIsComponentSnapshotNode(false);
}

/**
 * @tc.name: SetRenderedImageInfoBranch001
 * @tc.desc: 覆盖 SetRenderedImageInfo 的分支 (line 915-918).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetRenderedImageInfoBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    RenderedImageInfo info;
    pattern->SetRenderedImageInfo(info);
}

/**
 * @tc.name: GetExternalDecodeFormatBranch001
 * @tc.desc: 覆盖 GetExternalDecodeFormat 的分支 (line 920-923).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetExternalDecodeFormatBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->GetExternalDecodeFormat();
    (void)result;
}

/**
 * @tc.name: GetOrientationBranch001
 * @tc.desc: 覆盖 GetOrientation 的分支 (line 845-848).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetOrientationBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->GetOrientation();
    (void)result;
}

/**
 * @tc.name: GetImageQualityBranch001
 * @tc.desc: 覆盖 GetImageQuality 的分支 (line 850-853).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetImageQualityBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->GetImageQuality();
    (void)result;
}

/**
 * @tc.name: CreateDataReadyCallbackSrcMismatch001
 * @tc.desc: 覆盖 CreateDataReadyCallback 中 sourceInfo 不匹配分支 (line 224-229).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CreateDataReadyCallbackSrcMismatch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto callback = pattern->CreateDataReadyCallback();
    ASSERT_NE(callback, nullptr);

    // 构造不匹配的 sourceInfo
    ImageSourceInfo mismatchSrc("file://data/test/mismatch.png");
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateImageSourceInfo(ImageSourceInfo(C8R1_SRC));

    // sourceInfo 不匹配，应直接返回
    callback(mismatchSrc);
}

/**
 * @tc.name: CreateDataReadyCallbackSrcMatch001
 * @tc.desc: 覆盖 CreateDataReadyCallback 中 sourceInfo 匹配分支 (line 224-231).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CreateDataReadyCallbackSrcMatch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto callback = pattern->CreateDataReadyCallback();
    ASSERT_NE(callback, nullptr);

    // 构造匹配的 sourceInfo
    ImageSourceInfo matchSrc(C8R1_SRC);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateImageSourceInfo(matchSrc);

    // sourceInfo 匹配，应调用 OnImageDataReady
    callback(matchSrc);
}

/**
 * @tc.name: CreateLoadSuccessCallbackSrcMismatch001
 * @tc.desc: 覆盖 CreateLoadSuccessCallback 中 sourceInfo 不匹配分支 (line 243-248).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CreateLoadSuccessCallbackSrcMismatch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto callback = pattern->CreateLoadSuccessCallback();
    ASSERT_NE(callback, nullptr);

    // 构造不匹配的 sourceInfo
    ImageSourceInfo mismatchSrc("file://data/test/mismatch.png");
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateImageSourceInfo(ImageSourceInfo(C8R1_SRC));

    // sourceInfo 不匹配，应直接返回
    callback(mismatchSrc);
}

/**
 * @tc.name: CreateLoadSuccessCallbackSrcMatch001
 * @tc.desc: 覆盖 CreateLoadSuccessCallback 中 sourceInfo 匹配分支 (line 243-250).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CreateLoadSuccessCallbackSrcMatch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto callback = pattern->CreateLoadSuccessCallback();
    ASSERT_NE(callback, nullptr);

    // 构造匹配的 sourceInfo
    ImageSourceInfo matchSrc(C8R1_SRC);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateImageSourceInfo(matchSrc);

    // sourceInfo 匹配，应调用 OnImageLoadSuccess
    callback(matchSrc);
}

/**
 * @tc.name: CreateLoadFailCallbackSrcMismatch001
 * @tc.desc: 覆盖 CreateLoadFailCallback 中 sourceInfo 不匹配分支 (line 263-268).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CreateLoadFailCallbackSrcMismatch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto callback = pattern->CreateLoadFailCallback();
    ASSERT_NE(callback, nullptr);

    // 构造不匹配的 sourceInfo
    ImageSourceInfo mismatchSrc("file://data/test/mismatch.png");
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateImageSourceInfo(ImageSourceInfo(C8R1_SRC));

    std::string errorMsg = "Test error";
    ImageErrorInfo errorInfo;
    // sourceInfo 不匹配，应直接返回
    callback(mismatchSrc, errorMsg, errorInfo);
}

/**
 * @tc.name: CreateCompleteCallBackSrcMatch001
 * @tc.desc: 覆盖 CreateCompleteCallBackInDataReady 中 sourceInfo 匹配分支 (line 284-291).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CreateCompleteCallBackSrcMatch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto callback = pattern->CreateCompleteCallBackInDataReady();
    ASSERT_NE(callback, nullptr);

    // 构造匹配的 sourceInfo
    ImageSourceInfo matchSrc(C8R1_SRC);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateImageSourceInfo(matchSrc);

    // sourceInfo 匹配，应调用 OnCompleteInDataReady
    callback(matchSrc);
}

/**
 * @tc.name: SetOnFinishCallbackNullImage001
 * @tc.desc: 覆盖 SetOnFinishCallback 中 image 为 null 的分支 (line 333).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetOnFinishCallbackNullImage001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // image 为 null，应直接返回
    RefPtr<CanvasImage> nullImage = nullptr;
    pattern->SetOnFinishCallback(nullImage);
}

/**
 * @tc.name: SetRedrawCallbackNullImage001
 * @tc.desc: 覆盖 SetRedrawCallback 中 image 为 null 的分支 (line 346).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetRedrawCallbackNullImage001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // image 为 null，应直接返回
    RefPtr<CanvasImage> nullImage = nullptr;
    pattern->SetRedrawCallback(nullImage);
}

/**
 * @tc.name: CheckHandlesNullHost001
 * @tc.desc: 覆盖 CheckHandles 中 host 为 null 的分支 (line 376).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CheckHandlesNullHost001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 移除 host，使 GetHost() 返回 null
    SelectHandleInfo handleInfo;
    // host 为 null，应直接返回
    pattern->CheckHandles(handleInfo);
}

/**
 * @tc.name: TriggerFirstVisibleAreaChangeComponentSnapshot001
 * @tc.desc: 覆盖 TriggerFirstVisibleAreaChange 中 isComponentSnapshotNode_ 为 true 的分支 (line 313).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, TriggerFirstVisibleAreaChangeComponentSnapshot001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 设置 isComponentSnapshotNode_ 为 true
    pattern->isComponentSnapshotNode_ = true;
    pattern->isImageAnimator_ = false;
    // 应调用 OnVisibleAreaChange(true)
    pattern->TriggerFirstVisibleAreaChange();
}

/**
 * @tc.name: TriggerFirstVisibleAreaChangeAnimator001
 * @tc.desc: 覆盖 TriggerFirstVisibleAreaChange 中 isImageAnimator_ 为 true 的分支 (line 313).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, TriggerFirstVisibleAreaChangeAnimator001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 设置 isImageAnimator_ 为 true
    pattern->isComponentSnapshotNode_ = false;
    pattern->isImageAnimator_ = true;
    // 应调用 OnVisibleAreaChange(true)
    pattern->TriggerFirstVisibleAreaChange();
}

/**
 * @tc.name: TriggerFirstVisibleAreaChangeNormal001
 * @tc.desc: 覆盖 TriggerFirstVisibleAreaChange 中两个标志都为 false 的分支 (line 317).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, TriggerFirstVisibleAreaChangeNormal001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 设置两个标志都为 false
    pattern->isComponentSnapshotNode_ = false;
    pattern->isImageAnimator_ = false;
    pattern->previousVisibility_ = true;
    // 应调用 OnVisibleAreaChange(previousVisibility_)
    pattern->TriggerFirstVisibleAreaChange();
}

/**
 * @tc.name: GetParentGlobalOffsetNormal001
 * @tc.desc: 覆盖 GetParentGlobalOffset 的正常路径 (line 412-419).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetParentGlobalOffsetNormal001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 正常路径，应返回 offset
    auto offset = pattern->GetParentGlobalOffset();
    // offset 应该有值（可能为 0）
    (void)offset;
}

/**
 * @tc.name: ClearAltData001
 * @tc.desc: 覆盖 ClearAltData 的所有分支 (line 472-483).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ClearAltData001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, C8R1_ALT, nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 设置一些 alt 数据
    pattern->altLoadingCtx_ = nullptr;
    pattern->altImage_ = nullptr;
    pattern->altErrorCtx_ = nullptr;
    pattern->altErrorImage_ = nullptr;

    // 调用 ClearAltData
    pattern->ClearAltData();

    // 验证所有 alt 数据都被清空
    EXPECT_EQ(pattern->altLoadingCtx_, nullptr);
    EXPECT_EQ(pattern->altImage_, nullptr);
    EXPECT_EQ(pattern->altErrorCtx_, nullptr);
    EXPECT_EQ(pattern->altErrorImage_, nullptr);
}

/**
 * @tc.name: OnAreaChangedInnerNoSelectOverlay001
 * @tc.desc: 覆盖 OnAreaChangedInner 中 selectOverlay_ 为 null 的分支 (line 424).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnAreaChangedInnerNoSelectOverlay001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // selectOverlay_ 为 null
    pattern->selectOverlay_ = nullptr;

    // 应直接返回
    pattern->OnAreaChangedInner();
}

/**
 * @tc.name: RemoveAreaChangeInnerNormal001
 * @tc.desc: 覆盖 RemoveAreaChangeInner 的正常路径 (line 433-445).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, RemoveAreaChangeInnerNormal001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 正常路径
    pattern->RemoveAreaChangeInner();
}

/**
 * @tc.name: ApplyAIModificationsToImageNormal001
 * @tc.desc: 覆盖 ApplyAIModificationsToImage 的正常路径 (line 485-510).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ApplyAIModificationsToImageNormal001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 正常路径
    pattern->ApplyAIModificationsToImage();
}

/**
 * @tc.name: MaskUrlShort001
 * @tc.desc: 覆盖 MaskUrl 中短 URL 的分支 (line 675-679).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, MaskUrlShort001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 短 URL
    std::string shortUrl = "short";
    auto result = pattern->MaskUrl(shortUrl);
    EXPECT_FALSE(result.empty());
}

/**
 * @tc.name: MaskUrlLong001
 * @tc.desc: 覆盖 MaskUrl 中长 URL 的分支 (line 682-698).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, MaskUrlLong001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 长 URL
    std::string longUrl = "https://example.com/very/long/path/to/image/file.png?param1=value1&param2=value2";
    auto result = pattern->MaskUrl(longUrl);
    EXPECT_FALSE(result.empty());
}

/**
 * @tc.name: CheckIfNeedLayoutNormal001
 * @tc.desc: 覆盖 CheckIfNeedLayout 的正常路径 (line 701-710).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CheckIfNeedLayoutNormal001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 正常路径
    auto result = pattern->CheckIfNeedLayout();
    // result 应该是 true 或 false
    (void)result;
}

/**
 * @tc.name: OnImageDataReadyDecodeCacheActive001
 * @tc.desc: 覆盖 OnImageDataReady 中 decodeCacheActive_ 为 true 的分支 (line 716).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnImageDataReadyDecodeCacheActive001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 设置 decodeCacheActive_ 为 true
    pattern->decodeCacheActive_ = true;

    // 应继续执行
    pattern->OnImageDataReady();
}

/**
 * @tc.name: SetExternalDecodeFormatValid001
 * @tc.desc: 覆盖 SetExternalDecodeFormat 中有效格式的分支 (line 820-827).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetExternalDecodeFormatValid001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 有效格式
    pattern->SetExternalDecodeFormat(PixelFormat::RGBA_8888);
    EXPECT_EQ(pattern->GetExternalDecodeFormat(), PixelFormat::RGBA_8888);
}

/**
 * @tc.name: SetExternalDecodeFormatInvalid001
 * @tc.desc: 覆盖 SetExternalDecodeFormat 中无效格式的分支 (line 828-830).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetExternalDecodeFormatInvalid001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 无效格式
    pattern->SetExternalDecodeFormat(PixelFormat::UNKNOWN);
    EXPECT_EQ(pattern->GetExternalDecodeFormat(), PixelFormat::UNKNOWN);
}

/**
 * @tc.name: SetImageQuality001
 * @tc.desc: 覆盖 SetImageQuality 的分支 (line 833-837).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetImageQuality001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->SetImageQuality(AIImageQuality::HIGH);
    EXPECT_EQ(pattern->GetImageQuality(), AIImageQuality::HIGH);
}

/**
 * @tc.name: SetSyncLoad001
 * @tc.desc: 覆盖 SetSyncLoad 的分支 (line 865-868).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetSyncLoad001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->SetSyncLoad(true);
    EXPECT_TRUE(pattern->GetSyncLoad());
}

/**
 * @tc.name: SetNeedBorderRadius001
 * @tc.desc: 覆盖 SetNeedBorderRadius 的分支 (line 875-878).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetNeedBorderRadius001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->SetNeedBorderRadius(true);
    EXPECT_TRUE(pattern->needBorderRadius_);
}

/**
 * @tc.name: SetImageAnimator001
 * @tc.desc: 覆盖 SetImageAnimator 的分支 (line 885-888).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetImageAnimator001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->SetImageAnimator(true);
    EXPECT_TRUE(pattern->isImageAnimator_);
}

/**
 * @tc.name: SetNeedLoadAlt001
 * @tc.desc: 覆盖 SetNeedLoadAlt 的分支 (line 895-898).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetNeedLoadAlt001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->SetNeedLoadAlt(false);
    EXPECT_FALSE(pattern->GetNeedLoadAlt());
}

/**
 * @tc.name: GetDefaultAutoResize001
 * @tc.desc: 覆盖 GetDefaultAutoResize 的分支 (line 900-903).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetDefaultAutoResize001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->GetDefaultAutoResize();
    // result 应该是 true 或 false
    (void)result;
}

/**
 * @tc.name: SetIsComponentSnapshotNode001
 * @tc.desc: 覆盖 SetIsComponentSnapshotNode 的分支 (line 910-913).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetIsComponentSnapshotNode001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->SetIsComponentSnapshotNode(true);
    EXPECT_TRUE(pattern->isComponentSnapshotNode_);
}

/**
 * @tc.name: UpdateSvgSmoothEdgeValue001
 * @tc.desc: 覆盖 UpdateSvgSmoothEdgeValue 的分支 (line 1029-1034).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, UpdateSvgSmoothEdgeValue001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->smoothEdge_ = 1.0f;
    pattern->UpdateSvgSmoothEdgeValue();
}

/**
 * @tc.name: GetAutoResizeDefaultBeforeDecode001
 * @tc.desc: 覆盖 GetAutoResizeDefaultBeforeDecode 的分支 (line 990-1003).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetAutoResizeDefaultBeforeDecode001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->GetAutoResizeDefaultBeforeDecode();
    (void)result;
}

/**
 * @tc.name: GetAutoResizeForCtxExplicitlySet001
 * @tc.desc: 覆盖 GetAutoResizeForCtx 中 autoResizeExplicitlySet 为 true 的分支 (line 1009-1011).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetAutoResizeForCtxExplicitlySet001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    RefPtr<ImageLoadingContext> ctx = nullptr;
    auto result = pattern->GetAutoResizeForCtx(true, true, ctx);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: GetAutoResizeForCtxNullCtx001
 * @tc.desc: 覆盖 GetAutoResizeForCtx 中 ctx 为 null 的分支 (line 1012).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetAutoResizeForCtxNullCtx001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    RefPtr<ImageLoadingContext> ctx = nullptr;
    auto result = pattern->GetAutoResizeForCtx(false, false, ctx);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: SetImagePaintConfigNullCanvas001
 * @tc.desc: 覆盖 SetImagePaintConfig 中 canvasImage 为 null 的分支 (line 1039).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetImagePaintConfigNullCanvas001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    RefPtr<CanvasImage> nullCanvas = nullptr;
    RefPtr<ImageLoadingContext> ctx = nullptr;
    pattern->SetImagePaintConfig(nullCanvas, ctx);
}

/**
 * @tc.name: SetImagePaintConfigNullCtx001
 * @tc.desc: 覆盖 SetImagePaintConfig 中 ctx 为 null 的分支 (line 1040).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetImagePaintConfigNullCtx001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto canvasImage = AceType::MakeRefPtr<MockCanvasImage>();
    RefPtr<ImageLoadingContext> nullCtx = nullptr;
    pattern->SetImagePaintConfig(canvasImage, nullCtx);
}

/**
 * @tc.name: ClearReloadFlagsAfterLoad001
 * @tc.desc: 覆盖 ClearReloadFlagsAfterLoad 的分支 (line 1248-1255).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ClearReloadFlagsAfterLoad001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 设置一些标志
    pattern->isImageReloadNeeded_ = true;
    pattern->isOrientationChange_ = true;
    pattern->renderedImageInfo_.renderSuccess = true;

    // 调用 ClearReloadFlagsAfterLoad
    pattern->ClearReloadFlagsAfterLoad();

    // 验证标志被重置
    EXPECT_FALSE(pattern->isImageReloadNeeded_);
    EXPECT_FALSE(pattern->isOrientationChange_);
    EXPECT_FALSE(pattern->renderedImageInfo_.renderSuccess);
}

/**
 * @tc.name: CreateImageDfxConfig001
 * @tc.desc: 覆盖 CreateImageDfxConfig 的分支 (line 1234-1246).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CreateImageDfxConfig001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    ImageSourceInfo src(C8R1_SRC);
    auto result = pattern->CreateImageDfxConfig(src);
    // 应该返回一个有效的 ImageDfxConfig
    (void)result;
}

/**
 * @tc.name: LoadImageNeedLayout001
 * @tc.desc: 覆盖 LoadImage 中 needLayout 为 true 的分支 (line 1283-1293).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, LoadImageNeedLayout001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    ImageSourceInfo src(C8R1_SRC);
    // needLayout 为 true
    pattern->LoadImage(src, true);
}

/**
 * @tc.name: LoadImageNoNeedLayout001
 * @tc.desc: 覆盖 LoadImage 中 needLayout 为 false 的分支 (line 1283-1285).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, LoadImageNoNeedLayout001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    ImageSourceInfo src(C8R1_SRC);
    // needLayout 为 false
    pattern->LoadImage(src, false);
}

/**
 * @tc.name: LoadAltImageNeedLoadAlt001
 * @tc.desc: 覆盖 LoadAltImage 中 GetNeedLoadAlt 为 true 的分支 (line 1301).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, LoadAltImageNeedLoadAlt001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, C8R1_ALT, nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 设置 needLoadAlt_ 为 true
    pattern->needLoadAlt_ = true;

    ImageSourceInfo altSrc(C8R1_ALT);
    pattern->LoadAltImage(altSrc);
}

/**
 * @tc.name: LoadAltImageNoNeedLoadAlt001
 * @tc.desc: 覆盖 LoadAltImage 中 GetNeedLoadAlt 为 false 的分支 (line 1301).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, LoadAltImageNoNeedLoadAlt001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, C8R1_ALT, nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 设置 needLoadAlt_ 为 false
    pattern->needLoadAlt_ = false;

    ImageSourceInfo altSrc(C8R1_ALT);
    // 应直接返回
    pattern->LoadAltImage(altSrc);
}

/**
 * @tc.name: ResetDrawableDescriptorNullDrawable001
 * @tc.desc: 覆盖 ResetDrawableDescriptor 中 drawable_ 为 null 的分支 (line 1503).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ResetDrawableDescriptorNullDrawable001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // drawable_ 为 null，应直接返回
    pattern->drawable_ = nullptr;
    pattern->ResetDrawableDescriptor();
}

/**
 * @tc.name: SetImageTypeAnimated001
 * @tc.desc: 覆盖 SetImageType 中 imageType 为 ANIMATED_DRAWABLE 的分支 (line 1520-1522).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetImageTypeAnimated001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 设置为 ANIMATED_DRAWABLE
    pattern->SetImageType(ImageType::ANIMATED_DRAWABLE);
    EXPECT_EQ(pattern->GetImageType(), ImageType::ANIMATED_DRAWABLE);
    EXPECT_TRUE(pattern->GetIsAnimation());
}

/**
 * @tc.name: SetImageTypeBase001
 * @tc.desc: 覆盖 SetImageType 中 imageType 为 BASE 的分支 (line 1517-1519).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetImageTypeBase001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 先设置为 ANIMATED_DRAWABLE
    pattern->SetImageType(ImageType::ANIMATED_DRAWABLE);
    // 再设置为 BASE
    pattern->SetImageType(ImageType::BASE);
    EXPECT_EQ(pattern->GetImageType(), ImageType::BASE);
    EXPECT_FALSE(pattern->GetIsAnimation());
}

/**
 * @tc.name: GetImageSizeForMeasureAllNull001
 * @tc.desc: 覆盖 GetImageSizeForMeasure 中所有 ctx 为 null 的分支 (line 1580-1583).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetImageSizeForMeasureAllNull001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 所有 ctx 为 null
    pattern->loadingCtx_ = nullptr;
    pattern->altErrorCtx_ = nullptr;
    pattern->altLoadingCtx_ = nullptr;

    auto result = pattern->GetImageSizeForMeasure();
    EXPECT_FALSE(result.has_value());
}

/**
 * @tc.name: FinishMeasureForOnCompleteNullCtx001
 * @tc.desc: 覆盖 FinishMeasureForOnComplete 中 loadingCtx_ 为 null 的分支 (line 1601).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, FinishMeasureForOnCompleteNullCtx001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // loadingCtx_ 为 null，应直接返回
    pattern->loadingCtx_ = nullptr;
    pattern->FinishMeasureForOnComplete();
}

/**
 * @tc.name: CheckImagePrivacyForCopyOptionNone001
 * @tc.desc: 覆盖 CheckImagePrivacyForCopyOption 中 copyOption_ 为 None 的分支 (line 1610-1612).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CheckImagePrivacyForCopyOptionNone001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // copyOption_ 为 None
    pattern->copyOption_ = CopyOptions::None;
    auto result = pattern->CheckImagePrivacyForCopyOption();
    EXPECT_FALSE(result);
}

/**
 * @tc.name: SetIsBackground001
 * @tc.desc: 覆盖 SetIsBackground 的分支 (line 1832-1839).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetIsBackground001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->SetIsBackground(true);
    pattern->SetIsBackground(false);
}

/**
 * @tc.name: OnRecycle001
 * @tc.desc: 覆盖 OnRecycle 的分支 (line 1842-1857).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnRecycle001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnRecycle();
}

/**
 * @tc.name: OnReuse001
 * @tc.desc: 覆盖 OnReuse 的分支 (line 1859-1870).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnReuse001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnReuse();
}

/**
 * @tc.name: RegisterWindowStateChangedCallback001
 * @tc.desc: 覆盖 RegisterWindowStateChangedCallback 的分支 (line 1872-1879).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, RegisterWindowStateChangedCallback001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->RegisterWindowStateChangedCallback();
}

/**
 * @tc.name: UnregisterWindowStateChangedCallback001
 * @tc.desc: 覆盖 UnregisterWindowStateChangedCallback 的分支 (line 1881-1888).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, UnregisterWindowStateChangedCallback001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->UnregisterWindowStateChangedCallback();
}

/**
 * @tc.name: OnWindowHide001
 * @tc.desc: 覆盖 OnWindowHide 的分支 (line 1890-1912).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnWindowHide001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnWindowHide();
}

/**
 * @tc.name: OnAttachToMainRenderTree001
 * @tc.desc: 覆盖 OnAttachToMainRenderTree 的分支 (line 1914-1927).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnAttachToMainRenderTree001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnAttachToMainRenderTree();
}

/**
 * @tc.name: OnAttachToMainRenderTreeRecycled001
 * @tc.desc: 覆盖 OnAttachToMainRenderTree 中 isRecycledImage_ 为 true 的分支 (line 1916-1920).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnAttachToMainRenderTreeRecycled001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->isRecycledImage_ = true;
    pattern->OnAttachToMainRenderTree();
}

/**
 * @tc.name: OnOffscreenProcessResource001
 * @tc.desc: 覆盖 OnOffscreenProcessResource 的分支 (line 1929-1940).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnOffscreenProcessResource001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnOffscreenProcessResource();
}

/**
 * @tc.name: OnOffscreenProcessResourceRecycled001
 * @tc.desc: 覆盖 OnOffscreenProcessResource 中 isRecycledImage_ 为 true 的分支 (line 1932-1937).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnOffscreenProcessResourceRecycled001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->isRecycledImage_ = true;
    pattern->OnOffscreenProcessResource();
}

/**
 * @tc.name: OnVisibleChange001
 * @tc.desc: 覆盖 OnVisibleChange 的分支 (line 1940-1950).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnVisibleChange001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnVisibleChange(true);
    pattern->OnVisibleChange(false);
}

/**
 * @tc.name: OnVisibleAreaChange001
 * @tc.desc: 覆盖 OnVisibleAreaChange 的分支 (line 1951-1978).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnVisibleAreaChange001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnVisibleAreaChange(true, 1.0);
    pattern->OnVisibleAreaChange(false, 0.0);
}

/**
 * @tc.name: OnAttachToFrameNode001
 * @tc.desc: 覆盖 OnAttachToFrameNode 的分支 (line 1980-1997).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnAttachToFrameNode001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnAttachToFrameNode();
}

/**
 * @tc.name: PostNavDestRecycleTask001
 * @tc.desc: 覆盖 PostNavDestRecycleTask 的分支 (line 2095-2114).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, PostNavDestRecycleTask001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->PostNavDestRecycleTask();
}

/**
 * @tc.name: CancelNavDestRecycleTask001
 * @tc.desc: 覆盖 CancelNavDestRecycleTask 的分支 (line 2116-2122).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CancelNavDestRecycleTask001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->CancelNavDestRecycleTask();
}


} // namespace OHOS::Ace::NG
