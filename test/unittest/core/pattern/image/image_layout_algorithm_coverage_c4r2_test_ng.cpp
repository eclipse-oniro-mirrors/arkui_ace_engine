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

#include "core/components_ng/pattern/image/image_layout_algorithm.h"

namespace OHOS::Ace::NG {
namespace {
constexpr float C4R2_SRC_W = 300.0f;
constexpr float C4R2_SRC_H = 200.0f;
constexpr float C4R2_RATIO = 1.5f;
constexpr float C4R2_PARENT_IDEAL = 100.0f;
constexpr float C4R2_SELF_IDEAL = 10.0f;

class LoadingCtxScope {
public:
    LoadingCtxScope(const RefPtr<ImagePattern>& pattern, float width, float height)
        : pattern_(pattern), saved_(pattern->loadingCtx_)
    {
        auto ctx = AceType::MakeRefPtr<ImageLoadingContext>(
            ImageSourceInfo(IMAGE_SRC_URL, Dimension(width), Dimension(height)),
            LoadNotifier(nullptr, nullptr, nullptr));
        pattern_->loadingCtx_ = ctx;
    }
    ~LoadingCtxScope()
    {
        pattern_->loadingCtx_ = saved_;
    }

private:
    RefPtr<ImagePattern> pattern_;
    RefPtr<ImageLoadingContext> saved_ = nullptr;
};

void SetPolicy(const RefPtr<ImageLayoutProperty>& layoutProperty, LayoutCalPolicy width, LayoutCalPolicy height)
{
    LayoutPolicyProperty layoutPolicyProperty;
    layoutPolicyProperty.widthLayoutPolicy_ = width;
    layoutPolicyProperty.heightLayoutPolicy_ = height;
    layoutProperty->layoutPolicy_ = layoutPolicyProperty;
}

LayoutConstraintF MakeFullConstraint()
{
    LayoutConstraintF layoutConstraint;
    layoutConstraint.parentIdealSize.width_ = C4R2_PARENT_IDEAL;
    layoutConstraint.parentIdealSize.height_ = C4R2_PARENT_IDEAL;
    layoutConstraint.selfIdealSize.width_ = C4R2_SELF_IDEAL;
    layoutConstraint.selfIdealSize.height_ = C4R2_SELF_IDEAL;
    return layoutConstraint;
}
} // namespace

class ImageLayoutAlgorithmCoverageC4r2TestNg : public ImageBases {
public:
    struct Harness {
        RefPtr<FrameNode> frameNode;
        RefPtr<ImagePattern> pattern;
        RefPtr<ImageLayoutProperty> layoutProperty;
        RefPtr<GeometryNode> geometryNode;
        RefPtr<LayoutWrapperNode> wrapper;
        RefPtr<ImageLayoutAlgorithm> algorithm;
        bool valid = false;
    };

    Harness MakeHarness()
    {
        Harness h;
        h.frameNode = CreateImageNode(IMAGE_SRC_URL, "", nullptr);
        if (!h.frameNode) {
            return h;
        }
        h.pattern = h.frameNode->GetPattern<ImagePattern>();
        if (!h.pattern) {
            return h;
        }
        h.layoutProperty = h.frameNode->GetLayoutProperty<ImageLayoutProperty>();
        if (!h.layoutProperty) {
            return h;
        }
        h.geometryNode = AceType::MakeRefPtr<GeometryNode>();
        h.wrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
            h.frameNode, h.geometryNode, h.frameNode->GetLayoutProperty());
        if (!h.wrapper) {
            return h;
        }
        auto layoutAlgorithm = h.pattern->CreateLayoutAlgorithm();
        if (!layoutAlgorithm) {
            return h;
        }
        h.wrapper->SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(layoutAlgorithm));
        auto wrapperAlgo = h.wrapper->GetLayoutAlgorithm();
        if (!wrapperAlgo) {
            return h;
        }
        h.algorithm = AceType::DynamicCast<ImageLayoutAlgorithm>(wrapperAlgo->GetLayoutAlgorithm());
        h.valid = (h.algorithm != nullptr) && (h.geometryNode != nullptr);
        return h;
    }

    static void MeasureInfiniteBothAndWidth(const Harness& h, LayoutWrapperNode* wrapper, float rootWidth)
    {
        LayoutConstraintF bothInf;
        auto r1 = h.algorithm->MeasureContent(bothInf, wrapper);
        EXPECT_NE(r1, std::nullopt);
        if (r1) {
            EXPECT_FLOAT_EQ(r1->Width(), rootWidth);
            EXPECT_FLOAT_EQ(r1->Height(), rootWidth / C4R2_RATIO);
        }

        LayoutConstraintF infWidth;
        infWidth.maxSize = SizeF(Infinity<float>(), C4R2_PARENT_IDEAL);
        auto r2 = h.algorithm->MeasureContent(infWidth, wrapper);
        EXPECT_NE(r2, std::nullopt);
        if (r2) {
            EXPECT_FLOAT_EQ(r2->Width(), C4R2_PARENT_IDEAL * C4R2_RATIO);
            EXPECT_FLOAT_EQ(r2->Height(), C4R2_PARENT_IDEAL);
        }
    }
};

