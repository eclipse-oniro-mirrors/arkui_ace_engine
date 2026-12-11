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

#include "core/components_ng/pattern/image/image_layout_property.h"
#include "core/components_ng/pattern/image/image_render_property.h"
#include "core/components_ng/pattern/text/span_node.h"
#include "core/components_ng/pattern/text/text_model_ng.h"
#include "core/drawable/animated_drawable_descriptor.h"
#include "core/drawable/drawable_descriptor.h"
#include "core/drawable/picture_drawable_descriptor.h"

namespace OHOS::Ace::NG {

namespace {
const std::string COV_SRC = "file://data/test/cov.png";
const std::string COV_ALT = "file://data/test/cov_alt.png";
const std::string COV_RELOAD_KEY = "reload-key-r3";

RefPtr<FrameNode> MakeGuardNode()
{
    auto node = ImageBases::CreateImageNode(COV_SRC, COV_ALT);
    if (node) {
        node->layoutProperty_ = nullptr;
        node->paintProperty_ = nullptr;
    }
    return node;
}

class GuardPush {
public:
    explicit GuardPush(const RefPtr<FrameNode>& node)
    {
        ViewStackProcessor::GetInstance()->Push(node);
    }
    ~GuardPush()
    {
        ViewStackProcessor::GetInstance()->Pop();
    }
};

class CovAnimatedDrawable : public AnimatedDrawableDescriptor {
    DECLARE_ACE_TYPE(CovAnimatedDrawable, AnimatedDrawableDescriptor);
public:
    void LoadAsync(const LoadCallback&&) override {}
};

class CovPictureDrawable : public PictureDrawableDescriptor {
    DECLARE_ACE_TYPE(CovPictureDrawable, PictureDrawableDescriptor);
public:
    void LoadAsync(const LoadCallback&&) override {}
};

class CovDrawingColorFilter : public DrawingColorFilter {
    DECLARE_ACE_TYPE(CovDrawingColorFilter, DrawingColorFilter);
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
    int32_t marker_ = 13;
};
} // namespace

class ImageModelNgCoverageTestNg : public ImageBases {};

/**
 * @tc.name: ViewStackGuardLayoutSetters001
 * @tc.desc: View-stack guard battery for SetAlt, SetSmoothEdge, SetDynamicRangeMode, SetHdrBrightness.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageTestNg, ViewStackGuardLayoutSetters001, TestSize.Level1)
{
    ImageModelNG image;
    auto validNode = ImageModelNgCoverageTestNg::CreateImageNode(COV_SRC, COV_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNode();
    ASSERT_NE(guardNode, nullptr);
    auto validRender = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(validRender, nullptr);
    { GuardPush push(validNode); image.SetSmoothEdge(0.5f); image.SetHdrBrightness(1.5f); }
    EXPECT_FLOAT_EQ(validRender->GetSmoothEdge().value_or(-1.0f), 0.5f);
    EXPECT_FLOAT_EQ(validRender->GetHdrBrightness().value_or(-1.0f), 1.5f);
    { GuardPush push(guardNode); image.SetAlt(ImageSourceInfo(COV_ALT)); }
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    { GuardPush push(guardNode); image.SetSmoothEdge(0.6f); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPush push(guardNode); image.SetDynamicRangeMode(DynamicRangeMode::HIGH); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPush push(guardNode); image.SetHdrBrightness(2.0f); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
}

/**
 * @tc.name: ViewStackGuardBorderRadius001
 * @tc.desc: View-stack guard battery for SetBorderRadius (three overloads).
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageTestNg, ViewStackGuardBorderRadius001, TestSize.Level1)
{
    ImageModelNG image;
    auto guardNode = MakeGuardNode();
    ASSERT_NE(guardNode, nullptr);
    { GuardPush push(guardNode); image.SetBorderRadius(Dimension(10.0)); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    {
        GuardPush push(guardNode);
        image.SetBorderRadius(std::optional<Dimension>(Dimension(10.0)), std::nullopt,
            std::optional<Dimension>(Dimension(20.0)), std::nullopt);
    }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    {
        GuardPush push(guardNode);
        NG::BorderRadiusProperty borderRadius;
        borderRadius.radiusTopLeft = Dimension(10.0);
        image.SetBorderRadius(borderRadius);
    }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
}

/**
 * @tc.name: ViewStackGuardPaintSetters001
 * @tc.desc: View-stack guard battery for SetBackBorder, SetImageFit, SetImageMatrix,
 *  SetMatchTextDirection, SetFitOriginSize.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageTestNg, ViewStackGuardPaintSetters001, TestSize.Level1)
{
    ImageModelNG image;
    auto guardNode = MakeGuardNode();
    ASSERT_NE(guardNode, nullptr);
    { GuardPush push(guardNode); image.SetBackBorder(); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPush push(guardNode); image.SetImageFit(ImageFit::COVER); }
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPush push(guardNode); image.SetImageMatrix(Matrix4::CreateIdentity()); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPush push(guardNode); image.SetMatchTextDirection(true); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPush push(guardNode); image.SetFitOriginSize(true); }
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
}

/**
 * @tc.name: ViewStackGuardPaintSetters002
 * @tc.desc: View-stack guard battery for SetImageSourceSize, SetImageFill, ResetImageFill,
 *  SetImageInterpolation, SetImageRepeat, SetImageRenderMode, SetAutoResize.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageTestNg, ViewStackGuardPaintSetters002, TestSize.Level1)
{
    ImageModelNG image;
    auto guardNode = MakeGuardNode();
    ASSERT_NE(guardNode, nullptr);
    {
        GuardPush push(guardNode);
        image.SetImageSourceSize(
            std::pair<Dimension, Dimension>(Dimension(100.0), Dimension(200.0)));
    }
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    { GuardPush push(guardNode); image.SetImageFill(Color::RED); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPush push(guardNode); image.ResetImageFill(); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPush push(guardNode); image.SetImageInterpolation(ImageInterpolation::HIGH); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPush push(guardNode); image.SetImageRepeat(ImageRepeat::REPEAT_X); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPush push(guardNode); image.SetImageRenderMode(ImageRenderMode::TEMPLATE); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPush push(guardNode); image.SetAutoResize(true); }
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
}

/**
 * @tc.name: ViewStackGuardFilterSetters001
 * @tc.desc: View-stack guard battery for SetColorFilterMatrix, SetDrawingColorFilter.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageTestNg, ViewStackGuardFilterSetters001, TestSize.Level1)
{
    ImageModelNG image;
    auto guardNode = MakeGuardNode();
    ASSERT_NE(guardNode, nullptr);
    RefPtr<DrawingColorFilter> filter = AceType::MakeRefPtr<CovDrawingColorFilter>();
    ASSERT_NE(filter, nullptr);
    { GuardPush push(guardNode); image.SetColorFilterMatrix(std::vector<float>{ 4.0f, 5.0f, 6.0f }); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPush push(guardNode); image.SetDrawingColorFilter(filter); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
}

/**
 * @tc.name: NodeVariantGuardSetters001
 * @tc.desc: Node-variant guard battery for SetSmoothEdge, SetDynamicRangeMode, SetHdrBrightness, SetBorderRadius.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageTestNg, NodeVariantGuardSetters001, TestSize.Level1)
{
    auto validNode = ImageModelNgCoverageTestNg::CreateImageNode(COV_SRC, COV_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNode();
    ASSERT_NE(guardNode, nullptr);
    auto validRender = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(validRender, nullptr);
    ImageModelNG::SetSmoothEdge(AceType::RawPtr(validNode), 0.5f);
    EXPECT_FLOAT_EQ(validRender->GetSmoothEdge().value_or(-1.0f), 0.5f);
    ImageModelNG::SetSmoothEdge(AceType::RawPtr(guardNode), 0.6f);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    ImageModelNG::SetDynamicRangeMode(AceType::RawPtr(guardNode), DynamicRangeMode::HIGH);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    ImageModelNG::SetHdrBrightness(nullptr, 1.5f); ImageModelNG::SetHdrBrightness(AceType::RawPtr(guardNode), 1.5f);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    ImageModelNG::SetBorderRadius(AceType::RawPtr(guardNode), Dimension(10.0));
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    ImageModelNG::SetBorderRadius(AceType::RawPtr(guardNode),
        std::optional<Dimension>(Dimension(10.0)), std::nullopt,
        std::optional<Dimension>(Dimension(20.0)), std::nullopt);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    NG::BorderRadiusProperty borderRadius;
    borderRadius.radiusTopLeft = Dimension(10.0);
    ImageModelNG::SetBorderRadius(AceType::RawPtr(guardNode), borderRadius);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
}

/**
 * @tc.name: NodeVariantGuardSetters002
 * @tc.desc: Node-variant guard battery for SetBackBorder, ResetBackBorder, ResetImageFill,
 *  InitImage, SetDrawingColorFilter, SetAutoResize.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageTestNg, NodeVariantGuardSetters002, TestSize.Level1)
{
    auto guardNode = MakeGuardNode();
    ASSERT_NE(guardNode, nullptr);
    RefPtr<DrawingColorFilter> filter = AceType::MakeRefPtr<CovDrawingColorFilter>();
    ASSERT_NE(filter, nullptr);
    ImageModelNG::SetBackBorder(AceType::RawPtr(guardNode));
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    ImageModelNG::ResetBackBorder(AceType::RawPtr(guardNode));
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    ImageModelNG::ResetImageFill(AceType::RawPtr(guardNode));
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    std::string initSrc = COV_SRC;
    ImageModelNG::InitImage(AceType::RawPtr(guardNode), initSrc);
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    ImageModelNG::SetDrawingColorFilter(AceType::RawPtr(guardNode), filter);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    ImageModelNG::SetAutoResize(AceType::RawPtr(guardNode), true);
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
}

/**
 * @tc.name: ImageModelNgCreatePictureType001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageTestNg, ImageModelNgCreatePictureType001, TestSize.Level1)
{
    ImageModelNG image;
    ImageInfoConfig cfg;
    cfg.type = ImageType::PICTURE_DRAWABLE;
    cfg.src = std::make_shared<std::string>(COV_SRC);
    cfg.bundleName = BUNDLE_NAME;
    cfg.moduleName = MODULE_NAME;
    image.Create(cfg);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(pattern->GetImageType(), ImageType::PICTURE_DRAWABLE);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_FALSE(layoutProperty->GetImageSourceInfo().has_value());
}

/**
 * @tc.name: ImageModelNgResetImageNullGuard001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageTestNg, ImageModelNgResetImageNullGuard001, TestSize.Level1)
{
    RefPtr<PixelMap> pixMap = nullptr;
    auto validNode = ImageModelNG::CreateFrameNode(777003, COV_SRC, pixMap, "", "", false, false);
    ASSERT_NE(validNode, nullptr);
    auto layout = validNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layout, nullptr);
    auto before = layout->GetImageSourceInfo().value_or(ImageSourceInfo("")).GetSrc();
    EXPECT_EQ(before, COV_SRC);

    ImageModelNG::ResetImage(nullptr);

    auto after = layout->GetImageSourceInfo().value_or(ImageSourceInfo(""));
    EXPECT_EQ(after.GetSrc(), before);
}

/**
 * @tc.name: ImageModelNgSetReloadKeyCold001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageTestNg, ImageModelNgSetReloadKeyCold001, TestSize.Level1)
{
    auto validNode = ImageModelNgCoverageTestNg::CreateImageNode(COV_SRC, COV_ALT);
    ASSERT_NE(validNode, nullptr);
    auto layout = validNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layout, nullptr);

    ImageModelNG::SetReloadKey(AceType::RawPtr(validNode), COV_RELOAD_KEY);
    auto withKey = layout->GetImageSourceInfo();
    ASSERT_TRUE(withKey.has_value());
    EXPECT_TRUE(withKey.value().GetReloadKey().has_value());
    if (withKey.value().GetReloadKey().has_value()) {
        EXPECT_EQ(withKey.value().GetReloadKey().value(), COV_RELOAD_KEY);
    }

    ImageModelNG::SetReloadKey(AceType::RawPtr(validNode), "");
    auto cleared = layout->GetImageSourceInfo();
    ASSERT_TRUE(cleared.has_value());
    EXPECT_FALSE(cleared.value().GetReloadKey().has_value());

    ImageModelNG::SetReloadKey(nullptr, COV_RELOAD_KEY);
    EXPECT_NE(validNode, nullptr);

    auto guardNode = MakeGuardNode();
    ASSERT_NE(guardNode, nullptr);
    ImageModelNG::SetReloadKey(AceType::RawPtr(guardNode), COV_RELOAD_KEY);
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
}

/**
 * @tc.name: ImageModelNgCreateFrameNodeSpan001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageTestNg, ImageModelNgCreateFrameNodeSpan001, TestSize.Level1)
{
    RefPtr<PixelMap> pixMap = nullptr;
    auto spanNode = ImageModelNG::CreateFrameNode(777001, COV_SRC, pixMap, "", "", false, true);
    ASSERT_NE(spanNode, nullptr);
    EXPECT_NE(AceType::DynamicCast<ImageSpanNode>(spanNode), nullptr);

    auto normalNode = ImageModelNG::CreateFrameNode(777002, COV_SRC, pixMap, "", "", false, false);
    ASSERT_NE(normalNode, nullptr);
    EXPECT_EQ(AceType::DynamicCast<ImageSpanNode>(normalNode), nullptr);
    auto layout = normalNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layout, nullptr);
    auto srcInfo = layout->GetImageSourceInfo();
    ASSERT_TRUE(srcInfo.has_value());
    EXPECT_EQ(srcInfo.value().GetSrc(), COV_SRC);
}

/**
 * @tc.name: ImageModelNgSetDraggableTwice001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageTestNg, ImageModelNgSetDraggableTwice001, TestSize.Level1)
{
    ImageModelNG image;
    ImageInfoConfig cfg;
    cfg.src = std::make_shared<std::string>(COV_SRC);
    image.Create(cfg);
    image.SetDraggable(true);
    image.SetDraggable(true);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    EXPECT_TRUE(frameNode->IsDraggable());
}

/**
 * @tc.name: SetDrawableDescriptorTypes001
 * @tc.desc: SetDrawableDescriptor: ANIMATED, PICTURE, BASE type dispatch and layout-update path.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageTestNg, SetDrawableDescriptorTypes001, TestSize.Level1)
{
    auto animNode = ImageModelNgCoverageTestNg::CreateImageNode(COV_SRC, COV_ALT); ASSERT_NE(animNode, nullptr);
    auto picNode = ImageModelNgCoverageTestNg::CreateImageNode(COV_SRC, COV_ALT); ASSERT_NE(picNode, nullptr);
    auto elseNode = ImageModelNgCoverageTestNg::CreateImageNode(COV_SRC, COV_ALT); ASSERT_NE(elseNode, nullptr);
    auto animated = AceType::MakeRefPtr<CovAnimatedDrawable>(); ASSERT_NE(animated, nullptr);
    auto picture = AceType::MakeRefPtr<CovPictureDrawable>(); ASSERT_NE(picture, nullptr);
    auto base = AceType::MakeRefPtr<DrawableDescriptor>(); ASSERT_NE(base, nullptr);
    ImageModelNG::SetDrawableDescriptor(AceType::RawPtr(animNode), AceType::RawPtr(animated));
    auto animPattern = animNode->GetPattern<ImagePattern>();
    ASSERT_NE(animPattern, nullptr);
    EXPECT_EQ(animPattern->GetImageType(), ImageType::ANIMATED_DRAWABLE);
    ImageModelNG::SetDrawableDescriptor(AceType::RawPtr(picNode), AceType::RawPtr(picture));
    auto picPattern = picNode->GetPattern<ImagePattern>();
    ASSERT_NE(picPattern, nullptr);
    EXPECT_EQ(picPattern->GetImageType(), ImageType::PICTURE_DRAWABLE);
    ImageModelNG::SetDrawableDescriptor(AceType::RawPtr(elseNode), AceType::RawPtr(base));
    auto elsePattern = elseNode->GetPattern<ImagePattern>();
    ASSERT_NE(elsePattern, nullptr);
    EXPECT_EQ(elsePattern->GetImageType(), ImageType::BASE);
    auto elseLayout = elseNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(elseLayout, nullptr);
    EXPECT_TRUE(elseLayout->GetImageSourceInfo().has_value());
}

/**
 * @tc.name: SetDrawableDescriptorNullGuard001
 * @tc.desc: SetDrawableDescriptor: null guard on non-image node, null descriptor, and layout-update guard null side.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageTestNg, SetDrawableDescriptorNullGuard001, TestSize.Level1)
{
    auto elseNode = ImageModelNgCoverageTestNg::CreateImageNode(COV_SRC, COV_ALT);
    ASSERT_NE(elseNode, nullptr);
    auto base = AceType::MakeRefPtr<DrawableDescriptor>();
    ASSERT_NE(base, nullptr);
    TextModelNG text;
    text.Create(u"cov");
    auto textNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(textNode, nullptr);
    ImageModelNG::SetDrawableDescriptor(AceType::RawPtr(textNode), AceType::RawPtr(base));
    EXPECT_NE(elseNode, nullptr);
    ImageModelNG::SetDrawableDescriptor(AceType::RawPtr(elseNode), nullptr);
    EXPECT_NE(elseNode, nullptr);
    auto guardNode = MakeGuardNode();
    ASSERT_NE(guardNode, nullptr);
    auto base2 = AceType::MakeRefPtr<DrawableDescriptor>();
    ASSERT_NE(base2, nullptr);
    ImageModelNG::SetDrawableDescriptor(AceType::RawPtr(guardNode), AceType::RawPtr(base2));
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
}

/**
 * @tc.name: ImageModelNgSetResourceCold001
 * @tc.desc: G3-A cold function. First coverage of SetResource: the null-resource guard, the
 *  resource-to-source-info propagation on a valid node, and the layout-update guard null side
 *  on a property-less node.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageTestNg, ImageModelNgSetResourceCold001, TestSize.Level1)
{
    auto validNode = ImageModelNgCoverageTestNg::CreateImageNode(COV_SRC, COV_ALT);
    ASSERT_NE(validNode, nullptr);
    auto layout = validNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layout, nullptr);

    ArkUI_Resource res;
    res.resId = 42;
    res.src = "/media/cov_resource.png";
    res.bundleName = "cov.bundle";
    res.moduleName = "cov.module";

    ImageModelNG::SetResource(nullptr, nullptr);
    EXPECT_NE(validNode, nullptr);

    ImageModelNG::SetResource(AceType::RawPtr(validNode), &res);
    auto srcInfo = layout->GetImageSourceInfo();
    ASSERT_TRUE(srcInfo.has_value());
    const ImageSourceInfo& info = srcInfo.value();
    EXPECT_EQ(info.GetSrc(), res.src);
    EXPECT_EQ(info.GetBundleName(), res.bundleName);
    EXPECT_EQ(info.GetModuleName(), res.moduleName);

    auto guardNode = MakeGuardNode();
    ASSERT_NE(guardNode, nullptr);
    ImageModelNG::SetResource(AceType::RawPtr(guardNode), &res);
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
}

/**
 * @tc.name: ImageModelNgSetResizableSliceConfigChange001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageTestNg, ImageModelNgSetResizableSliceConfigChange001, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    ImageModelNG image;
    ImageInfoConfig cfg;
    cfg.src = std::make_shared<std::string>(COV_SRC);
    image.Create(cfg);

    ImageResizableSlice sliceA;
    sliceA.SetResizableLeft(Dimension(10.0));
    sliceA.SetResizableTop(Dimension(20.0));
    image.SetResizableSlice(sliceA);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderProp = frameNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(renderProp, nullptr);
    auto written = renderProp->GetImageResizableSlice();
    ASSERT_TRUE(written.has_value());
    EXPECT_TRUE(written.value() == sliceA);

    ImageResizableSlice sliceB;
    sliceB.SetResizableLeft(Dimension(80.0));
    renderProp->UpdateImageResizableSlice(sliceB);
    auto overwritten = renderProp->GetImageResizableSlice();
    ASSERT_TRUE(overwritten.has_value());
    EXPECT_TRUE(overwritten.value() == sliceB);

    pattern->OnColorModeChange(static_cast<uint32_t>(ColorMode::DARK));
    auto reloaded = renderProp->GetImageResizableSlice();
    ASSERT_TRUE(reloaded.has_value());
    EXPECT_TRUE(reloaded.value() == sliceA);

    ImageModelNG orphan;
    orphan.SetResizableSlice(sliceA);
    EXPECT_NE(frameNode, nullptr);
    g_isConfigChangePerform = false;
}


} // namespace OHOS::Ace::NG
