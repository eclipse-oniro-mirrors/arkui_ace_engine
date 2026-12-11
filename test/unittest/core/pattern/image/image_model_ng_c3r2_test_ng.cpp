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

#include "core/common/resource/resource_manager.h"
#include "core/common/resource/resource_object.h"
#include "core/common/resource/resource_parse_utils.h"
#include "core/components/theme/resource_adapter.h"
#include "core/components_ng/pattern/image/image_layout_property.h"
#include "core/components_ng/pattern/image/image_render_property.h"
#include "ui/base/versions.h"

namespace OHOS::Ace::NG {
namespace {
const std::string C3R2_SRC = "file://data/test/c3r2_src.png";
const std::string C3R2_ALT = "file://data/test/c3r2_alt.png";
const std::string C3R2_BUNDLE = "c3r2.bundle";
const std::string C3R2_MODULE = "c3r2.module";
constexpr int32_t C3R2_INSTANCE_ID = 778299;
constexpr uint32_t C3R2_MEDIA_ID = 1002;
const std::string C3R2_MEDIA_PATH = "/data/c3r2/media.png";
const std::string C3R2_BYNAME_PATH = "/data/c3r2/byname.png";

class C3r2MediaAdapter : public ResourceAdapter {
    DECLARE_ACE_TYPE(C3r2MediaAdapter, ResourceAdapter);

public:
    std::string GetMediaPath(uint32_t resId) override
    {
        return resId == C3R2_MEDIA_ID ? C3R2_MEDIA_PATH : "";
    }
    std::string GetMediaPathByName(const std::string& resName) override
    {
        return C3R2_BYNAME_PATH;
    }
    Color GetColor(uint32_t resId) override { return Color(); }
    Dimension GetDimension(uint32_t resId) override { return Dimension(); }
    std::string GetString(uint32_t resId) override { return ""; }
    std::vector<std::string> GetStringArray(uint32_t resId) const override { return {}; }
    double GetDouble(uint32_t resId) override { return 0.0; }
    int32_t GetInt(uint32_t resId) override { return 0; }
};

void ResetStackC3r2()
{
    ViewStackProcessor::GetInstance()->ClearStack();
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetMainFrameNode(), nullptr);
}

class ConfigChangeHookC3r2 {
public:
    explicit ConfigChangeHookC3r2(bool value) : saved_(g_isConfigChangePerform)
    {
        g_isConfigChangePerform = value;
    }
    ~ConfigChangeHookC3r2()
    {
        g_isConfigChangePerform = saved_;
    }

private:
    bool saved_ = false;
};

class SystemColorChangeC3r2 {
public:
    SystemColorChangeC3r2()
    {
        auto pipeline = MockPipelineContext::GetCurrent();
        if (pipeline) {
            saved_ = pipeline->IsSystemColorChange();
            pipeline->SetIsSystemColorChange(true);
        }
    }
    ~SystemColorChangeC3r2()
    {
        auto pipeline = MockPipelineContext::GetCurrent();
        if (pipeline) {
            pipeline->SetIsSystemColorChange(saved_);
        }
    }

private:
    bool saved_ = false;
};

class ApiTargetVersionC3r2 {
public:
    explicit ApiTargetVersionC3r2(int32_t version)
    {
        auto container = MockContainer::Current();
        if (container) {
            saved_ = container->GetApiTargetVersion();
            container->SetApiTargetVersion(version);
        }
    }
    ~ApiTargetVersionC3r2()
    {
        auto container = MockContainer::Current();
        if (container) {
            container->SetApiTargetVersion(saved_);
        }
    }

private:
    int32_t saved_ = 0;
};

class ThemeManagerC3r2 {
public:
    ThemeManagerC3r2(const RefPtr<MockPipelineContext>& pipeline, const RefPtr<MockThemeManager>& manager)
        : pipeline_(pipeline)
    {
        if (pipeline_) {
            saved_ = pipeline_->GetThemeManager();
            pipeline_->SetThemeManager(manager);
        }
    }
    ~ThemeManagerC3r2()
    {
        if (pipeline_) {
            pipeline_->SetThemeManager(saved_);
        }
    }

private:
    RefPtr<MockPipelineContext> pipeline_;
    RefPtr<ThemeManager> saved_;
};

class AdapterGuardC3r2 {
public:
    AdapterGuardC3r2()
    {
        RefPtr<ResourceAdapter> adapter = AceType::MakeRefPtr<C3r2MediaAdapter>();
        ResourceManager::GetInstance().AddResourceAdapter(
            C3R2_BUNDLE, C3R2_MODULE, C3R2_INSTANCE_ID, adapter, true);
    }
    ~AdapterGuardC3r2()
    {
        ResourceManager::GetInstance().RemoveResourceAdapter(C3R2_BUNDLE, C3R2_MODULE, C3R2_INSTANCE_ID);
    }
};
} // namespace

