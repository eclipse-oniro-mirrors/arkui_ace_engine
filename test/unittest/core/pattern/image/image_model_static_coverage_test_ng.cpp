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

#include "core/components_ng/pattern/image/image_model_static.h"
#include "core/components_ng/pattern/image/image_layout_property.h"
#include "core/components_ng/pattern/image/image_render_property.h"
#include "core/drawable/animated_drawable_descriptor.h"
#include "core/drawable/picture_drawable_descriptor.h"
#include "core/drawable/drawable_descriptor.h"
#include "core/pipeline_ng/pipeline_context.h"

namespace OHOS::Ace::NG {

namespace {
const std::string COV_SRC = "file://data/test/cov.png";
const std::string COV_ALT = "file://data/test/cov_alt.png";
const std::string COV_NETWORK = "https://example.com/cov.png";
const std::string COV_RELOAD_KEY = "reload-key-1";

RefPtr<FrameNode> MakeGuardNode()
{
    auto node = ImageBases::CreateImageNode(COV_SRC, COV_ALT);
    if (node) {
        node->layoutProperty_ = nullptr;
        node->paintProperty_ = nullptr;
    }
    return node;
}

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
} // namespace

class ImageModelStaticCoverageTestNg : public ImageBases {
public:
    static void PaintGuardSmoothAndRepeat(
        const RefPtr<FrameNode>& guardNode,
        const RefPtr<FrameNode>& freshNode,
        const RefPtr<FrameNode>& preNode,
        const RefPtr<ImageRenderProperty>& freshRender,
        const RefPtr<ImageRenderProperty>& preRender)
    {
        ImageModelStatic::SetSmoothEdge(AceType::RawPtr(guardNode), 0.5f);
        EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
        ImageModelStatic::SetSmoothEdge(AceType::RawPtr(guardNode), std::nullopt);
        EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
        ImageModelStatic::SetSmoothEdge(AceType::RawPtr(freshNode), std::nullopt);
        EXPECT_FALSE(freshRender->GetSmoothEdge().has_value());
        ImageModelStatic::SetSmoothEdge(AceType::RawPtr(preNode), 0.5f);
        EXPECT_TRUE(preRender->GetSmoothEdge().has_value());
        ImageModelStatic::SetSmoothEdge(AceType::RawPtr(preNode), std::nullopt);
        EXPECT_FALSE(preRender->GetSmoothEdge().has_value());

        ImageModelStatic::SetDynamicRangeMode(AceType::RawPtr(guardNode), DynamicRangeMode::HIGH);
        EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
        EXPECT_NE(guardNode->GetRenderContext(), nullptr);

        ImageModelStatic::SetImageRepeat(AceType::RawPtr(guardNode), ImageRepeat::REPEAT_X);
        EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
        ImageModelStatic::SetImageRepeat(AceType::RawPtr(guardNode), std::nullopt);
        EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
        ImageModelStatic::SetImageRepeat(AceType::RawPtr(freshNode), std::nullopt);
        EXPECT_FALSE(freshRender->GetImageRepeat().has_value());
        ImageModelStatic::SetImageRepeat(AceType::RawPtr(preNode), ImageRepeat::REPEAT_X);
        EXPECT_TRUE(preRender->GetImageRepeat().has_value());
        ImageModelStatic::SetImageRepeat(AceType::RawPtr(preNode), std::nullopt);
        EXPECT_FALSE(preRender->GetImageRepeat().has_value());
    }

