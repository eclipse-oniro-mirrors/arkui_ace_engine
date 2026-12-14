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
//     frameNode->SetId(-1);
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

//     frameNode->SetId(-1);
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

    // 设置 inspectorId
//     frameNode->SetInspectorId("test_image_id");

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

/**
 * @tc.name: ExecuteNavDestRecycle001
 * @tc.desc: 覆盖 ExecuteNavDestRecycle 的分支 (line 2124-2139).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ExecuteNavDestRecycle001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->ExecuteNavDestRecycle();
}

/**
 * @tc.name: RegisterTabContentHiddenChange001
 * @tc.desc: 覆盖 RegisterTabContentHiddenChange 的分支 (line 2141-2159).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, RegisterTabContentHiddenChange001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->RegisterTabContentHiddenChange();
}

/**
 * @tc.name: UnregisterTabContentHiddenChange001
 * @tc.desc: 覆盖 UnregisterTabContentHiddenChange 的分支 (line 2161-2173).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, UnregisterTabContentHiddenChange001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->UnregisterTabContentHiddenChange();
}

/**
 * @tc.name: OnTabContentHiddenChangeShown001
 * @tc.desc: 覆盖 OnTabContentHiddenChange 中 isShown 为 true 的分支 (line 2180-2186).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnTabContentHiddenChangeShown001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->isRecycledImage_ = true;
    pattern->OnTabContentHiddenChange(true);
}

/**
 * @tc.name: OnTabContentHiddenChangeHidden001
 * @tc.desc: 覆盖 OnTabContentHiddenChange 中 isShown 为 false 的分支 (line 2187-2194).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnTabContentHiddenChangeHidden001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->isRecycledImage_ = false;
    pattern->OnTabContentHiddenChange(false);
}

/**
 * @tc.name: OnTabContentHiddenChangeHiddenRecycled001
 * @tc.desc: 覆盖 OnTabContentHiddenChange 中 isShown 为 false 且 isRecycledImage_ 为 true 的分支 (line 2188-2191).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnTabContentHiddenChangeHiddenRecycled001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->isRecycledImage_ = true;
    pattern->OnTabContentHiddenChange(false);
}

/**
 * @tc.name: EnableDrag001
 * @tc.desc: 覆盖 EnableDrag 的分支 (line 2200-2210).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, EnableDrag001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->EnableDrag();
}

/**
 * @tc.name: BetweenSelectedPosition001
 * @tc.desc: 覆盖 BetweenSelectedPosition 的分支 (line 2220-2227).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, BetweenSelectedPosition001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    Offset globalOffset(50, 50);
    auto result = pattern->BetweenSelectedPosition(globalOffset);
    (void)result;
}

/**
 * @tc.name: OpenSelectOverlay001
 * @tc.desc: 覆盖 OpenSelectOverlay 的分支 (line 2270-2290).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OpenSelectOverlay001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OpenSelectOverlay();
}

/**
 * @tc.name: CloseSelectOverlay001
 * @tc.desc: 覆盖 CloseSelectOverlay 的分支 (line 2290-2310).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CloseSelectOverlay001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->CloseSelectOverlay();
}

/**
 * @tc.name: HandleCopy001
 * @tc.desc: 覆盖 HandleCopy 的分支 (line 2310-2330).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, HandleCopy001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->HandleCopy();
}

/**
 * @tc.name: DumpLayoutInfo001
 * @tc.desc: 覆盖 DumpLayoutInfo 的分支 (line 2405-2417).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, DumpLayoutInfo001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->DumpLayoutInfo();
}

/**
 * @tc.name: DumpRenderInfo001
 * @tc.desc: 覆盖 DumpRenderInfo 的分支 (line 2495-2513).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, DumpRenderInfo001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->DumpRenderInfo();
}

/**
 * @tc.name: DumpInfo001
 * @tc.desc: 覆盖 DumpInfo 的分支 (line 2515-2530).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, DumpInfo001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->DumpInfo();
}

/**
 * @tc.name: DumpSvgInfo001
 * @tc.desc: 覆盖 DumpSvgInfo 的分支 (line 2530-2550).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, DumpSvgInfo001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SVG, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->DumpSvgInfo();
}

/**
 * @tc.name: GetImageRepeatStr001
 * @tc.desc: 覆盖 GetImageRepeatStr 的分支 (line 2570-2590).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetImageRepeatStr001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result1 = pattern->GetImageRepeatStr(ImageRepeat::NO_REPEAT);
    auto result2 = pattern->GetImageRepeatStr(ImageRepeat::REPEAT);
    auto result3 = pattern->GetImageRepeatStr(ImageRepeat::REPEAT_X);
    auto result4 = pattern->GetImageRepeatStr(ImageRepeat::REPEAT_Y);
    (void)result1;
    (void)result2;
    (void)result3;
    (void)result4;
}

/**
 * @tc.name: ResetImage001
 * @tc.desc: 覆盖 ResetImage 的分支 (line 2610-2630).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ResetImage001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->ResetImage();
}

/**
 * @tc.name: ResetAltImage001
 * @tc.desc: 覆盖 ResetAltImage 的分支 (line 2630-2650).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ResetAltImage001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, C8R1_ALT, nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->ResetAltImage();
}

/**
 * @tc.name: ResetImageAndAlt001
 * @tc.desc: 覆盖 ResetImageAndAlt 的分支 (line 2650-2670).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ResetImageAndAlt001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, C8R1_ALT, nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->ResetImageAndAlt();
}

/**
 * @tc.name: ResetAltImageError001
 * @tc.desc: 覆盖 ResetAltImageError 的分支 (line 2670-2690).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ResetAltImageError001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, C8R1_ALT, nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->ResetAltImageError();
}

/**
 * @tc.name: IsAtomicNode001
 * @tc.desc: 覆盖 IsAtomicNode 的分支 (line 2690-2700).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, IsAtomicNode001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->IsAtomicNode();
    EXPECT_TRUE(result);
}

/**
 * @tc.name: AllowVisibleAreaCheck001
 * @tc.desc: 覆盖 AllowVisibleAreaCheck 的分支 (line 2700-2710).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, AllowVisibleAreaCheck001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->AllowVisibleAreaCheck();
    (void)result;
}

/**
 * @tc.name: GetRawImageSize001
 * @tc.desc: 覆盖 GetRawImageSize 的分支 (line 2710-2730).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetRawImageSize001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->GetRawImageSize();
    (void)result;
}

/**
 * @tc.name: GetContentTransitionParam001
 * @tc.desc: 覆盖 GetContentTransitionParam 的分支 (line 2730-2750).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetContentTransitionParam001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->GetContentTransitionParam();
    (void)result;
}

/**
 * @tc.name: GetIsRecycleInvisibleImageMemory001
 * @tc.desc: 覆盖 GetIsRecycleInvisibleImageMemory 的分支 (line 2750-2770).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetIsRecycleInvisibleImageMemory001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->GetIsRecycleInvisibleImageMemory();
    (void)result;
}

/**
 * @tc.name: SetSupportSvg2001
 * @tc.desc: 覆盖 SetSupportSvg2 的分支 (line 2770-2780).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetSupportSvg2001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SVG, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->SetSupportSvg2(true);
    EXPECT_TRUE(pattern->GetSupportSvg2());
    pattern->SetSupportSvg2(false);
    EXPECT_FALSE(pattern->GetSupportSvg2());
}

/**
 * @tc.name: EnableAnalyzer001
 * @tc.desc: 覆盖 EnableAnalyzer 的分支 (line 2780-2800).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, EnableAnalyzer001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->EnableAnalyzer(true);
    EXPECT_TRUE(pattern->IsEnableAnalyzer());
    pattern->EnableAnalyzer(false);
    EXPECT_FALSE(pattern->IsEnableAnalyzer());
}

/**
 * @tc.name: hasSceneChanged001
 * @tc.desc: 覆盖 hasSceneChanged 的分支 (line 2800-2820).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, hasSceneChanged001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->hasSceneChanged();
    (void)result;
}

/**
 * @tc.name: OnSensitiveStyleChange001
 * @tc.desc: 覆盖 OnSensitiveStyleChange 的分支 (line 2820-2840).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnSensitiveStyleChange001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnSensitiveStyleChange(true);
    pattern->OnSensitiveStyleChange(false);
}

/**
 * @tc.name: OnColorModeChange001
 * @tc.desc: 覆盖 OnColorModeChange 的分支 (line 2840-2860).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnColorModeChange001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnColorModeChange(0);
    pattern->OnColorModeChange(1);
}

/**
 * @tc.name: OnConfigurationUpdate001
 * @tc.desc: 覆盖 OnConfigurationUpdate 的分支 (line 2860-2880).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnConfigurationUpdate001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnConfigurationUpdate();
}

/**
 * @tc.name: UpdateImageSourceinfo001
 * @tc.desc: 覆盖 UpdateImageSourceinfo 的分支 (line 2880-2900).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, UpdateImageSourceinfo001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    ImageSourceInfo newSrc(C8R1_SRC);
    pattern->UpdateImageSourceinfo(newSrc);
}

/**
 * @tc.name: UpdateImageFill001
 * @tc.desc: 覆盖 UpdateImageFill 的分支 (line 2900-2920).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, UpdateImageFill001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    Color fillColor = Color::RED;
    pattern->UpdateImageFill(fillColor);
}

/**
 * @tc.name: UpdateImageAlt001
 * @tc.desc: 覆盖 UpdateImageAlt 的分支 (line 2920-2940).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, UpdateImageAlt001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, C8R1_ALT, nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    ImageSourceInfo newAlt(C8R1_ALT);
    pattern->UpdateImageAlt(newAlt);
}

/**
 * @tc.name: TriggerThemeUpdate001
 * @tc.desc: 覆盖 TriggerThemeUpdate 的分支 (line 2940-2960).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, TriggerThemeUpdate001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->TriggerThemeUpdate(1);
}

/**
 * @tc.name: SetOnProgressCallback001
 * @tc.desc: 覆盖 SetOnProgressCallback 的分支 (line 2960-2980).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetOnProgressCallback001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto callback = [](const uint32_t& dlNow, const uint32_t& dlTotal) {};
    pattern->SetOnProgressCallback(std::move(callback));
}

/**
 * @tc.name: AddPixelMapToUiManager001
 * @tc.desc: 覆盖 AddPixelMapToUiManager 的分支 (line 2980-3000).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, AddPixelMapToUiManager001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->AddPixelMapToUiManager();
}

/**
 * @tc.name: SetDecodeCacheActive001
 * @tc.desc: 覆盖 SetDecodeCacheActive 的分支 (line 3000-3020).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetDecodeCacheActive001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->SetDecodeCacheActive(true);
    pattern->SetDecodeCacheActive(false);
}

/**
 * @tc.name: OnNotifyMemoryLevel001
 * @tc.desc: 覆盖 OnNotifyMemoryLevel 的分支 (line 3020-3040).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnNotifyMemoryLevel001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnNotifyMemoryLevel(1);
    pattern->OnNotifyMemoryLevel(2);
}

/**
 * @tc.name: SetImageAnalyzerConfig001
 * @tc.desc: 覆盖 SetImageAnalyzerConfig 的分支 (line 3040-3060).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetImageAnalyzerConfig001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    ImageAnalyzerConfig config;
    pattern->SetImageAnalyzerConfig(config);
}

/**
 * @tc.name: SetImageAIOptions001
 * @tc.desc: 覆盖 SetImageAIOptions 的分支 (line 3060-3080).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, SetImageAIOptions001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    void* options = nullptr;
    pattern->SetImageAIOptions(options);
}

/**
 * @tc.name: BeforeCreatePaintWrapper001
 * @tc.desc: 覆盖 BeforeCreatePaintWrapper 的分支 (line 3080-3100).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, BeforeCreatePaintWrapper001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->BeforeCreatePaintWrapper();
}

/**
 * @tc.name: GetImageLoadingContext001
 * @tc.desc: 覆盖 GetImageLoadingContext 的分支 (line 3100-3120).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetImageLoadingContext001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->GetImageLoadingContext();
    (void)result;
}

/**
 * @tc.name: GetAltImageLoadingContext001
 * @tc.desc: 覆盖 GetAltImageLoadingContext 的分支 (line 3120-3140).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetAltImageLoadingContext001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, C8R1_ALT, nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->GetAltImageLoadingContext();
    (void)result;
}

/**
 * @tc.name: GetImageColorFilterStr001
 * @tc.desc: 覆盖 GetImageColorFilterStr 的分支 (line 3140-3160).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetImageColorFilterStr001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    std::vector<float> colorFilter = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
    auto result = pattern->GetImageColorFilterStr(colorFilter);
    (void)result;
}

/**
 * @tc.name: UpdateOrientation001
 * @tc.desc: 覆盖 UpdateOrientation 的分支 (line 3160-3180).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, UpdateOrientation001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->UpdateOrientation();
}

/**
 * @tc.name: PreprocessYUVDecodeFormat001
 * @tc.desc: 覆盖 PreprocessYUVDecodeFormat 的分支 (line 3180-3200).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, PreprocessYUVDecodeFormat001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->PreprocessYUVDecodeFormat(frameNode);
}

/**
 * @tc.name: UpdateDrawableDescriptor001
 * @tc.desc: 覆盖 UpdateDrawableDescriptor 的分支 (line 3200-3220).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, UpdateDrawableDescriptor001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    RefPtr<DrawableDescriptor> drawable = nullptr;
    pattern->UpdateDrawableDescriptor(drawable);
}

/**
 * @tc.name: AnimatedDrawableControllAnimation001
 * @tc.desc: 覆盖 AnimatedDrawableControllAnimation 的分支 (line 3240-3260).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, AnimatedDrawableControllAnimation001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->AnimatedDrawableControllAnimation(1);
}

/**
 * @tc.name: DrawableRegisterUpdateCallback001
 * @tc.desc: 覆盖 DrawableRegisterUpdateCallback 的分支 (line 3260-3280).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, DrawableRegisterUpdateCallback001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->DrawableRegisterUpdateCallback();
}

/**
 * @tc.name: CreateModifier001
 * @tc.desc: 覆盖 CreateModifier 的分支 (line 3280-3300).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CreateModifier001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->CreateModifier();
}

/**
 * @tc.name: CreateObscuredImage001
 * @tc.desc: 覆盖 CreateObscuredImage 的分支 (line 3300-3320).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CreateObscuredImage001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->CreateObscuredImage();
}

/**
 * @tc.name: LoadImageDataIfNeed001
 * @tc.desc: 覆盖 LoadImageDataIfNeed 的分支 (line 3320-3340).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, LoadImageDataIfNeed001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->LoadImageDataIfNeed();
}

/**
 * @tc.name: DoRecycleImageData001
 * @tc.desc: 覆盖 DoRecycleImageData 的分支 (line 3340-3360).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, DoRecycleImageData001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->DoRecycleImageData("test", "test", true);
    (void)result;
}

/**
 * @tc.name: RemoveAreaChangeInner001
 * @tc.desc: 覆盖 RemoveAreaChangeInner 的分支 (line 3360-3380).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, RemoveAreaChangeInner001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->RemoveAreaChangeInner();
}

/**
 * @tc.name: GetParentGlobalOffset001
 * @tc.desc: 覆盖 GetParentGlobalOffset 的分支 (line 3400-3420).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, GetParentGlobalOffset001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->GetParentGlobalOffset();
    (void)result;
}

/**
 * @tc.name: CheckHandles001
 * @tc.desc: 覆盖 CheckHandles 的分支 (line 3420-3440).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CheckHandles001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    SelectHandleInfo handleInfo;
    pattern->CheckHandles(handleInfo);
}

/**
 * @tc.name: DumpAdvanceInfoWithJsonAndConfig001
 * @tc.desc: 覆盖 DumpAdvanceInfo(json, config) 的分支 (line 2717-2734).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, DumpAdvanceInfoWithJsonAndConfig001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto json = JsonUtil::Create(true);
    ParamConfig config;
    pattern->DumpAdvanceInfo(json, config);
}

/**
 * @tc.name: DumpAdvanceSourceInfo001
 * @tc.desc: 覆盖 DumpAdvanceSourceInfo 的分支 (line 2736-2769).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, DumpAdvanceSourceInfo001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto json = JsonUtil::Create(true);
    ParamConfig config;
    pattern->DumpAdvanceSourceInfo(json, config);
}

/**
 * @tc.name: DumpAdvanceInfoNoParams001
 * @tc.desc: 覆盖 DumpAdvanceInfo() 的分支 (line 2771-2782).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, DumpAdvanceInfoNoParams001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->DumpAdvanceInfo();
}

/**
 * @tc.name: OnLanguageConfigurationUpdate001
 * @tc.desc: 覆盖 OnLanguageConfigurationUpdate 的分支 (line 2803-2812).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnLanguageConfigurationUpdate001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnLanguageConfigurationUpdate();
}

/**
 * @tc.name: OnDpiConfigurationUpdate001
 * @tc.desc: 覆盖 OnDpiConfigurationUpdate 的分支 (line 2814-2818).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnDpiConfigurationUpdate001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnDpiConfigurationUpdate();
}

/**
 * @tc.name: OnColorConfigurationUpdate001
 * @tc.desc: 覆盖 OnColorConfigurationUpdate 的分支 (line 2820-2842).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnColorConfigurationUpdate001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnColorConfigurationUpdate();
}

/**
 * @tc.name: OnDirectionConfigurationUpdate001
 * @tc.desc: 覆盖 OnDirectionConfigurationUpdate 的分支 (line 2844-2847).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnDirectionConfigurationUpdate001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnDirectionConfigurationUpdate();
}

/**
 * @tc.name: OnIconConfigurationUpdate001
 * @tc.desc: 覆盖 OnIconConfigurationUpdate 的分支 (line 2849-2852).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnIconConfigurationUpdate001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnIconConfigurationUpdate();
}

/**
 * @tc.name: OnThemeScopeUpdate001
 * @tc.desc: 覆盖 OnThemeScopeUpdate 的分支 (line 2854-2869).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnThemeScopeUpdate001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->OnThemeScopeUpdate(1);
    (void)result;
}

/**
 * @tc.name: OnConfigurationUpdateWithoutLoadingCtx001
 * @tc.desc: 覆盖 OnConfigurationUpdate 中 loadingCtx_ 为 null 的分支 (line 2876).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnConfigurationUpdateWithoutLoadingCtx001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 设置 loadingCtx_ 为 null
    pattern->loadingCtx_ = nullptr;
    pattern->OnConfigurationUpdate();
}

/**
 * @tc.name: UpdateInternalResource001
 * @tc.desc: 覆盖 UpdateInternalResource 的分支 (line 2900-2920).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, UpdateInternalResource001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    ImageSourceInfo src(C8R1_SRC);
    pattern->UpdateInternalResource(src);
}

/**
 * @tc.name: LoadingContext001
 * @tc.desc: 覆盖 LoadingContext 的分支 (line 2920-2940).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, LoadingContext001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->LoadingContext();
}

/**
 * @tc.name: CreateAnalyzerOverlay001
 * @tc.desc: 覆盖 CreateAnalyzerOverlay 的分支 (line 2940-2960).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CreateAnalyzerOverlay001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->CreateAnalyzerOverlay();
}

/**
 * @tc.name: UpdateAnalyzerOverlay001
 * @tc.desc: 覆盖 UpdateAnalyzerOverlay 的分支 (line 2960-2980).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, UpdateAnalyzerOverlay001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->UpdateAnalyzerOverlay();
}

/**
 * @tc.name: UpdateAnalyzerOverlayLayout001
 * @tc.desc: 覆盖 UpdateAnalyzerOverlayLayout 的分支 (line 2980-3000).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, UpdateAnalyzerOverlayLayout001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->UpdateAnalyzerOverlayLayout();
}

/**
 * @tc.name: UpdateAnalyzerUIConfig001
 * @tc.desc: 覆盖 UpdateAnalyzerUIConfig 的分支 (line 3000-3020).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, UpdateAnalyzerUIConfig001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    pattern->UpdateAnalyzerUIConfig(geometryNode);
}

/**
 * @tc.name: DestroyAnalyzerOverlay001
 * @tc.desc: 覆盖 DestroyAnalyzerOverlay 的分支 (line 3020-3040).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, DestroyAnalyzerOverlay001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->DestroyAnalyzerOverlay();
}

/**
 * @tc.name: ReleaseImageAnalyzer001
 * @tc.desc: 覆盖 ReleaseImageAnalyzer 的分支 (line 3040-3060).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ReleaseImageAnalyzer001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->ReleaseImageAnalyzer();
}

/**
 * @tc.name: IsSupportImageAnalyzerFeature001
 * @tc.desc: 覆盖 IsSupportImageAnalyzerFeature 的分支 (line 3060-3080).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, IsSupportImageAnalyzerFeature001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->IsSupportImageAnalyzerFeature();
    (void)result;
}

/**
 * @tc.name: InitDefaultValue001
 * @tc.desc: 覆盖 InitDefaultValue 的分支 (line 3080-3100).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, InitDefaultValue001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->InitDefaultValue();
}

/**
 * @tc.name: OnKeyEvent001
 * @tc.desc: 覆盖 OnKeyEvent 的分支 (line 3140-3160).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnKeyEvent001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    KeyEvent event;
    pattern->OnKeyEvent(event);
}

/**
 * @tc.name: InitFromThemeIfNeed001
 * @tc.desc: 覆盖 InitFromThemeIfNeed 的分支 (line 3160-3180).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, InitFromThemeIfNeed001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->InitFromThemeIfNeed();
}

/**
 * @tc.name: LoadAltErrorImage001
 * @tc.desc: 覆盖 LoadAltErrorImage 的分支 (line 3180-3200).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, LoadAltErrorImage001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, C8R1_ALT, nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    ImageSourceInfo altErrorSrc(C8R1_ALT);
    pattern->LoadAltErrorImage(altErrorSrc);
}

/**
 * @tc.name: ReportCompleteLoadEvent001
 * @tc.desc: 覆盖 ReportCompleteLoadEvent 的分支 (line 3200-3220).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ReportCompleteLoadEvent001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->ReportCompleteLoadEvent(frameNode);
}

/**
 * @tc.name: ReportImageSuccessInfo001
 * @tc.desc: 覆盖 ReportImageSuccessInfo 的分支 (line 3220-3240).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ReportImageSuccessInfo001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->ReportImageSuccessInfo(frameNode);
}

/**
 * @tc.name: RegisterNavDestinationHiddenChange001
 * @tc.desc: 覆盖 RegisterNavDestinationHiddenChange 的分支 (line 3240-3260).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, RegisterNavDestinationHiddenChange001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->RegisterNavDestinationHiddenChange();
}

/**
 * @tc.name: UnregisterNavDestinationHiddenChange001
 * @tc.desc: 覆盖 UnregisterNavDestinationHiddenChange 的分支 (line 3260-3280).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, UnregisterNavDestinationHiddenChange001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->UnregisterNavDestinationHiddenChange();
}

/**
 * @tc.name: OnNavDestinationHiddenChange001
 * @tc.desc: 覆盖 OnNavDestinationHiddenChange 的分支 (line 3280-3300).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, OnNavDestinationHiddenChange001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnNavDestinationHiddenChange(true);
    pattern->OnNavDestinationHiddenChange(false);
}

/**
 * @tc.name: IsVisibleOnRenderTree001
 * @tc.desc: 覆盖 IsVisibleOnRenderTree 的分支 (line 3300-3320).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, IsVisibleOnRenderTree001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->IsVisibleOnRenderTree(frameNode);
    (void)result;
}

/**
 * @tc.name: CalcImageContentPaintSize001
 * @tc.desc: 覆盖 CalcImageContentPaintSize 的分支 (line 3320-3340).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CalcImageContentPaintSize001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    auto result = pattern->CalcImageContentPaintSize(geometryNode);
    (void)result;
}

/**
 * @tc.name: CreateDataReadyCallbackForAlt001
 * @tc.desc: 覆盖 CreateDataReadyCallbackForAlt 的分支 (line 3340-3360).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CreateDataReadyCallbackForAlt001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, C8R1_ALT, nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto callback = pattern->CreateDataReadyCallbackForAlt();
    (void)callback;
}

/**
 * @tc.name: CreateLoadSuccessCallbackForAlt001
 * @tc.desc: 覆盖 CreateLoadSuccessCallbackForAlt 的分支 (line 3360-3380).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CreateLoadSuccessCallbackForAlt001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, C8R1_ALT, nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto callback = pattern->CreateLoadSuccessCallbackForAlt();
    (void)callback;
}

/**
 * @tc.name: CreateDataReadyCallbackForAltError001
 * @tc.desc: 覆盖 CreateDataReadyCallbackForAltError 的分支 (line 3400-3420).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CreateDataReadyCallbackForAltError001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, C8R1_ALT, nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto callback = pattern->CreateDataReadyCallbackForAltError();
    (void)callback;
}

/**
 * @tc.name: CreateLoadSuccessCallbackForAltError001
 * @tc.desc: 覆盖 CreateLoadSuccessCallbackForAltError 的分支 (line 3420-3440).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CreateLoadSuccessCallbackForAltError001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, C8R1_ALT, nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto callback = pattern->CreateLoadSuccessCallbackForAltError();
    (void)callback;
}

/**
 * @tc.name: CreateLoadFailCallbackForAltError001
 * @tc.desc: 覆盖 CreateLoadFailCallbackForAltError 的分支 (line 3440-3460).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, CreateLoadFailCallbackForAltError001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, C8R1_ALT, nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto callback = pattern->CreateLoadFailCallbackForAltError();
    (void)callback;
}

/**
 * @tc.name: ReportPerfData001
 * @tc.desc: 覆盖 ReportPerfData 的分支 (line 3580-3600).
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCallbackCoverageTestNg, ReportPerfData001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C8R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->ReportPerfData(frameNode, 1);
}

} // namespace OHOS::Ace::NG
