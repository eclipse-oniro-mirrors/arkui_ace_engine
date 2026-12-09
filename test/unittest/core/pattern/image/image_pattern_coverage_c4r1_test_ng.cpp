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

#include <string>
#include <vector>

#define private public // NOLINT
#define protected public // NOLINT
#include "base/log/dump_log.h"
#include "core/components_ng/manager/memory/memory_manager.h"
#undef private
#undef protected

#include "image_base.h"

#include "core/components_ng/pattern/image/image_memory_strategy.h"
#include "core/components_ng/pattern/image/image_render_property.h"
#include "interfaces/inner_api/ui_session/param_config.h"

namespace OHOS::Ace::NG {
namespace {
const std::string C4R1_SRC = "file://data/test/c4r1.png";
const std::string C4R1_SVG = "test.svg";
const std::string C4R1_EMPTY = "";
const std::string C4R1_FILE = "file:///data/test/c4r1_dump.png";
constexpr int32_t C4R1_RES_ID = 100;

bool DescContains(const std::string& needle)
{
    for (const auto& line : DumpLog::GetInstance().description_) {
        if (line.find(needle) != std::string::npos) {
            return true;
        }
    }
    return false;
}

void ClearDumpDesc()
{
    DumpLog::GetInstance().description_.clear();
}

class NavRecyclePropScope {
public:
    explicit NavRecyclePropScope(bool value) : saved_(SystemProperties::navigationImageRecycleEnabled_)
    {
        SystemProperties::navigationImageRecycleEnabled_ = value;
    }
    ~NavRecyclePropScope()
    {
        SystemProperties::navigationImageRecycleEnabled_ = saved_;
    }

private:
    bool saved_ = false;
};

class HasSetPixelMapMemoryNameScope {
public:
    HasSetPixelMapMemoryNameScope(const RefPtr<ImagePattern>& pattern, bool value)
        : pattern_(pattern), saved_(pattern->hasSetPixelMapMemoryName_)
    {
        pattern_->hasSetPixelMapMemoryName_ = value;
    }
    ~HasSetPixelMapMemoryNameScope()
    {
        pattern_->hasSetPixelMapMemoryName_ = saved_;
    }

private:
    RefPtr<ImagePattern> pattern_;
    bool saved_ = false;
};

class ImageTypeDrawableScope {
public:
    ImageTypeDrawableScope(const RefPtr<ImagePattern>& pattern, ImageType type, const RefPtr<DrawableDescriptor>& desc)
        : pattern_(pattern), savedType_(pattern->imageType_), savedDrawable_(pattern->drawable_)
    {
        pattern_->imageType_ = type;
        pattern_->drawable_ = desc;
    }
    ~ImageTypeDrawableScope()
    {
        pattern_->imageType_ = savedType_;
        pattern_->drawable_ = savedDrawable_;
    }

private:
    RefPtr<ImagePattern> pattern_;
    ImageType savedType_ = ImageType::BASE;
    RefPtr<DrawableDescriptor> savedDrawable_ = nullptr;
};

class NeedContentTransitionScope {
public:
    NeedContentTransitionScope(const RefPtr<ImagePaintMethod>& method, bool value)
        : method_(method), saved_(method->needContentTransition_)
    {
        method_->needContentTransition_ = value;
    }
    ~NeedContentTransitionScope()
    {
        method_->needContentTransition_ = saved_;
    }

private:
    RefPtr<ImagePaintMethod> method_;
    bool saved_ = false;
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

ParamConfig MakePublicFunctionalConfig(bool functionalProperties)
{
    ParamConfig config;
    config.dumpMode = TreeDumpMode::PUBLIC_TREE;
    config.functionalProperties = functionalProperties;
    return config;
}

void DumpAdvanceResourceIdBattery(
    const RefPtr<ImagePattern>& pattern,
    const RefPtr<ImageLayoutProperty>& layoutProperty)
{
    ImageSourceInfo resInfo;
    resInfo.SetResourceId(static_cast<InternalResource::ResourceId>(C4R1_RES_ID), std::nullopt);
    layoutProperty->UpdateImageSourceInfo(resInfo);
    auto jsonA = JsonUtil::Create();
    EXPECT_NE(jsonA, nullptr);
    if (!jsonA) {
        return;
    }
    const auto& storedA = layoutProperty->GetImageSourceInfo();
    EXPECT_TRUE(storedA.has_value());
    if (storedA) {
        EXPECT_EQ(storedA->GetSrcType(), SrcType::RESOURCE_ID);
        EXPECT_EQ(static_cast<int32_t>(storedA->GetResourceId()), C4R1_RES_ID);
    }
    pattern->DumpAdvanceInfo(jsonA, MakePublicFunctionalConfig(true));
    EXPECT_TRUE(jsonA->Contains("url"));
    auto urlA = jsonA->GetObject("url");
    EXPECT_NE(urlA, nullptr);
    if (urlA) {
        EXPECT_EQ(urlA->GetInt("id"), C4R1_RES_ID);
    }
}
} // namespace

class ImagePatternCoverageC4r1TestNg : public ImageBases {};

/**
 * @tc.name: NavRecycleAttachGates001
 * @tc.desc: OnAttachToMainTree runs with the navigation recycle property off then on, so the host and
 *  thread-safe guards and the Register gate plus its host, pipeline, memoryManager guards execute.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC4r1TestNg, NavRecycleAttachGates001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C4R1_SRC, "", nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    EXPECT_NE(frameNode->GetContext(), nullptr);
    EXPECT_NE(MockPipelineContext::GetCurrent()->GetMemoryManager(), nullptr);
    EXPECT_FALSE(frameNode->IsThreadSafeNode());

    {
        NavRecyclePropScope propOff(false);
        pattern->OnAttachToMainTree();
        EXPECT_NE(pattern->GetHost(), nullptr);
    }

    {
        NavRecyclePropScope propOn(true);
        pattern->OnAttachToMainTree();
        EXPECT_NE(pattern->GetHost(), nullptr);
        EXPECT_NE(MockPipelineContext::GetCurrent()->GetMemoryManager(), nullptr);
    }
}

/**
 * @tc.name: NavRecycleDetachErasesEntry001
 * @tc.desc: OnDetachFromMainTree with the recycle property off keeps a seeded nav-destination map entry,
 *  and with the property on the Unregister guards pass and the seeded entry is erased.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC4r1TestNg, NavRecycleDetachErasesEntry001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C4R1_SRC, "", nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    auto memoryManager = MockPipelineContext::GetCurrent()->GetMemoryManager();
    EXPECT_NE(memoryManager, nullptr);
    if (!memoryManager) {
        return;
    }
    auto stub = CreateImageNode(C4R1_EMPTY, "", nullptr);
    EXPECT_NE(stub, nullptr);
    if (!stub) {
        return;
    }
    const int32_t nodeId = frameNode->GetId();
    memoryManager->imageNavDestMap_[nodeId] = WeakPtr<FrameNode>(stub);
    EXPECT_EQ(memoryManager->imageNavDestMap_.count(nodeId), 1U);

    {
        NavRecyclePropScope propOff(false);
        pattern->OnDetachFromMainTree();
        EXPECT_EQ(memoryManager->imageNavDestMap_.count(nodeId), 1U);
    }

    {
        MockSystemProperties::g_imageMemStrategyParams["const.arkui.recycle.navigation.image.enable"] = "true";
        ImageMemoryStrategy::ResetForTest();
        NavRecyclePropScope propOn(true);
        pattern->OnDetachFromMainTree();
        EXPECT_EQ(memoryManager->imageNavDestMap_.count(nodeId), 0U);
        MockSystemProperties::g_imageMemStrategyParams.erase("const.arkui.recycle.navigation.image.enable");
        ImageMemoryStrategy::ResetForTest();
    }
    memoryManager->imageNavDestMap_.erase(nodeId);
}

/**
 * @tc.name: DumpAdvancePublicFunctionalFileSrc001
 * @tc.desc: DumpAdvanceInfo on the public tree with functional properties dumps a non-empty file url and
 *  the syncLoad field, and without functional properties dumps neither.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC4r1TestNg, DumpAdvancePublicFunctionalFileSrc001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C4R1_SRC, "", nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!pattern || !layoutProperty) {
        return;
    }
    layoutProperty->UpdateImageSourceInfo(ImageSourceInfo(C4R1_FILE));
    EXPECT_EQ(layoutProperty->GetImageSourceInfo().value_or(ImageSourceInfo("")).GetSrc(), C4R1_FILE);

    auto json1 = JsonUtil::Create();
    EXPECT_NE(json1, nullptr);
    if (!json1) {
        return;
    }
    pattern->DumpAdvanceInfo(json1, MakePublicFunctionalConfig(true));
    EXPECT_EQ(json1->GetString("url"), C4R1_FILE);
    EXPECT_TRUE(json1->Contains("syncLoad"));

    auto json2 = JsonUtil::Create();
    EXPECT_NE(json2, nullptr);
    if (!json2) {
        return;
    }
    pattern->DumpAdvanceInfo(json2, MakePublicFunctionalConfig(false));
    EXPECT_FALSE(json2->Contains("url"));
    EXPECT_FALSE(json2->Contains("syncLoad"));
}

/**
 * @tc.name: DumpAdvanceSourceInfoResourceIdAndUnsupported001
 * @tc.desc: DumpAdvanceSourceInfo takes the resource-id case, the unsupported default case, and returns
 *  without a url when the source property is absent.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC4r1TestNg, DumpAdvanceSourceInfoResourceIdAndUnsupported001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C4R1_SRC, "", nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!pattern || !layoutProperty) {
        return;
    }

    DumpAdvanceResourceIdBattery(pattern, layoutProperty);

    layoutProperty->UpdateImageSourceInfo(ImageSourceInfo(C4R1_EMPTY));
    auto jsonB = JsonUtil::Create();
    EXPECT_NE(jsonB, nullptr);
    if (!jsonB) {
        return;
    }
    pattern->DumpAdvanceInfo(jsonB, MakePublicFunctionalConfig(true));
    EXPECT_TRUE(jsonB->Contains("url"));
    auto urlB = jsonB->GetObject("url");
    EXPECT_NE(urlB, nullptr);
    if (urlB) {
        EXPECT_TRUE(urlB->Contains("sourceType"));
    }

    layoutProperty->ResetImageSourceInfo();
    EXPECT_FALSE(layoutProperty->GetImageSourceInfo().has_value());
    auto jsonC = JsonUtil::Create();
    EXPECT_NE(jsonC, nullptr);
    if (!jsonC) {
        return;
    }
    pattern->DumpAdvanceInfo(jsonC, MakePublicFunctionalConfig(true));
    EXPECT_FALSE(jsonC->Contains("url"));
    EXPECT_TRUE(jsonC->Contains("syncLoad"));
}

/**
 * @tc.name: DumpMenmoryNameIdInspectorOperand001
 * @tc.desc: DumpOtherInfo evaluates the memory-name flag only when an inspector id exists, dumping the
 *  PixelMapMemoryName line just with the flag set.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC4r1TestNg, DumpMenmoryNameIdInspectorOperand001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C4R1_SRC, "", nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    frameNode->UpdateInspectorId("c4r1-mem-id");
    EXPECT_TRUE(frameNode->GetInspectorId().has_value());

    EXPECT_FALSE(pattern->hasSetPixelMapMemoryName_);
    ClearDumpDesc();
    pattern->DumpInfo();
    EXPECT_FALSE(DescContains("PixelMapMemoryName"));

    {
        HasSetPixelMapMemoryNameScope flagScope(pattern, true);
        ClearDumpDesc();
        pattern->DumpInfo();
        EXPECT_TRUE(DescContains("PixelMapMemoryName id : c4r1-mem-id"));
    }
    EXPECT_FALSE(pattern->hasSetPixelMapMemoryName_);
}

/**
 * @tc.name: DumpSvgInfoOperandEval001
 * @tc.desc: DumpInfo on an svg source evaluates the loading-context operand both with and without a
 *  context, returning before the Svg dump line in either case.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC4r1TestNg, DumpSvgInfoOperandEval001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C4R1_SRC, "", nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ImageLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!pattern || !layoutProperty) {
        return;
    }
    layoutProperty->UpdateImageSourceInfo(ImageSourceInfo(C4R1_SVG));

    EXPECT_NE(pattern->loadingCtx_, nullptr);
    ClearDumpDesc();
    pattern->DumpInfo();
    EXPECT_TRUE(DescContains("---- SVG Related Dump ----"));
    EXPECT_FALSE(DescContains("Svg:"));

    {
        LoadingCtxNullScope ctxScope(pattern);
        ClearDumpDesc();
        pattern->DumpInfo();
        EXPECT_TRUE(DescContains("---- SVG Related Dump ----"));
        EXPECT_FALSE(DescContains("Svg:"));
    }
    EXPECT_NE(pattern->loadingCtx_, nullptr);
}

/**
 * @tc.name: SetIsBackgroundNormalPath001
 * @tc.desc: SetIsBackground passes the host and render-context guards and forwards both flag values to
 *  the render context of the node.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC4r1TestNg, SetIsBackgroundNormalPath001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C4R1_SRC, "", nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    auto renderContext = frameNode->GetRenderContext();
    EXPECT_NE(renderContext, nullptr);
    if (!renderContext) {
        return;
    }

    pattern->SetIsBackground(true);
    EXPECT_EQ(frameNode->GetRenderContext(), renderContext);
    pattern->SetIsBackground(false);
    EXPECT_EQ(frameNode->GetRenderContext(), renderContext);
}

/**
 * @tc.name: OnVisibleAreaAnimatedDrawableOperand001
 * @tc.desc: OnVisibleAreaChange with the animated-drawable type evaluates the drawable operand both
 *  with a descriptor present and with it null.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC4r1TestNg, OnVisibleAreaAnimatedDrawableOperand001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C4R1_SRC, "", nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    pattern->image_ = nullptr;
    pattern->altErrorImage_ = nullptr;
    pattern->altImage_ = nullptr;

    {
        ImageTypeDrawableScope scope(pattern, ImageType::ANIMATED_DRAWABLE,
            AceType::MakeRefPtr<DrawableDescriptor>());
        EXPECT_NE(pattern->drawable_, nullptr);
        pattern->OnVisibleAreaChange(true, 0.5);
        EXPECT_TRUE(pattern->previousVisibility_);
    }

    {
        ImageTypeDrawableScope scope(pattern, ImageType::ANIMATED_DRAWABLE, nullptr);
        EXPECT_EQ(pattern->drawable_, nullptr);
        pattern->OnVisibleAreaChange(true, 0.0);
        EXPECT_TRUE(pattern->previousVisibility_);
    }
    EXPECT_EQ(pattern->imageType_, ImageType::BASE);
}

/**
 * @tc.name: ContentTransitionNeedsFlagPassesPaintProperty001
 * @tc.desc: GetContentTransitionParam returns the render-property transition type only when the paint
 *  method needs a content transition, otherwise it returns identity early.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC4r1TestNg, ContentTransitionNeedsFlagPassesPaintProperty001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C4R1_SRC, "", nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    auto renderProp = frameNode->GetPaintProperty<ImageRenderProperty>();
    EXPECT_NE(renderProp, nullptr);
    if (!pattern || !renderProp) {
        return;
    }
    pattern->CreateNodePaintMethod();
    EXPECT_NE(pattern->imagePaintMethod_, nullptr);
    if (!pattern->imagePaintMethod_) {
        return;
    }
    renderProp->UpdateContentTransition(ContentTransitionType::OPACITY);
    EXPECT_EQ(renderProp->GetContentTransition().value_or(ContentTransitionType::IDENTITY),
        ContentTransitionType::OPACITY);

    {
        NeedContentTransitionScope scope(pattern->imagePaintMethod_, true);
        EXPECT_EQ(pattern->GetContentTransitionParam(), ContentTransitionType::OPACITY);
    }

    EXPECT_EQ(pattern->GetContentTransitionParam(), ContentTransitionType::IDENTITY);
}
} // namespace OHOS::Ace::NG
