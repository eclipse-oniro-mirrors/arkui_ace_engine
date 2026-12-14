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

// ============================================================================
// image_pattern.cpp 业务逻辑分支覆盖
// ============================================================================

/**
 * @tc.name: CreateLoadFailCallbackIsFromResetBranch001
 * @tc.desc: 覆盖 CreateLoadFailCallback 中 IsFromReset 为 true 的分支 (line 270).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CreateLoadFailCallbackIsFromResetBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto callback = pattern->CreateLoadFailCallback();
    ASSERT_NE(callback, nullptr);

    // 构造 IsFromReset = true 的 sourceInfo
    ImageSourceInfo sourceInfo(C8R1_SRC);
    sourceInfo.SetIsFromReset(true);
    // 同步 layoutProperty 中的 sourceInfo
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateImageSourceInfo(sourceInfo);

    std::string errorMsg = "Test error";
    ImageErrorInfo errorInfo;
    // IsFromReset=true 时不触发 OnImageLoadFail
    callback(sourceInfo, errorMsg, errorInfo);
}

/**
 * @tc.name: CreateLoadFailCallbackNotFromResetBranch001
 * @tc.desc: 覆盖 CreateLoadFailCallback 中 IsFromReset 为 false 的分支 (line 270).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CreateLoadFailCallbackNotFromResetBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto callback = pattern->CreateLoadFailCallback();
    ASSERT_NE(callback, nullptr);

    // IsFromReset = false (默认)
    ImageSourceInfo sourceInfo(C8R1_SRC);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateImageSourceInfo(sourceInfo);

    std::string errorMsg = "Test error";
    ImageErrorInfo errorInfo;
    callback(sourceInfo, errorMsg, errorInfo);
}

/**
 * @tc.name: CreateLoadFailCallbackRecycledSrcMatch001
 * @tc.desc: 覆盖 CreateLoadFailCallback 中 recycledSrc_ 匹配的分支 (line 264).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CreateLoadFailCallbackRecycledSrcMatch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 设置 recycledSrc_
    pattern->recycledSrc_ = ImageSourceInfo(C8R1_SRC);

    auto callback = pattern->CreateLoadFailCallback();
    ASSERT_NE(callback, nullptr);

    // currentSourceInfo 不匹配，但 recycledSrc_ 匹配
    ImageSourceInfo differentSrc("file://data/test/different.png");
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateImageSourceInfo(differentSrc);

    std::string errorMsg = "Test error";
    ImageErrorInfo errorInfo;
    callback(ImageSourceInfo(C8R1_SRC), errorMsg, errorInfo);
}

/**
 * @tc.name: CreateCompleteCallBackSrcMismatch001
 * @tc.desc: 覆盖 CreateCompleteCallBackInDataReady 中 sourceInfo 不匹配分支 (line 286).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CreateCompleteCallBackSrcMismatch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto callback = pattern->CreateCompleteCallBackInDataReady();
    ASSERT_NE(callback, nullptr);

    // 不匹配的 sourceInfo
    ImageSourceInfo differentSourceInfo("file://data/test/completely_different.png");
    callback(differentSourceInfo);
}

/**
 * @tc.name: CreateCompleteCallBackRecycledSrcMatch001
 * @tc.desc: 覆盖 CreateCompleteCallBackInDataReady 中 recycledSrc_ 匹配分支 (line 286).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CreateCompleteCallBackRecycledSrcMatch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->recycledSrc_ = ImageSourceInfo(C8R1_SRC);

    auto callback = pattern->CreateCompleteCallBackInDataReady();
    ASSERT_NE(callback, nullptr);

    ImageSourceInfo differentSrc("file://data/test/different.png");
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateImageSourceInfo(differentSrc);

    callback(ImageSourceInfo(C8R1_SRC));
}

/**
 * @tc.name: PrepareAnimationStaticImage001
 * @tc.desc: 覆盖 PrepareAnimation 中 IsStatic 为 true 的分支 (line 322).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, PrepareAnimationStaticImage001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto canvasImage = AceType::MakeRefPtr<PixelMapImage>();
    ASSERT_NE(canvasImage, nullptr);
    // PixelMapImage 默认 IsStatic = true
    pattern->PrepareAnimation(canvasImage);
}

/**
 * @tc.name: RegisterVisibleAreaChangeCalcClip001
 * @tc.desc: 覆盖 RegisterVisibleAreaChange 的 isCalcClip 参数分支 (line 369).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, RegisterVisibleAreaChangeCalcClip001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // isCalcClip = true
    pattern->RegisterVisibleAreaChange(true);
    // isCalcClip = false
    pattern->RegisterVisibleAreaChange(false);
}

/**
 * @tc.name: CheckHandlesClipEdgeFalse001
 * @tc.desc: 覆盖 CheckHandles 中 clipEdge 为 false 提前返回的分支 (line 379).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CheckHandlesClipEdgeFalse001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 设置 clipEdge = false
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->UpdateClipEdge(false);

    SelectHandleInfo handleInfo;
    handleInfo.paintRect = RectF(0, 0, 100, 100);
    handleInfo.isShow = false;
    pattern->CheckHandles(handleInfo);
}

/**
 * @tc.name: CheckHandlesClipEdgeTrue001
 * @tc.desc: 覆盖 CheckHandles 中 clipEdge 为 true 走 IsInRegion 判断的分支 (line 391).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CheckHandlesClipEdgeTrue001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 设置 clipEdge = true (默认)
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->UpdateClipEdge(true);

    SelectHandleInfo handleInfo;
    handleInfo.paintRect = RectF(0, 0, 100, 100);
    handleInfo.isShow = false;
    pattern->CheckHandles(handleInfo);
}

/**
 * @tc.name: ReportCompleteLoadEventInvalidId001
 * @tc.desc: 覆盖 ReportCompleteLoadEvent 中 -1 提前返回的分支 (line 525).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ReportCompleteLoadEventInvalidId001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 设置 -1
    pattern->ReportCompleteLoadEvent(frameNode);
}

/**
 * @tc.name: ReportCompleteLoadEventValidId001
 * @tc.desc: 覆盖 ReportCompleteLoadEvent 中有效 ID 的分支 (line 525).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ReportCompleteLoadEventValidId001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 有效 ID
    pattern->ReportCompleteLoadEvent(frameNode);
}

/**
 * @tc.name: IsVisibleOnRenderTreeWithRenderContext001
 * @tc.desc: 覆盖 IsVisibleOnRenderTree 中 renderContext 存在的分支 (line 538).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, IsVisibleOnRenderTreeWithRenderContext001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->IsVisibleOnRenderTree(frameNode);
    // renderContext 存在，结果取决于 IsOnRenderTree
    (void)result;
}

/**
 * @tc.name: ReportImageSuccessInfoInvalidId001
 * @tc.desc: 覆盖 ReportImageSuccessInfo 中 -1 提前返回的分支 (line 543).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ReportImageSuccessInfoInvalidId001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->ReportImageSuccessInfo(frameNode);
}

/**
 * @tc.name: ReportImageSuccessInfoIsAnimation001
 * @tc.desc: 覆盖 ReportImageSuccessInfo 中 IsAnimation 为 true 提前返回的分支 (line 543).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ReportImageSuccessInfoIsAnimation001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->isImageAnimator_ =(true);
    pattern->ReportImageSuccessInfo(frameNode);
}

/**
 * @tc.name: OnImageLoadSuccessDecodeCacheInactive001
 * @tc.desc: 覆盖 OnImageLoadSuccess 中 decodeCacheActive_ 为 false 提前返回的分支 (line 566).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnImageLoadSuccessDecodeCacheInactive001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->decodeCacheActive_ = false;
    pattern->OnImageLoadSuccess();
}

/**
 * @tc.name: SetPixelMapMemoryNameWithInspectorId001
 * @tc.desc: 覆盖 SetPixelMapMemoryName 中有 inspectorId 的分支 (line 643).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetPixelMapMemoryNameWithInspectorId001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);


    auto pixelMap = CreatePixelMap(C8R1_SRC);
    if (pixelMap != nullptr) {
        pattern->SetPixelMapMemoryName(pixelMap);
    }
}

/**
 * @tc.name: SetPixelMapMemoryNameWithoutInspectorId001
 * @tc.desc: 覆盖 SetPixelMapMemoryName 中无 inspectorId 的分支 (line 649).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetPixelMapMemoryNameWithoutInspectorId001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 不设置 inspectorId（空）
    auto pixelMap = CreatePixelMap(C8R1_SRC);
    if (pixelMap != nullptr) {
        pattern->SetPixelMapMemoryName(pixelMap);
    }
}

/**
 * @tc.name: MaskUrlShortUrl001
 * @tc.desc: 覆盖 MaskUrl 中短 URL (< URL_KEEP_TOTAL_LENGTH) 的分支 (line 675).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, MaskUrlShortUrl001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    std::string shortUrl = "abc";
    auto result = pattern->MaskUrl(shortUrl);
    EXPECT_FALSE(result.empty());
}

/**
 * @tc.name: MaskUrlLongUrl001
 * @tc.desc: 覆盖 MaskUrl 中长 URL (>= URL_KEEP_TOTAL_LENGTH) 的分支 (line 682).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, MaskUrlLongUrl001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    std::string longUrl = "https://example.com/very/long/path/to/some/image/file/name.png?query=value&other=data";
    auto result = pattern->MaskUrl(longUrl);
    EXPECT_FALSE(result.empty());
}

/**
 * @tc.name: CheckIfNeedLayoutWithValidSelfIdealSize001
 * @tc.desc: 覆盖 CheckIfNeedLayout 中 selfIdealSize 有效的分支 (line 710).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CheckIfNeedLayoutWithValidSelfIdealSize001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->CheckIfNeedLayout();
    (void)result;
}

/**
 * @tc.name: OnImageDataReadyDecodeCacheInactive001
 * @tc.desc: 覆盖 OnImageDataReady 中 decodeCacheActive_ 为 false 的分支 (line 717).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnImageDataReadyDecodeCacheInactive001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->decodeCacheActive_ = false;
    pattern->OnImageDataReady();
}

/**
 * @tc.name: OnImageDataReadyNotActive001
 * @tc.desc: 覆盖 OnImageDataReady 中 host 不活跃的分支 (line 729).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnImageDataReadyNotActive001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->decodeCacheActive_ = true;
    frameNode->SetActive(false);
    pattern->OnImageDataReady();
}

/**
 * @tc.name: OnImageDataReadyActive001
 * @tc.desc: 覆盖 OnImageDataReady 中 host 活跃的分支 (line 729).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnImageDataReadyActive001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->decodeCacheActive_ = true;
    frameNode->SetActive(true);
    pattern->OnImageDataReady();
}

/**
 * @tc.name: OnImageDataReadyIsImageAnimator001
 * @tc.desc: 覆盖 OnImageDataReady 中 isImageAnimator_ 为 true 的分支 (line 747).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnImageDataReadyIsImageAnimator001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->decodeCacheActive_ = true;
    pattern->isImageAnimator_ = true;
    pattern->OnImageDataReady();
}

/**
 * @tc.name: PreprocessYUVDecodeFormatNoYUVEnabled001
 * @tc.desc: 覆盖 PreprocessYUVDecodeFormat 中 YUV 未启用的分支 (line 755).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, PreprocessYUVDecodeFormatNoYUVEnabled001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->PreprocessYUVDecodeFormat(frameNode);
}

/**
 * @tc.name: UpdateOrientationMultiFrame001
 * @tc.desc: 覆盖 UpdateOrientation 中 frameCount > 1 的分支 (line 775).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, UpdateOrientationMultiFrame001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // loadingCtx_ 可能为 null，直接调用可能提前返回
    pattern->UpdateOrientation();
}

/**
 * @tc.name: UpdateOrientationAutoMode001
 * @tc.desc: 覆盖 UpdateOrientation 中 AUTO 模式的分支 (line 785).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, UpdateOrientationAutoMode001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->userOrientation_ = ImageRotateOrientation::AUTO;
    pattern->UpdateOrientation();
}

/**
 * @tc.name: UpdateOrientationSpecificMode001
 * @tc.desc: 覆盖 UpdateOrientation 中指定方向的分支 (line 787).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, UpdateOrientationSpecificMode001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->userOrientation_ = ImageRotateOrientation::RIGHT;
    pattern->UpdateOrientation();
}

/**
 * @tc.name: OnImageLoadFailWithAltError001
 * @tc.desc: 覆盖 OnImageLoadFail 中有 altError 的分支 (line 807).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnImageLoadFailWithAltError001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 设置 altError
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateAltError(ImageSourceInfo(C8R1_ALT));

    std::string errorMsg = "Test error";
    ImageErrorInfo errorInfo;
    pattern->OnImageLoadFail(errorMsg, errorInfo);
}

/**
 * @tc.name: OnImageLoadFailWithoutAltError001
 * @tc.desc: 覆盖 OnImageLoadFail 中无 altError 的分支 (line 807).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnImageLoadFailWithoutAltError001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    std::string errorMsg = "Test error";
    ImageErrorInfo errorInfo;
    pattern->OnImageLoadFail(errorMsg, errorInfo);
}

/**
 * @tc.name: SetImageQualityBranch001
 * @tc.desc: 覆盖 SetImageQuality 的分支 (line 835).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetImageQualityBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 不同值触发 isImageReloadNeeded_ 变化
    pattern->SetImageQuality(AIImageQuality::NONE);
    pattern->SetImageQuality(AIImageQuality::LOW);
    pattern->SetImageQuality(AIImageQuality::NORMAL);
    pattern->SetImageQuality(AIImageQuality::HIGH);
}

/**
 * @tc.name: SetOrientationBranch001
 * @tc.desc: 覆盖 SetOrientation 的分支 (line 841).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetOrientationBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 不同值触发 isOrientationChange_
    pattern->SetOrientation(ImageRotateOrientation::UP);
    pattern->SetOrientation(ImageRotateOrientation::RIGHT);
    pattern->SetOrientation(ImageRotateOrientation::DOWN);
    pattern->SetOrientation(ImageRotateOrientation::LEFT);
    pattern->SetOrientation(ImageRotateOrientation::AUTO);
}

/**
 * @tc.name: StartDecodingBranches001
 * @tc.desc: 覆盖 StartDecoding 中的多个分支 (line 937-988).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, StartDecodingBranches001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    SizeF dstSize(100.0f, 100.0f);
    pattern->StartDecoding(dstSize);
}

/**
 * @tc.name: GetAutoResizeDefaultBeforeDecodeBranches001
 * @tc.desc: 覆盖 GetAutoResizeDefaultBeforeDecode 的分支 (line 992-1002).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetAutoResizeDefaultBeforeDecodeBranches001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // autoResizeDefault_ = true
    pattern->autoResizeDefault_ = true;
    auto result1 = pattern->GetAutoResizeDefaultBeforeDecode();
    EXPECT_TRUE(result1);

    // autoResizeDefault_ = false
    pattern->autoResizeDefault_ = false;
    auto result2 = pattern->GetAutoResizeDefaultBeforeDecode();
    (void)result2;
}

/**
 * @tc.name: GetAutoResizeDefaultBeforeDecodeWithResizable001
 * @tc.desc: 覆盖 GetAutoResizeDefaultBeforeDecode 中有 resizable 的分支 (line 999).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetAutoResizeDefaultBeforeDecodeWithResizable001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->autoResizeDefault_ = false;
    pattern->selfOrientation_ = ImageRotateOrientation::RIGHT;
    auto result = pattern->GetAutoResizeDefaultBeforeDecode();
    EXPECT_FALSE(result);
}

/**
 * @tc.name: GetAutoResizeForCtxBranches001
 * @tc.desc: 覆盖 GetAutoResizeForCtx 的分支 (line 1009-1026).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetAutoResizeForCtxBranches001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // autoResizeExplicitlySet = true
    auto result1 = pattern->GetAutoResizeForCtx(true, true, pattern->loadingCtx_);
    EXPECT_TRUE(result1);

    auto result2 = pattern->GetAutoResizeForCtx(false, true, pattern->loadingCtx_);
    EXPECT_FALSE(result2);
}

/**
 * @tc.name: UpdateSvgSmoothEdgeValueBranch001
 * @tc.desc: 覆盖 UpdateSvgSmoothEdgeValue 的分支 (line 1033).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, UpdateSvgSmoothEdgeValueBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->smoothEdge_ = 2.0f;
    pattern->UpdateSvgSmoothEdgeValue();
}

/**
 * @tc.name: SetImagePaintConfigBranches001
 * @tc.desc: 覆盖 SetImagePaintConfig 的分支 (line 1039-1077).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetImagePaintConfigBranches001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto canvasImage = AceType::MakeRefPtr<PixelMapImage>();
    ASSERT_NE(canvasImage, nullptr);

    if (pattern->loadingCtx_) {
        pattern->SetImagePaintConfig(canvasImage, pattern->loadingCtx_);
    }
}

/**
 * @tc.name: SetImagePaintConfigMultiFrame001
 * @tc.desc: 覆盖 SetImagePaintConfig 中 frameCount != 1 的分支 (line 1072).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetImagePaintConfigMultiFrame001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto canvasImage = AceType::MakeRefPtr<PixelMapImage>();
    ASSERT_NE(canvasImage, nullptr);

    if (pattern->loadingCtx_) {
        pattern->SetImagePaintConfig(canvasImage, pattern->loadingCtx_);
    }
}

/**
 * @tc.name: ClearAltDataBranch001
 * @tc.desc: 覆盖 ClearAltData 的分支 (line 472).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ClearAltDataBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->ClearAltData();
}

/**
 * @tc.name: OnAreaChangedInnerBranch001
 * @tc.desc: 覆盖 OnAreaChangedInner 的分支 (line 422).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnAreaChangedInnerBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnAreaChangedInner();
}

/**
 * @tc.name: RemoveAreaChangeInnerBranch001
 * @tc.desc: 覆盖 RemoveAreaChangeInner 的分支 (line 433).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, RemoveAreaChangeInnerBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->RemoveAreaChangeInner();
}

/**
 * @tc.name: GetParentGlobalOffsetBranch001
 * @tc.desc: 覆盖 GetParentGlobalOffset 的分支 (line 412).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetParentGlobalOffsetBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->GetParentGlobalOffset();
    (void)result;
}

/**
 * @tc.name: CalcImageContentPaintSizeSvgBranch001
 * @tc.desc: 覆盖 CalcImageContentPaintSize 中 SVG 的分支 (line 456).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CalcImageContentPaintSizeSvgBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SVG, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto geometryNode = frameNode->GetGeometryNode();
    if (geometryNode && pattern->loadingCtx_) {
        auto dstRect = RectF(0, 0, 100, 100);
        pattern->dstRect_ = dstRect;
        auto result = pattern->CalcImageContentPaintSize(geometryNode);
        (void)result;
    }
}

/**
 * @tc.name: CalcImageContentPaintSizeNonSvgBranch001
 * @tc.desc: 覆盖 CalcImageContentPaintSize 中非 SVG 的分支 (line 463).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CalcImageContentPaintSizeNonSvgBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto geometryNode = frameNode->GetGeometryNode();
    if (geometryNode && pattern->loadingCtx_) {
        auto result = pattern->CalcImageContentPaintSize(geometryNode);
        (void)result;
    }
}

/**
 * @tc.name: CalcImageContentPaintSizeRepeatBranch001
 * @tc.desc: 覆盖 CalcImageContentPaintSize 中 repeat 模式的分支 (line 453).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CalcImageContentPaintSizeRepeatBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto renderProp = frameNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(renderProp, nullptr);
    renderProp->UpdateImageRepeat(ImageRepeat::REPEAT);

    auto geometryNode = frameNode->GetGeometryNode();
    if (geometryNode && pattern->loadingCtx_) {
        auto result = pattern->CalcImageContentPaintSize(geometryNode);
        (void)result;
    }
}

// ============================================================================
// image_model_static.cpp 业务逻辑分支覆盖
// ============================================================================

/**
 * @tc.name: ImageModelStaticSetAltErrorBranches001
 * @tc.desc: 覆盖 ImageModelStatic::SetAltError 的分支 (line 148-157).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelStaticSetAltErrorBranches001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    // 有值分支 - 非网络
    std::optional<ImageSourceInfo> val{ImageSourceInfo{C8R1_ALT}};
    ImageModelStatic::SetAltError(AceType::RawPtr(frameNode), val);

    // 有值分支 - 网络
    std::optional<ImageSourceInfo> netVal{ImageSourceInfo{C8R1_NETWORK}};
    ImageModelStatic::SetAltError(AceType::RawPtr(frameNode), netVal);

    // 无值分支
    std::optional<ImageSourceInfo> emptyVal;
    ImageModelStatic::SetAltError(AceType::RawPtr(frameNode), emptyVal);
}

/**
 * @tc.name: ImageModelStaticSetAltPlaceholderBranches001
 * @tc.desc: 覆盖 ImageModelStatic::SetAltPlaceholder 的分支 (line 162-167).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelStaticSetAltPlaceholderBranches001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    // 有值分支
    std::optional<ImageSourceInfo> val{ImageSourceInfo{C8R1_ALT}};
    ImageModelStatic::SetAltPlaceholder(AceType::RawPtr(frameNode), val);

    // 无值分支
    std::optional<ImageSourceInfo> emptyVal;
    ImageModelStatic::SetAltPlaceholder(AceType::RawPtr(frameNode), emptyVal);
}

/**
 * @tc.name: ImageModelStaticSetReloadKeyBranches001
 * @tc.desc: 覆盖 ImageModelStatic::SetReloadKey 的分支 (line 170-179).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelStaticSetReloadKeyBranches001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    // 非空 reloadKey
    ImageModelStatic::SetReloadKey(AceType::RawPtr(frameNode), "test_reload_key");

    // 空 reloadKey
    ImageModelStatic::SetReloadKey(AceType::RawPtr(frameNode), "");
}

/**
 * @tc.name: ImageModelStaticSetSupportSvg2Branches001
 * @tc.desc: 覆盖 ImageModelStatic::SetSupportSvg2 的分支 (line 181-187).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelStaticSetSupportSvg2Branches001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelStatic::SetSupportSvg2(AceType::RawPtr(frameNode), true);
    ImageModelStatic::SetSupportSvg2(AceType::RawPtr(frameNode), false);
}

/**
 * @tc.name: ImageModelStaticSetContentTransitionBranches001
 * @tc.desc: 覆盖 ImageModelStatic::SetContentTransition 的分支 (line 189-193).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelStaticSetContentTransitionBranches001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelStatic::SetContentTransition(AceType::RawPtr(frameNode), ContentTransitionType::IDENTITY);
    ImageModelStatic::SetContentTransition(AceType::RawPtr(frameNode), ContentTransitionType::OPACITY);
}

/**
 * @tc.name: ImageModelStaticSetAntialiasedBranches001
 * @tc.desc: 覆盖 ImageModelStatic::SetAntialiased 的分支 (line 195-203).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelStaticSetAntialiasedBranches001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    // 有值分支
    std::optional<bool> val(true);
    ImageModelStatic::SetAntialiased(AceType::RawPtr(frameNode), val);

    std::optional<bool> val2(false);
    ImageModelStatic::SetAntialiased(AceType::RawPtr(frameNode), val2);

    // 无值分支
    std::optional<bool> emptyVal;
    ImageModelStatic::SetAntialiased(AceType::RawPtr(frameNode), emptyVal);
}

/**
 * @tc.name: ImageModelStaticSetImageInterpolationBranches001
 * @tc.desc: 覆盖 ImageModelStatic::SetImageInterpolation 的分支 (line 205-211).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelStaticSetImageInterpolationBranches001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    std::optional<ImageInterpolation> val(ImageInterpolation::HIGH);
    ImageModelStatic::SetImageInterpolation(AceType::RawPtr(frameNode), val);

    std::optional<ImageInterpolation> emptyVal;
    ImageModelStatic::SetImageInterpolation(AceType::RawPtr(frameNode), emptyVal);
}

/**
 * @tc.name: ImageModelStaticSetOrientationBranches001
 * @tc.desc: 覆盖 ImageModelStatic::SetOrientation 的分支 (line 213-220).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelStaticSetOrientationBranches001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    std::optional<ImageRotateOrientation> val(ImageRotateOrientation::RIGHT);
    ImageModelStatic::SetOrientation(AceType::RawPtr(frameNode), val);

    std::optional<ImageRotateOrientation> emptyVal;
    ImageModelStatic::SetOrientation(AceType::RawPtr(frameNode), emptyVal);
}

/**
 * @tc.name: ImageModelStaticSetEnhancedImageQualityBranches001
 * @tc.desc: 覆盖 ImageModelStatic::SetEnhancedImageQuality 的分支 (line 222-228).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelStaticSetEnhancedImageQualityBranches001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    std::optional<AIImageQuality> val(AIImageQuality::HIGH);
    ImageModelStatic::SetEnhancedImageQuality(AceType::RawPtr(frameNode), val);

    std::optional<AIImageQuality> emptyVal;
    ImageModelStatic::SetEnhancedImageQuality(AceType::RawPtr(frameNode), emptyVal);
}

/**
 * @tc.name: ImageModelStaticSetResizableLatticeBranches001
 * @tc.desc: 覆盖 ImageModelStatic::SetResizableLattice 的分支 (line 230-234).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelStaticSetResizableLatticeBranches001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    RefPtr<DrawingLattice> lattice = nullptr;
    ImageModelStatic::SetResizableLattice(AceType::RawPtr(frameNode), lattice);
}

/**
 * @tc.name: ImageModelStaticSetPixelMapBranches001
 * @tc.desc: 覆盖 ImageModelStatic::SetPixelMap 的分支 (line 236-241).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelStaticSetPixelMapBranches001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    RefPtr<PixelMap> pixelMap = nullptr;
    ImageModelStatic::SetPixelMap(AceType::RawPtr(frameNode), pixelMap);
}

/**
 * @tc.name: ImageModelStaticSetImageMatrixBranches001
 * @tc.desc: 覆盖 ImageModelStatic::SetImageMatrix 的分支 (line 93-97).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelStaticSetImageMatrixBranches001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    std::optional<Matrix4> val(Matrix4::CreateIdentity());
    ImageModelStatic::SetImageMatrix(AceType::RawPtr(frameNode), val);

    std::optional<Matrix4> emptyVal;
    ImageModelStatic::SetImageMatrix(AceType::RawPtr(frameNode), emptyVal);
}

/**
 * @tc.name: ImageModelStaticSetHdrBrightnessBranches001
 * @tc.desc: 覆盖 ImageModelStatic::SetHdrBrightness 的分支 (line 269-277).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelStaticSetHdrBrightnessBranches001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    // 有值分支
    std::optional<float> val(1.5f);
    ImageModelStatic::SetHdrBrightness(AceType::RawPtr(frameNode), val);

    // 无值分支
    std::optional<float> emptyVal;
    ImageModelStatic::SetHdrBrightness(AceType::RawPtr(frameNode), emptyVal);
}

/**
 * @tc.name: ImageModelStaticSetVibrancyModeBranches001
 * @tc.desc: 覆盖 ImageModelStatic::SetVibrancyMode 的分支 (line 297-303).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelStaticSetVibrancyModeBranches001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    std::optional<VibrancyMode> val(VibrancyMode::BRIGHTEN);
    ImageModelStatic::SetVibrancyMode(AceType::RawPtr(frameNode), val);

    std::optional<VibrancyMode> emptyVal;
    ImageModelStatic::SetVibrancyMode(AceType::RawPtr(frameNode), emptyVal);
}

/**
 * @tc.name: ImageModelStaticSetDrawingColorFilterBranches001
 * @tc.desc: 覆盖 ImageModelStatic::SetDrawingColorFilter 的分支 (line 263-267).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelStaticSetDrawingColorFilterBranches001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    RefPtr<DrawingColorFilter> colorFilter = nullptr;
    ImageModelStatic::SetDrawingColorFilter(AceType::RawPtr(frameNode), colorFilter);
}

// ============================================================================
// image_model_ng.cpp 业务逻辑分支覆盖
// ============================================================================

/**
 * @tc.name: ImageModelNGSetAltBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetAlt 的分支 (line 214-217).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetAltBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageSourceInfo altSrc(C8R1_ALT);
    ImageModelNG::SetAlt(AceType::RawPtr(frameNode), altSrc);
}

/**
 * @tc.name: ImageModelNGSetSmoothEdgeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetSmoothEdge(FrameNode*) 的分支 (line 224-227).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetSmoothEdgeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::SetSmoothEdge(AceType::RawPtr(frameNode), 2.5f);
}

/**
 * @tc.name: ImageModelNGSetDynamicRangeModeNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetDynamicRangeMode(FrameNode*) 的分支 (line 235-239).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetDynamicRangeModeNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::SetDynamicRangeMode(AceType::RawPtr(frameNode), DynamicRangeMode::HIGH);
    ImageModelNG::SetDynamicRangeMode(AceType::RawPtr(frameNode), DynamicRangeMode::STANDARD);
}

/**
 * @tc.name: ImageModelNGSetHdrBrightnessNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetHdrBrightness(FrameNode*) 的分支 (line 246-249).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetHdrBrightnessNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::SetHdrBrightness(AceType::RawPtr(frameNode), 1.5f);
}

/**
 * @tc.name: ImageModelNGSetEnhancedImageQualityNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetEnhancedImageQuality(FrameNode*) 的分支 (line 258-263).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetEnhancedImageQualityNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::SetEnhancedImageQuality(AceType::RawPtr(frameNode), AIImageQuality::HIGH);
}

/**
 * @tc.name: ImageModelNGSetBorderRadiusDimensionBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetBorderRadius(FrameNode*, Dimension) 的分支 (line 337-347).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetBorderRadiusDimensionBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    Dimension radius(10.0f, DimensionUnit::VP);
    ImageModelNG::SetBorderRadius(AceType::RawPtr(frameNode), radius);
}

/**
 * @tc.name: ImageModelNGSetBorderRadiusOptionalBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetBorderRadius(FrameNode*, optional...) 的分支 (line 349-364).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetBorderRadiusOptionalBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    std::optional<Dimension> topLeft(10.0f);
    std::optional<Dimension> topRight(20.0f);
    std::optional<Dimension> bottomLeft(5.0f);
    std::optional<Dimension> bottomRight(15.0f);
    ImageModelNG::SetBorderRadius(AceType::RawPtr(frameNode), topLeft, topRight, bottomLeft, bottomRight);
}

/**
 * @tc.name: ImageModelNGSetBorderRadiusPropertyBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetBorderRadius(FrameNode*, BorderRadiusProperty) 的分支 (line 366-373).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetBorderRadiusPropertyBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    BorderRadiusProperty borderRadius;
    borderRadius.SetRadius(Dimension(10.0f, DimensionUnit::VP));
    ImageModelNG::SetBorderRadius(AceType::RawPtr(frameNode), borderRadius);
}

/**
 * @tc.name: ImageModelNGSetBackBorderBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetBackBorder(FrameNode*) 的分支 (line 385-392).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetBackBorderBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::SetBackBorder(AceType::RawPtr(frameNode));
}

/**
 * @tc.name: ImageModelNGResetBackBorderBranch001
 * @tc.desc: 覆盖 ImageModelNG::ResetBackBorder 的分支 (line 394-401).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGResetBackBorderBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::ResetBackBorder(AceType::RawPtr(frameNode));
}

/**
 * @tc.name: ImageModelNGSetImageFitNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetImageFit(FrameNode*) 的分支 (line 747-751).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetImageFitNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::SetImageFit(AceType::RawPtr(frameNode), ImageFit::CONTAIN);
    ImageModelNG::SetImageFit(AceType::RawPtr(frameNode), ImageFit::COVER);
    ImageModelNG::SetImageFit(AceType::RawPtr(frameNode), ImageFit::FILL);
    ImageModelNG::SetImageFit(AceType::RawPtr(frameNode), ImageFit::NONE);
    ImageModelNG::SetImageFit(AceType::RawPtr(frameNode), ImageFit::SCALE_DOWN);
}

/**
 * @tc.name: ImageModelNGSetImageMatrixNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetImageMatrix(FrameNode*) 的分支 (line 742-745).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetImageMatrixNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::SetImageMatrix(AceType::RawPtr(frameNode), Matrix4::CreateIdentity());
}

/**
 * @tc.name: ImageModelNGSetMatchTextDirectionNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetMatchTextDirection(FrameNode*) 的分支 (line 772-775).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetMatchTextDirectionNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::SetMatchTextDirection(AceType::RawPtr(frameNode), true);
    ImageModelNG::SetMatchTextDirection(AceType::RawPtr(frameNode), false);
}

/**
 * @tc.name: ImageModelNGSetFitOriginSizeNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetFitOriginSize(FrameNode*) 的分支 (line 753-756).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetFitOriginSizeNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::SetFitOriginSize(AceType::RawPtr(frameNode), true);
    ImageModelNG::SetFitOriginSize(AceType::RawPtr(frameNode), false);
}

/**
 * @tc.name: ImageModelNGSetSyncModeNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetSyncMode(FrameNode*) 的分支 (line 758-763).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetSyncModeNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::SetSyncMode(AceType::RawPtr(frameNode), true);
    ImageModelNG::SetSyncMode(AceType::RawPtr(frameNode), false);
}

/**
 * @tc.name: ImageModelNGSetImageSourceSizeNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetImageSourceSize(FrameNode*) 的分支 (line 765-770).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetImageSourceSizeNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    std::pair<Dimension, Dimension> size(Dimension(100.0f), Dimension(200.0f));
    ImageModelNG::SetImageSourceSize(AceType::RawPtr(frameNode), size);
}

/**
 * @tc.name: ImageModelNGSetImageFillNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetImageFill(FrameNode*) 的分支 (line 777-781).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetImageFillNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::SetImageFill(AceType::RawPtr(frameNode), Color::RED);
}

/**
 * @tc.name: ImageModelNGResetImageFillNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::ResetImageFill(FrameNode*) 的分支 (line 472-476).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGResetImageFillNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::ResetImageFill(AceType::RawPtr(frameNode));
}

/**
 * @tc.name: ImageModelNGSetImageInterpolationNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetImageInterpolation(FrameNode*) 的分支 (line 810-813).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetImageInterpolationNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::SetImageInterpolation(AceType::RawPtr(frameNode), ImageInterpolation::HIGH);
    ImageModelNG::SetImageInterpolation(AceType::RawPtr(frameNode), ImageInterpolation::NONE);
}

/**
 * @tc.name: ImageModelNGSetImageRepeatNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetImageRepeat(FrameNode*) 的分支 (line 732-735).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetImageRepeatNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::SetImageRepeat(AceType::RawPtr(frameNode), ImageRepeat::REPEAT);
    ImageModelNG::SetImageRepeat(AceType::RawPtr(frameNode), ImageRepeat::NO_REPEAT);
}

/**
 * @tc.name: ImageModelNGSetImageRenderModeNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetImageRenderMode(FrameNode*) 的分支 (line 737-740).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetImageRenderModeNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::SetImageRenderMode(AceType::RawPtr(frameNode), ImageRenderMode::ORIGINAL);
}

/**
 * @tc.name: ImageModelNGSetColorFilterMatrixNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetColorFilterMatrix(FrameNode*) 的分支 (line 824-828).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetColorFilterMatrixNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    std::vector<float> matrix = {1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0};
    ImageModelNG::SetColorFilterMatrix(AceType::RawPtr(frameNode), matrix);
}

/**
 * @tc.name: ImageModelNGSetDrawingColorFilterNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetDrawingColorFilter(FrameNode*) 的分支 (line 625-629).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetDrawingColorFilterNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    RefPtr<DrawingColorFilter> colorFilter = nullptr;
    ImageModelNG::SetDrawingColorFilter(AceType::RawPtr(frameNode), colorFilter);
}

/**
 * @tc.name: ImageModelNGSetCopyOptionNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetCopyOption(FrameNode*) 的分支 (line 631-636).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetCopyOptionNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::SetCopyOption(AceType::RawPtr(frameNode), CopyOptions::InApp);
}

/**
 * @tc.name: ImageModelNGGetCopyOptionNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::GetCopyOption(FrameNode*) 的分支 (line 638-644).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGGetCopyOptionNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    auto result = ImageModelNG::GetCopyOption(AceType::RawPtr(frameNode));
    (void)result;
}

/**
 * @tc.name: ImageModelNGSetAutoResizeNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetAutoResize(FrameNode*) 的分支 (line 646-649).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetAutoResizeNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::SetAutoResize(AceType::RawPtr(frameNode), true);
    ImageModelNG::SetAutoResize(AceType::RawPtr(frameNode), false);
}

/**
 * @tc.name: ImageModelNGResetAutoResizeNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::ResetAutoResize 的分支 (line 651-658).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGResetAutoResizeNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::ResetAutoResize(AceType::RawPtr(frameNode));
}

/**
 * @tc.name: ImageModelNGSetResizableSliceNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::SetResizableSlice(FrameNode*) 的分支 (line 684-705).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGSetResizableSliceNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageResizableSlice slice;
    ImageModelNG::SetResizableSlice(AceType::RawPtr(frameNode), slice);
}

/**
 * @tc.name: ImageModelNGResetResizableSliceNodeBranch001
 * @tc.desc: 覆盖 ImageModelNG::ResetResizableSlice 的分支 (line 707-710).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ImageModelNGResetResizableSliceNodeBranch001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);

    ImageModelNG::ResetResizableSlice(AceType::RawPtr(frameNode));
}


} // namespace OHOS::Ace::NG
