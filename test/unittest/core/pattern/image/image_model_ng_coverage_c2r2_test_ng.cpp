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

#include "base/image/image_resizable_slice.h"
#include "core/common/resource/resource_object.h"
#include "core/common/resource/resource_parse_utils.h"
#include "core/components_ng/pattern/image/image_layout_property.h"
#include "core/components_ng/pattern/image/image_render_property.h"
#include "interfaces/inner_api/ace/ai/image_analyzer.h"
#include "ui/base/versions.h"

namespace OHOS::Ace::NG {

namespace {
const std::string C2R2_SRC = "file://data/test/c2r2.png";
const std::string C2R2_ALT = "file://data/test/c2r2_alt.png";
const std::string C2R2_ALT2 = "file://data/test/c2r2_alt2.png";
const std::string C2R2_NET = "https://cov.test/alt_err.png";

RefPtr<FrameNode> MakeGuardC2r2()
{
    auto node = ImageBases::CreateImageNode(C2R2_SRC, C2R2_ALT);
    if (node) {
        node->layoutProperty_ = nullptr;
        node->paintProperty_ = nullptr;
    }
    return node;
}

class GuardPushC2r2 {
public:
    explicit GuardPushC2r2(const RefPtr<FrameNode>& node)
    {
        ViewStackProcessor::GetInstance()->Push(node);
    }
    ~GuardPushC2r2()
    {
        ViewStackProcessor::GetInstance()->Pop();
    }
};

void ResetStackC2r2()
{
    ViewStackProcessor::GetInstance()->ClearStack();
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetMainFrameNode(), nullptr);
}

class ConfigChangeHookC2r2 {
public:
    explicit ConfigChangeHookC2r2(bool value) : saved_(g_isConfigChangePerform)
    {
        g_isConfigChangePerform = value;
    }
    ~ConfigChangeHookC2r2()
    {
        g_isConfigChangePerform = saved_;
    }

private:
    bool saved_ = false;
};

class SystemColorChangeC2r2 {
public:
    SystemColorChangeC2r2()
    {
        auto pipeline = MockPipelineContext::GetCurrent();
        if (pipeline) {
            saved_ = pipeline->IsSystemColorChange();
            pipeline->SetIsSystemColorChange(true);
        }
    }
    ~SystemColorChangeC2r2()
    {
        auto pipeline = MockPipelineContext::GetCurrent();
        if (pipeline) {
            pipeline->SetIsSystemColorChange(saved_);
        }
    }

private:
    bool saved_ = false;
};

class ApiTargetVersionC2r2 {
public:
    explicit ApiTargetVersionC2r2(int32_t version)
    {
        auto container = MockContainer::Current();
        if (container) {
            saved_ = container->GetApiTargetVersion();
            container->SetApiTargetVersion(version);
        }
    }
    ~ApiTargetVersionC2r2()
    {
        auto container = MockContainer::Current();
        if (container) {
            container->SetApiTargetVersion(saved_);
        }
    }

private:
    int32_t saved_ = 0;
};

class ThemeManagerC2r2 {
public:
    ThemeManagerC2r2(const RefPtr<MockPipelineContext>& pipeline, const RefPtr<MockThemeManager>& manager)
        : pipeline_(pipeline)
    {
        if (pipeline_) {
            saved_ = pipeline_->GetThemeManager();
            pipeline_->SetThemeManager(manager);
        }
    }
    ~ThemeManagerC2r2()
    {
        if (pipeline_) {
            pipeline_->SetThemeManager(saved_);
        }
    }

private:
    RefPtr<MockPipelineContext> pipeline_;
    RefPtr<ThemeManager> saved_;
};

void AltError1397Battery(
    const RefPtr<FrameNode>& validNode,
    const RefPtr<FrameNode>& netNode,
    const RefPtr<FrameNode>& eqNode,
    const RefPtr<FrameNode>& guardNode,
    ImageModelNG& image)
{
    ResetStackC2r2();
    image.SetAltError(ImageSourceInfo(C2R2_NET));
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(validNode)).GetSrc(), C2R2_ALT);

    {
        GuardPushC2r2 push(netNode);
        image.SetAltError(ImageSourceInfo(C2R2_NET));
    }
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(netNode)).GetSrc(), C2R2_NET);

    {
        GuardPushC2r2 push(guardNode);
        image.SetAltError(ImageSourceInfo(C2R2_NET));
    }
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(guardNode)).GetSrc(), "");

    {
        GuardPushC2r2 push(eqNode);
        image.SetAltError(ImageSourceInfo(C2R2_NET));
    }
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(eqNode)).GetSrc(), C2R2_NET);
}
} // namespace