class ImageModelNgC3r2TestNg : public ImageBases {};

/**
 * @tc.name: ResetImageFillNullSidePair001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgC3r2TestNg, ResetImageFillNullSidePair001, TestSize.Level1)
{
    ResetStackC3r2();
    auto node = ImageBases::CreateImageNode(C3R2_SRC, C3R2_ALT);
    ASSERT_NE(node, nullptr);
    ImageModelNG::SetImageFill(AceType::RawPtr(node), Color(0xFF112233));
    auto* paint = node->GetPaintPropertyPtr<ImageRenderProperty>();
    ASSERT_NE(paint, nullptr);
    ASSERT_TRUE(paint->GetSvgFillColor().has_value());
    ImageModelNG model;

    model.ResetImageFill();
    EXPECT_TRUE(paint->GetSvgFillColor().has_value());

    model.ResetImageFill(nullptr);
    EXPECT_TRUE(paint->GetSvgFillColor().has_value());

    ViewStackProcessor::GetInstance()->Push(node);
    model.ResetImageFill();
    ResetStackC3r2();
    EXPECT_FALSE(paint->GetSvgFillColor().has_value());

    ImageModelNG::SetImageFill(AceType::RawPtr(node), Color(0xFF445566));
    ASSERT_TRUE(paint->GetSvgFillColor().has_value());
    model.ResetImageFill(AceType::RawPtr(node));
    EXPECT_FALSE(paint->GetSvgFillColor().has_value());
}

/**
 * @tc.name: SrcAltNonEmptyMediaPathLambda001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgC3r2TestNg, SrcAltNonEmptyMediaPathLambda001, TestSize.Level1)
{
    RefPtr<PixelMap> pixMap = nullptr;
    auto node = ImageModelNG::CreateFrameNode(778210, C3R2_SRC, pixMap, "", "", false, false);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    ImageModelNG::SetAlt(AceType::RawPtr(node), ImageSourceInfo(C3R2_ALT));
    SystemColorChangeC3r2 sysColor;
    AdapterGuardC3r2 adapterGuard;

    std::vector<ResourceObjectParams> emptyParams;
    auto resEmpty = AceType::MakeRefPtr<ResourceObject>(
        -1, static_cast<int32_t>(ResourceType::MEDIA), emptyParams, C3R2_BUNDLE, C3R2_MODULE, C3R2_INSTANCE_ID);
    ImageModelNG::CreateWithResourceObj(AceType::RawPtr(node), ImageResourceType::SRC, resEmpty);
    ImageModelNG::CreateWithResourceObj(AceType::RawPtr(node), ImageResourceType::ALT, resEmpty);
    pattern->OnColorModeChange(static_cast<uint32_t>(ColorMode::DARK));
    EXPECT_EQ(ImageModelNG::GetSrc(AceType::RawPtr(node)).GetSrc(), "");
    EXPECT_EQ(ImageModelNG::GetAlt(AceType::RawPtr(node)).GetSrc(), "");

    std::vector<ResourceObjectParams> nulParams;
    nulParams.push_back(ResourceObjectParams { .value = std::nullopt, .type = ResourceObjectParamType::NONE });
    auto resNul = AceType::MakeRefPtr<ResourceObject>(
        -1, static_cast<int32_t>(ResourceType::MEDIA), nulParams, C3R2_BUNDLE, C3R2_MODULE, C3R2_INSTANCE_ID);
    ImageModelNG::CreateWithResourceObj(AceType::RawPtr(node), ImageResourceType::SRC, resNul);
    ImageModelNG::CreateWithResourceObj(AceType::RawPtr(node), ImageResourceType::ALT, resNul);
    pattern->OnColorModeChange(static_cast<uint32_t>(ColorMode::DARK));
    EXPECT_EQ(ImageModelNG::GetSrc(AceType::RawPtr(node)).GetSrc(), "");
    EXPECT_EQ(ImageModelNG::GetAlt(AceType::RawPtr(node)).GetSrc(), "");

    std::vector<ResourceObjectParams> mediaParams;
    mediaParams.push_back(
        ResourceObjectParams { .value = std::string("byname.seed"), .type = ResourceObjectParamType::STRING });
    auto resMedia = AceType::MakeRefPtr<ResourceObject>(static_cast<int32_t>(C3R2_MEDIA_ID),
        static_cast<int32_t>(ResourceType::MEDIA), mediaParams, C3R2_BUNDLE, C3R2_MODULE, C3R2_INSTANCE_ID);
    ImageModelNG::CreateWithResourceObj(AceType::RawPtr(node), ImageResourceType::SRC, resMedia);
    ImageModelNG::CreateWithResourceObj(AceType::RawPtr(node), ImageResourceType::ALT, resMedia);
    pattern->OnColorModeChange(static_cast<uint32_t>(ColorMode::DARK));
    EXPECT_EQ(ImageModelNG::GetSrc(AceType::RawPtr(node)).GetSrc(), C3R2_MEDIA_PATH);
    EXPECT_EQ(ImageModelNG::GetAlt(AceType::RawPtr(node)).GetSrc(), C3R2_MEDIA_PATH);
}

/**
 * @tc.name: FillColorLowApiTargetEarlyReturn001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgC3r2TestNg, FillColorLowApiTargetEarlyReturn001, TestSize.Level1)
{
    RefPtr<PixelMap> pixMap = nullptr;
    auto node = ImageModelNG::CreateFrameNode(778211, C3R2_SRC, pixMap, "", "", false, false);
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    ThemeManagerC3r2 themeGuard(pipeline, themeManager);
    auto theme = AceType::MakeRefPtr<ImageTheme>();
    ASSERT_NE(theme, nullptr);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(theme));
    const Color themeFillBefore = theme->GetFillColor();
    theme->fillColor_ = Color(0xFF00AA00);
    SystemColorChangeC3r2 sysColor;

    auto badRes = AceType::MakeRefPtr<ResourceObject>(C3R2_BUNDLE, C3R2_MODULE, C3R2_INSTANCE_ID);
    badRes->SetIsResource(false);
    EXPECT_EQ(ImageModelNG::GetFillColor(AceType::RawPtr(node)), static_cast<uint32_t>(-1));

    {
        ApiTargetVersionC3r2 apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_TEN));
        ImageModelNG::CreateWithResourceObj(AceType::RawPtr(node), ImageResourceType::FILL_COLOR, badRes);
        pattern->OnColorModeChange(static_cast<uint32_t>(ColorMode::DARK));
    }
    EXPECT_EQ(ImageModelNG::GetFillColor(AceType::RawPtr(node)), static_cast<uint32_t>(-1));
    theme->fillColor_ = themeFillBefore;
}

/**
 * @tc.name: ImageFillSetByUserHookOffSkip001
 * @tc.type: FUNC
 */
HWTEST_F(ImageModelNgC3r2TestNg, ImageFillSetByUserHookOffSkip001, TestSize.Level1)
{
    ConfigChangeHookC3r2 hook(false);
    RefPtr<PixelMap> pixMap = nullptr;
    auto node = ImageModelNG::CreateFrameNode(778212, C3R2_SRC, pixMap, "", "", false, false);
    ASSERT_NE(node, nullptr);
    auto layout = node->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(layout, nullptr);
    EXPECT_FALSE(layout->GetImageFillSetByUser().has_value());

    ImageModelNG::SetImageFillSetByUser(AceType::RawPtr(node), true);
    EXPECT_FALSE(layout->GetImageFillSetByUser().has_value());

    {
        ConfigChangeHookC3r2 hookOn(true);
        ImageModelNG::SetImageFillSetByUser(AceType::RawPtr(node), true);
    }
    EXPECT_TRUE(layout->GetImageFillSetByUser().value_or(false));
}
} // namespace OHOS::Ace::NG
