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
#include "base/image/image_resizable_slice.h"
#include "core/components_ng/pattern/image/image_layout_property.h"
#include "core/components_ng/pattern/image/image_render_property.h"
#include "core/components_ng/pattern/text/text_model_ng.h"
#include "interfaces/inner_api/ace/ai/image_analyzer.h"

namespace OHOS::Ace::NG {

namespace {
const std::string COV2_SRC = "file://data/test/cov2.png";
const std::string COV2_ALT = "file://data/test/cov2_alt.png";
const std::string COV2_ALT2 = "file://data/test/cov2_alt2.png";
const std::string COV2_NET = "https://cov.test/alt_err.png";
const std::string COV2_RES_SRC = "/media/cov2_resource.png";

RefPtr<FrameNode> MakeGuardNode2()
{
    auto node = ImageBases::CreateImageNode(COV2_SRC, COV2_ALT);
    if (node) {
        node->layoutProperty_ = nullptr;
        node->paintProperty_ = nullptr;
    }
    return node;
}

class GuardPush2 {
public:
    explicit GuardPush2(const RefPtr<FrameNode>& node)
    {
        ViewStackProcessor::GetInstance()->Push(node);
    }
    ~GuardPush2()
    {
        ViewStackProcessor::GetInstance()->Pop();
    }
};

class CovDrawingLattice : public DrawingLattice {
    DECLARE_ACE_TYPE(CovDrawingLattice, DrawingLattice);
public:
    std::string DumpToString() override
    {
        return "cov2-lattice";
    }
    void* GetDrawingLatticeNative() override
    {
        return nullptr;
    }
    napi_value GetDrawingLatticeNapiValue(NativeEngine* nativeEngine) override
    {
        return nullptr;
    }
};

class CovDrawingColorFilter2 : public DrawingColorFilter {
    DECLARE_ACE_TYPE(CovDrawingColorFilter2, DrawingColorFilter);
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
    int32_t marker_ = 27;
};
} // namespace

class ImageModelNgCoverage2TestNg : public ImageBases {};

/**
 * @tc.name: ImageModelNgAltFamilyNodeDirectBattery001_AltSetterNullGuard001
 * @tc.desc: SetAlt null/guard test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg, ImageModelNgAltFamilyNodeDirectBattery001_AltSetterNullGuard001, TestSize.Level1)
{
    auto validNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNode2();
    ASSERT_NE(guardNode, nullptr);

    ImageModelNG::SetAlt(AceType::RawPtr(validNode), ImageSourceInfo(COV2_ALT2));
    EXPECT_EQ(ImageModelNG::GetAlt(AceType::RawPtr(validNode)).GetSrc(), COV2_ALT2);

    ImageModelNG::SetAlt(nullptr, ImageSourceInfo(COV2_SRC));
    EXPECT_EQ(ImageModelNG::GetAlt(AceType::RawPtr(validNode)).GetSrc(), COV2_ALT2);
    ImageModelNG::SetAlt(AceType::RawPtr(guardNode), ImageSourceInfo(COV2_SRC));
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    EXPECT_EQ(ImageModelNG::GetAlt(AceType::RawPtr(guardNode)).GetSrc(), "");
}

/**
 * @tc.name: ImageModelNgAltFamilyNodeDirectBattery001_AltPixelMapNullGuard001
 * @tc.desc: SetAltPixelMap null test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg,
    ImageModelNgAltFamilyNodeDirectBattery001_AltPixelMapNullGuard001, TestSize.Level1)
{
    auto validNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(validNode, nullptr);
    int32_t dummy = 0;

    ImageModelNG::SetAlt(AceType::RawPtr(validNode), ImageSourceInfo(COV2_ALT2));

    ImageModelNG::SetAltPixelMap(nullptr, &dummy);
    EXPECT_EQ(ImageModelNG::GetAlt(AceType::RawPtr(validNode)).GetSrc(), COV2_ALT2);
    ImageModelNG::SetAltPixelMap(AceType::RawPtr(validNode), nullptr);
    EXPECT_EQ(ImageModelNG::GetAlt(AceType::RawPtr(validNode)).GetSrc(), COV2_ALT2);
    ImageModelNG::SetAltPixelMap(AceType::RawPtr(validNode), &dummy);
    EXPECT_EQ(ImageModelNG::GetAlt(AceType::RawPtr(validNode)).GetSrc(), COV2_ALT2);
}

/**
 * @tc.name: ImageModelNgAltFamilyNodeDirectBattery001_DownloadProgressNullGuard001
 * @tc.desc: SetOnDownloadProgress null test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg,
    ImageModelNgAltFamilyNodeDirectBattery001_DownloadProgressNullGuard001, TestSize.Level1)
{
    auto validNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto pattern = validNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    TextModelNG text;
    text.Create(u"cov2");
    auto textNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(textNode, nullptr);

    auto onProgress = [](const uint32_t&, const uint32_t&) {};
    ImageModelNG::SetOnDownloadProgress(nullptr, onProgress);
    EXPECT_FALSE(static_cast<bool>(pattern->onProgressCallback_));
    ImageModelNG::SetOnDownloadProgress(AceType::RawPtr(textNode), onProgress);
    EXPECT_FALSE(static_cast<bool>(pattern->onProgressCallback_));
    EXPECT_EQ(ImageModelNG::GetSrc(AceType::RawPtr(textNode)).GetSrc(), "");
    ImageModelNG::SetOnDownloadProgress(AceType::RawPtr(validNode), onProgress);
    EXPECT_TRUE(static_cast<bool>(pattern->onProgressCallback_));
}

/**
 * @tc.name: ImageModelNgAltFamilyNodeDirectBattery001_ResizableLatticeNullGuard001
 * @tc.desc: SetResizableLattice/GetResizableLattice null test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg,
    ImageModelNgAltFamilyNodeDirectBattery001_ResizableLatticeNullGuard001, TestSize.Level1)
{
    auto validNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNode2();
    ASSERT_NE(guardNode, nullptr);

    auto lattice = AceType::MakeRefPtr<CovDrawingLattice>();
    ASSERT_NE(lattice, nullptr);
    EXPECT_EQ(ImageModelNG::GetResizableLattice(nullptr), nullptr);
    EXPECT_EQ(ImageModelNG::GetResizableLattice(AceType::RawPtr(guardNode)), nullptr);
    EXPECT_EQ(ImageModelNG::GetResizableLattice(AceType::RawPtr(validNode)), nullptr);
    ImageModelNG::SetResizableLattice(AceType::RawPtr(validNode), lattice);
    EXPECT_EQ(ImageModelNG::GetResizableLattice(AceType::RawPtr(validNode)).GetRawPtr(),
        AceType::RawPtr(lattice));
}

/**
 * @tc.name: ImageModelNgAltFamilyNodeDirectBattery001_ImageAnalyzerConfigNullGuard001
 * @tc.desc: SetImageAnalyzerConfig null test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg,
    ImageModelNgAltFamilyNodeDirectBattery001_ImageAnalyzerConfigNullGuard001, TestSize.Level1)
{
    auto validNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto pattern = validNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    TextModelNG text;
    text.Create(u"cov2");
    auto textNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(textNode, nullptr);

    ImageAnalyzerConfig cfg;
    cfg.tag = "cov2";
    ImageModelNG::SetImageAnalyzerConfig(nullptr, &cfg);
    EXPECT_FALSE(pattern->IsEnableAnalyzer());
    ImageModelNG::SetImageAnalyzerConfig(AceType::RawPtr(textNode), &cfg);
    EXPECT_FALSE(pattern->IsEnableAnalyzer());
    ImageModelNG::SetImageAnalyzerConfig(AceType::RawPtr(validNode), &cfg);
    EXPECT_FALSE(pattern->IsEnableAnalyzer());
}

/**
 * @tc.name: ImageModelNgAltFamilyNodeDirectBattery001_SupportSvg2NullGuard001
 * @tc.desc: SetSupportSvg2/GetSupportSvg2 null test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg,
    ImageModelNgAltFamilyNodeDirectBattery001_SupportSvg2NullGuard001, TestSize.Level1)
{
    auto validNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNode2();
    ASSERT_NE(guardNode, nullptr);

    EXPECT_EQ(ImageModelNG::GetSupportSvg2(nullptr), false);
    EXPECT_EQ(ImageModelNG::GetSupportSvg2(AceType::RawPtr(guardNode)), false);
    auto beforeSvg = ImageModelNG::GetSupportSvg2(AceType::RawPtr(validNode));
    ImageModelNG::SetSupportSvg2(AceType::RawPtr(validNode), !beforeSvg);
    EXPECT_EQ(ImageModelNG::GetSupportSvg2(AceType::RawPtr(validNode)), !beforeSvg);
}

/**
 * @tc.name: ImageModelNgAltFamilyNodeDirectBattery001_AltErrorNullGuard001
 * @tc.desc: SetAltError null/guard test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg, ImageModelNgAltFamilyNodeDirectBattery001_AltErrorNullGuard001, TestSize.Level1)
{
    auto altErrNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(altErrNode, nullptr);
    auto altErrNode2 = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(altErrNode2, nullptr);
    auto guardNode = MakeGuardNode2();
    ASSERT_NE(guardNode, nullptr);

    ImageModelNG::SetAltError(AceType::RawPtr(altErrNode), ImageSourceInfo(COV2_NET));
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(altErrNode)).GetSrc(), COV2_NET);
    ImageModelNG::SetAltError(AceType::RawPtr(altErrNode2), ImageSourceInfo(COV2_SRC));
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(altErrNode2)).GetSrc(), COV2_SRC);
    ImageModelNG::SetAltError(nullptr, ImageSourceInfo(COV2_NET));
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(altErrNode)).GetSrc(), COV2_NET);
    ImageModelNG::SetAltError(AceType::RawPtr(guardNode), ImageSourceInfo(COV2_NET));
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(guardNode)).GetSrc(), "");
}

/**
 * @tc.name: ImageModelNgAltFamilyNodeDirectBattery001_AltErrorResourceNullGuard001
 * @tc.desc: SetAltErrorResource null test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg,
    ImageModelNgAltFamilyNodeDirectBattery001_AltErrorResourceNullGuard001, TestSize.Level1)
{
    auto altErrNode3 = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(altErrNode3, nullptr);
    auto guardNode = MakeGuardNode2();
    ASSERT_NE(guardNode, nullptr);

    ArkUI_Resource res;
    res.resId = 43;
    res.src = COV2_RES_SRC;
    res.bundleName = "cov2.bundle";
    res.moduleName = "cov2.module";

    ImageModelNG::SetAltErrorResource(nullptr, &res);
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(altErrNode3)).GetSrc(), "");
    ImageModelNG::SetAltErrorResource(AceType::RawPtr(altErrNode3), nullptr);
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(altErrNode3)).GetSrc(), "");
    ImageModelNG::SetAltErrorResource(AceType::RawPtr(altErrNode3), &res);
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(altErrNode3)).GetSrc(), COV2_RES_SRC);
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(altErrNode3)).GetBundleName(), "cov2.bundle");
    ImageModelNG::SetAltErrorResource(AceType::RawPtr(guardNode), &res);
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(guardNode)).GetSrc(), "");
}

/**
 * @tc.name: ImageModelNgAltFamilyNodeDirectBattery001_AltErrorPixelMapNullGuard001
 * @tc.desc: SetAltErrorPixelMap null test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg,
    ImageModelNgAltFamilyNodeDirectBattery001_AltErrorPixelMapNullGuard001, TestSize.Level1)
{
    auto altErrNode3 = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(altErrNode3, nullptr);
    int32_t dummy = 0;

    ArkUI_Resource res;
    res.resId = 43;
    res.src = COV2_RES_SRC;
    res.bundleName = "cov2.bundle";
    res.moduleName = "cov2.module";
    ImageModelNG::SetAltErrorResource(AceType::RawPtr(altErrNode3), &res);

    ImageModelNG::SetAltErrorPixelMap(nullptr, &dummy);
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(altErrNode3)).GetSrc(), COV2_RES_SRC);
    ImageModelNG::SetAltErrorPixelMap(AceType::RawPtr(altErrNode3), nullptr);
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(altErrNode3)).GetSrc(), COV2_RES_SRC);
    ImageModelNG::SetAltErrorPixelMap(AceType::RawPtr(altErrNode3), &dummy);
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(altErrNode3)).GetSrc(), COV2_RES_SRC);
}

/**
 * @tc.name: ImageModelNgAltFamilyNodeDirectBattery001_AltPlaceholderResourceNullGuard001
 * @tc.desc: SetAltPlaceholderResource null test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg,
    ImageModelNgAltFamilyNodeDirectBattery001_AltPlaceholderResourceNullGuard001, TestSize.Level1)
{
    auto placeholderNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(placeholderNode, nullptr);
    auto guardNode = MakeGuardNode2();
    ASSERT_NE(guardNode, nullptr);

    ArkUI_Resource res;
    res.resId = 43;
    res.src = COV2_RES_SRC;
    res.bundleName = "cov2.bundle";
    res.moduleName = "cov2.module";

    ImageModelNG::SetAltPlaceholderResource(nullptr, &res);
    EXPECT_EQ(ImageModelNG::GetAltPlaceholder(AceType::RawPtr(placeholderNode)).GetSrc(), "");
    ImageModelNG::SetAltPlaceholderResource(AceType::RawPtr(placeholderNode), nullptr);
    EXPECT_EQ(ImageModelNG::GetAltPlaceholder(AceType::RawPtr(placeholderNode)).GetSrc(), "");
    ImageModelNG::SetAltPlaceholderResource(AceType::RawPtr(placeholderNode), &res);
    EXPECT_EQ(ImageModelNG::GetAltPlaceholder(AceType::RawPtr(placeholderNode)).GetSrc(), COV2_RES_SRC);
    ImageModelNG::SetAltPlaceholderResource(AceType::RawPtr(guardNode), &res);
    EXPECT_EQ(ImageModelNG::GetAltPlaceholder(AceType::RawPtr(guardNode)).GetSrc(), "");
}

/**
 * @tc.name: ImageModelNgAltFamilyNodeDirectBattery001_AltPlaceholderPixelMapNullGuard001
 * @tc.desc: SetAltPlaceholderPixelMap null test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg,
    ImageModelNgAltFamilyNodeDirectBattery001_AltPlaceholderPixelMapNullGuard001, TestSize.Level1)
{
    auto placeholderNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(placeholderNode, nullptr);
    auto guardNode = MakeGuardNode2();
    ASSERT_NE(guardNode, nullptr);
    int32_t dummy = 0;

    ArkUI_Resource res;
    res.resId = 43;
    res.src = COV2_RES_SRC;
    res.bundleName = "cov2.bundle";
    res.moduleName = "cov2.module";
    ImageModelNG::SetAltPlaceholderResource(AceType::RawPtr(placeholderNode), &res);

    ImageModelNG::SetAltPlaceholderPixelMap(nullptr, &dummy);
    EXPECT_EQ(ImageModelNG::GetAltPlaceholder(AceType::RawPtr(placeholderNode)).GetSrc(), COV2_RES_SRC);
    ImageModelNG::SetAltPlaceholderPixelMap(AceType::RawPtr(placeholderNode), nullptr);
    EXPECT_EQ(ImageModelNG::GetAltPlaceholder(AceType::RawPtr(placeholderNode)).GetSrc(), COV2_RES_SRC);
    ImageModelNG::SetAltPlaceholderPixelMap(AceType::RawPtr(placeholderNode), &dummy);
    EXPECT_EQ(ImageModelNG::GetAltPlaceholder(AceType::RawPtr(placeholderNode)).GetSrc(), COV2_RES_SRC);
    EXPECT_EQ(ImageModelNG::GetAltPlaceholder(nullptr).GetSrc(), "");
    EXPECT_EQ(ImageModelNG::GetAltPlaceholder(AceType::RawPtr(guardNode)).GetSrc(), "");
    EXPECT_EQ(ImageModelNG::GetAltPlaceholder(AceType::RawPtr(placeholderNode)).GetSrc(), COV2_RES_SRC);
}

/**
 * @tc.name: ImageModelNgAltFamilyNodeDirectBattery001_ResetImageAltErrorNullGuard001
 * @tc.desc: ResetImageAltError null test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg,
    ImageModelNgAltFamilyNodeDirectBattery001_ResetImageAltErrorNullGuard001, TestSize.Level1)
{
    auto altErrNode3 = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(altErrNode3, nullptr);
    auto guardNode = MakeGuardNode2();
    ASSERT_NE(guardNode, nullptr);

    TextModelNG text;
    text.Create(u"cov2");
    auto textNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(textNode, nullptr);

    ArkUI_Resource res;
    res.resId = 43;
    res.src = COV2_RES_SRC;
    res.bundleName = "cov2.bundle";
    res.moduleName = "cov2.module";
    ImageModelNG::SetAltErrorResource(AceType::RawPtr(altErrNode3), &res);

    ImageModelNG::ResetImageAltError(nullptr);
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(altErrNode3)).GetSrc(), COV2_RES_SRC);
    textNode->layoutProperty_ = nullptr;
    textNode->paintProperty_ = nullptr;
    ImageModelNG::ResetImageAltError(AceType::RawPtr(textNode));
    EXPECT_EQ(textNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(altErrNode3)).GetSrc(), COV2_RES_SRC);
    ImageModelNG::ResetImageAltError(AceType::RawPtr(guardNode));
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(guardNode)).GetSrc(), "");
    ImageModelNG::ResetImageAltError(AceType::RawPtr(altErrNode3));
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(altErrNode3)).GetSrc(), "");
}

/**
 * @tc.name: ImageModelNgAltFamilyNodeDirectBattery001_AntiAliasNullGuard001
 * @tc.desc: SetAntiAlias/GetAntiAlias null test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg, ImageModelNgAltFamilyNodeDirectBattery001_AntiAliasNullGuard001, TestSize.Level1)
{
    auto validNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNode2();
    ASSERT_NE(guardNode, nullptr);

    ImageModelNG::SetAntiAlias(nullptr, true);
    EXPECT_EQ(ImageModelNG::GetAntiAlias(AceType::RawPtr(validNode)), false);
    ImageModelNG::SetAntiAlias(AceType::RawPtr(guardNode), true);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    EXPECT_EQ(ImageModelNG::GetAntiAlias(AceType::RawPtr(guardNode)), false);
    ImageModelNG::SetAntiAlias(AceType::RawPtr(validNode), true);
    EXPECT_EQ(ImageModelNG::GetAntiAlias(AceType::RawPtr(validNode)), true);
    EXPECT_EQ(ImageModelNG::GetAntiAlias(nullptr), false);
}

/**
 * @tc.name: ImageModelNgResizableLatticeNodeBattery001_ResizableSliceNullGuard001
 * @tc.desc: SetResizableSlice instance null/guard test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg,
    ImageModelNgResizableLatticeNodeBattery001_ResizableSliceNullGuard001, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    auto validNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNode2();
    ASSERT_NE(guardNode, nullptr);
    auto renderProp = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(renderProp, nullptr);

    ImageResizableSlice sliceA;
    sliceA.SetResizableLeft(Dimension(10.0));
    sliceA.SetResizableTop(Dimension(20.0));
    ImageResizableSlice sliceB;
    sliceB.SetResizableLeft(Dimension(80.0));
    sliceB.SetResizableTop(Dimension(90.0));

    {
        GuardPush2 push(validNode);
        ImageModelNG image;
        image.SetResizableSlice(sliceA);
    }
    auto writtenA = renderProp->GetImageResizableSlice();
    ASSERT_TRUE(writtenA.has_value());
    EXPECT_TRUE(writtenA.value() == sliceA);
    {
        GuardPush2 push(guardNode);
        ImageModelNG image;
        image.SetResizableSlice(sliceB);
    }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    {
        GuardPush2 push(validNode);
        ImageModelNG image;
        image.SetResizableSlice(sliceA);
    }
    auto sameA = renderProp->GetImageResizableSlice();
    ASSERT_TRUE(sameA.has_value());
    EXPECT_TRUE(sameA.value() == sliceA);

    ImageModelNG::SetResizableSlice(nullptr, sliceB);
    auto unchangedC = renderProp->GetImageResizableSlice();
    ASSERT_TRUE(unchangedC.has_value());
    EXPECT_TRUE(unchangedC.value() == sliceA);
    ImageModelNG::SetResizableSlice(AceType::RawPtr(guardNode), sliceB);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    g_isConfigChangePerform = false;
}

/**
 * @tc.name: ImageModelNgResizableLatticeNodeBattery001_ResizableSliceOverwriteReload001
 * @tc.desc: SetResizableSlice overwrite and reload test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg,
    ImageModelNgResizableLatticeNodeBattery001_ResizableSliceOverwriteReload001, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    auto validNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto pattern = validNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderProp = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(renderProp, nullptr);

    ImageResizableSlice sliceB;
    sliceB.SetResizableLeft(Dimension(80.0));
    sliceB.SetResizableTop(Dimension(90.0));
    ImageResizableSlice sliceC;
    sliceC.SetResizableLeft(Dimension(30.0));
    sliceC.SetResizableTop(Dimension(40.0));

    ImageModelNG::SetResizableSlice(AceType::RawPtr(validNode), sliceC);
    auto writtenC = renderProp->GetImageResizableSlice();
    ASSERT_TRUE(writtenC.has_value());
    EXPECT_TRUE(writtenC.value() == sliceC);

    renderProp->UpdateImageResizableSlice(sliceB);
    auto overwritten = renderProp->GetImageResizableSlice();
    ASSERT_TRUE(overwritten.has_value());
    EXPECT_TRUE(overwritten.value() == sliceB);
    pattern->OnColorModeChange(static_cast<uint32_t>(ColorMode::DARK));
    auto reloaded = renderProp->GetImageResizableSlice();
    ASSERT_TRUE(reloaded.has_value());
    EXPECT_TRUE(reloaded.value() == sliceC);
    g_isConfigChangePerform = false;
}

/**
 * @tc.name: ImageModelNgResizableLatticeNodeBattery001_ResizableSliceHookOff001
 * @tc.desc: SetResizableSlice hook off test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg,
    ImageModelNgResizableLatticeNodeBattery001_ResizableSliceHookOff001, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    auto validNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto renderProp = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(renderProp, nullptr);

    ImageResizableSlice sliceA;
    sliceA.SetResizableLeft(Dimension(10.0));
    sliceA.SetResizableTop(Dimension(20.0));

    ImageModelNG::SetResizableSlice(AceType::RawPtr(validNode), sliceA);

    g_isConfigChangePerform = false;
    ImageModelNG::SetResizableSlice(AceType::RawPtr(validNode), sliceA);
    auto hookOff = renderProp->GetImageResizableSlice();
    ASSERT_TRUE(hookOff.has_value());
    EXPECT_TRUE(hookOff.value() == sliceA);
}

/**
 * @tc.name: ImageModelNgResizableLatticeNodeBattery001_ResetResizableSliceNullGuard001
 * @tc.desc: ResetResizableSlice null/guard test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg,
    ImageModelNgResizableLatticeNodeBattery001_ResetResizableSliceNullGuard001, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    auto validNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto freshNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(freshNode, nullptr);
    auto guardNode = MakeGuardNode2();
    ASSERT_NE(guardNode, nullptr);
    auto renderProp = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(renderProp, nullptr);

    ImageResizableSlice sliceA;
    sliceA.SetResizableLeft(Dimension(10.0));
    sliceA.SetResizableTop(Dimension(20.0));
    ImageModelNG::SetResizableSlice(AceType::RawPtr(validNode), sliceA);

    ImageModelNG::ResetResizableSlice(nullptr);
    auto beforeReset = renderProp->GetImageResizableSlice();
    ASSERT_TRUE(beforeReset.has_value());
    EXPECT_TRUE(beforeReset.value() == sliceA);
    ImageModelNG::ResetResizableSlice(AceType::RawPtr(guardNode));
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    auto freshRender = freshNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(freshRender, nullptr);
    EXPECT_FALSE(static_cast<bool>(freshRender->GetImagePaintStyle()));
    ImageModelNG::ResetResizableSlice(AceType::RawPtr(freshNode));
    EXPECT_FALSE(freshRender->GetImageResizableSlice().has_value());
    ImageModelNG::ResetResizableSlice(AceType::RawPtr(validNode));
    EXPECT_FALSE(renderProp->GetImageResizableSlice().has_value());
    ImageModelNG::ResetResizableSlice(AceType::RawPtr(validNode));
    EXPECT_FALSE(renderProp->GetImageResizableSlice().has_value());
    g_isConfigChangePerform = false;
}

/**
 * @tc.name: ImageModelNgResizableLatticeNodeBattery001_ResizableLatticeNullGuard001
 * @tc.desc: SetResizableLattice null/guard test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg,
    ImageModelNgResizableLatticeNodeBattery001_ResizableLatticeNullGuard001, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    auto validNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNode2();
    ASSERT_NE(guardNode, nullptr);
    auto lattice = AceType::MakeRefPtr<CovDrawingLattice>();
    ASSERT_NE(lattice, nullptr);
    {
        ImageModelNG image;
        image.SetResizableLattice(lattice);
    }
    EXPECT_EQ(ImageModelNG::GetResizableLattice(AceType::RawPtr(validNode)), nullptr);
    {
        ImageModelNG image;
        image.ResetResizableLattice();
    }
    EXPECT_EQ(ImageModelNG::GetResizableLattice(AceType::RawPtr(validNode)), nullptr);
    {
        GuardPush2 push(validNode);
        ImageModelNG image;
        image.SetResizableLattice(lattice);
    }
    EXPECT_EQ(ImageModelNG::GetResizableLattice(AceType::RawPtr(validNode)).GetRawPtr(),
        AceType::RawPtr(lattice));
    {
        GuardPush2 push(guardNode);
        ImageModelNG image;
        image.SetResizableLattice(lattice);
    }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    {
        GuardPush2 push(validNode);
        ImageModelNG image;
        image.SetResizableLattice(lattice);
    }
    EXPECT_EQ(ImageModelNG::GetResizableLattice(AceType::RawPtr(validNode)).GetRawPtr(),
        AceType::RawPtr(lattice));

    ImageModelNG::SetResizableLattice(nullptr, lattice);
    EXPECT_EQ(ImageModelNG::GetResizableLattice(AceType::RawPtr(validNode)).GetRawPtr(),
        AceType::RawPtr(lattice));
    ImageModelNG::SetResizableLattice(AceType::RawPtr(guardNode), lattice);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    g_isConfigChangePerform = false;
}

/**
 * @tc.name: ImageModelNgResizableLatticeNodeBattery001_ResetResizableLatticeNullGuard001
 * @tc.desc: ResetResizableLattice null/guard test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg,
    ImageModelNgResizableLatticeNodeBattery001_ResetResizableLatticeNullGuard001, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    auto validNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNode2();
    ASSERT_NE(guardNode, nullptr);

    auto lattice = AceType::MakeRefPtr<CovDrawingLattice>();
    ASSERT_NE(lattice, nullptr);
    ImageModelNG::SetResizableLattice(AceType::RawPtr(validNode), lattice);

    {
        GuardPush2 push(validNode);
        ImageModelNG image;
        image.ResetResizableLattice();
    }
    EXPECT_EQ(ImageModelNG::GetResizableLattice(AceType::RawPtr(validNode)), nullptr);
    {
        GuardPush2 push(guardNode);
        ImageModelNG image;
        image.ResetResizableLattice();
    }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    {
        GuardPush2 push(validNode);
        ImageModelNG image;
        image.ResetResizableLattice();
    }
    EXPECT_EQ(ImageModelNG::GetResizableLattice(AceType::RawPtr(validNode)), nullptr);

    ImageModelNG::SetResizableLattice(AceType::RawPtr(validNode), lattice);
    EXPECT_EQ(ImageModelNG::GetResizableLattice(AceType::RawPtr(validNode)).GetRawPtr(),
        AceType::RawPtr(lattice));
    ImageModelNG::ResetResizableLattice(nullptr);
    EXPECT_EQ(ImageModelNG::GetResizableLattice(AceType::RawPtr(validNode)).GetRawPtr(),
        AceType::RawPtr(lattice));
    ImageModelNG::ResetResizableLattice(AceType::RawPtr(guardNode));
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    ImageModelNG::ResetResizableLattice(AceType::RawPtr(validNode));
    EXPECT_EQ(ImageModelNG::GetResizableLattice(AceType::RawPtr(validNode)), nullptr);
    g_isConfigChangePerform = false;
}

/**
 * @tc.name: ImageModelNgResizableLatticeNodeBattery001_AntiAliasAndPlaceholder001
 * @tc.desc: SetAntiAlias and SetAltPlaceholder test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg,
    ImageModelNgResizableLatticeNodeBattery001_AntiAliasAndPlaceholder001, TestSize.Level1)
{
    auto validNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto freshNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(freshNode, nullptr);
    auto guardNode = MakeGuardNode2();
    ASSERT_NE(guardNode, nullptr);
    auto freshRender = freshNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(freshRender, nullptr);

    EXPECT_FALSE(static_cast<bool>(freshRender->GetImagePaintStyle()));
    EXPECT_EQ(ImageModelNG::GetAntiAlias(AceType::RawPtr(freshNode)), false);
    ImageModelNG::SetAntiAlias(AceType::RawPtr(freshNode), true);
    EXPECT_TRUE(static_cast<bool>(freshRender->GetImagePaintStyle()));
    EXPECT_EQ(ImageModelNG::GetAntiAlias(AceType::RawPtr(freshNode)), true);

    ImageModelNG::SetAltPlaceholder(nullptr, ImageSourceInfo(COV2_ALT));
    EXPECT_EQ(ImageModelNG::GetAlt(AceType::RawPtr(validNode)).GetSrc(), COV2_ALT);
    ImageModelNG::SetAltPlaceholder(AceType::RawPtr(guardNode), ImageSourceInfo(COV2_ALT));
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    ImageModelNG::SetAltPlaceholder(AceType::RawPtr(validNode), ImageSourceInfo(COV2_ALT));
    EXPECT_EQ(ImageModelNG::GetAltPlaceholder(AceType::RawPtr(validNode)).GetSrc(), COV2_ALT);
}

/**
 * @tc.name: ImageModelNgNodeSetterGuardBattery001_NodeSetterPositiveControl001
 * @tc.desc: Positive control test for node setters.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg,
    ImageModelNgNodeSetterGuardBattery001_NodeSetterPositiveControl001, TestSize.Level1)
{
    auto validNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto renderValid = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(renderValid, nullptr);
    auto layoutValid = validNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutValid, nullptr);

    ImageModelNG::SetImageRepeat(AceType::RawPtr(validNode), ImageRepeat::REPEAT_X);
    EXPECT_EQ(ImageModelNG::GetObjectRepeat(AceType::RawPtr(validNode)), ImageRepeat::REPEAT_X);
    ImageModelNG::SetImageRenderMode(AceType::RawPtr(validNode), ImageRenderMode::TEMPLATE);
    EXPECT_EQ(ImageModelNG::GetImageRenderMode(AceType::RawPtr(validNode)), ImageRenderMode::TEMPLATE);
    ImageModelNG::SetImageFit(AceType::RawPtr(validNode), ImageFit::CONTAIN);
    EXPECT_EQ(ImageModelNG::GetObjectFit(AceType::RawPtr(validNode)), ImageFit::CONTAIN);
    ImageModelNG::SetFitOriginSize(AceType::RawPtr(validNode), true);
    EXPECT_EQ(ImageModelNG::GetFitOriginalSize(AceType::RawPtr(validNode)), true);
    ImageModelNG::SetImageSourceSize(AceType::RawPtr(validNode),
        std::pair<Dimension, Dimension>(Dimension(100.0), Dimension(200.0)));
    auto sourceSize = ImageModelNG::GetImageSourceSize(AceType::RawPtr(validNode));
    EXPECT_FLOAT_EQ(sourceSize.first.Value(), 100.0f);
    EXPECT_FLOAT_EQ(sourceSize.second.Value(), 200.0f);
    ImageModelNG::SetMatchTextDirection(AceType::RawPtr(validNode), true);
    EXPECT_EQ(ImageModelNG::GetMatchTextDirection(AceType::RawPtr(validNode)), true);
    ImageModelNG::SetImageFill(AceType::RawPtr(validNode), Color(0xFF112233));
    EXPECT_EQ(ImageModelNG::GetFillColor(AceType::RawPtr(validNode)), 0xFF112233U);
    ImageModelNG::SetImageInterpolation(AceType::RawPtr(validNode), ImageInterpolation::HIGH);
    EXPECT_EQ(ImageModelNG::GetInterpolation(AceType::RawPtr(validNode)), ImageInterpolation::HIGH);
    RefPtr<DrawingColorFilter> filter = AceType::MakeRefPtr<CovDrawingColorFilter2>();
    ASSERT_NE(filter, nullptr);
    ImageModelNG::SetDrawingColorFilter(AceType::RawPtr(validNode), filter);
    EXPECT_NE(ImageModelNG::GetDrawingColorFilter(AceType::RawPtr(validNode)), nullptr);
    ImageModelNG::SetColorFilterMatrix(AceType::RawPtr(validNode), std::vector<float>{ 4.0f, 5.0f, 6.0f });
    auto colorFilter = ImageModelNG::GetColorFilter(AceType::RawPtr(validNode));
    ASSERT_EQ(colorFilter.size(), 3U);
    EXPECT_FLOAT_EQ(colorFilter[0], 4.0f);
    EXPECT_EQ(ImageModelNG::GetDrawingColorFilter(AceType::RawPtr(validNode)), nullptr);
    ImageModelNG::SetOrientation(AceType::RawPtr(validNode), ImageRotateOrientation::DOWN);
    EXPECT_EQ(ImageModelNG::GetOrientation(AceType::RawPtr(validNode)), ImageRotateOrientation::DOWN);
}

/**
 * @tc.name: ImageModelNgNodeSetterGuardBattery001_NodeSetterNullGuard001
 * @tc.desc: Null guard test for node setters.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg, ImageModelNgNodeSetterGuardBattery001_NodeSetterNullGuard001, TestSize.Level1)
{
    auto validNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNode2();
    ASSERT_NE(guardNode, nullptr);
    auto renderValid = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(renderValid, nullptr);

    ImageModelNG::SetImageRepeat(AceType::RawPtr(guardNode), ImageRepeat::NO_REPEAT);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    ImageModelNG::SetImageRenderMode(AceType::RawPtr(guardNode), ImageRenderMode::ORIGINAL);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    ImageModelNG::SetImageMatrix(AceType::RawPtr(validNode), Matrix4::CreateIdentity());
    EXPECT_TRUE(renderValid->GetImageMatrix().has_value());
    ImageModelNG::SetImageMatrix(nullptr, Matrix4::CreateIdentity());
    EXPECT_TRUE(renderValid->GetImageMatrix().has_value());
    ImageModelNG::SetImageMatrix(AceType::RawPtr(guardNode), Matrix4::CreateIdentity());
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    ImageModelNG::SetImageFit(nullptr, ImageFit::SCALE_DOWN);
    ImageModelNG::SetImageFit(AceType::RawPtr(guardNode), ImageFit::SCALE_DOWN);
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    ImageModelNG::SetFitOriginSize(AceType::RawPtr(guardNode), false);
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    ImageModelNG::SetImageSourceSize(AceType::RawPtr(guardNode),
        std::pair<Dimension, Dimension>(Dimension(1.0), Dimension(2.0)));
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    ImageModelNG::SetMatchTextDirection(AceType::RawPtr(guardNode), false);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    ImageModelNG::SetImageFill(AceType::RawPtr(guardNode), Color::RED);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    EXPECT_EQ(ImageModelNG::GetFillColor(AceType::RawPtr(guardNode)), static_cast<uint32_t>(-1));
}

/**
 * @tc.name: ImageModelNgNodeSetterGuardBattery001_AltResourceNullGuard001
 * @tc.desc: SetAltResource null/guard test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg, ImageModelNgNodeSetterGuardBattery001_AltResourceNullGuard001, TestSize.Level1)
{
    auto altResNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(altResNode, nullptr);
    auto guardNode = MakeGuardNode2();
    ASSERT_NE(guardNode, nullptr);

    ArkUI_Resource res;
    res.resId = 44;
    res.src = COV2_RES_SRC;
    res.bundleName = "cov2.bundle";
    res.moduleName = "cov2.module";

    ImageModelNG::SetAltResource(nullptr, &res);
    EXPECT_EQ(ImageModelNG::GetAlt(AceType::RawPtr(altResNode)).GetSrc(), COV2_ALT);
    ImageModelNG::SetAltResource(AceType::RawPtr(altResNode), nullptr);
    EXPECT_EQ(ImageModelNG::GetAlt(AceType::RawPtr(altResNode)).GetSrc(), COV2_ALT);
    ImageModelNG::SetAltResource(AceType::RawPtr(altResNode), &res);
    EXPECT_EQ(ImageModelNG::GetAlt(AceType::RawPtr(altResNode)).GetSrc(), COV2_RES_SRC);
    EXPECT_EQ(ImageModelNG::GetAlt(AceType::RawPtr(altResNode)).GetBundleName(), "cov2.bundle");
    EXPECT_EQ(ImageModelNG::GetAlt(AceType::RawPtr(altResNode)).GetModuleName(), "cov2.module");
    ImageModelNG::SetAltResource(AceType::RawPtr(guardNode), &res);
    EXPECT_EQ(ImageModelNG::GetAlt(AceType::RawPtr(guardNode)).GetSrc(), "");
}

/**
 * @tc.name: ImageModelNgNodeSetterGuardBattery001_InterpolationAndColorFilterNullGuard001
 * @tc.desc: SetImageInterpolation and SetColorFilterMatrix null/guard test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg,
    ImageModelNgNodeSetterGuardBattery001_InterpolationAndColorFilterNullGuard001, TestSize.Level1)
{
    auto validNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNode2();
    ASSERT_NE(guardNode, nullptr);
    auto renderValid = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(renderValid, nullptr);

    ImageModelNG::SetImageMatrix(AceType::RawPtr(validNode), Matrix4::CreateIdentity());

    ImageModelNG::SetImageInterpolation(AceType::RawPtr(guardNode), ImageInterpolation::LOW);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);

    ImageModelNG::SetColorFilterMatrix(nullptr, std::vector<float>{ 1.0f, 2.0f, 3.0f });
    EXPECT_TRUE(renderValid->GetImageMatrix().has_value());
    ImageModelNG::SetColorFilterMatrix(AceType::RawPtr(guardNode), std::vector<float>{ 1.0f, 2.0f, 3.0f });
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    EXPECT_EQ(ImageModelNG::GetColorFilter(AceType::RawPtr(guardNode)).size(), 20U);
    ImageModelNG::SetColorFilterMatrix(AceType::RawPtr(validNode), std::vector<float>{ 7.0f });
    EXPECT_EQ(ImageModelNG::GetDrawingColorFilter(AceType::RawPtr(validNode)), nullptr);
}

/**
 * @tc.name: ImageModelNgNodeSetterGuardBattery001_DraggableNullGuard001
 * @tc.desc: SetDraggable test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg, ImageModelNgNodeSetterGuardBattery001_DraggableNullGuard001, TestSize.Level1)
{
    auto validNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(validNode, nullptr);

    ImageModelNG::SetDraggable(AceType::RawPtr(validNode), false);
    EXPECT_EQ(ImageModelNG::GetDraggable(AceType::RawPtr(validNode)), false);
    ImageModelNG::SetDraggable(AceType::RawPtr(validNode), true);
    ImageModelNG::SetDraggable(AceType::RawPtr(validNode), true);
    EXPECT_EQ(ImageModelNG::GetDraggable(AceType::RawPtr(validNode)), true);
}

/**
 * @tc.name: ImageModelNgNodeSetterGuardBattery001_ResetImageSrcAndAltNullGuard001
 * @tc.desc: ResetImageSrc and ResetImageAlt null/guard test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg,
    ImageModelNgNodeSetterGuardBattery001_ResetImageSrcAndAltNullGuard001, TestSize.Level1)
{
    auto altResNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(altResNode, nullptr);
    auto guardNode = MakeGuardNode2();
    ASSERT_NE(guardNode, nullptr);

    ImageModelNG::ResetImageSrc(AceType::RawPtr(guardNode));
    EXPECT_EQ(ImageModelNG::GetSrc(AceType::RawPtr(guardNode)).GetSrc(), "");
    ImageModelNG::ResetImageSrc(AceType::RawPtr(altResNode));
    EXPECT_EQ(ImageModelNG::GetSrc(AceType::RawPtr(altResNode)).GetSrc(), "");
    ImageModelNG::ResetImageAlt(AceType::RawPtr(guardNode));
    EXPECT_EQ(ImageModelNG::GetAlt(AceType::RawPtr(guardNode)).GetSrc(), "");
    ImageModelNG::ResetImageAlt(AceType::RawPtr(altResNode));
    EXPECT_EQ(ImageModelNG::GetAlt(AceType::RawPtr(altResNode)).GetSrc(), "");
}

/**
 * @tc.name: ImageModelNgNodeSetterGuardBattery001_OrientationNullGuard001
 * @tc.desc: SetOrientation null/guard test.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverage2TestNg, ImageModelNgNodeSetterGuardBattery001_OrientationNullGuard001, TestSize.Level1)
{
    auto validNode = ImageModelNgCoverage2TestNg::CreateImageNode(COV2_SRC, COV2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNode2();
    ASSERT_NE(guardNode, nullptr);

    {
        GuardPush2 push(validNode);
        ImageModelNG image;
        image.SetOrientation(ImageRotateOrientation::RIGHT);
    }
    EXPECT_EQ(ImageModelNG::GetOrientation(AceType::RawPtr(validNode)), ImageRotateOrientation::RIGHT);
    {
        GuardPush2 push(guardNode);
        ImageModelNG image;
        image.SetOrientation(ImageRotateOrientation::LEFT);
    }
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    {
        ImageModelNG image;
        image.SetOrientation(ImageRotateOrientation::LEFT);
    }
    EXPECT_EQ(ImageModelNG::GetOrientation(AceType::RawPtr(validNode)), ImageRotateOrientation::RIGHT);
    {
        GuardPush2 push(validNode);
        ImageModelNG image;
        image.SetOrientation(ImageRotateOrientation::RIGHT);
    }
    EXPECT_EQ(ImageModelNG::GetOrientation(AceType::RawPtr(validNode)), ImageRotateOrientation::RIGHT);

    ImageModelNG::SetOrientation(AceType::RawPtr(guardNode), ImageRotateOrientation::UP_MIRRORED);
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    EXPECT_EQ(ImageModelNG::GetOrientation(AceType::RawPtr(guardNode)), ImageRotateOrientation::UP);
    ImageModelNG::SetOrientation(AceType::RawPtr(validNode), ImageRotateOrientation::DOWN);
    EXPECT_EQ(ImageModelNG::GetOrientation(AceType::RawPtr(validNode)), ImageRotateOrientation::DOWN);
}


} // namespace OHOS::Ace::NG
