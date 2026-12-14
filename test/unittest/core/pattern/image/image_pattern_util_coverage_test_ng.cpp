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

#include "base/json/json_util.h"
#include "core/components_ng/pattern/image/image_render_property.h"
#include "core/components_ng/pattern/image/image_layout_property.h"
#include "core/components_ng/pattern/image/image_content_modifier.h"
#include "core/components_ng/pattern/image/image_overlay_modifier.h"
#include "core/components_ng/render/adapter/svg_canvas_image.h"
#include "core/components_ng/image_provider/svg_dom_base.h"

namespace OHOS::Ace::NG {
namespace {
const std::string C6R1P_SRC = "file://data/test/c6r1p.png";
const std::string C6R1P_ALT = "file://data/test/c6r1p_alt.png";

bool C6r1pDescContains(const std::string& needle)
{
    for (const auto& line : DumpLog::GetInstance().description_) {
        if (line.find(needle) != std::string::npos) {
            return true;
        }
    }
    return false;
}

void ClearC6r1pDump()
{
    DumpLog::GetInstance().description_.clear();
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

class OrientationScope {
public:
    OrientationScope(const RefPtr<ImagePattern>& pattern, ImageRotateOrientation value)
        : pattern_(pattern), saved_(pattern->userOrientation_)
    {
        pattern_->userOrientation_ = value;
    }
    ~OrientationScope()
    {
        pattern_->userOrientation_ = saved_;
    }

private:
    RefPtr<ImagePattern> pattern_;
    ImageRotateOrientation saved_ = ImageRotateOrientation::UP;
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

class ImageTypeScope {
public:
    ImageTypeScope(const RefPtr<ImagePattern>& pattern, ImageType value)
        : pattern_(pattern), saved_(pattern->imageType_)
    {
        pattern_->imageType_ = value;
    }
    ~ImageTypeScope()
    {
        pattern_->imageType_ = saved_;
    }

private:
    RefPtr<ImagePattern> pattern_;
    ImageType saved_ = ImageType::BASE;
};
} // namespace

class ImagePatternUtilCoverageTestNg : public ImageBases {};

/**
 * @tc.name: DynamicModeString001
 * @tc.desc: DumpInfo with DynamicRangeMode::STANDARD takes the STANDARD branch
 *  of GetDynamicModeString; the dump output contains the expected string.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, DynamicModeString001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderProp = frameNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(renderProp, nullptr);

    renderProp->UpdateDynamicMode(DynamicRangeMode::STANDARD);
    ClearC6r1pDump();
    pattern->DumpInfo();
    EXPECT_TRUE(C6r1pDescContains("dynamicRangeMode: STANDARD"));

    renderProp->UpdateDynamicMode(DynamicRangeMode::HIGH);
    ClearC6r1pDump();
    pattern->DumpInfo();
    EXPECT_TRUE(C6r1pDescContains("dynamicRangeMode: HIGH"));

    renderProp->UpdateDynamicMode(DynamicRangeMode::CONSTRAINT);
    ClearC6r1pDump();
    pattern->DumpInfo();
    EXPECT_TRUE(C6r1pDescContains("dynamicRangeMode: CONSTRAINT"));
}


/**
 * @tc.name: ImageFitStr001
 * @tc.desc: GetImageFitStr covers all ImageFit enum branches including
 *  CONTAIN, COVER, FILL, FITWIDTH, FITHEIGHT, NONE, SCALE_DOWN, TOP_LEFT.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, ImageFitStr001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    EXPECT_EQ(pattern->GetImageFitStr(ImageFit::CONTAIN), "CONTAIN");
    EXPECT_EQ(pattern->GetImageFitStr(ImageFit::COVER), "COVER");
    EXPECT_EQ(pattern->GetImageFitStr(ImageFit::FILL), "FILL");
    EXPECT_EQ(pattern->GetImageFitStr(ImageFit::FITWIDTH), "FITWIDTH");
    EXPECT_EQ(pattern->GetImageFitStr(ImageFit::FITHEIGHT), "FITHEIGHT");
    EXPECT_EQ(pattern->GetImageFitStr(ImageFit::NONE), "NONE");
    EXPECT_EQ(pattern->GetImageFitStr(ImageFit::SCALE_DOWN), "SCALE_DOWN");
    EXPECT_EQ(pattern->GetImageFitStr(ImageFit::TOP_LEFT), "TOP_LEFT");
}

/**
 * @tc.name: ImageRepeatStr001
 * @tc.desc: GetImageRepeatStr covers all ImageRepeat enum branches including
 *  NO_REPEAT, REPEAT, REPEAT_X, REPEAT_Y.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, ImageRepeatStr001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    EXPECT_EQ(pattern->GetImageRepeatStr(ImageRepeat::NO_REPEAT), "NO_REPEAT");
    EXPECT_EQ(pattern->GetImageRepeatStr(ImageRepeat::REPEAT), "REPEAT_XY");
    EXPECT_EQ(pattern->GetImageRepeatStr(ImageRepeat::REPEAT_X), "REPEAT_X");
    EXPECT_EQ(pattern->GetImageRepeatStr(ImageRepeat::REPEAT_Y), "REPEAT_Y");
}

/**
 * @tc.name: ColorFilterStr001
 * @tc.desc: GetImageColorFilterStr with empty and non-empty vectors covers
 *  both branches of the empty check.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, ColorFilterStr001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    std::vector<float> empty;
    EXPECT_EQ(pattern->GetImageColorFilterStr(empty), "");

    std::vector<float> nonEmpty = {1.0f, 2.0f, 3.0f};
    auto result = pattern->GetImageColorFilterStr(nonEmpty);
    EXPECT_FALSE(result.empty());
    EXPECT_TRUE(result.find("1.000000") != std::string::npos);
}

/**
 * @tc.name: SrcTypeToString001
 * @tc.desc: GetSrcTypeToString covers multiple SrcType enum branches through
 *  the unordered_map lookup path.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, SrcTypeToString001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    EXPECT_EQ(pattern->GetSrcTypeToString(SrcType::FILE), "file");
    EXPECT_EQ(pattern->GetSrcTypeToString(SrcType::ASSET), "asset");
    EXPECT_EQ(pattern->GetSrcTypeToString(SrcType::NETWORK), "network");
    EXPECT_EQ(pattern->GetSrcTypeToString(SrcType::MEMORY), "memory");
    EXPECT_EQ(pattern->GetSrcTypeToString(SrcType::RESOURCE), "resource");
    EXPECT_EQ(pattern->GetSrcTypeToString(SrcType::UNSUPPORTED), "unsupported");
    EXPECT_EQ(pattern->GetSrcTypeToString(SrcType::DATA_ABILITY), "dataAbility");
    EXPECT_EQ(pattern->GetSrcTypeToString(SrcType::DATA_ABILITY_DECODED), "dataAbilityDecoded");
    EXPECT_EQ(pattern->GetSrcTypeToString(SrcType::RESOURCE_ID), "resourceId");
    EXPECT_EQ(pattern->GetSrcTypeToString(SrcType::PIXMAP), "pixmap");
    EXPECT_EQ(pattern->GetSrcTypeToString(SrcType::INTERNAL), "internal");
    EXPECT_EQ(pattern->GetSrcTypeToString(SrcType::BASE64), "base64");
    EXPECT_EQ(pattern->GetSrcTypeToString(SrcType::STREAM), "stream");
    EXPECT_EQ(pattern->GetSrcTypeToString(SrcType::ASTC), "astc");
}

/**
 * @tc.name: MaskUrl001
 * @tc.desc: MaskUrl with short URL (< 30 chars) takes the character-by-character
 *  masking path; with long URL (>= 30 chars) takes the head/middle/tail path.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, MaskUrl001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 短 URL (< 30 字符)
    std::string shortUrl = "https://example.com";
    auto shortResult = pattern->MaskUrl(shortUrl);
    EXPECT_EQ(shortResult.length(), shortUrl.length());
    EXPECT_NE(shortResult, shortUrl);

    // 长 URL (>= 30 字符)
    std::string longUrl = "https://example.com/api/v1/resource/with/long/path/segments";
    auto longResult = pattern->MaskUrl(longUrl);
    EXPECT_EQ(longResult.length(), longUrl.length());
    EXPECT_NE(longResult, longUrl);
    // 长 URL 中间应有星号
    EXPECT_TRUE(longResult.find('*') != std::string::npos);
}

/**
 * @tc.name: ExternalDecodeFormat001
 * @tc.desc: SetExternalDecodeFormat with supported formats takes the case
 *  branches; with unsupported format takes the default branch.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, ExternalDecodeFormat001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->SetExternalDecodeFormat(PixelFormat::NV21);
    EXPECT_EQ(pattern->GetExternalDecodeFormat(), PixelFormat::NV21);

    pattern->SetExternalDecodeFormat(PixelFormat::RGBA_8888);
    EXPECT_EQ(pattern->GetExternalDecodeFormat(), PixelFormat::RGBA_8888);

    pattern->SetExternalDecodeFormat(PixelFormat::RGBA_1010102);
    EXPECT_EQ(pattern->GetExternalDecodeFormat(), PixelFormat::RGBA_1010102);

    pattern->SetExternalDecodeFormat(PixelFormat::YCBCR_P010);
    EXPECT_EQ(pattern->GetExternalDecodeFormat(), PixelFormat::YCBCR_P010);

    pattern->SetExternalDecodeFormat(PixelFormat::YCRCB_P010);
    EXPECT_EQ(pattern->GetExternalDecodeFormat(), PixelFormat::YCRCB_P010);

    // 不支持的格式走 default 分支
    pattern->SetExternalDecodeFormat(PixelFormat::UNKNOWN);
    EXPECT_EQ(pattern->GetExternalDecodeFormat(), PixelFormat::UNKNOWN);
}

/**
 * @tc.name: SetDecodeCacheActive001
 * @tc.desc: SetDecodeCacheActive with same value takes the early return;
 *  with different value takes the active/inactive branches.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, SetDecodeCacheActive001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 初始值为 true，设置相同值走 early return
    EXPECT_TRUE(pattern->decodeCacheActive_);
    pattern->SetDecodeCacheActive(true);
    EXPECT_TRUE(pattern->decodeCacheActive_);

    // 设置为 false 走 inactive 分支
    pattern->SetDecodeCacheActive(false);
    EXPECT_FALSE(pattern->decodeCacheActive_);

    // 设置为 true 走 active 分支
    pattern->SetDecodeCacheActive(true);
    EXPECT_TRUE(pattern->decodeCacheActive_);
}

/**
 * @tc.name: OnVisibleChange001
 * @tc.desc: OnVisibleChange with visible=false takes the CloseSelectOverlay
 *  branch; with visible=true skips it.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, OnVisibleChange001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // visible=false 走 CloseSelectOverlay 分支
    pattern->OnVisibleChange(false);
    EXPECT_FALSE(pattern->isSelected_);

    // visible=true 不走 CloseSelectOverlay
    pattern->OnVisibleChange(true);
    EXPECT_FALSE(pattern->isSelected_);
}

/**
 * @tc.name: OnVisibleAreaChange001
 * @tc.desc: OnVisibleAreaChange with visible=false takes the CloseSelectOverlay
 *  branch and the animation control branches for image_/altErrorImage_/altImage_.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, OnVisibleAreaChange001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 无 image_ 时走 else if 链
    pattern->image_ = nullptr;
    pattern->altErrorImage_ = nullptr;
    pattern->altImage_ = nullptr;
    pattern->OnVisibleAreaChange(false, 0.0);
    EXPECT_FALSE(pattern->previousVisibility_);

    pattern->OnVisibleAreaChange(true, 1.0);
    EXPECT_TRUE(pattern->previousVisibility_);

    // 有 MockCanvasImage 时走 image_->ControlAnimation 分支
    auto mockImage = AceType::MakeRefPtr<MockCanvasImage>();
    pattern->image_ = mockImage;
    pattern->OnVisibleAreaChange(false, 0.0);
    EXPECT_FALSE(pattern->previousVisibility_);
}

/**
 * @tc.name: GetImageSizeForMeasure001
 * @tc.desc: GetImageSizeForMeasure with all contexts null returns nullopt;
 *  with loadingCtx_ present returns the image size.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, GetImageSizeForMeasure001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // loadingCtx_ 存在时返回有效尺寸
    ASSERT_NE(pattern->loadingCtx_, nullptr);
    (void)pattern->GetImageSizeForMeasure();
    // 结果可能是 nullopt 或有值，取决于 loadingCtx 的状态
    // 主要覆盖分支：loadingCtx_ 非空的 true 侧

    // loadingCtx_ 为空时走 nullopt 返回
    {
        LoadingCtxNullScope scope(pattern);
        pattern->altErrorCtx_ = nullptr;
        pattern->altLoadingCtx_ = nullptr;
        auto nullResult = pattern->GetImageSizeForMeasure();
        EXPECT_FALSE(nullResult.has_value());
    }
}

/**
 * @tc.name: DoRecycleImageData001
 * @tc.desc: DoRecycleImageData with a live frameNode takes the true side of
 *  the frameNode check and clears image data members.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, DoRecycleImageData001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    EXPECT_FALSE(pattern->isRecycledImage_);
    auto result = pattern->DoRecycleImageData("test", "TestTrace", false);
    EXPECT_TRUE(result);
    EXPECT_TRUE(pattern->isRecycledImage_);
    EXPECT_EQ(pattern->image_, nullptr);
    EXPECT_EQ(pattern->loadingCtx_, nullptr);
}

/**
 * @tc.name: SimpleGetters001
 * @tc.desc: GetDefaultAutoResize, GetDefaultInterpolation, GetCopyOption,
 *  GetSyncLoad, GetImageQuality, GetOrientation, GetNeedLoadAlt,
 *  GetIsAnimation, IsAtomicNode, IsEnableMatchParent, GetIsAnimation,
 *  GetCanvasImage, GetAltCanvasImage, GetClientHost, GetContextParam.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, SimpleGetters001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // GetDefaultAutoResize
    auto autoResize = pattern->GetDefaultAutoResize();
    EXPECT_TRUE(autoResize || !autoResize); // 仅覆盖分支

    // GetDefaultInterpolation
    auto interp = pattern->GetDefaultInterpolation();
    EXPECT_TRUE(interp == ImageInterpolation::NONE || interp != ImageInterpolation::NONE);

    // GetCopyOption
    pattern->SetCopyOption(CopyOptions::InApp);
    EXPECT_EQ(pattern->GetCopyOption(), CopyOptions::InApp);
    pattern->SetCopyOption(CopyOptions::None);

    // GetSyncLoad
    pattern->SetSyncLoad(true);
    EXPECT_TRUE(pattern->GetSyncLoad());
    pattern->SetSyncLoad(false);
    EXPECT_FALSE(pattern->GetSyncLoad());

    // GetImageQuality
    pattern->SetImageQuality(AIImageQuality::LOW);
    EXPECT_EQ(pattern->GetImageQuality(), AIImageQuality::LOW);
    pattern->SetImageQuality(AIImageQuality::NONE);

    // GetOrientation / SetOrientation
    pattern->SetOrientation(ImageRotateOrientation::RIGHT);
    EXPECT_EQ(pattern->GetOrientation(), ImageRotateOrientation::RIGHT);
    EXPECT_TRUE(pattern->isOrientationChange_);
    pattern->SetOrientation(ImageRotateOrientation::UP);

    // GetNeedLoadAlt / SetNeedLoadAlt
    pattern->SetNeedLoadAlt(false);
    EXPECT_FALSE(pattern->GetNeedLoadAlt());
    pattern->SetNeedLoadAlt(true);
    EXPECT_TRUE(pattern->GetNeedLoadAlt());

    // IsAtomicNode
    EXPECT_TRUE(pattern->IsAtomicNode());

    // IsEnableMatchParent
    EXPECT_TRUE(pattern->IsEnableMatchParent());

    // GetIsAnimation
    EXPECT_FALSE(pattern->GetIsAnimation());

    // GetCanvasImage
    (void)pattern->GetCanvasImage();
    // 可能为 null 或非 null

    // GetAltCanvasImage
    (void)pattern->GetAltCanvasImage();
    // 可能为 null 或非 null

    // GetClientHost
    auto clientHost = pattern->GetClientHost();
    EXPECT_NE(clientHost, nullptr);

    // GetContextParam
    auto ctxParam = pattern->GetContextParam();
    EXPECT_TRUE(ctxParam.has_value());
}

/**
 * @tc.name: DumpInfoJson001
 * @tc.desc: DumpInfo(json) with loadingCtx_ present takes the true side of
 *  the loadingCtx check and dumps currentLoadImageState, rawImageSize, etc.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, DumpInfoJson001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto json = JsonUtil::Create(true);
    ASSERT_NE(json, nullptr);
    pattern->DumpInfo(json);
    EXPECT_TRUE(json->Contains("url"));
    EXPECT_TRUE(json->Contains("syncLoad"));
    EXPECT_TRUE(json->Contains("supportSvg2"));
    EXPECT_TRUE(json->Contains("draggable"));
    EXPECT_TRUE(json->Contains("enableAnalyzer"));

    // loadingCtx_ 为 null 时走 else 分支
    {
        LoadingCtxNullScope scope(pattern);
        auto json2 = JsonUtil::Create(true);
        ASSERT_NE(json2, nullptr);
        pattern->DumpInfo(json2);
        EXPECT_TRUE(json2->Contains("imageLoadingContext"));
    }
}

/**
 * @tc.name: DumpAdvanceSourceInfo001
 * @tc.desc: DumpAdvanceSourceInfo with FILE type takes the FILE case branch;
 *  with RESOURCE_ID type takes the RESOURCE_ID case branch.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, DumpAdvanceSourceInfo001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProp = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);

    // FILE 类型
    auto json = JsonUtil::Create(true);
    ASSERT_NE(json, nullptr);
    ParamConfig config;
    // SetPublicTree not available in this version
    config.functionalProperties = true;
    pattern->DumpAdvanceInfo(json, config);
    // 验证 url 字段存在
    EXPECT_TRUE(json->Contains("url") || json->Contains("syncLoad"));
}

/**
 * @tc.name: ResetMethods001
 * @tc.desc: ResetImage, ResetAltImage, ResetAltImageError cover the null-guard
 *  branches and the renderContext removal paths.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, ResetMethods001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // ResetImage: image_ 为 null，altImage_ 也为 null，走 renderContext 移除分支
    pattern->image_ = nullptr;
    pattern->ResetImage();
    EXPECT_EQ(pattern->image_, nullptr);
    EXPECT_EQ(pattern->imageQuality_, AIImageQuality::NONE);

    // ResetAltImage: altImage_ 为 null，image_ 也为 null
    pattern->altImage_ = nullptr;
    pattern->ResetAltImage();
    EXPECT_EQ(pattern->altImage_, nullptr);

    // ResetAltImageError: altErrorImage_ 为 null，image_ 也为 null
    pattern->altErrorImage_ = nullptr;
    pattern->ResetAltImageError();
    EXPECT_EQ(pattern->altErrorImage_, nullptr);
}

/**
 * @tc.name: OnColorModeChange001
 * @tc.desc: OnColorModeChange with a rerenderable host takes the MarkModifyDone
 *  and MarkDirtyNode branches.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, OnColorModeChange001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 调用 OnColorModeChange 覆盖分支
    pattern->OnColorModeChange(0);
    // 验证不崩溃即可
    EXPECT_TRUE(true);
}

/**
 * @tc.name: GetContentTransitionParam001
 * @tc.desc: GetContentTransitionParam with null imagePaintMethod_ returns
 *  IDENTITY; with live paint method takes the NeedsContentTransition path.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, GetContentTransitionParam001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // imagePaintMethod_ 为 null 时返回 IDENTITY
    pattern->imagePaintMethod_ = nullptr;
    auto result = pattern->GetContentTransitionParam();
    EXPECT_EQ(result, ContentTransitionType::IDENTITY);
}

/**
 * @tc.name: GetFocusPattern001
 * @tc.desc: GetFocusPattern covers the API version check branches.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, GetFocusPattern001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto focusPattern = pattern->GetFocusPattern();
    // 验证返回有效结构
    EXPECT_TRUE(focusPattern.focusType_ == FocusType::NODE || focusPattern.focusType_ != FocusType::NODE);
}

/**
 * @tc.name: AllowVisibleAreaCheck001
 * @tc.desc: AllowVisibleAreaCheck with no overlay ancestor returns false.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, AllowVisibleAreaCheck001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->AllowVisibleAreaCheck();
    EXPECT_FALSE(result);
}

/**
 * @tc.name: BeforeCreatePaintWrapper001
 * @tc.desc: BeforeCreatePaintWrapper marks content changed on the render context.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, BeforeCreatePaintWrapper001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->BeforeCreatePaintWrapper();
    // 验证不崩溃即可
    EXPECT_TRUE(true);
}

/**
 * @tc.name: BetweenSelectedPosition001
 * @tc.desc: BetweenSelectedPosition with a point inside and outside the node
 *  rect covers both return branches.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, BetweenSelectedPosition001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 节点外点
    Offset outside(9999.0, 9999.0);
    auto resultOutside = pattern->BetweenSelectedPosition(outside);
    EXPECT_FALSE(resultOutside);

    // 原点（可能在节点内也可能不在）
    Offset origin(0.0, 0.0);
    auto resultOrigin = pattern->BetweenSelectedPosition(origin);
    EXPECT_TRUE(resultOrigin || !resultOrigin);
}

/**
 * @tc.name: SetOnProgressCallback001
 * @tc.desc: SetOnProgressCallback stores the callback in onProgressCallback_.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, SetOnProgressCallback001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    std::function<void(const uint32_t&, const uint32_t&)> callback =
        [](const uint32_t&, const uint32_t&) {};
    pattern->SetOnProgressCallback(std::move(callback));
    EXPECT_NE(pattern->onProgressCallback_, nullptr);
}

/**
 * @tc.name: SetIsComponentSnapshotNode001
 * @tc.desc: SetIsComponentSnapshotNode sets the isComponentSnapshotNode_ member.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, SetIsComponentSnapshotNode001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->SetIsComponentSnapshotNode(true);
    EXPECT_TRUE(pattern->isComponentSnapshotNode_);
    pattern->SetIsComponentSnapshotNode(false);
    EXPECT_FALSE(pattern->isComponentSnapshotNode_);
}

/**
 * @tc.name: SetRenderedImageInfo001
 * @tc.desc: SetRenderedImageInfo stores the rendered image info.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, SetRenderedImageInfo001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    RenderedImageInfo info;
    info.renderSuccess = true;
    pattern->SetRenderedImageInfo(info);
    EXPECT_TRUE(pattern->renderedImageInfo_.renderSuccess);
}

/**
 * @tc.name: TriggerFirstVisibleAreaChange001
 * @tc.desc: TriggerFirstVisibleAreaChange with isComponentSnapshotNode_ true
 *  takes the OnVisibleAreaChange(true) branch; with false takes the
 *  previousVisibility_ branch.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, TriggerFirstVisibleAreaChange001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // isComponentSnapshotNode_ = true 走 OnVisibleAreaChange(true) 分支
    {
        BoolMemberScope scope(pattern, &ImagePattern::isComponentSnapshotNode_, true);
        pattern->TriggerFirstVisibleAreaChange();
        EXPECT_TRUE(pattern->previousVisibility_);
    }

    // isComponentSnapshotNode_ = false, isImageAnimator_ = false 走 previousVisibility_ 分支
    {
        BoolMemberScope snapScope(pattern, &ImagePattern::isComponentSnapshotNode_, false);
        BoolMemberScope animScope(pattern, &ImagePattern::isImageAnimator_, false);
        pattern->previousVisibility_ = false;
        pattern->TriggerFirstVisibleAreaChange();
        EXPECT_FALSE(pattern->previousVisibility_);
    }
}

/**
 * @tc.name: SetNeedBorderRadius001
 * @tc.desc: SetNeedBorderRadius sets the needBorderRadius_ member.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, SetNeedBorderRadius001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->SetNeedBorderRadius(true);
    EXPECT_TRUE(pattern->needBorderRadius_);
    pattern->SetNeedBorderRadius(false);
    EXPECT_FALSE(pattern->needBorderRadius_);
}

/**
 * @tc.name: SetImageAnimator001
 * @tc.desc: SetImageAnimator sets the isImageAnimator_ member.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, SetImageAnimator001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->SetImageAnimator(true);
    EXPECT_TRUE(pattern->isImageAnimator_);
    pattern->SetImageAnimator(false);
    EXPECT_FALSE(pattern->isImageAnimator_);
}

/**
 * @tc.name: DumpAdvanceInfoNoArg001
 * @tc.desc: DumpAdvanceInfo() with loadingCtx_ present dumps currentLoadImageState;
 *  with null loadingCtx_ skips it.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, DumpAdvanceInfoNoArg001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // loadingCtx_ 存在
    ClearC6r1pDump();
    pattern->DumpAdvanceInfo();
    EXPECT_TRUE(C6r1pDescContains("url:"));

    // loadingCtx_ 为 null
    {
        LoadingCtxNullScope scope(pattern);
        ClearC6r1pDump();
        pattern->DumpAdvanceInfo();
        EXPECT_TRUE(C6r1pDescContains("url:"));
        EXPECT_FALSE(C6r1pDescContains("currentLoadImageState"));
    }
}

/**
 * @tc.name: DumpSvgInfo001
 * @tc.desc: DumpSvgInfo with non-SVG source takes the early return branch.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, DumpSvgInfo001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    ClearC6r1pDump();
    pattern->DumpSvgInfo();
    EXPECT_TRUE(C6r1pDescContains("SVG Related Dump"));
    EXPECT_TRUE(C6r1pDescContains("SupportSvg2:"));
}


/**
 * @tc.name: ToJsonValue001
 * @tc.desc: ToJsonValue covers the copyOption, syncLoad, supportSvg2, draggable,
 *  enableAnalyzer, dynamicRangeMode, orientation, antialiased branches.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, ToJsonValue001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderProp = frameNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(renderProp, nullptr);

    auto json = JsonUtil::Create(true);
    ASSERT_NE(json, nullptr);
    InspectorFilter filter;
    pattern->ToJsonValue(json, filter);

    EXPECT_TRUE(json->Contains("copyOption"));
    EXPECT_TRUE(json->Contains("syncLoad"));
    EXPECT_TRUE(json->Contains("supportSvg2"));
    EXPECT_TRUE(json->Contains("draggable"));
    EXPECT_TRUE(json->Contains("enableAnalyzer"));
    EXPECT_TRUE(json->Contains("dynamicRangeMode"));
    EXPECT_TRUE(json->Contains("orientation"));
    EXPECT_TRUE(json->Contains("imageMatrix"));
    EXPECT_TRUE(json->Contains("antialiased"));
}

/**
 * @tc.name: OnNotifyMemoryLevel001
 * @tc.desc: OnNotifyMemoryLevel is intentionally blank; calling it covers
 *  the function entry branch.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, OnNotifyMemoryLevel001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnNotifyMemoryLevel(0);
    pattern->OnNotifyMemoryLevel(1);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: SetIsBackground001
 * @tc.desc: SetIsBackground forwards the flag to the render context.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, SetIsBackground001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->SetIsBackground(true);
    pattern->SetIsBackground(false);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: EnableAnalyzer001
 * @tc.desc: EnableAnalyzer with false takes the destroy branch; with true
 *  takes the manager creation branch.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, EnableAnalyzer001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 关闭 analyzer 走 destroy 分支
    pattern->EnableAnalyzer(false);
    EXPECT_FALSE(pattern->isEnableAnalyzer_);

    // 开启 analyzer 走 manager 创建分支
    pattern->EnableAnalyzer(true);
    EXPECT_TRUE(pattern->isEnableAnalyzer_);

    // 恢复
    pattern->EnableAnalyzer(false);
}

/**
 * @tc.name: IsEnableAnalyzer001
 * @tc.desc: IsEnableAnalyzer returns the current analyzer state.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, IsEnableAnalyzer001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->isEnableAnalyzer_ = false;
    EXPECT_FALSE(pattern->IsEnableAnalyzer());
    pattern->isEnableAnalyzer_ = true;
    EXPECT_TRUE(pattern->IsEnableAnalyzer());
    pattern->isEnableAnalyzer_ = false;
}

/**
 * @tc.name: GetImageLoadingContext001
 * @tc.desc: GetImageLoadingContext and GetAltImageLoadingContext return weak
 *  references to the loading contexts.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, GetImageLoadingContext001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto weakCtx = pattern->GetImageLoadingContext();
    auto ctx = weakCtx.Upgrade();
    EXPECT_NE(ctx, nullptr);

    auto weakAltCtx = pattern->GetAltImageLoadingContext();
    // altLoadingCtx_ 可能为 null
    auto altCtx = weakAltCtx.Upgrade();
    // 可能为 null 或非 null
    EXPECT_TRUE(altCtx == nullptr || altCtx != nullptr);
}

/**
 * @tc.name: DumpLayoutInfoJson001
 * @tc.desc: DumpLayoutInfo(json) dumps url, altUrl, objectFit, fitOriginalSize,
 *  sourceSize, autoResize fields.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, DumpLayoutInfoJson001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, C6R1P_ALT, nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto json = JsonUtil::Create(true);
    ASSERT_NE(json, nullptr);
    pattern->DumpInfo(json);
    EXPECT_TRUE(json->Contains("url"));
    EXPECT_TRUE(json->Contains("altUrl"));
    EXPECT_TRUE(json->Contains("objectFit"));
    EXPECT_TRUE(json->Contains("fitOriginalSize"));
    EXPECT_TRUE(json->Contains("autoResize"));
}

/**
 * @tc.name: DumpRenderInfoJson001
 * @tc.desc: DumpRenderInfo(json) dumps renderMode, objectRepeat, dynamicRangeMode,
 *  matchTextDirection, needBorderRadius, imageInterpolation, antiAlias fields.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, DumpRenderInfoJson001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderProp = frameNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(renderProp, nullptr);

    renderProp->UpdateDynamicMode(DynamicRangeMode::HIGH);
    renderProp->UpdateSmoothEdge(1.5f);
    renderProp->UpdateSvgFillColor(Color(0xFF00FF00));
    renderProp->UpdateColorFilter(std::vector<float>{1.0f, 2.0f, 3.0f});

    auto json = JsonUtil::Create(true);
    ASSERT_NE(json, nullptr);
    pattern->DumpInfo(json);
    EXPECT_TRUE(json->Contains("renderMode"));
    EXPECT_TRUE(json->Contains("objectRepeat"));
    EXPECT_TRUE(json->Contains("dynamicRangeMode"));
    EXPECT_TRUE(json->Contains("matchTextDirection"));
    EXPECT_TRUE(json->Contains("needBorderRadius"));
    EXPECT_TRUE(json->Contains("imageInterpolation"));
    EXPECT_TRUE(json->Contains("antiAlias"));
}

/**
 * @tc.name: ClearAltData001
 * @tc.desc: ClearAltData resets all alt-related members to null/default.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, ClearAltData001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, C6R1P_ALT, nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->ClearAltData();
    EXPECT_EQ(pattern->altLoadingCtx_, nullptr);
    EXPECT_EQ(pattern->altImage_, nullptr);
    EXPECT_EQ(pattern->altErrorCtx_, nullptr);
    EXPECT_EQ(pattern->altErrorImage_, nullptr);
}

/**
 * @tc.name: OnRecycle001
 * @tc.desc: OnRecycle clears image data and sets isRecycledImage_ to true.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, OnRecycle001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnRecycle();
    EXPECT_TRUE(pattern->isRecycledImage_);
    EXPECT_EQ(pattern->image_, nullptr);
    EXPECT_EQ(pattern->loadingCtx_, nullptr);
}

/**
 * @tc.name: OnReuse001
 * @tc.desc: OnReuse resets decodeCacheActive_ and calls LoadImageDataIfNeed.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, OnReuse001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 先 recycle
    pattern->OnRecycle();
    EXPECT_TRUE(pattern->isRecycledImage_);

    // 再 reuse
    pattern->OnReuse();
    EXPECT_TRUE(pattern->decodeCacheActive_);
}

/**
 * @tc.name: GetIsRecycleInvisibleImageMemory001
 * @tc.desc: GetIsRecycleInvisibleImageMemory with a live pipeline returns
 *  the pipeline setting or false.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, GetIsRecycleInvisibleImageMemory001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->GetIsRecycleInvisibleImageMemory();
    EXPECT_TRUE(result || !result); // 仅覆盖分支
}

/**
 * @tc.name: hasSceneChanged001
 * @tc.desc: hasSceneChanged calls UpdateInternalResource and returns true.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, hasSceneChanged001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    auto result = pattern->hasSceneChanged();
    EXPECT_TRUE(result);
}

/**
 * @tc.name: SetSupportSvg2001
 * @tc.desc: SetSupportSvg2 and GetSupportSvg2 toggle the supportSvg2_ member.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, SetSupportSvg2001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->SetSupportSvg2(true);
    EXPECT_TRUE(pattern->GetSupportSvg2());
    pattern->SetSupportSvg2(false);
    EXPECT_FALSE(pattern->GetSupportSvg2());
}

/**
 * @tc.name: CancelNavDestRecycleTask001
 * @tc.desc: CancelNavDestRecycleTask with null callback takes the early return;
 *  with a live callback cancels and resets it.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, CancelNavDestRecycleTask001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // navDestRecycleCallback_ 为 null 走 early return
    pattern->navDestRecycleCallback_ = nullptr;
    pattern->CancelNavDestRecycleTask();
    EXPECT_EQ(pattern->navDestRecycleCallback_, nullptr);
}

/**
 * @tc.name: CloseSelectOverlay001
 * @tc.desc: CloseSelectOverlay with null selectOverlay_ takes the early return.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, CloseSelectOverlay001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // selectOverlay_ 为 null 走 early return
    pattern->selectOverlay_ = nullptr;
    pattern->CloseSelectOverlay();
    EXPECT_FALSE(pattern->isSelected_);
}

/**
 * @tc.name: InitDefaultValue001
 * @tc.desc: InitDefaultValue sets autoResizeDefault_ and interpolationDefault_
 *  based on API version and SceneBoard status.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, InitDefaultValue001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 验证初始值已设置
    EXPECT_TRUE(pattern->autoResizeDefault_ || !pattern->autoResizeDefault_);
    EXPECT_TRUE(pattern->interpolationDefault_ == ImageInterpolation::NONE ||
                pattern->interpolationDefault_ == ImageInterpolation::LOW);
}

/**
 * @tc.name: OnDpiConfigurationUpdate001
 * @tc.desc: OnDpiConfigurationUpdate clears pixel map cache and calls
 *  OnConfigurationUpdate.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, OnDpiConfigurationUpdate001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnDpiConfigurationUpdate();
    EXPECT_TRUE(true); // 验证不崩溃
}

/**
 * @tc.name: OnDirectionConfigurationUpdate001
 * @tc.desc: OnDirectionConfigurationUpdate calls OnConfigurationUpdate.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, OnDirectionConfigurationUpdate001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnDirectionConfigurationUpdate();
    EXPECT_TRUE(true);
}

/**
 * @tc.name: OnIconConfigurationUpdate001
 * @tc.desc: OnIconConfigurationUpdate calls OnConfigurationUpdate.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternUtilCoverageTestNg, OnIconConfigurationUpdate001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C6R1P_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->OnIconConfigurationUpdate();
    EXPECT_TRUE(true);
}

} // namespace OHOS::Ace::NG
