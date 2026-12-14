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

    std::vector<float> colorFilter = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                                     0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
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