    static void DrawableDescriptorAnimatedAndPicture(
        const RefPtr<FrameNode>& animNode,
        const RefPtr<FrameNode>& picNode)
    {
        auto animated = AceType::MakeRefPtr<CovAnimatedDrawable>();
        ASSERT_NE(animated, nullptr);
        ImageModelStatic::SetDrawableDescriptor(AceType::RawPtr(animNode), AceType::RawPtr(animated));
        auto animPattern = animNode->GetPattern<ImagePattern>();
        ASSERT_NE(animPattern, nullptr);
        EXPECT_EQ(animPattern->GetImageType(), ImageType::ANIMATED_DRAWABLE);

        auto picture = AceType::MakeRefPtr<CovPictureDrawable>();
        ASSERT_NE(picture, nullptr);
        ImageModelStatic::SetDrawableDescriptor(AceType::RawPtr(picNode), AceType::RawPtr(picture));
        auto picPattern = picNode->GetPattern<ImagePattern>();
        ASSERT_NE(picPattern, nullptr);
        EXPECT_EQ(picPattern->GetImageType(), ImageType::PICTURE_DRAWABLE);
    }
};

/**
 * @tc.name: ImageModelStaticLayoutGuardBattery001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelStaticCoverageTestNg, ImageModelStaticLayoutGuardBattery001, TestSize.Level1)
{
    auto guardNode = MakeGuardNode();
    ASSERT_NE(guardNode, nullptr);
    auto validNode = ImageModelStaticCoverageTestNg::CreateImageNode(COV_SRC, COV_ALT);
    ASSERT_NE(validNode, nullptr);

    ImageModelStatic::SetSrc(AceType::RawPtr(validNode), ImageSourceInfo(COV_SRC));
    auto validLayout = validNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(validLayout, nullptr);
    EXPECT_TRUE(validLayout->GetImageSourceInfo().has_value());

    ImageModelStatic::SetSrc(AceType::RawPtr(guardNode), ImageSourceInfo(COV_SRC));
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    EXPECT_NE(guardNode->GetPattern<ImagePattern>(), nullptr);
    ImageModelStatic::SetSrc(AceType::RawPtr(guardNode), std::nullopt);
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);

    ImageModelStatic::SetImageFit(AceType::RawPtr(guardNode), ImageFit::CONTAIN);
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    ImageModelStatic::SetImageFit(AceType::RawPtr(guardNode), std::nullopt);
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);

    ImageModelStatic::SetImageSourceSize(AceType::RawPtr(guardNode),
        std::pair<Dimension, Dimension>(Dimension(100.0_vp), Dimension(100.0_vp)));
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    ImageModelStatic::SetImageSourceSize(AceType::RawPtr(guardNode), std::nullopt);
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
}

/**
 * @tc.name: ImageModelStaticLayoutGuardBattery002
 * @tc.desc: G2 battery (layout family, part 2). SetAlt/SetAltError/SetAltPlaceholder/SetOrientation/
 *  SetPixelMap on a node whose layout property is absent take the null side of the ACE guard; the
 *  guard skips Update/Reset so the node keeps no property and is not corrupted.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelStaticCoverageTestNg, ImageModelStaticLayoutGuardBattery002, TestSize.Level1)
{
    auto guardNode = MakeGuardNode();
    ASSERT_NE(guardNode, nullptr);

    ImageModelStatic::SetAlt(AceType::RawPtr(guardNode), ImageSourceInfo(COV_ALT));
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    ImageModelStatic::SetAlt(AceType::RawPtr(guardNode), std::nullopt);
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);

    ImageModelStatic::SetAltError(AceType::RawPtr(guardNode), ImageSourceInfo(COV_NETWORK));
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    ImageModelStatic::SetAltError(AceType::RawPtr(guardNode), ImageSourceInfo(COV_ALT));
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    ImageModelStatic::SetAltError(AceType::RawPtr(guardNode), std::nullopt);
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);

    ImageModelStatic::SetAltPlaceholder(AceType::RawPtr(guardNode), ImageSourceInfo(COV_ALT));
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    ImageModelStatic::SetAltPlaceholder(AceType::RawPtr(guardNode), std::nullopt);
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);

    ImageModelStatic::SetOrientation(AceType::RawPtr(guardNode), ImageRotateOrientation::RIGHT);
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    EXPECT_NE(guardNode->GetPattern<ImagePattern>(), nullptr);

    RefPtr<PixelMap> nullPixelMap = nullptr;
    ImageModelStatic::SetPixelMap(AceType::RawPtr(guardNode), nullPixelMap);
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
}

/**
 * @tc.name: ImageModelStaticPaintGuardBattery001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelStaticCoverageTestNg, ImageModelStaticPaintGuardBattery001, TestSize.Level1)
{
    auto guardNode = MakeGuardNode();
    ASSERT_NE(guardNode, nullptr);
    auto freshNode = ImageModelStaticCoverageTestNg::CreateImageNode(COV_SRC, COV_ALT);
    ASSERT_NE(freshNode, nullptr);
    auto preNode = ImageModelStaticCoverageTestNg::CreateImageNode(COV_SRC, COV_ALT);
    ASSERT_NE(preNode, nullptr);
    auto freshRender = freshNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(freshRender, nullptr);
    auto preRender = preNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(preRender, nullptr);

    PaintGuardSmoothAndRepeat(guardNode, freshNode, preNode, freshRender, preRender);

    ImageModelStatic::SetImageRenderMode(AceType::RawPtr(guardNode), ImageRenderMode::TEMPLATE);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    ImageModelStatic::SetImageRenderMode(AceType::RawPtr(guardNode), std::nullopt);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    ImageModelStatic::SetImageRenderMode(AceType::RawPtr(freshNode), std::nullopt);
    EXPECT_FALSE(freshRender->GetImageRenderMode().has_value());
    ImageModelStatic::SetImageRenderMode(AceType::RawPtr(preNode), ImageRenderMode::TEMPLATE);
    EXPECT_TRUE(preRender->GetImageRenderMode().has_value());
    ImageModelStatic::SetImageRenderMode(AceType::RawPtr(preNode), std::nullopt);
    EXPECT_FALSE(preRender->GetImageRenderMode().has_value());

    ImageModelStatic::SetImageMatrix(AceType::RawPtr(guardNode), Matrix4::CreateIdentity());
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);

    ImageModelStatic::SetImageFill(AceType::RawPtr(guardNode), Color::RED);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    ImageModelStatic::SetImageFill(AceType::RawPtr(guardNode), std::nullopt);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    ImageModelStatic::SetImageFill(AceType::RawPtr(freshNode), std::nullopt);
    EXPECT_FALSE(freshRender->GetSvgFillColor().has_value());
    ImageModelStatic::SetImageFill(AceType::RawPtr(preNode), Color::RED);
    EXPECT_TRUE(preRender->GetSvgFillColor().has_value());
    ImageModelStatic::SetImageFill(AceType::RawPtr(preNode), std::nullopt);
    EXPECT_FALSE(preRender->GetSvgFillColor().has_value());
}

/**
 * @tc.name: ImageModelStaticPaintGuardBattery002
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelStaticCoverageTestNg, ImageModelStaticPaintGuardBattery002, TestSize.Level1)
{
    auto guardNode = MakeGuardNode();
    ASSERT_NE(guardNode, nullptr);

    ImageModelStatic::SetContentTransition(AceType::RawPtr(guardNode), ContentTransitionType::IDENTITY);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);

    ImageModelStatic::SetAntialiased(AceType::RawPtr(guardNode), true);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    ImageModelStatic::SetAntialiased(AceType::RawPtr(guardNode), std::nullopt);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);

    ImageModelStatic::SetImageInterpolation(AceType::RawPtr(guardNode), ImageInterpolation::HIGH);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);

    RefPtr<DrawingLattice> nullLattice = nullptr;
    ImageModelStatic::SetResizableLattice(AceType::RawPtr(guardNode), nullLattice);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);

    RefPtr<DrawingColorFilter> nullFilter = nullptr;
    ImageModelStatic::SetDrawingColorFilter(AceType::RawPtr(guardNode), nullFilter);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    ImageModelStatic::SetDrawingColorFilter(AceType::RawPtr(guardNode), nullFilter);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);

    ImageModelStatic::SetHdrBrightness(AceType::RawPtr(guardNode), 1.5f);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    ImageModelStatic::SetHdrBrightness(AceType::RawPtr(guardNode), std::nullopt);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
}

/**
 * @tc.name: ImageModelStaticSetReloadKeyCold001
 * @tc.desc: G2 cold function. First coverage of SetReloadKey: entry guards on null node and on a
 *  node without an image layout property, the reloadKey.empty() ternary on both sides, and the
 *  layout-property update on a node that does hold one.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelStaticCoverageTestNg, ImageModelStaticSetReloadKeyCold001, TestSize.Level1)
{
    auto validNode = ImageModelStaticCoverageTestNg::CreateImageNode(COV_SRC, COV_ALT);
    ASSERT_NE(validNode, nullptr);
    auto layoutProperty = validNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    ImageModelStatic::SetReloadKey(AceType::RawPtr(validNode), COV_RELOAD_KEY);
    auto withKey = layoutProperty->GetImageSourceInfo();
    ASSERT_TRUE(withKey.has_value());
    EXPECT_TRUE(withKey.value().GetReloadKey().has_value());
    if (withKey.value().GetReloadKey().has_value()) {
        EXPECT_EQ(withKey.value().GetReloadKey().value(), COV_RELOAD_KEY);
    }

    ImageModelStatic::SetReloadKey(AceType::RawPtr(validNode), "");
    auto cleared = layoutProperty->GetImageSourceInfo();
    ASSERT_TRUE(cleared.has_value());
    EXPECT_FALSE(cleared.value().GetReloadKey().has_value());

    ImageModelStatic::SetReloadKey(nullptr, COV_RELOAD_KEY);
    EXPECT_NE(validNode, nullptr);

    auto guardNode = MakeGuardNode();
    ASSERT_NE(guardNode, nullptr);
    ImageModelStatic::SetReloadKey(AceType::RawPtr(guardNode), COV_RELOAD_KEY);
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
}

/**
 * @tc.name: ImageModelStaticSetDrawableDescriptorCold001
 * @tc.desc: G2 cold function. First coverage of SetDrawableDescriptor: entry guards, the
 *  ANIMATED/PICTURE dispatch that stamps the pattern image type, the else path that writes the
 *  pixel-map source, and the layout update guard null side on a property-less node.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelStaticCoverageTestNg, ImageModelStaticSetDrawableDescriptorCold001, TestSize.Level1)
{
    auto animNode = ImageModelStaticCoverageTestNg::CreateImageNode(COV_SRC, COV_ALT);
    ASSERT_NE(animNode, nullptr);
    auto picNode = ImageModelStaticCoverageTestNg::CreateImageNode(COV_SRC, COV_ALT);
    ASSERT_NE(picNode, nullptr);
    auto elseNode = ImageModelStaticCoverageTestNg::CreateImageNode(COV_SRC, COV_ALT);
    ASSERT_NE(elseNode, nullptr);

    DrawableDescriptorAnimatedAndPicture(animNode, picNode);

    auto base = AceType::MakeRefPtr<DrawableDescriptor>();
    ASSERT_NE(base, nullptr);
    ImageModelStatic::SetDrawableDescriptor(AceType::RawPtr(elseNode), AceType::RawPtr(base));
    auto elsePattern = elseNode->GetPattern<ImagePattern>();
    ASSERT_NE(elsePattern, nullptr);
    EXPECT_EQ(elsePattern->GetImageType(), ImageType::BASE);
    auto elseLayout = elseNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(elseLayout, nullptr);
    EXPECT_TRUE(elseLayout->GetImageSourceInfo().has_value());

    auto guardNode = MakeGuardNode();
    ASSERT_NE(guardNode, nullptr);
    auto base2 = AceType::MakeRefPtr<DrawableDescriptor>();
    ASSERT_NE(base2, nullptr);
    ImageModelStatic::SetDrawableDescriptor(AceType::RawPtr(guardNode), AceType::RawPtr(base2));
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);

    ImageModelStatic::SetDrawableDescriptor(nullptr, AceType::RawPtr(base));
    EXPECT_NE(elseNode, nullptr);
    ImageModelStatic::SetDrawableDescriptor(AceType::RawPtr(elseNode), nullptr);
    EXPECT_NE(elseNode, nullptr);
}


} // namespace OHOS::Ace::NG