class ImageModelNgCoverageC2r2TestNg : public ImageBases {};

/**
 * @tc.name: ImageAnalyzerTrioViewStackGuards001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC2r2TestNg, ImageAnalyzerTrioViewStackGuards001, TestSize.Level1)
{
    auto imageNode = ImageModelNgCoverageC2r2TestNg::CreateImageNode(C2R2_SRC, C2R2_ALT);
    ASSERT_NE(imageNode, nullptr);
    auto pattern = imageNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    ImageAnalyzerConfig cfg;
    cfg.tag = "c2r2";
    int32_t aiOptions = 0;
    ImageModelNG image;

    ResetStackC2r2();
    image.SetImageAnalyzerConfig(cfg);
    image.SetImageAnalyzerConfig(static_cast<void*>(&cfg));
    image.SetImageAIOptions(&aiOptions);
    EXPECT_FALSE(pattern->IsEnableAnalyzer());
    EXPECT_EQ(pattern->imageAnalyzerManager_, nullptr);

    {
        GuardPushC2r2 push(imageNode);
        image.SetImageAnalyzerConfig(cfg);
        EXPECT_FALSE(pattern->IsEnableAnalyzer());
        image.SetImageAnalyzerConfig(static_cast<void*>(&cfg));
        EXPECT_FALSE(pattern->IsEnableAnalyzer());
        image.SetImageAIOptions(&aiOptions);
    }
    EXPECT_NE(pattern->imageAnalyzerManager_, nullptr);
    ResetStackC2r2();
}

/**
 * @tc.name: AltErrorInstanceNetworkBattery001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC2r2TestNg, AltErrorInstanceNetworkBattery001, TestSize.Level1)
{
    auto validNode = ImageModelNgCoverageC2r2TestNg::CreateImageNode(C2R2_SRC, C2R2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto netNode = ImageModelNgCoverageC2r2TestNg::CreateImageNode(C2R2_SRC, C2R2_ALT);
    ASSERT_NE(netNode, nullptr);
    auto eqNode = ImageModelNgCoverageC2r2TestNg::CreateImageNode(C2R2_SRC, C2R2_ALT);
    ASSERT_NE(eqNode, nullptr);
    auto guardNode = MakeGuardC2r2();
    ASSERT_NE(guardNode, nullptr);
    ImageModelNG image;

    ImageModelNG::SetAltError(AceType::RawPtr(validNode), ImageSourceInfo(C2R2_ALT));
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(validNode)).GetSrc(), C2R2_ALT);
    ImageModelNG::SetAltError(AceType::RawPtr(eqNode), ImageSourceInfo(""));
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(eqNode)).GetSrc(), "");

    AltError1397Battery(validNode, netNode, eqNode, guardNode, image);

    {
        GuardPushC2r2 push(guardNode);
        image.SetAltError(ImageSourceInfo(C2R2_ALT));
    }
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    EXPECT_EQ(ImageModelNG::GetAltError(AceType::RawPtr(guardNode)).GetSrc(), "");
    ResetStackC2r2();
}

/**
 * @tc.name: ContentTransitionInstanceBattery001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC2r2TestNg, ContentTransitionInstanceBattery001, TestSize.Level1)
{
    auto validNode = ImageModelNgCoverageC2r2TestNg::CreateImageNode(C2R2_SRC, C2R2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardC2r2();
    ASSERT_NE(guardNode, nullptr);
    ImageModelNG image;

    ResetStackC2r2();
    image.SetContentTransition(ContentTransitionType::OPACITY);
    EXPECT_EQ(ImageModelNG::GetContentTransition(AceType::RawPtr(validNode)),
        ContentTransitionType::IDENTITY);

    {
        GuardPushC2r2 push(validNode);
        image.SetContentTransition(ContentTransitionType::OPACITY);
    }
    EXPECT_EQ(ImageModelNG::GetContentTransition(AceType::RawPtr(validNode)),
        ContentTransitionType::OPACITY);

    {
        GuardPushC2r2 push(guardNode);
        image.SetContentTransition(ContentTransitionType::OPACITY);
    }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);

    ImageModelNG::SetContentTransition(AceType::RawPtr(guardNode), ContentTransitionType::OPACITY);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    EXPECT_EQ(ImageModelNG::GetContentTransition(AceType::RawPtr(guardNode)),
        ContentTransitionType::IDENTITY);
    ResetStackC2r2();
}

/**
 * @tc.name: AltPlaceholderInstanceBattery001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC2r2TestNg, AltPlaceholderInstanceBattery001, TestSize.Level1)
{
    auto validNode = ImageModelNgCoverageC2r2TestNg::CreateImageNode(C2R2_SRC, C2R2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardC2r2();
    ASSERT_NE(guardNode, nullptr);
    ImageModelNG image;

    ResetStackC2r2();
    image.SetAltPlaceholder(ImageSourceInfo(C2R2_ALT2));
    EXPECT_EQ(ImageModelNG::GetAltPlaceholder(AceType::RawPtr(validNode)).GetSrc(), "");

    {
        GuardPushC2r2 push(validNode);
        image.SetAltPlaceholder(ImageSourceInfo(C2R2_ALT2));
    }
    EXPECT_EQ(ImageModelNG::GetAltPlaceholder(AceType::RawPtr(validNode)).GetSrc(), C2R2_ALT2);

    {
        GuardPushC2r2 push(guardNode);
        image.SetAltPlaceholder(ImageSourceInfo(C2R2_ALT2));
    }
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    EXPECT_EQ(ImageModelNG::GetAltPlaceholder(AceType::RawPtr(guardNode)).GetSrc(), "");
    ResetStackC2r2();
}

/**
 * @tc.name: AntiAliasInstanceBattery001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC2r2TestNg, AntiAliasInstanceBattery001, TestSize.Level1)
{
    auto validNode = ImageModelNgCoverageC2r2TestNg::CreateImageNode(C2R2_SRC, C2R2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardC2r2();
    ASSERT_NE(guardNode, nullptr);
    auto validRender = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(validRender, nullptr);
    ImageModelNG image;

    ResetStackC2r2();
    image.SetAntiAlias(true);
    EXPECT_FALSE(static_cast<bool>(validRender->GetImagePaintStyle()));
    EXPECT_EQ(ImageModelNG::GetAntiAlias(AceType::RawPtr(validNode)), false);

    {
        GuardPushC2r2 push(validNode);
        image.SetAntiAlias(true);
    }
    EXPECT_TRUE(static_cast<bool>(validRender->GetImagePaintStyle()));
    EXPECT_EQ(ImageModelNG::GetAntiAlias(AceType::RawPtr(validNode)), true);

    {
        GuardPushC2r2 push(guardNode);
        image.SetAntiAlias(true);
    }
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    EXPECT_EQ(ImageModelNG::GetAntiAlias(AceType::RawPtr(guardNode)), false);
    ResetStackC2r2();
}

/**
 * @tc.name: ImageFillSetByUserHookBattery001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC2r2TestNg, ImageFillSetByUserHookBattery001, TestSize.Level1)
{
    ConfigChangeHookC2r2 hook(true);
    auto validNode = ImageModelNgCoverageC2r2TestNg::CreateImageNode(C2R2_SRC, C2R2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto guardNode = MakeGuardC2r2();
    ASSERT_NE(guardNode, nullptr);
    auto layout = validNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layout, nullptr);
    ImageModelNG image;

    ImageModelNG::SetImageFillSetByUser(AceType::RawPtr(validNode), true);
    EXPECT_TRUE(layout->GetImageFillSetByUser().value_or(false));

    ResetStackC2r2();
    image.SetImageFillSetByUser(false);
    EXPECT_TRUE(layout->GetImageFillSetByUser().value_or(false));

    {
        GuardPushC2r2 push(validNode);
        image.SetImageFillSetByUser(false);
    }
    EXPECT_FALSE(layout->GetImageFillSetByUser().value_or(true));

    {
        GuardPushC2r2 push(guardNode);
        image.SetImageFillSetByUser(false);
    }
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);

    ImageModelNG::SetImageFillSetByUser(AceType::RawPtr(guardNode), false);
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    ResetStackC2r2();
}

/**
 * @tc.name: FillColorResourceReloadLambda001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC2r2TestNg, FillColorResourceReloadLambda001, TestSize.Level1)
{
    auto node = ImageModelNgCoverageC2r2TestNg::CreateImageNode(C2R2_SRC, C2R2_ALT);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    ThemeManagerC2r2 themeGuard(pipeline, themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<ImageTheme>()));
    auto theme = pipeline->GetTheme<ImageTheme>();
    ASSERT_NE(theme, nullptr);
    SystemColorChangeC2r2 sysColor;
    const uint32_t themeFillBefore = theme->GetFillColor().GetValue();

    RefPtr<ResourceObject> okRes =
        AceType::MakeRefPtr<ResourceObject>("c2r2.bundle", "c2r2.module", 100000);
    okRes->SetIsResource(false);
    okRes->SetColorMode(ColorMode::LIGHT);
    okRes->SetColor(Color(0xFF112233));
    EXPECT_EQ(ImageModelNG::GetFillColor(AceType::RawPtr(node)), static_cast<uint32_t>(-1));
    ImageModelNG::CreateWithResourceObj(AceType::RawPtr(node), ImageResourceType::FILL_COLOR, okRes);
    pattern->OnColorModeChange(static_cast<uint32_t>(ColorMode::DARK));
    EXPECT_EQ(ImageModelNG::GetFillColor(AceType::RawPtr(node)), 0xFF112233U);

    theme->fillColor_ = Color(0xFF00AA00);
    RefPtr<ResourceObject> badRes =
        AceType::MakeRefPtr<ResourceObject>("c2r2.bundle", "c2r2.module", 100000);
    badRes->SetIsResource(false);
    {
        ApiTargetVersionC2r2 apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN));
        ImageModelNG::CreateWithResourceObj(
            AceType::RawPtr(node), ImageResourceType::FILL_COLOR, badRes);
        pattern->OnColorModeChange(static_cast<uint32_t>(ColorMode::DARK));
    }
    EXPECT_EQ(ImageModelNG::GetFillColor(AceType::RawPtr(node)), 0xFF00AA00U);
    theme->fillColor_ = Color(themeFillBefore);
}

/**
 * @tc.name: SrcAltResourceParamsNulloptLambda001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC2r2TestNg, SrcAltResourceParamsNulloptLambda001, TestSize.Level1)
{
    RefPtr<PixelMap> pixMap = nullptr;
    auto node = ImageModelNG::CreateFrameNode(778201, C2R2_SRC, pixMap, "", "", false, false);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    ImageModelNG::SetAlt(AceType::RawPtr(node), ImageSourceInfo(C2R2_ALT));
    SystemColorChangeC2r2 sysColor;

    std::vector<ResourceObjectParams> nulParams;
    nulParams.push_back(ResourceObjectParams { .value = std::nullopt,
        .type = ResourceObjectParamType::NONE });
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(1002,
        static_cast<int32_t>(ResourceType::MEDIA), nulParams, "com.c2r2.test", "entry", 100000);

    EXPECT_EQ(ImageModelNG::GetSrc(AceType::RawPtr(node)).GetSrc(), C2R2_SRC);
    ImageModelNG::CreateWithResourceObj(AceType::RawPtr(node), ImageResourceType::SRC, resObj);
    pattern->OnColorModeChange(static_cast<uint32_t>(ColorMode::DARK));
    EXPECT_EQ(ImageModelNG::GetSrc(AceType::RawPtr(node)).GetSrc(), "");

    EXPECT_EQ(ImageModelNG::GetAlt(AceType::RawPtr(node)).GetSrc(), C2R2_ALT);
    ImageModelNG::CreateWithResourceObj(AceType::RawPtr(node), ImageResourceType::ALT, resObj);
    pattern->OnColorModeChange(static_cast<uint32_t>(ColorMode::DARK));
    EXPECT_EQ(ImageModelNG::GetAlt(AceType::RawPtr(node)).GetSrc(), "");
}

/**
 * @tc.name: OrientationNullSideDeferred001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC2r2TestNg, OrientationNullSideDeferred001, TestSize.Level1)
{
    auto validNode = ImageModelNgCoverageC2r2TestNg::CreateImageNode(C2R2_SRC, C2R2_ALT);
    ASSERT_NE(validNode, nullptr);
    ImageModelNG::SetOrientation(AceType::RawPtr(validNode), ImageRotateOrientation::RIGHT);
    EXPECT_EQ(ImageModelNG::GetOrientation(AceType::RawPtr(validNode)),
        ImageRotateOrientation::RIGHT);

    ResetStackC2r2();
    {
        ImageModelNG image;
        image.SetOrientation(ImageRotateOrientation::LEFT);
    }
    EXPECT_EQ(ImageModelNG::GetOrientation(AceType::RawPtr(validNode)),
        ImageRotateOrientation::RIGHT);

    ImageModelNG::SetOrientation(nullptr, ImageRotateOrientation::DOWN);
    EXPECT_EQ(ImageModelNG::GetOrientation(AceType::RawPtr(validNode)),
        ImageRotateOrientation::RIGHT);
}

/**
 * @tc.name: ResizableSliceReloadCastNullDeferred001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC2r2TestNg, ResizableSliceReloadCastNullDeferred001, TestSize.Level1)
{
    ConfigChangeHookC2r2 hook(true);
    auto validNode = ImageModelNgCoverageC2r2TestNg::CreateImageNode(C2R2_SRC, C2R2_ALT);
    ASSERT_NE(validNode, nullptr);
    auto validPattern = validNode->GetPattern<ImagePattern>();
    ASSERT_NE(validPattern, nullptr);
    auto validRender = validNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(validRender, nullptr);
    auto guardNode = MakeGuardC2r2();
    ASSERT_NE(guardNode, nullptr);
    auto guardPattern = guardNode->GetPattern<ImagePattern>();
    ASSERT_NE(guardPattern, nullptr);

    ImageResizableSlice sliceA;
    sliceA.SetResizableLeft(Dimension(10.0));
    sliceA.SetResizableTop(Dimension(20.0));
    ImageResizableSlice sliceB;
    sliceB.SetResizableLeft(Dimension(80.0));
    sliceB.SetResizableTop(Dimension(90.0));

    ImageModelNG::SetResizableSlice(AceType::RawPtr(validNode), sliceA);
    validRender->UpdateImageResizableSlice(sliceB);
    auto overwritten = validRender->GetImageResizableSlice();
    ASSERT_TRUE(overwritten.has_value());
    EXPECT_TRUE(overwritten.value() == sliceB);
    validPattern->OnColorModeChange(static_cast<uint32_t>(ColorMode::DARK));
    auto reloaded = validRender->GetImageResizableSlice();
    ASSERT_TRUE(reloaded.has_value());
    EXPECT_TRUE(reloaded.value() == sliceA);

    ImageModelNG::SetResizableSlice(AceType::RawPtr(guardNode), sliceB);
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    guardNode->shouldRerender_ = false;
    guardPattern->OnColorModeChange(static_cast<uint32_t>(ColorMode::DARK));
    guardNode->shouldRerender_ = true;
    EXPECT_EQ(guardNode->GetPaintPropertyPtr<ImageRenderProperty>(), nullptr);
    EXPECT_EQ(guardNode->GetLayoutPropertyPtr<ImageLayoutProperty>(), nullptr);
    auto sibling = validRender->GetImageResizableSlice();
    ASSERT_TRUE(sibling.has_value());
    EXPECT_TRUE(sibling.value() == sliceA);
}

/**
 * @tc.name: OnImageLoadSuccessNullCanvasProbe001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgCoverageC2r2TestNg, OnImageLoadSuccessNullCanvasProbe001, TestSize.Level1)
{
    auto frameNode = ImageModelNgCoverageC2r2TestNg::CreateImageNode(C2R2_SRC, C2R2_ALT);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    ImageSourceInfo sourceInfo(C2R2_SRC);
    LoadNotifier loadNotifier(nullptr, nullptr, nullptr);
    pattern->loadingCtx_ = AceType::MakeRefPtr<ImageLoadingContext>(sourceInfo, std::move(loadNotifier));
    ASSERT_NE(pattern->loadingCtx_, nullptr);
    EXPECT_EQ(pattern->image_, nullptr);

    pattern->OnImageLoadSuccess();
    EXPECT_NE(pattern->image_, nullptr);
}


} // namespace OHOS::Ace::NG