/**
 * @tc.name: MeasureWrapWrapBattery001
 * @tc.type: FUNC
 */
HWTEST_F(ImageLayoutAlgorithmCoverageC4r2TestNg, MeasureWrapWrapBattery001, TestSize.Level1)
{
    auto h = MakeHarness();
    EXPECT_TRUE(h.valid);
    if (!h.valid) {
        return;
    }
    SetPolicy(h.layoutProperty, LayoutCalPolicy::WRAP_CONTENT, LayoutCalPolicy::WRAP_CONTENT);
    h.layoutProperty->UpdateLayoutConstraint(MakeFullConstraint());
    LoadingCtxScope ctxScope(h.pattern, C4R2_SRC_W, C4R2_SRC_H);
    EXPECT_NE(h.pattern->GetImageSizeForMeasure(), std::nullopt);
    h.algorithm->Measure(AceType::RawPtr(h.wrapper));
    auto frameSize = h.geometryNode->GetFrameSize();
    EXPECT_FLOAT_EQ(frameSize.Width(), C4R2_PARENT_IDEAL);
    EXPECT_FLOAT_EQ(frameSize.Height(), C4R2_PARENT_IDEAL);
}

/**
 * @tc.name: MeasureFixMatchBattery002
 * @tc.type: FUNC
 */
HWTEST_F(ImageLayoutAlgorithmCoverageC4r2TestNg, MeasureFixMatchBattery002, TestSize.Level1)
{
    auto h = MakeHarness();
    EXPECT_TRUE(h.valid);
    if (!h.valid) {
        return;
    }
    SetPolicy(h.layoutProperty, LayoutCalPolicy::FIX_AT_IDEAL_SIZE, LayoutCalPolicy::MATCH_PARENT);
    h.layoutProperty->UpdateLayoutConstraint(MakeFullConstraint());
    h.layoutProperty->UpdateContentConstraint();
    LoadingCtxScope ctxScope(h.pattern, C4R2_SRC_W, C4R2_SRC_H);
    h.algorithm->Measure(AceType::RawPtr(h.wrapper));
    auto frameSize = h.geometryNode->GetFrameSize();
    EXPECT_FLOAT_EQ(frameSize.Width(), C4R2_SRC_W);
    EXPECT_FLOAT_EQ(frameSize.Height(), C4R2_PARENT_IDEAL);
}

/**
 * @tc.name: MeasureNoImageEarlyReturn003
 * @tc.type: FUNC
 */
HWTEST_F(ImageLayoutAlgorithmCoverageC4r2TestNg, MeasureNoImageEarlyReturn003, TestSize.Level1)
{
    auto h = MakeHarness();
    EXPECT_TRUE(h.valid);
    if (!h.valid) {
        return;
    }
    SetPolicy(h.layoutProperty, LayoutCalPolicy::WRAP_CONTENT, LayoutCalPolicy::FIX_AT_IDEAL_SIZE);
    h.layoutProperty->UpdateLayoutConstraint(MakeFullConstraint());
    EXPECT_EQ(h.pattern->GetImageSizeForMeasure(), std::nullopt);
    h.algorithm->Measure(AceType::RawPtr(h.wrapper));
    auto frameSize = h.geometryNode->GetFrameSize();
    EXPECT_FLOAT_EQ(frameSize.Width(), 0.0f);
    EXPECT_FLOAT_EQ(frameSize.Height(), 0.0f);
}

