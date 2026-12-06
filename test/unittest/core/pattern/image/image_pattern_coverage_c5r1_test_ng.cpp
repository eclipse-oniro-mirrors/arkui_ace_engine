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
#include "core/components_ng/event/drag_event.h"
#include "core/components_ng/pattern/image/image_render_property.h"
#include "core/gestures/drag_event.h"
#include "interfaces/inner_api/ace/ai/image_analyzer.h"
#include "test/mock/frameworks/core/common/mock_udmf.h"

namespace OHOS::Ace::NG {
namespace {
const std::string C5R1_SRC = "file://data/test/c5r1.png";
const std::string C5R1_ALT = "file://data/test/c5r1_alt.png";
const std::string C5R1_OTHER = "file://data/test/c5r1_other.png";
const std::string C5R1_PH = "file://data/test/c5r1_ph.png";
const std::string C5R1_ERR1 = "file://data/test/c5r1_err1.png";
const std::string C5R1_ERR2 = "file://data/test/c5r1_err2.png";
const std::string C5R1_ERR3 = "file://data/test/c5r1_err3.png";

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

RefPtr<ImageLoadingContext> MakePlainCtx(const std::string& src)
{
    ImageSourceInfo sourceInfo(src);
    LoadNotifier loadNotifier(nullptr, nullptr, nullptr);
    return AceType::MakeRefPtr<ImageLoadingContext>(sourceInfo, std::move(loadNotifier));
}

class C5r1Lattice : public DrawingLattice {
    DECLARE_ACE_TYPE(C5r1Lattice, DrawingLattice);

public:
    std::string DumpToString() override
    {
        return "c5r1";
    }
};

class DelayExecutorScope {
public:
    explicit DelayExecutorScope(const RefPtr<MockTaskExecutor>& executor)
    {
        auto pipeline = MockPipelineContext::GetCurrent();
        saved_ = pipeline->GetTaskExecutor();
        pipeline->SetTaskExecutor(executor);
    }
    ~DelayExecutorScope()
    {
        MockPipelineContext::GetCurrent()->SetTaskExecutor(saved_);
    }

private:
    RefPtr<TaskExecutor> saved_;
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

class AltCtxScope {
public:
    AltCtxScope(const RefPtr<ImagePattern>& pattern, const std::string& src)
        : pattern_(pattern), saved_(pattern->altLoadingCtx_)
    {
        pattern_->altLoadingCtx_ = MakePlainCtx(src);
    }
    ~AltCtxScope()
    {
        pattern_->altLoadingCtx_ = saved_;
    }

private:
    RefPtr<ImagePattern> pattern_;
    RefPtr<ImageLoadingContext> saved_ = nullptr;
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

namespace {
constexpr float RESIZABLE_SLICE_LEFT = 10.0f;
constexpr float RESIZABLE_SLICE_RIGHT = 20.0f;
}

void DumpRenderPropertySetupAndString(
    const RefPtr<ImagePattern>& pattern,
    const RefPtr<ImageRenderProperty>& renderProp)
{
    ImageResizableSlice slice;
    slice.SetResizableLeft(Dimension(RESIZABLE_SLICE_LEFT));
    slice.SetResizableRight(Dimension(RESIZABLE_SLICE_RIGHT));
    renderProp->UpdateImageResizableSlice(slice);
    EXPECT_TRUE(renderProp->HasImageResizableSlice());
    EXPECT_TRUE(renderProp->GetImageResizableSliceValue({}).Valid());
    renderProp->UpdateImageResizableLattice(AceType::MakeRefPtr<C5r1Lattice>());
    renderProp->UpdateHdrBrightness(0.5f);
    renderProp->UpdateMatchTextDirection(true);
    renderProp->UpdateImageRenderMode(ImageRenderMode::TEMPLATE);
    renderProp->UpdateColorFilter(std::vector<float>{1.0f, 2.0f, 3.0f});
    renderProp->UpdateSvgFillColor(Color(0xFF00FF00));

    ClearDumpDesc();
    pattern->DumpInfo();
    EXPECT_TRUE(DescContains("resizable slice: "));
    EXPECT_TRUE(DescContains("resizableLattice:c5r1"));
    EXPECT_TRUE(DescContains("hdrBrightness: 0.500000"));
    EXPECT_TRUE(DescContains("matchTextDirection:true"));
}

void DumpMemberFlagsScopeTests(
    const RefPtr<ImagePattern>& pattern,
    const RefPtr<ImageRenderProperty>& renderProp)
{
    BoolMemberScope syncScope(pattern, &ImagePattern::syncLoad_, true);
    BoolMemberScope dragScope(pattern, &ImagePattern::enableDrag_, true);
    OrientationScope orientScope(pattern, ImageRotateOrientation::RIGHT);

    ClearDumpDesc();
    pattern->DumpInfo();
    EXPECT_TRUE(DescContains("syncLoad:true"));
    EXPECT_TRUE(DescContains("draggable:true"));
    EXPECT_TRUE(DescContains("userOrientation: RIGHT"));

    ClearDumpDesc();
    pattern->DumpAdvanceInfo();
    EXPECT_TRUE(DescContains("syncLoad:true"));

    auto json = JsonUtil::Create();
    EXPECT_NE(json, nullptr);
    if (!json) {
        return;
    }
    pattern->DumpInfo(json);
    EXPECT_TRUE(json->Contains("currentLoadImageState"));
    EXPECT_FALSE(json->Contains("imageLoadingContext"));
    EXPECT_EQ(json->GetString("dynamicRangeMode"), "HIGH");
}

void BizStateDragAndAnalyzerTests(const RefPtr<ImagePattern>& pattern)
{
    pattern->image_ = nullptr;
    auto dragEvent = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    EXPECT_NE(dragEvent, nullptr);
    if (!dragEvent) {
        return;
    }
    {
        auto* udmf = static_cast<MockUdmfClient*>(UdmfClient::GetInstance());
        EXPECT_CALL(*udmf, AddImageRecord(::testing::_, ::testing::_)).Times(1);
        pattern->UpdateDragEvent(dragEvent);
        testing::Mock::VerifyAndClearExpectations(udmf);
    }
    EXPECT_NE(pattern->loadingCtx_, nullptr);

    {
        BoolMemberScope onScope(pattern, &ImagePattern::isEnableAnalyzer_, true);
        ImageAnalyzerConfig cfg;
        pattern->SetImageAnalyzerConfig(cfg);
        EXPECT_TRUE(pattern->isEnableAnalyzer_);
    }
    {
        BoolMemberScope offScope(pattern, &ImagePattern::isEnableAnalyzer_, false);
        ImageAnalyzerConfig cfg;
        pattern->SetImageAnalyzerConfig(cfg);
        EXPECT_FALSE(pattern->isEnableAnalyzer_);
    }
}

void BizConfigOnConfigUpdateTests(
    const RefPtr<ImagePattern>& pattern,
    const RefPtr<ImageLayoutProperty>& layoutProperty)
{
    pattern->isLoadAlt_ = false;
    pattern->OnConfigurationUpdate();
    EXPECT_TRUE(pattern->isLoadAlt_);

    layoutProperty->UpdateAltPlaceholder(ImageSourceInfo(C5R1_PH));
    pattern->OnConfigurationUpdate();
    EXPECT_FALSE(pattern->isLoadAlt_);

    layoutProperty->ResetAltPlaceholder();
    layoutProperty->ResetAlt();
    pattern->OnConfigurationUpdate();
    EXPECT_FALSE(pattern->isLoadAlt_);

    layoutProperty->UpdateAltError(ImageSourceInfo(C5R1_ERR1));
    auto preCtx = MakePlainCtx(C5R1_ERR2);
    pattern->altErrorCtx_ = preCtx;
    pattern->OnConfigurationUpdate();
    EXPECT_NE(pattern->altErrorCtx_, nullptr);
    EXPECT_NE(pattern->altErrorCtx_, preCtx);

    pattern->altErrorCtx_ = nullptr;
    layoutProperty->UpdateAltError(ImageSourceInfo(C5R1_ERR3));
    pattern->OnConfigurationUpdate();
    EXPECT_NE(pattern->altErrorCtx_, nullptr);
}
} // namespace

class ImagePatternCoverageC5r1TestNg : public ImageBases {};

/**
 * @tc.name: OnImageDataReadyInactiveLogPair001
 * @tc.desc: OnImageDataReady with the decode cache flag off takes the discarded side and returns
 *  without touching the loading context.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC5r1TestNg, OnImageDataReadyInactiveLogPair001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C5R1_SRC, "", nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    auto ctxBefore = pattern->loadingCtx_;
    EXPECT_NE(ctxBefore, nullptr);
    pattern->decodeCacheActive_ = false;

    pattern->OnImageDataReady();
    EXPECT_EQ(pattern->loadingCtx_, ctxBefore);
    EXPECT_EQ(pattern->image_, nullptr);
}

/**
 * @tc.name: LoadSuccessAltMismatchLogPair001
 * @tc.desc: The alt load-success lambda with the alt-load flag on reads the alt source, and a
 *  mismatching callback source takes the not-match side without writing altImage_.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC5r1TestNg, LoadSuccessAltMismatchLogPair001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C5R1_SRC, C5R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    BoolMemberScope altFlag(pattern, &ImagePattern::isLoadAlt_, true);
    AltCtxScope altCtxScope(pattern, C5R1_ALT);
    EXPECT_TRUE(pattern->decodeCacheActive_);
    EXPECT_NE(pattern->altLoadingCtx_, nullptr);

    auto callback = pattern->CreateLoadSuccessCallbackForAlt();
    callback(ImageSourceInfo(C5R1_OTHER));
    EXPECT_EQ(pattern->altImage_, nullptr);
    EXPECT_TRUE(pattern->isLoadAlt_);
}

/**
 * @tc.name: VisibleAreaInnerLambdaFirstrun001
 * @tc.desc: The inner visible-area callback stored by RegisterVisibleAreaChange runs on first
 *  invocation and forwards the visibility to the pattern.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC5r1TestNg, VisibleAreaInnerLambdaFirstrun001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C5R1_SRC, "", nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    pattern->RegisterVisibleAreaChange(false);
    auto eventHub = frameNode->GetEventHub<EventHub>();
    EXPECT_NE(eventHub, nullptr);
    if (!eventHub) {
        return;
    }
    auto& info = eventHub->GetVisibleAreaCallback(false);
    EXPECT_TRUE(info.callback != nullptr);
    if (!info.callback) {
        auto& userInfo = eventHub->GetVisibleAreaCallback(true);
        EXPECT_TRUE(userInfo.callback != nullptr);
        if (!userInfo.callback) {
            return;
        }
        EXPECT_FALSE(pattern->previousVisibility_);
        userInfo.callback(true, 1.0);
        EXPECT_TRUE(pattern->previousVisibility_);
        return;
    }

    EXPECT_FALSE(pattern->previousVisibility_);
    info.callback(true, 1.0);
    EXPECT_TRUE(pattern->previousVisibility_);
}

/**
 * @tc.name: NavDestRecycleLambdaFirstrun001
 * @tc.desc: The pending nav-destination recycle callback runs on direct invocation and resets
 *  the member through ExecuteNavDestRecycle.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC5r1TestNg, NavDestRecycleLambdaFirstrun001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C5R1_SRC, "", nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    pattern->isRecycledImage_ = false;
    DelayExecutorScope scope(AceType::MakeRefPtr<MockTaskExecutor>(true));
    pattern->OnNavDestinationHiddenChange(false);
    EXPECT_NE(pattern->navDestRecycleCallback_, nullptr);
    if (!pattern->navDestRecycleCallback_) {
        return;
    }
    auto callback = pattern->navDestRecycleCallback_;

    (*callback)();
    EXPECT_EQ(pattern->navDestRecycleCallback_, nullptr);
}

/**
 * @tc.name: DumpRenderPropertyMatrixBattery001
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC5r1TestNg, DumpRenderPropertyMatrixBattery001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C5R1_SRC, "", nullptr);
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

    DumpRenderPropertySetupAndString(pattern, renderProp);

    auto json = JsonUtil::Create();
    EXPECT_NE(json, nullptr);
    if (!json) {
        return;
    }
    pattern->DumpInfo(json);
    EXPECT_EQ(json->GetString("renderMode"), "Template");
    EXPECT_TRUE(json->Contains("colorFilter"));
    EXPECT_TRUE(json->Contains("fillColor"));

    ImageResizableSlice invalidSlice;
    renderProp->UpdateImageResizableSlice(invalidSlice);
    EXPECT_TRUE(renderProp->HasImageResizableSlice());
    EXPECT_FALSE(renderProp->GetImageResizableSliceValue({}).Valid());
    ClearDumpDesc();
    pattern->DumpInfo();
    EXPECT_TRUE(DescContains("resizableSlice: Slice is null"));
    EXPECT_FALSE(DescContains("resizable slice: "));
}

/**
 * @tc.name: DumpMemberFlagsBattery001
 * @tc.desc: DumpInfo and DumpAdvanceInfo with sync-load, drag and right-orientation members set
 *  dump the true sides, and the json entry dumps the live context and the high and constraint
 *  dynamic modes.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC5r1TestNg, DumpMemberFlagsBattery001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C5R1_SRC, "", nullptr);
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
    EXPECT_NE(pattern->loadingCtx_, nullptr);
    renderProp->UpdateDynamicMode(DynamicRangeMode::HIGH);

    DumpMemberFlagsScopeTests(pattern, renderProp);

    EXPECT_FALSE(pattern->syncLoad_);
    EXPECT_FALSE(pattern->enableDrag_);
    EXPECT_EQ(pattern->userOrientation_, ImageRotateOrientation::UP);

    renderProp->UpdateDynamicMode(DynamicRangeMode::CONSTRAINT);
    auto json2 = JsonUtil::Create();
    EXPECT_NE(json2, nullptr);
    if (!json2) {
        return;
    }
    pattern->DumpInfo(json2);
    EXPECT_EQ(json2->GetString("dynamicRangeMode"), "CONSTRAINT");
}

/**
 * @tc.name: BizStateDragAnalyzerSensitive001
 * @tc.desc: GetRawImageSize without a context returns the sentinel size, UpdateDragEvent with a
 *  live context and no image sets event data, SetImageAnalyzerConfig passes the enabled guard,
 *  and the sensitive else side clears a seeded flag.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC5r1TestNg, BizStateDragAnalyzerSensitive001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C5R1_SRC, "", nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }

    {
        LoadingCtxNullScope ctxScope(pattern);
        auto rawSize = pattern->GetRawImageSize();
        EXPECT_FLOAT_EQ(rawSize.Width(), -1.0f);
        EXPECT_FLOAT_EQ(rawSize.Height(), -1.0f);
    }
    EXPECT_NE(pattern->loadingCtx_, nullptr);

    BizStateDragAndAnalyzerTests(pattern);

    {
        BoolMemberScope sensScope(pattern, &ImagePattern::isSensitive_, true);
        pattern->OnSensitiveStyleChange(false);
        EXPECT_FALSE(pattern->isSensitive_);
    }
}

/**
 * @tc.name: DataReadyAltMatchedSide001
 * @tc.desc: The alt data-ready lambda with the alt-load flag on reads the alt source and a
 *  matching callback source passes the not-match return without writing altImage_.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC5r1TestNg, DataReadyAltMatchedSide001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C5R1_SRC, C5R1_ALT, nullptr);
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<ImagePattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    BoolMemberScope altFlag(pattern, &ImagePattern::isLoadAlt_, true);
    AltCtxScope altCtxScope(pattern, C5R1_ALT);
    EXPECT_NE(pattern->altLoadingCtx_, nullptr);

    auto callback = pattern->CreateDataReadyCallbackForAlt();
    callback(ImageSourceInfo(C5R1_ALT));
    EXPECT_EQ(pattern->altImage_, nullptr);
    EXPECT_TRUE(pattern->isLoadAlt_);
}

/**
 * @tc.name: BizConfigTypeStateBattery001
 * @tc.desc: OnConfigurationUpdate walks the alt chain on the placeholder, alt and empty operand
 *  sides and the alt-error side with a mismatched and a missing context, UpdateDrawableDescriptor
 *  unregisters a replaced descriptor, CreateModifier builds the overlay modifier with a copy
 *  option, and SetImageType leaves the animated-drawable type.
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternCoverageC5r1TestNg, BizConfigTypeStateBattery001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C5R1_SRC, C5R1_ALT, nullptr);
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

    BizConfigOnConfigUpdateTests(pattern, layoutProperty);

    {
        auto drawableA = AceType::MakeRefPtr<DrawableDescriptor>();
        auto drawableB = AceType::MakeRefPtr<DrawableDescriptor>();
        EXPECT_NE(drawableA, nullptr);
        EXPECT_NE(drawableB, nullptr);
        pattern->drawable_ = drawableA;
        pattern->UpdateDrawableDescriptor(drawableB);
        EXPECT_EQ(pattern->drawable_, drawableB);
        pattern->drawable_ = nullptr;
    }

    {
        CopyOptionScope optScope(pattern, CopyOptions::InApp);
        auto savedOverlay = pattern->overlayMod_;
        pattern->overlayMod_ = nullptr;
        pattern->CreateModifier();
        EXPECT_NE(pattern->overlayMod_, nullptr);
        pattern->overlayMod_ = savedOverlay;
    }

    {
        ImageTypeScope typeScope(pattern, ImageType::ANIMATED_DRAWABLE);
        pattern->SetImageType(ImageType::BASE);
        EXPECT_EQ(pattern->GetImageType(), ImageType::BASE);
    }
    EXPECT_EQ(pattern->imageType_, ImageType::BASE);
}
} // namespace OHOS::Ace::NG
