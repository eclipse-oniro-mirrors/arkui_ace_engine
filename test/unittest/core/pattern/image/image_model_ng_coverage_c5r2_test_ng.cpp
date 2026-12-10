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
#include "core/components_ng/pattern/text/text_model_ng.h"

namespace OHOS::Ace::NG {
namespace {
const std::string C5R2_SRC = "file://data/test/c5r2_src.png";
const std::string C5R2_ALT = "file://data/test/c5r2_alt.png";
const std::string C5R2_OTHER_SRC = "file://data/test/c5r2_other.png";
const std::string C5R2_RES_SRC = "/media/c5r2_resource.png";
const std::string C5R2_ERR_SEED = "file://data/test/c5r2_err_seed.png";
const std::string C5R2_ERR_OTHER = "file://data/test/c5r2_err_other.png";
const std::string C5R2_PH_SEED = "file://data/test/c5r2_ph_seed.png";
const std::string C5R2_ALT_SEED = "file://data/test/c5r2_alt_seed.png";
const std::string C5R2_SEED_SRC = "file://data/test/c5r2_seed_src.png";

RefPtr<FrameNode> MakeGuardNodeC5r2()
{
    auto node = ImageBases::CreateImageNode(C5R2_SRC, C5R2_ALT);
    if (node) {
        node->layoutProperty_ = nullptr;
        node->paintProperty_ = nullptr;
    }
    return node;
}

class GuardPushC5r2 {
public:
    explicit GuardPushC5r2(const RefPtr<FrameNode>& node)
    {
        ViewStackProcessor::GetInstance()->Push(node);
    }
    ~GuardPushC5r2()
    {
        ViewStackProcessor::GetInstance()->Pop();
    }
};

void ResetStackC5r2()
{
    ViewStackProcessor::GetInstance()->ClearStack();
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetMainFrameNode(), nullptr);
}

class ConfigChangeHookC5r2 {
public:
    explicit ConfigChangeHookC5r2(bool value) : saved_(g_isConfigChangePerform)
    {
        g_isConfigChangePerform = value;
    }
    ~ConfigChangeHookC5r2()
    {
        g_isConfigChangePerform = saved_;
    }

private:
    bool saved_ = false;
};

class C5r2Lattice : public DrawingLattice {
    DECLARE_ACE_TYPE(C5r2Lattice, DrawingLattice);

public:
    std::string DumpToString() override
    {
        return "c5r2-lattice";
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

ImageResizableSlice MakeSliceC5r2(double left, double right, double top, double bottom)
{
    ImageResizableSlice slice;
    slice.SetResizableLeft(Dimension(left));
    slice.SetResizableRight(Dimension(right));
    slice.SetResizableTop(Dimension(top));
    slice.SetResizableBottom(Dimension(bottom));
    return slice;
}
} // namespace

class ImageModelNgCoverageC5r2TestNg : public ImageBases {};

/**
 * @tc.name: NodeVariantNullSideSetters001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC5r2TestNg, NodeVariantNullSideSetters001, TestSize.Level1)
{
    ResetStackC5r2();
    auto validNode = ImageBases::CreateImageNode(C5R2_SRC, C5R2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNodeC5r2();
    ASSERT_NE(guardNode, nullptr);
    auto validRender = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(validRender, nullptr);
    auto* rawValid = AceType::RawPtr(validNode);
    auto* rawGuard = AceType::RawPtr(guardNode);
    ImageModelNG::SetInitialSrc(rawValid, C5R2_SEED_SRC, "", "");
    ImageModelNG::SetBorderRadius(rawValid, Dimension(8.0));
    auto radiusBefore = validRender->GetBorderRadius();
    ASSERT_TRUE(radiusBefore.has_value());
    ImageModelNG::SetInitialSrc(nullptr, C5R2_OTHER_SRC, "b2", "m2");
    EXPECT_EQ(ImageModelNG::GetSrc(rawValid).GetSrc(), C5R2_SEED_SRC);
    ImageModelNG::SetInitialSrc(rawGuard, C5R2_OTHER_SRC, "", "");
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    EXPECT_EQ(ImageModelNG::GetSrc(rawGuard).GetSrc(), "");
    ImageModelNG::SetBorderRadius(nullptr, Dimension(4.0));
    EXPECT_TRUE(validRender->GetBorderRadius() == radiusBefore);
    ImageModelNG::SetBorderRadius(nullptr, Dimension(1.0), Dimension(2.0), Dimension(3.0), Dimension(4.0));
    EXPECT_TRUE(validRender->GetBorderRadius() == radiusBefore);
    NG::BorderRadiusProperty prop;
    prop.radiusTopLeft = Dimension(2.0);
    prop.multiValued = true;
    ImageModelNG::SetBorderRadius(nullptr, prop);
    EXPECT_TRUE(validRender->GetBorderRadius() == radiusBefore);
    EXPECT_TRUE(validRender->GetNeedBorderRadius().value_or(false));
    ResetStackC5r2();
}

/**
 * @tc.name: NodeVariantNullSideSetters002
 * @tc.desc: Node-variant statics SetResource, SetAltResource, SetContentTransition, SetAltError
 *  called with nullptr take the frameNode-null side; a seeded valid node keeps every value,
 *  proving the null-side calls returned before writing.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC5r2TestNg, NodeVariantNullSideSetters002, TestSize.Level1)
{
    ResetStackC5r2();
    auto validNode = ImageBases::CreateImageNode(C5R2_SRC, C5R2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNodeC5r2();
    ASSERT_NE(guardNode, nullptr);
    auto validRender = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(validRender, nullptr);
    auto* rawValid = AceType::RawPtr(validNode);
    ImageModelNG::SetInitialSrc(rawValid, C5R2_SEED_SRC, "", "");
    ImageModelNG::SetContentTransition(rawValid, ContentTransitionType::OPACITY);
    ImageModelNG::SetAltError(rawValid, ImageSourceInfo(C5R2_ERR_SEED));
    ArkUI_Resource res;
    res.resId = 43;
    res.src = C5R2_RES_SRC;
    res.bundleName = "c5r2.bundle";
    res.moduleName = "c5r2.module";
    ImageModelNG::SetResource(nullptr, &res);
    EXPECT_EQ(ImageModelNG::GetSrc(rawValid).GetSrc(), C5R2_SEED_SRC);
    ImageModelNG::SetAltResource(nullptr, &res);
    EXPECT_EQ(ImageModelNG::GetAlt(rawValid).GetSrc(), C5R2_ALT);
    ImageModelNG::SetContentTransition(nullptr, ContentTransitionType::IDENTITY);
    EXPECT_EQ(validRender->GetContentTransition().value_or(ContentTransitionType::IDENTITY),
        ContentTransitionType::OPACITY);
    ImageModelNG::SetAltError(nullptr, ImageSourceInfo(C5R2_ERR_OTHER));
    EXPECT_EQ(ImageModelNG::GetAltError(rawValid).GetSrc(), C5R2_ERR_SEED);
    ResetStackC5r2();
}

/**
 * @tc.name: InstanceClearStackSetters001
 * @tc.desc: Instance setters SetHdrBrightness, SetBorderRadius (single/multi/prop), SetImageMatrix
 *  on a verified-empty stack take the frameNode-null side and return; all seeds are written through
 *  the node variants with values different from every trigger (L1).
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC5r2TestNg, InstanceClearStackSetters001, TestSize.Level1)
{
    ResetStackC5r2();
    auto validNode = ImageBases::CreateImageNode(C5R2_SRC, C5R2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto validRender = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(validRender, nullptr);
    auto* rawValid = AceType::RawPtr(validNode);
    ImageModelNG image;
    ImageModelNG::SetHdrBrightness(rawValid, 0.25f);
    ImageModelNG::SetBorderRadius(rawValid, Dimension(8.0));
    auto radiusBefore = validRender->GetBorderRadius();
    ASSERT_TRUE(radiusBefore.has_value());
    auto m1 = Matrix4::CreateTranslate(3.0, 4.0, 0.0);
    ImageModelNG::SetImageMatrix(rawValid, m1);
    ResetStackC5r2();
    image.SetHdrBrightness(0.5f);
    EXPECT_FLOAT_EQ(validRender->GetHdrBrightness().value_or(-1.0f), 0.25f);
    image.SetBorderRadius(Dimension(4.0));
    EXPECT_TRUE(validRender->GetBorderRadius() == radiusBefore);
    auto radiusOpt = std::optional<Dimension>(Dimension(1.0));
    auto radiusOpt3 = std::optional<Dimension>(Dimension(3.0));
    image.SetBorderRadius(radiusOpt, std::nullopt, radiusOpt3, std::nullopt);
    EXPECT_TRUE(validRender->GetBorderRadius() == radiusBefore);
    NG::BorderRadiusProperty prop2;
    prop2.radiusTopLeft = Dimension(2.0);
    prop2.multiValued = true;
    image.SetBorderRadius(prop2);
    EXPECT_TRUE(validRender->GetBorderRadius() == radiusBefore);
    image.SetImageMatrix(Matrix4::CreateScale(2.0, 2.0, 1.0));
    EXPECT_TRUE(ImageModelNG::GetImageMatrix(rawValid) == m1);
    ResetStackC5r2();
}

/**
 * @tc.name: InstanceClearStackSetters002
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC5r2TestNg, InstanceClearStackSetters002, TestSize.Level1)
{
    ResetStackC5r2();
    auto validNode = ImageBases::CreateImageNode(C5R2_SRC, C5R2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto validRender = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(validRender, nullptr);
    auto* rawValid = AceType::RawPtr(validNode);
    ImageModelNG image;
    auto slice1 = MakeSliceC5r2(3.0, 4.0, 5.0, 6.0);
    ImageModelNG::SetResizableSlice(rawValid, slice1);
    ImageModelNG::SetAltError(rawValid, ImageSourceInfo(C5R2_ERR_SEED));
    auto sliceBefore = validRender->GetImageResizableSlice();
    ASSERT_TRUE(sliceBefore.has_value());
    ResetStackC5r2();
    auto slice2 = MakeSliceC5r2(7.0, 8.0, 9.0, 10.0);
    image.SetResizableSlice(slice2);
    EXPECT_TRUE(validRender->GetImageResizableSlice() == sliceBefore);
    image.SetAltError(ImageSourceInfo(C5R2_ERR_OTHER));
    EXPECT_EQ(ImageModelNG::GetAltError(rawValid).GetSrc(), C5R2_ERR_SEED);
    {
        ConfigChangeHookC5r2 hook(true);
        ResetStackC5r2();
        auto slice3 = MakeSliceC5r2(11.0, 12.0, 13.0, 14.0);
        image.SetResizableSlice(slice3);
    }
    EXPECT_TRUE(validRender->GetImageResizableSlice() == sliceBefore);
    ResetStackC5r2();
}

/**
 * @tc.name: PaintInstanceCastNullSetters001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC5r2TestNg, PaintInstanceCastNullSetters001, TestSize.Level1)
{
    ResetStackC5r2();
    auto validNode = ImageBases::CreateImageNode(C5R2_SRC, C5R2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNodeC5r2();
    ASSERT_NE(guardNode, nullptr);
    auto validRender = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(validRender, nullptr);
    auto* rawValid = AceType::RawPtr(validNode);
    ImageModelNG image;
    ImageModelNG::SetHdrBrightness(rawValid, 0.25f);
    ImageModelNG::SetBorderRadius(rawValid, Dimension(8.0));
    auto radiusBefore = validRender->GetBorderRadius();
    ASSERT_TRUE(radiusBefore.has_value());
    { GuardPushC5r2 push(guardNode); image.SetHdrBrightness(0.5f); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPushC5r2 push(validNode); image.SetHdrBrightness(0.25f); }
    EXPECT_FLOAT_EQ(validRender->GetHdrBrightness().value_or(-1.0f), 0.25f);
    { GuardPushC5r2 push(guardNode); image.SetBorderRadius(Dimension(4.0)); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    EXPECT_TRUE(guardNode->GetPattern<ImagePattern>()->needBorderRadius_);
    { GuardPushC5r2 push(validNode); image.SetBorderRadius(Dimension(8.0)); }
    EXPECT_TRUE(validRender->GetBorderRadius() == radiusBefore);
    ResetStackC5r2();
}

/**
 * @tc.name: PaintInstanceCastNullSetters002
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC5r2TestNg, PaintInstanceCastNullSetters002, TestSize.Level1)
{
    ResetStackC5r2();
    auto validNode = ImageBases::CreateImageNode(C5R2_SRC, C5R2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNodeC5r2();
    ASSERT_NE(guardNode, nullptr);
    auto validRender = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(validRender, nullptr);
    auto* rawValid = AceType::RawPtr(validNode);
    ImageModelNG image;
    auto radiusOpt = std::optional<Dimension>(Dimension(1.0));
    auto radiusOpt3 = std::optional<Dimension>(Dimension(3.0));
    NG::BorderRadiusProperty prop;
    prop.radiusTopLeft = Dimension(2.0);
    prop.multiValued = true;
    auto m1 = Matrix4::CreateTranslate(3.0, 4.0, 0.0);
    ImageModelNG::SetImageMatrix(rawValid, m1);
    ImageModelNG::SetBorderRadius(rawValid, radiusOpt, std::nullopt, radiusOpt3, std::nullopt);
    auto radiusBefore293 = validRender->GetBorderRadius();
    ASSERT_TRUE(radiusBefore293.has_value());
    { GuardPushC5r2 push(guardNode); image.SetBorderRadius(radiusOpt, std::nullopt, radiusOpt3, std::nullopt); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPushC5r2 push(validNode); image.SetBorderRadius(radiusOpt, std::nullopt, radiusOpt3, std::nullopt); }
    EXPECT_TRUE(validRender->GetBorderRadius() == radiusBefore293);
    ImageModelNG::SetBorderRadius(rawValid, prop);
    auto radiusBefore330 = validRender->GetBorderRadius();
    ASSERT_TRUE(radiusBefore330.has_value());
    { GuardPushC5r2 push(guardNode); image.SetBorderRadius(prop); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPushC5r2 push(validNode); image.SetBorderRadius(prop); }
    EXPECT_TRUE(validRender->GetBorderRadius() == radiusBefore330);
    { GuardPushC5r2 push(guardNode); image.SetImageMatrix(Matrix4::CreateScale(2.0, 2.0, 1.0)); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPushC5r2 push(validNode); image.SetImageMatrix(m1); }
    EXPECT_TRUE(ImageModelNG::GetImageMatrix(rawValid) == m1);
    ResetStackC5r2();
}

/**
 * @tc.name: PaintInstanceCastNullSetters003
 * @tc.desc: Paint-family instance setters SetSmoothEdge and SetMatchTextDirection with the
 *  property-null guard node pushed take the cast-null side; each also runs the equal-value write
 *  on a seeded valid node (inlined Check early-return).
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC5r2TestNg, PaintInstanceCastNullSetters003, TestSize.Level1)
{
    ResetStackC5r2();
    auto validNode = ImageBases::CreateImageNode(C5R2_SRC, C5R2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNodeC5r2();
    ASSERT_NE(guardNode, nullptr);
    auto validRender = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(validRender, nullptr);
    auto* rawValid = AceType::RawPtr(validNode);
    ImageModelNG image;
    ImageModelNG::SetSmoothEdge(rawValid, 0.5f);
    ImageModelNG::SetMatchTextDirection(rawValid, true);
    { GuardPushC5r2 push(guardNode); image.SetSmoothEdge(0.6f); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPushC5r2 push(validNode); image.SetSmoothEdge(0.5f); }
    EXPECT_FLOAT_EQ(validRender->GetSmoothEdge().value_or(-1.0f), 0.5f);
    { GuardPushC5r2 push(guardNode); image.SetMatchTextDirection(false); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPushC5r2 push(validNode); image.SetMatchTextDirection(true); }
    EXPECT_TRUE(validRender->GetMatchTextDirection().value_or(false));
    ResetStackC5r2();
}

/**
 * @tc.name: PaintInstanceCastNullSetters004
 * @tc.desc: Paint-family instance setters SetImageInterpolation, SetImageRepeat, SetImageRenderMode
 *  with the property-null guard node pushed take the cast-null side; each also runs the equal-value
 *  write on a seeded valid node (inlined Check early-return).
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC5r2TestNg, PaintInstanceCastNullSetters004, TestSize.Level1)
{
    ResetStackC5r2();
    auto validNode = ImageBases::CreateImageNode(C5R2_SRC, C5R2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNodeC5r2();
    ASSERT_NE(guardNode, nullptr);
    auto validRender = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(validRender, nullptr);
    auto* rawValid = AceType::RawPtr(validNode);
    ImageModelNG image;
    ImageModelNG::SetImageInterpolation(rawValid, ImageInterpolation::LOW);
    ImageModelNG::SetImageRepeat(rawValid, ImageRepeat::REPEAT_X);
    ImageModelNG::SetImageRenderMode(rawValid, ImageRenderMode::TEMPLATE);
    { GuardPushC5r2 push(guardNode); image.SetImageInterpolation(ImageInterpolation::NONE); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPushC5r2 push(validNode); image.SetImageInterpolation(ImageInterpolation::LOW); }
    EXPECT_TRUE(validRender->GetImageInterpolation().value_or(ImageInterpolation::NONE) ==
        ImageInterpolation::LOW);
    { GuardPushC5r2 push(guardNode); image.SetImageRepeat(ImageRepeat::NO_REPEAT); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPushC5r2 push(validNode); image.SetImageRepeat(ImageRepeat::REPEAT_X); }
    EXPECT_TRUE(validRender->GetImageRepeat().value_or(ImageRepeat::NO_REPEAT) == ImageRepeat::REPEAT_X);
    { GuardPushC5r2 push(guardNode); image.SetImageRenderMode(ImageRenderMode::ORIGINAL); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPushC5r2 push(validNode); image.SetImageRenderMode(ImageRenderMode::TEMPLATE); }
    EXPECT_TRUE(validRender->GetImageRenderMode().value_or(ImageRenderMode::ORIGINAL) ==
        ImageRenderMode::TEMPLATE);
    ResetStackC5r2();
}

/**
 * @tc.name: PaintInstanceCastNullSetters005
 * @tc.desc: Paint-family instance setter SetResizableSlice with the property-null guard node pushed
 *  takes the cast-null side; also runs the equal-value write on a seeded valid node (inlined Check
 *  early-return).
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC5r2TestNg, PaintInstanceCastNullSetters005, TestSize.Level1)
{
    ResetStackC5r2();
    auto validNode = ImageBases::CreateImageNode(C5R2_SRC, C5R2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNodeC5r2();
    ASSERT_NE(guardNode, nullptr);
    auto validRender = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(validRender, nullptr);
    auto* rawValid = AceType::RawPtr(validNode);
    ImageModelNG image;
    auto slice1 = MakeSliceC5r2(3.0, 4.0, 5.0, 6.0);
    ImageModelNG::SetResizableSlice(rawValid, slice1);
    auto slice2 = MakeSliceC5r2(7.0, 8.0, 9.0, 10.0);
    { GuardPushC5r2 push(guardNode); image.SetResizableSlice(slice2); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPushC5r2 push(validNode); image.SetResizableSlice(slice1); }
    EXPECT_TRUE(validRender->GetImageResizableSlice().value_or(ImageResizableSlice{}) == slice1);
    ResetStackC5r2();
}

/**
 * @tc.name: LayoutInstanceCastNullSetters001
 * @tc.desc: Layout-family instance setters SetAlt, SetFitOriginSize, SetAutoResize with the
 *  property-null guard node pushed take the cast-null side of the ACE_UPDATE_LAYOUT_PROPERTY macro;
 *  each also runs the equal-value write on a seeded valid node (inlined Check early-return).
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC5r2TestNg, LayoutInstanceCastNullSetters001, TestSize.Level1)
{
    ResetStackC5r2();
    auto validNode = ImageBases::CreateImageNode(C5R2_SRC, C5R2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNodeC5r2();
    ASSERT_NE(guardNode, nullptr);
    auto validLayout = validNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(validLayout, nullptr);
    auto* rawValid = AceType::RawPtr(validNode);
    ImageModelNG image;
    ImageModelNG::SetAlt(rawValid, ImageSourceInfo(C5R2_ALT_SEED));
    ImageModelNG::SetFitOriginSize(rawValid, true);
    ImageModelNG::SetAutoResize(rawValid, false);
    { GuardPushC5r2 push(guardNode); image.SetAlt(ImageSourceInfo(C5R2_ALT)); }
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    { GuardPushC5r2 push(validNode); image.SetAlt(ImageSourceInfo(C5R2_ALT_SEED)); }
    EXPECT_EQ(ImageModelNG::GetAlt(rawValid).GetSrc(), C5R2_ALT_SEED);
    { GuardPushC5r2 push(guardNode); image.SetFitOriginSize(false); }
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    { GuardPushC5r2 push(validNode); image.SetFitOriginSize(true); }
    EXPECT_TRUE(validLayout->GetFitOriginalSize().value_or(false));
    { GuardPushC5r2 push(guardNode); image.SetAutoResize(true); }
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    { GuardPushC5r2 push(validNode); image.SetAutoResize(false); }
    EXPECT_FALSE(validLayout->GetAutoResize().value_or(true));
    ResetStackC5r2();
}

/**
 * @tc.name: LayoutInstanceCastNullSetters002
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC5r2TestNg, LayoutInstanceCastNullSetters002, TestSize.Level1)
{
    ResetStackC5r2();
    auto validNode = ImageBases::CreateImageNode(C5R2_SRC, C5R2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNodeC5r2();
    ASSERT_NE(guardNode, nullptr);
    auto validLayout = validNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(validLayout, nullptr);
    auto* rawValid = AceType::RawPtr(validNode);
    ImageModelNG image;
    ImageModelNG::SetAltError(rawValid, ImageSourceInfo(C5R2_ERR_SEED));
    ImageModelNG::SetAltPlaceholder(rawValid, ImageSourceInfo(C5R2_PH_SEED));
    {
        ConfigChangeHookC5r2 hook(true);
        ImageModelNG::SetImageFillSetByUser(rawValid, true);
    }
    ASSERT_TRUE(validLayout->GetImageFillSetByUser().value_or(false));
    { GuardPushC5r2 push(guardNode); image.SetAltError(ImageSourceInfo(C5R2_ERR_OTHER)); }
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    { GuardPushC5r2 push(validNode); image.SetAltError(ImageSourceInfo(C5R2_ERR_SEED)); }
    EXPECT_EQ(ImageModelNG::GetAltError(rawValid).GetSrc(), C5R2_ERR_SEED);
    { GuardPushC5r2 push(guardNode); image.SetAltPlaceholder(ImageSourceInfo(C5R2_SRC)); }
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    { GuardPushC5r2 push(validNode); image.SetAltPlaceholder(ImageSourceInfo(C5R2_PH_SEED)); }
    EXPECT_EQ(ImageModelNG::GetAltPlaceholder(rawValid).GetSrc(), C5R2_PH_SEED);
    {
        ConfigChangeHookC5r2 hook(true);
        { GuardPushC5r2 push(guardNode); image.SetImageFillSetByUser(true); }
        EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
        { GuardPushC5r2 push(validNode); image.SetImageFillSetByUser(true); }
        EXPECT_TRUE(validLayout->GetImageFillSetByUser().value_or(false));
    }
    ResetStackC5r2();
}

/**
 * @tc.name: LatticeTransitionCastNullSetters001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC5r2TestNg, LatticeTransitionCastNullSetters001, TestSize.Level1)
{
    ResetStackC5r2();
    auto validNode = ImageBases::CreateImageNode(C5R2_SRC, C5R2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNodeC5r2();
    ASSERT_NE(guardNode, nullptr);
    auto validRender = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(validRender, nullptr);
    auto* rawValid = AceType::RawPtr(validNode);
    auto lattice = AceType::MakeRefPtr<C5r2Lattice>();
    ASSERT_NE(lattice, nullptr);
    ImageModelNG image;
    ImageModelNG::SetResizableLattice(rawValid, lattice);
    { GuardPushC5r2 push(guardNode); image.SetResizableLattice(lattice); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPushC5r2 push(validNode); image.SetResizableLattice(lattice); }
    EXPECT_EQ(ImageModelNG::GetResizableLattice(rawValid).GetRawPtr(), AceType::RawPtr(lattice));
    { GuardPushC5r2 push(guardNode); image.ResetResizableLattice(); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPushC5r2 push(validNode); image.ResetResizableLattice(); }
    EXPECT_TRUE(validRender->GetImageResizableLattice().has_value());
    { GuardPushC5r2 push(validNode); image.ResetResizableLattice(); }
    EXPECT_EQ(ImageModelNG::GetResizableLattice(rawValid), nullptr);
    ResetStackC5r2();
}

/**
 * @tc.name: LatticeTransitionCastNullSetters002
 * @tc.desc: Transition instance setters SetContentTransition and SetAntiAlias with the property-null
 *  guard node pushed take the cast-null side; the equal-value halves drive the inlined Check
 *  early-return side, re-writing the seeded OPACITY/true values.
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC5r2TestNg, LatticeTransitionCastNullSetters002, TestSize.Level1)
{
    ResetStackC5r2();
    auto validNode = ImageBases::CreateImageNode(C5R2_SRC, C5R2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardNodeC5r2();
    ASSERT_NE(guardNode, nullptr);
    auto validRender = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(validRender, nullptr);
    auto* rawValid = AceType::RawPtr(validNode);
    ImageModelNG image;
    ImageModelNG::SetContentTransition(rawValid, ContentTransitionType::OPACITY);
    ImageModelNG::SetAntiAlias(rawValid, true);
    { GuardPushC5r2 push(guardNode); image.SetContentTransition(ContentTransitionType::IDENTITY); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPushC5r2 push(validNode); image.SetContentTransition(ContentTransitionType::OPACITY); }
    EXPECT_EQ(validRender->GetContentTransition().value_or(ContentTransitionType::IDENTITY),
        ContentTransitionType::OPACITY);
    { GuardPushC5r2 push(guardNode); image.SetAntiAlias(false); }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    { GuardPushC5r2 push(validNode); image.SetAntiAlias(true); }
    EXPECT_TRUE(ImageModelNG::GetAntiAlias(rawValid));
    ResetStackC5r2();
}

/**
 * @tc.name: GetSupportSvg2TextNodeSide001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC5r2TestNg, GetSupportSvg2TextNodeSide001, TestSize.Level1)
{
    ResetStackC5r2();
    auto validNode = ImageBases::CreateImageNode(C5R2_SRC, C5R2_ALT);
    ASSERT_NE(validNode, nullptr);
    TextModelNG text;
    text.Create(u"c5r2text");
    auto textNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(textNode, nullptr);
    auto* rawValid = AceType::RawPtr(validNode);
    auto* rawText = AceType::RawPtr(textNode);

    ImageModelNG::SetSupportSvg2(rawValid, true);
    EXPECT_TRUE(ImageModelNG::GetSupportSvg2(rawValid));
    EXPECT_EQ(ImageModelNG::GetSupportSvg2(nullptr), false);

    EXPECT_EQ(ImageModelNG::GetSupportSvg2(rawText), false);
    EXPECT_NE(textNode->GetPattern(), nullptr);

    ResetStackC5r2();
}

} // namespace OHOS::Ace::NG