/**
 * @tc.name: MeasureMatchMatchElsePath004
 * @tc.type: FUNC
 */
HWTEST_F(ImageLayoutAlgorithmCoverageC4r2TestNg, MeasureMatchMatchElsePath004, TestSize.Level1)
{
    auto h = MakeHarness();
    EXPECT_TRUE(h.valid);
    if (!h.valid) {
        return;
    }
    SetPolicy(h.layoutProperty, LayoutCalPolicy::MATCH_PARENT, LayoutCalPolicy::MATCH_PARENT);
    h.layoutProperty->UpdateLayoutConstraint(MakeFullConstraint());
    h.layoutProperty->UpdateContentConstraint();
    h.algorithm->Measure(AceType::RawPtr(h.wrapper));
    auto frameSize = h.geometryNode->GetFrameSize();
    EXPECT_FLOAT_EQ(frameSize.Width(), C4R2_PARENT_IDEAL);
    EXPECT_FLOAT_EQ(frameSize.Height(), C4R2_PARENT_IDEAL);
}

/**
 * @tc.name: MeasureNoConstraintInvalidFrame005
 * @tc.type: FUNC
 */
HWTEST_F(ImageLayoutAlgorithmCoverageC4r2TestNg, MeasureNoConstraintInvalidFrame005, TestSize.Level1)
{
    auto h = MakeHarness();
    EXPECT_TRUE(h.valid);
    if (!h.valid) {
        return;
    }
    SetPolicy(h.layoutProperty, LayoutCalPolicy::WRAP_CONTENT, LayoutCalPolicy::FIX_AT_IDEAL_SIZE);
    LoadingCtxScope ctxScope(h.pattern, C4R2_SRC_W, C4R2_SRC_H);
    EXPECT_NE(h.pattern->GetImageSizeForMeasure(), std::nullopt);
    h.algorithm->Measure(AceType::RawPtr(h.wrapper));
    auto frameSize = h.geometryNode->GetFrameSize();
    EXPECT_FLOAT_EQ(frameSize.Width(), 0.0f);
    EXPECT_FLOAT_EQ(frameSize.Height(), 0.0f);
}

/**
 * @tc.name: GetMaxSizeInfiniteConstraintBattery006
 * @tc.desc: MeasureContent with a null self ideal walks the infinite-constraint quadrants of the
 *  max-size helper: both infinite matches the root width, width-only infinite keeps the height,
 *  height-only infinite keeps the width, and the finite run takes the plain return.
 * @tc.type: FUNC
 */
HWTEST_F(ImageLayoutAlgorithmCoverageC4r2TestNg, GetMaxSizeInfiniteConstraintBattery006, TestSize.Level1)
{
    auto h = MakeHarness();
    EXPECT_TRUE(h.valid);
    if (!h.valid) {
        return;
    }
    LoadingCtxScope ctxScope(h.pattern, C4R2_SRC_W, C4R2_SRC_H);
    auto* wrapper = AceType::RawPtr(h.wrapper);
    const float rootWidth = PipelineContext::GetCurrentRootWidth();

    MeasureInfiniteBothAndWidth(h, wrapper, rootWidth);

    LayoutConstraintF infHeight;
    infHeight.maxSize = SizeF(C4R2_PARENT_IDEAL, Infinity<float>());
    auto r3 = h.algorithm->MeasureContent(infHeight, wrapper);
    EXPECT_NE(r3, std::nullopt);
    if (r3) {
        EXPECT_FLOAT_EQ(r3->Width(), C4R2_PARENT_IDEAL);
        EXPECT_FLOAT_EQ(r3->Height(), C4R2_PARENT_IDEAL / C4R2_RATIO);
    }

    LayoutConstraintF bothFinite;
    bothFinite.maxSize = SizeF(C4R2_PARENT_IDEAL, C4R2_PARENT_IDEAL);
    auto r4 = h.algorithm->MeasureContent(bothFinite, wrapper);
    EXPECT_NE(r4, std::nullopt);
    if (r4) {
        EXPECT_FLOAT_EQ(r4->Width(), C4R2_PARENT_IDEAL);
        EXPECT_FLOAT_EQ(r4->Height(), C4R2_PARENT_IDEAL);
    }
}

/**
 * @tc.name: MeasureContentNoImageNullopt007
 * @tc.desc: MeasureContent with a half-set self ideal on a node without a decoded size reaches the
 *  raw size check and returns the empty optional.
 * @tc.type: FUNC
 */
HWTEST_F(ImageLayoutAlgorithmCoverageC4r2TestNg, MeasureContentNoImageNullopt007, TestSize.Level1)
{
    auto h = MakeHarness();
    EXPECT_TRUE(h.valid);
    if (!h.valid) {
        return;
    }
    EXPECT_EQ(h.pattern->GetImageSizeForMeasure(), std::nullopt);
    LayoutConstraintF constraint;
    constraint.selfIdealSize.width_ = C4R2_SELF_IDEAL;
    auto result = h.algorithm->MeasureContent(constraint, AceType::RawPtr(h.wrapper));
    EXPECT_EQ(result, std::nullopt);
}

/**
 * @tc.name: MeasureContentSizeSetBattery008
 * @tc.desc: MeasureContent with one self ideal side set derives the missing side from the source
 *  aspect ratio: the width-only run fills height by ratio, the height-only run fills width.
 * @tc.type: FUNC
 */
HWTEST_F(ImageLayoutAlgorithmCoverageC4r2TestNg, MeasureContentSizeSetBattery008, TestSize.Level1)
{
    auto h = MakeHarness();
    EXPECT_TRUE(h.valid);
    if (!h.valid) {
        return;
    }
    LoadingCtxScope ctxScope(h.pattern, C4R2_SRC_W, C4R2_SRC_H);
    auto* wrapper = AceType::RawPtr(h.wrapper);

    LayoutConstraintF widthOnly;
    widthOnly.selfIdealSize.width_ = C4R2_SELF_IDEAL;
    auto r1 = h.algorithm->MeasureContent(widthOnly, wrapper);
    EXPECT_NE(r1, std::nullopt);
    if (r1) {
        EXPECT_FLOAT_EQ(r1->Width(), C4R2_SELF_IDEAL);
        EXPECT_FLOAT_EQ(r1->Height(), C4R2_SELF_IDEAL / C4R2_RATIO);
    }

    LayoutConstraintF heightOnly;
    heightOnly.selfIdealSize.height_ = C4R2_SELF_IDEAL;
    auto r2 = h.algorithm->MeasureContent(heightOnly, wrapper);
    EXPECT_NE(r2, std::nullopt);
    if (r2) {
        EXPECT_FLOAT_EQ(r2->Width(), C4R2_SELF_IDEAL * C4R2_RATIO);
        EXPECT_FLOAT_EQ(r2->Height(), C4R2_SELF_IDEAL);
    }
}

/**
 * @tc.name: MeasureContentZeroRatioProbe009
 * @tc.desc: Probe for the zero aspect ratio guard: a decoded size with near-zero width against a
 *  hundred height makes the ratio fall inside the near-zero tolerance and the content measure
 *  returns the empty optional.
 * @tc.type: FUNC
 */
HWTEST_F(ImageLayoutAlgorithmCoverageC4r2TestNg, MeasureContentZeroRatioProbe009, TestSize.Level1)
{
    auto h = MakeHarness();
    EXPECT_TRUE(h.valid);
    if (!h.valid) {
        return;
    }
    LoadingCtxScope ctxScope(h.pattern, 0.002f, C4R2_PARENT_IDEAL);
    LayoutConstraintF constraint;
    auto result = h.algorithm->MeasureContent(constraint, AceType::RawPtr(h.wrapper));
    EXPECT_EQ(result, std::nullopt);
}
} // namespace OHOS::Ace::NG
