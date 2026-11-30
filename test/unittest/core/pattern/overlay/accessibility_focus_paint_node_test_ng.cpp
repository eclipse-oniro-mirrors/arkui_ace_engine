/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include <array>
#include <limits>

#include "gtest/gtest.h"

#define private public
#define protected public
#include "base/geometry/point.h"
#include "core/accessibility/accessibility_manager.h"
#include "core/components_ng/pattern/overlay/accessibility_focus_paint_node_pattern.h"
#include "core/components_ng/pattern/overlay/overlay_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {
constexpr double PAINT_CORNER_TOLERANCE = 0.01;

class FocusPaintRenderContext : public RenderContext {
    DECLARE_ACE_TYPE(FocusPaintRenderContext, RenderContext);
public:
    RectF GetPaintRectWithoutTransform() override
    {
        return rect;
    }

    Matrix4 GetMatrixWithTransformRotate() override
    {
        return GetTransformMatrixValue(transform);
    }

    RectF rect;
    Matrix4 transform = Matrix4::CreateIdentity();
};

RefPtr<FrameNode> CreateFocusTestNode(const std::string& tag, const RectF& rect,
    const Matrix4& transform = Matrix4::CreateIdentity())
{
    auto node = FrameNode::CreateFrameNode(
        tag, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    auto context = AceType::MakeRefPtr<FocusPaintRenderContext>();
    context->rect = rect;
    context->transform = transform;
    node->renderContext_ = context;
    context->SetHostNode(node);
    node->GetGeometryNode()->SetFrameOffset(rect.GetOffset());
    node->GetGeometryNode()->SetFrameSize(rect.GetSize());
    return node;
}

RefPtr<FrameNode> CreateFocusTestPaint(const RefPtr<FrameNode>& focus, const RefPtr<FrameNode>& root)
{
    auto pattern = AceType::MakeRefPtr<AccessibilityFocusPaintNodePattern>(focus);
    auto paint = FrameNode::CreateFrameNode(
        V2::ACCESSIBILITY_FOCUS_PAINT_NODE_TAG, ElementRegister::GetInstance()->MakeUniqueId(), pattern);
    paint->renderContext_ = AceType::MakeRefPtr<FocusPaintRenderContext>();
    paint->renderContext_->SetHostNode(paint);
    pattern->UpdateRootNode(root);
    pattern->UpdateRenderWithFocusNode();
    return paint;
}

void ExpectPaintCorners(const RefPtr<FrameNode>& paint, Matrix4 rootToWindow,
    const std::array<Point, 4>& expected)
{
    auto geometry = paint->GetGeometryNode();
    auto offset = geometry->GetFrameOffset();
    auto size = geometry->GetFrameSize();
    auto transform = rootToWindow * Matrix4::CreateTranslate(offset.GetX(), offset.GetY(), 0) *
        paint->GetRenderContext()->GetTransformMatrixValue(Matrix4::CreateIdentity());
    const std::array<Point, 4> corners = { Point(0, 0), Point(size.Width(), 0),
        Point(size.Width(), size.Height()), Point(0, size.Height()) };
    for (size_t i = 0; i < corners.size(); ++i) {
        auto actual = transform * corners[i];
        EXPECT_NEAR(actual.GetX(), expected[i].GetX(), PAINT_CORNER_TOLERANCE);
        EXPECT_NEAR(actual.GetY(), expected[i].GetY(), PAINT_CORNER_TOLERANCE);
    }
}

} // namespace

class AccessibilityFocusPaintNodeTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
};

void AccessibilityFocusPaintNodeTestNg::SetUpTestCase()
{
    MockPipelineContext::SetUp();
}

void AccessibilityFocusPaintNodeTestNg::TearDownTestCase()
{
    MockPipelineContext::TearDown();
}

/**
 * @tc.name: UpdateFocusNode001
 * @tc.desc: Verify update node correctly.
 * @tc.type: FUNC
 */
HWTEST_F(AccessibilityFocusPaintNodeTestNg, UpdateFocusNode001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create focus node.
     */
    auto focusFrameNode = NG::FrameNode::CreateFrameNode("focusNode", 1, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(focusFrameNode, nullptr);

    /**
     * @tc.steps: step2. create paint node.
     */
    auto paintNode = NG::FrameNode::CreateFrameNode(V2::ACCESSIBILITY_FOCUS_PAINT_NODE_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<NG::AccessibilityFocusPaintNodePattern>(focusFrameNode));
    ASSERT_NE(paintNode, nullptr);

    /**
     * @tc.steps: step3. get AccessibilityFocusPaintNodePattern from paint node.
     */
    auto pattern = paintNode->GetPattern<NG::AccessibilityFocusPaintNodePattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step4. call UpdateFocusNode.
     */
    pattern->UpdateFocusNode(focusFrameNode);

    /**
     * @tc.expected: pattern->GetFocusNode() == WeakPtr<FrameNode>(focusFrameNode)
     */
    EXPECT_EQ(pattern->GetFocusNode(), WeakPtr<FrameNode>(focusFrameNode));
    /**
     * @tc.expected: focusFrameNode->GetPaintNode() == pattern->GetHost()
     */
    EXPECT_EQ(focusFrameNode->GetPaintNode(), pattern->GetHost());
}

/**
 * @tc.name: UpdateRootNode001
 * @tc.desc: Verify update root node correctly.
 * @tc.type: FUNC
 */
HWTEST_F(AccessibilityFocusPaintNodeTestNg, UpdateRootNode001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create focus node.
     */
    auto focusFrameNode = NG::FrameNode::CreateFrameNode("focusNode", 2, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(focusFrameNode, nullptr);

    /**
     * @tc.steps: step2. create paint node.
     */
    auto paintNode = NG::FrameNode::CreateFrameNode(V2::ACCESSIBILITY_FOCUS_PAINT_NODE_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<NG::AccessibilityFocusPaintNodePattern>(focusFrameNode));
    ASSERT_NE(paintNode, nullptr);

    /**
     * @tc.steps: step3. get AccessibilityFocusPaintNodePattern from paint node.
     */
    auto pattern = paintNode->GetPattern<NG::AccessibilityFocusPaintNodePattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step4. get overlayManager.
     */
    auto pipelineContext = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto overlayManager = pipelineContext->GetOverlayManager();
    ASSERT_NE(overlayManager, nullptr);
    focusFrameNode->AttachContext(AceType::RawPtr(pipelineContext));

    /**
     * @tc.steps: step5. create root node.
     */
    auto rootNode = AceType::DynamicCast<NG::FrameNode>(overlayManager->FindWindowScene(focusFrameNode));
    /**
     * @tc.steps: step6. call UpdateRootNode.
     */
    pattern->UpdateRootNode(rootNode);

    /**
     * @tc.expected: pattern->GetRootNode() == WeakPtr<FrameNode>(rootNode)
     */
    EXPECT_EQ(pattern->GetRootNode(), WeakPtr<FrameNode>(rootNode));
}

/**
 * @tc.name: UpdateRenderWithFocusNode001
 * @tc.desc: Verify update render correctly.
 * @tc.type: FUNC
 */
HWTEST_F(AccessibilityFocusPaintNodeTestNg, UpdateRenderWithFocusNode001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create focus node.
     */
    auto focusFrameNode = NG::FrameNode::CreateFrameNode("focusNode", 3, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(focusFrameNode, nullptr);

    /**
     * @tc.steps: step2. create paint node.
     */
    auto paintNode = NG::FrameNode::CreateFrameNode(V2::ACCESSIBILITY_FOCUS_PAINT_NODE_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<NG::AccessibilityFocusPaintNodePattern>(focusFrameNode));
    ASSERT_NE(paintNode, nullptr);

    /**
     * @tc.steps: step3. get AccessibilityFocusPaintNodePattern from paint node.
     */
    auto pattern = paintNode->GetPattern<NG::AccessibilityFocusPaintNodePattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step4. call UpdateRenderWithFocusNode().
     */
    pattern->UpdateRenderWithFocusNode();

    /**
     * @tc.steps: step5. get geometry node from focusFrameNode.
     */
    auto focusGeometryNode = focusFrameNode->GetGeometryNode();
    ASSERT_NE(focusGeometryNode, nullptr);

    /**
     * @tc.steps: step6. get geometry node from host.
     */
    auto host = pattern->GetHost();
    ASSERT_NE(host, nullptr);
    auto hostGeometryNode = host->GetGeometryNode();
    ASSERT_NE(hostGeometryNode, nullptr);

    /**
     * @tc.expected: focusGeometryNode->GetFrameOffset() == hostGeometryNode->GetFrameOffset()
     */
    EXPECT_EQ(focusGeometryNode->GetFrameOffset(), hostGeometryNode->GetFrameOffset());
}

/**
 * @tc.name: OnDetachFromFocusNode001
 * @tc.desc: Verify detach from focus node correctly.
 * @tc.type: FUNC
 */
HWTEST_F(AccessibilityFocusPaintNodeTestNg, OnDetachFromFocusNode001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create focus node.
     */
    auto focusFrameNode = NG::FrameNode::CreateFrameNode("focusNode", 11, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(focusFrameNode, nullptr);

    /**
     * @tc.steps: step2. create paint node.
     */
    auto paintNode = NG::FrameNode::CreateFrameNode(V2::ACCESSIBILITY_FOCUS_PAINT_NODE_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<NG::AccessibilityFocusPaintNodePattern>(focusFrameNode));
    ASSERT_NE(paintNode, nullptr);

    /**
     * @tc.steps: step3. get AccessibilityFocusPaintNodePattern from paint node.
     */
    auto pattern = paintNode->GetPattern<NG::AccessibilityFocusPaintNodePattern>();
    ASSERT_NE(pattern, nullptr);
    /**
     * @tc.steps: step4. call OnDetachFromFocusNode.
     */
    pattern->OnDetachFromFocusNode();

    /**
     * @tc.expected: (pattern->GetFocusNode()).Upgrade() == nullptr.
     */
    EXPECT_TRUE((pattern->GetFocusNode()).Upgrade() == nullptr);
}

/**
 * @tc.name: PaintLayoutRootOffset
 * @tc.desc: Exercise the layout entry point with a floating window root offset.
 * @tc.type: FUNC
 */
HWTEST_F(AccessibilityFocusPaintNodeTestNg, PaintLayoutRootOffset, TestSize.Level1)
{
    auto root = CreateFocusTestNode("root", RectF(100, 80, 600, 400));
    auto focus = CreateFocusTestNode("focus", RectF(30, 40, 100, 60));
    focus->MountToParent(root);
    auto paint = CreateFocusTestPaint(focus, root);
    EXPECT_EQ(paint->GetGeometryNode()->GetFrameSize(), SizeF(100, 60));
    ExpectPaintCorners(paint, Matrix4::CreateTranslate(100, 80, 0),
        { Point(130, 120), Point(230, 120), Point(230, 180), Point(130, 180) });
}

/**
 * @tc.name: PaintLayoutWindowBoundaryRotation
 * @tc.desc: A window boundary's rotation is inherited once, rather than cancelled by an inverse matrix.
 * @tc.type: FUNC
 */
HWTEST_F(AccessibilityFocusPaintNodeTestNg, PaintLayoutWindowBoundaryRotation, TestSize.Level1)
{
    auto rootMatrix = Matrix4::CreateTranslate(1100, 1080, 0) * Matrix4::CreateRotate(90, 0, 0, 1) *
        Matrix4::CreateTranslate(-1100, -1080, 0);
    auto root = CreateFocusTestNode("root", RectF(100, 80, 2000, 2000), rootMatrix);
    root->SetWindowBoundary();
    auto focus = CreateFocusTestNode("focus", RectF(900, 900, 100, 40));
    focus->MountToParent(root);
    auto paint = CreateFocusTestPaint(focus, root);
    ExpectPaintCorners(paint, rootMatrix * Matrix4::CreateTranslate(100, 80, 0),
        { Point(1200, 980), Point(1200, 1080), Point(1160, 1080), Point(1160, 980) });
}

/**
 * @tc.name: PaintLayoutNonuniformScaleAndRotation
 * @tc.desc: Preserve the order of parent nonuniform scaling and focus rotation.
 * @tc.type: FUNC
 */
HWTEST_F(AccessibilityFocusPaintNodeTestNg, PaintLayoutNonuniformScaleAndRotation, TestSize.Level1)
{
    auto rootMatrix = Matrix4::CreateTranslate(100, 80, 0) * Matrix4::CreateScale(2, 3, 1) *
        Matrix4::CreateTranslate(-100, -80, 0);
    auto root = CreateFocusTestNode("root", RectF(100, 80, 2000, 2000), rootMatrix);
    auto focusMatrix = Matrix4::CreateTranslate(100, 70, 0) * Matrix4::CreateRotate(90, 0, 0, 1) *
        Matrix4::CreateTranslate(-100, -70, 0);
    auto focus = CreateFocusTestNode("focus", RectF(50, 50, 100, 40), focusMatrix);
    focus->MountToParent(root);
    auto paint = CreateFocusTestPaint(focus, root);
    ExpectPaintCorners(paint, rootMatrix * Matrix4::CreateTranslate(100, 80, 0),
        { Point(340, 140), Point(340, 440), Point(260, 440), Point(260, 140) });
}

/**
 * @tc.name: PaintLayoutMirroredRoot
 * @tc.desc: A mirrored root must not make the focus rectangle's width negative or clip it away.
 * @tc.type: FUNC
 */
HWTEST_F(AccessibilityFocusPaintNodeTestNg, PaintLayoutMirroredRoot, TestSize.Level1)
{
    auto rootMatrix = Matrix4::CreateTranslate(1100, 1080, 0) * Matrix4::CreateScale(-1, 1, 1) *
        Matrix4::CreateTranslate(-1100, -1080, 0);
    auto root = CreateFocusTestNode("root", RectF(100, 80, 2000, 2000), rootMatrix);
    auto focus = CreateFocusTestNode("focus", RectF(50, 50, 100, 40));
    focus->MountToParent(root);
    auto paint = CreateFocusTestPaint(focus, root);
    EXPECT_EQ(paint->GetGeometryNode()->GetFrameSize(), SizeF(100, 40));
    ExpectPaintCorners(paint, rootMatrix * Matrix4::CreateTranslate(100, 80, 0),
        { Point(2050, 130), Point(1950, 130), Point(1950, 170), Point(2050, 170) });
}

/**
 * @tc.name: PaintLayoutNestedTransforms
 * @tc.desc: Preserve quarter turns, mirror and nonuniform scale below the root in the correct order.
 * @tc.type: FUNC
 */
HWTEST_F(AccessibilityFocusPaintNodeTestNg, PaintLayoutNestedTransforms, TestSize.Level1)
{
    auto root = CreateFocusTestNode("root", RectF(100, 80, 2000, 2000));
    auto parentMatrix = Matrix4::CreateTranslate(800, 800, 0) * Matrix4::CreateScale(2, 3, 1) *
        Matrix4::CreateTranslate(-800, -800, 0);
    auto parent = CreateFocusTestNode("parent", RectF(800, 800, 500, 500), parentMatrix);
    parent->MountToParent(root);
    const Matrix4 transforms[] = { Matrix4::CreateIdentity(), Matrix4::CreateRotate(90, 0, 0, 1),
        Matrix4::CreateRotate(180, 0, 0, 1), Matrix4::CreateScale(-1, 2, 1),
        Matrix4::CreateRotate(270, 0, 0, 1) * Matrix4::CreateScale(2, 0.5, 1) };
    for (auto focusMatrix : transforms) {
        auto focus = CreateFocusTestNode("focus", RectF(30, 40, 100, 60), focusMatrix);
        focus->MountToParent(parent);
        auto paint = CreateFocusTestPaint(focus, root);
        const std::array<Point, 4> corners = { Point(30, 40), Point(130, 40), Point(130, 100), Point(30, 100) };
        std::array<Point, 4> expected;
        for (size_t i = 0; i < corners.size(); ++i) {
            auto point = focusMatrix * corners[i];
            expected[i] = Point(900 + 2 * point.GetX(), 880 + 3 * point.GetY());
        }
        ExpectPaintCorners(paint, Matrix4::CreateTranslate(100, 80, 0), expected);
    }
}

/**
 * @tc.name: PaintLayoutScrollableClip
 * @tc.desc: Crop a partially visible focus frame in the same coordinate system as its scrollable ancestor.
 * @tc.type: FUNC
 */
HWTEST_F(AccessibilityFocusPaintNodeTestNg, PaintLayoutScrollableClip, TestSize.Level1)
{
    auto root = CreateFocusTestNode("root", RectF(100, 80, 600, 400));
    auto scroll = CreateFocusTestNode(V2::SCROLL_ETS_TAG, RectF(20, 30, 100, 80));
    scroll->MountToParent(root);
    auto focus = CreateFocusTestNode("focus", RectF(60, 50, 80, 60));
    focus->MountToParent(scroll);
    auto paint = CreateFocusTestPaint(focus, root);
    EXPECT_EQ(paint->GetGeometryNode()->GetFrameSize(), SizeF(40, 30));
    ExpectPaintCorners(paint, Matrix4::CreateTranslate(100, 80, 0),
        { Point(180, 160), Point(220, 160), Point(220, 190), Point(180, 190) });
}

/**
 * @tc.name: PaintLayoutQuarterTurnClip
 * @tc.desc: Clip a focus rectangle rotated by 90 degrees without losing its local orientation.
 * @tc.type: FUNC
 */
HWTEST_F(AccessibilityFocusPaintNodeTestNg, PaintLayoutQuarterTurnClip, TestSize.Level1)
{
    auto root = CreateFocusTestNode("root", RectF(100, 80, 600, 400));
    auto scroll = CreateFocusTestNode(V2::SCROLL_ETS_TAG, RectF(20, 30, 100, 80));
    scroll->MountToParent(root);
    auto focusMatrix = Matrix4::CreateTranslate(100, 80, 0) * Matrix4::CreateRotate(90, 0, 0, 1) *
        Matrix4::CreateTranslate(-100, -80, 0);
    auto focus = CreateFocusTestNode("focus", RectF(60, 50, 80, 60), focusMatrix);
    focus->MountToParent(scroll);
    auto paint = CreateFocusTestPaint(focus, root);
    EXPECT_EQ(paint->GetGeometryNode()->GetFrameSize(), SizeF(40, 30));
    ExpectPaintCorners(paint, Matrix4::CreateTranslate(100, 80, 0),
        { Point(220, 150), Point(220, 190), Point(190, 190), Point(190, 150) });
}

/**
 * @tc.name: PaintLayoutCollapsedAndRecovery
 * @tc.desc: Clear zero or near-zero scale geometry, then repaint when the focus becomes visible again.
 * @tc.type: FUNC
 */
HWTEST_F(AccessibilityFocusPaintNodeTestNg, PaintLayoutCollapsedAndRecovery, TestSize.Level1)
{
    auto root = CreateFocusTestNode("root", RectF(100, 80, 600, 400));
    auto focus = CreateFocusTestNode("focus", RectF(30, 40, 100, 60));
    focus->MountToParent(root);
    auto paint = CreateFocusTestPaint(focus, root);
    auto focusContext = AceType::DynamicCast<FocusPaintRenderContext>(focus->GetRenderContext());
    constexpr double nearZeroScale = std::numeric_limits<double>::epsilon();
    constexpr double subnormalScale = std::numeric_limits<double>::denorm_min();
    const Matrix4 transforms[] = { Matrix4::CreateScale(0, 2, 1), Matrix4::CreateScale(2, 0, 1),
        Matrix4::CreateScale(nearZeroScale, 2, 1), Matrix4::CreateScale(2, -nearZeroScale, 1),
        Matrix4::CreateScale(subnormalScale, 2, 1), Matrix4::CreateScale(2, -subnormalScale, 1) };
    for (const auto& transform : transforms) {
        focusContext->transform = transform;
        paint->GetPattern<AccessibilityFocusPaintNodePattern>()->UpdateRenderWithFocusNode();
        EXPECT_EQ(paint->GetGeometryNode()->GetFrameSize(), SizeF());
        EXPECT_TRUE(paint->GetRenderContext()->GetTransformMatrixValue(Matrix4::CreateIdentity()).IsIdentityMatrix());

        focusContext->transform = Matrix4::CreateIdentity();
        paint->GetPattern<AccessibilityFocusPaintNodePattern>()->UpdateRenderWithFocusNode();
        EXPECT_EQ(paint->GetGeometryNode()->GetFrameSize(), SizeF(100, 60));
        ExpectPaintCorners(paint, Matrix4::CreateTranslate(100, 80, 0),
            { Point(130, 120), Point(230, 120), Point(230, 180), Point(130, 180) });
    }
}

/**
 * @tc.name: PaintLayoutOutsideRoot
 * @tc.desc: Hide an offscreen focus frame and recover on movement back inside the root.
 * @tc.type: FUNC
 */
HWTEST_F(AccessibilityFocusPaintNodeTestNg, PaintLayoutOutsideRoot, TestSize.Level1)
{
    auto root = CreateFocusTestNode("root", RectF(100, 80, 600, 400));
    auto focus = CreateFocusTestNode("focus", RectF(700, 40, 100, 60));
    focus->MountToParent(root);
    auto paint = CreateFocusTestPaint(focus, root);
    EXPECT_EQ(paint->GetGeometryNode()->GetFrameSize(), SizeF());
    auto context = AceType::DynamicCast<FocusPaintRenderContext>(focus->GetRenderContext());
    context->rect.SetOffset(OffsetF(30, 40));
    paint->GetPattern<AccessibilityFocusPaintNodePattern>()->UpdateRenderWithFocusNode();
    ExpectPaintCorners(paint, Matrix4::CreateTranslate(100, 80, 0),
        { Point(130, 120), Point(230, 120), Point(230, 180), Point(130, 180) });
}

/**
 * @tc.name: PaintLayoutFocusIsRoot
 * @tc.desc: Focusing root itself must not copy root's offset or transforms into its paint child.
 * @tc.type: FUNC
 */
HWTEST_F(AccessibilityFocusPaintNodeTestNg, PaintLayoutFocusIsRoot, TestSize.Level1)
{
    auto root = CreateFocusTestNode("root", RectF(100, 80, 600, 400), Matrix4::CreateScale(2, 3, 1));
    auto paint = CreateFocusTestPaint(root, root);
    EXPECT_EQ(paint->GetGeometryNode()->GetFrameSize(), SizeF(600, 400));
    EXPECT_TRUE(paint->GetRenderContext()->GetTransformMatrixValue(Matrix4::CreateIdentity()).IsIdentityMatrix());
}
/**
 * @tc.name: PaintLayoutScaleKeepsStrokeWidth
 * @tc.desc: Bake nonuniform scale into geometry so the render matrix does not scale the focus stroke.
 * @tc.type: FUNC
 */
HWTEST_F(AccessibilityFocusPaintNodeTestNg, PaintLayoutScaleKeepsStrokeWidth, TestSize.Level1)
{
    auto root = CreateFocusTestNode("root", RectF(100, 80, 600, 400));
    auto focusMatrix = Matrix4::CreateTranslate(30, 40, 0) * Matrix4::CreateScale(2, 3, 1) *
        Matrix4::CreateTranslate(-30, -40, 0);
    auto focus = CreateFocusTestNode("focus", RectF(30, 40, 100, 60), focusMatrix);
    focus->MountToParent(root);
    auto paint = CreateFocusTestPaint(focus, root);
    EXPECT_EQ(paint->GetGeometryNode()->GetFrameSize(), SizeF(200, 180));
    auto transform = paint->GetRenderContext()->GetTransformMatrixValue(Matrix4::CreateIdentity());
    EXPECT_TRUE(transform.IsIdentityMatrix());
    ExpectPaintCorners(paint, Matrix4::CreateTranslate(100, 80, 0),
        { Point(130, 120), Point(330, 120), Point(330, 300), Point(130, 300) });
}

/**
 * @tc.name: PaintLayoutResponseRegionAndReset
 * @tc.desc: Preserve local response-region axes for a quarter turn and clear old rotation on subsequent updates.
 * @tc.type: FUNC
 */
HWTEST_F(AccessibilityFocusPaintNodeTestNg, PaintLayoutResponseRegionAndReset, TestSize.Level1)
{
    auto root = CreateFocusTestNode("root", RectF(100, 80, 600, 400));
    auto focusMatrix = Matrix4::CreateTranslate(80, 70, 0) * Matrix4::CreateRotate(90, 0, 0, 1) *
        Matrix4::CreateTranslate(-80, -70, 0);
    auto focus = CreateFocusTestNode("focus", RectF(30, 40, 100, 60), focusMatrix);
    focus->MountToParent(root);
    auto paint = CreateFocusTestPaint(focus, root);
    auto offset = paint->GetGeometryNode()->GetFrameOffset();
    auto transform = Matrix4::CreateTranslate(100 + offset.GetX(), 80 + offset.GetY(), 0) *
        paint->GetRenderContext()->GetTransformMatrixValue(Matrix4::CreateIdentity());
    // Response regions may extend beyond the node bounds and are expressed in the node's local axes.
    auto responseStart = transform * Point(-10, -20);
    auto responseEnd = transform * Point(120, 80);
    EXPECT_NEAR(responseStart.GetX(), 230, PAINT_CORNER_TOLERANCE);
    EXPECT_NEAR(responseStart.GetY(), 90, PAINT_CORNER_TOLERANCE);
    EXPECT_NEAR(responseEnd.GetX(), 130, PAINT_CORNER_TOLERANCE);
    EXPECT_NEAR(responseEnd.GetY(), 220, PAINT_CORNER_TOLERANCE);

    auto context = AceType::DynamicCast<FocusPaintRenderContext>(focus->GetRenderContext());
    context->transform = Matrix4::CreateIdentity();
    paint->GetPattern<AccessibilityFocusPaintNodePattern>()->UpdateRenderWithFocusNode();
    EXPECT_TRUE(paint->GetRenderContext()->GetTransformMatrixValue(Matrix4::CreateIdentity()).IsIdentityMatrix());
    EXPECT_EQ(paint->GetGeometryNode()->GetFrameOffset(), OffsetF(30, 40));
    ExpectPaintCorners(paint, Matrix4::CreateTranslate(100, 80, 0),
        { Point(130, 120), Point(230, 120), Point(230, 180), Point(130, 180) });
}
/**
 * @tc.name: PaintLayoutResponseRegionScaleMapping
 * @tc.desc: Map a focus-local response region through the scale baked into the paint frame.
 * @tc.type: FUNC
 */
HWTEST_F(AccessibilityFocusPaintNodeTestNg, PaintLayoutResponseRegionScaleMapping, TestSize.Level1)
{
    auto root = CreateFocusTestNode("root", RectF(100, 80, 2000, 2000));
    auto focusMatrix = Matrix4::CreateTranslate(30, 40, 0) * Matrix4::CreateScale(2, 3, 1) *
        Matrix4::CreateTranslate(-30, -40, 0);
    auto focus = CreateFocusTestNode("focus", RectF(30, 40, 100, 60), focusMatrix);
    focus->MountToParent(root);
    auto paint = CreateFocusTestPaint(focus, root);
    auto pattern = paint->GetPattern<AccessibilityFocusPaintNodePattern>();
    // The (2, 3) scale is baked into the frame size, so the unscaled focus-local response
    // region (10, 5, 120, 70) must be reported to the paint node as (20, 15, 240, 210).
    auto mapped = pattern->MapFocusRectToPaintLocal(RectT<int32_t>(10, 5, 120, 70));
    EXPECT_EQ(mapped, RectT<int32_t>(20, 15, 240, 210));

    // Cross-check: the mapped rect must cover the same root area as the focus-local rect.
    auto offset = paint->GetGeometryNode()->GetFrameOffset();
    auto paintTransform = Matrix4::CreateTranslate(100 + offset.GetX(), 80 + offset.GetY(), 0) *
        paint->GetRenderContext()->GetTransformMatrixValue(Matrix4::CreateIdentity());
    auto focusTransform = Matrix4::CreateTranslate(100, 80, 0) * focusMatrix *
        Matrix4::CreateTranslate(30, 40, 0);
    auto mappedTopLeft = paintTransform * Point(mapped.Left(), mapped.Top());
    auto focusTopLeft = focusTransform * Point(10, 5);
    EXPECT_NEAR(mappedTopLeft.GetX(), focusTopLeft.GetX(), PAINT_CORNER_TOLERANCE);
    EXPECT_NEAR(mappedTopLeft.GetY(), focusTopLeft.GetY(), PAINT_CORNER_TOLERANCE);
    auto mappedBottomRight = paintTransform * Point(mapped.Right(), mapped.Bottom());
    auto focusBottomRight = focusTransform * Point(130, 75);
    EXPECT_NEAR(mappedBottomRight.GetX(), focusBottomRight.GetX(), PAINT_CORNER_TOLERANCE);
    EXPECT_NEAR(mappedBottomRight.GetY(), focusBottomRight.GetY(), PAINT_CORNER_TOLERANCE);

    // Dropping the scale must restore the identity mapping.
    auto context = AceType::DynamicCast<FocusPaintRenderContext>(focus->GetRenderContext());
    context->transform = Matrix4::CreateIdentity();
    pattern->UpdateRenderWithFocusNode();
    EXPECT_EQ(pattern->MapFocusRectToPaintLocal(RectT<int32_t>(10, 5, 120, 70)),
        RectT<int32_t>(10, 5, 120, 70));
}

/**
 * @tc.name: PaintLayoutResponseRegionClipAnchor
 * @tc.desc: Re-anchor a response region when the focus frame is clipped by the root edge.
 * @tc.type: FUNC
 */
HWTEST_F(AccessibilityFocusPaintNodeTestNg, PaintLayoutResponseRegionClipAnchor, TestSize.Level1)
{
    auto root = CreateFocusTestNode("root", RectF(100, 80, 600, 400));
    auto focus = CreateFocusTestNode("focus", RectF(-30, 40, 100, 60));
    focus->MountToParent(root);
    auto paint = CreateFocusTestPaint(focus, root);
    EXPECT_EQ(paint->GetGeometryNode()->GetFrameOffset(), OffsetF(0, 40));
    EXPECT_EQ(paint->GetGeometryNode()->GetFrameSize(), SizeF(70, 60));
    auto pattern = paint->GetPattern<AccessibilityFocusPaintNodePattern>();
    // Only 70 px of the focus width are visible, so the paint frame is anchored 30 px right of
    // the focus frame: the response region offset must shift by the clipped amount.
    auto mapped = pattern->MapFocusRectToPaintLocal(RectT<int32_t>(10, 5, 120, 70));
    EXPECT_EQ(mapped, RectT<int32_t>(-20, 5, 120, 70));

    // Cross-check: the mapped top-left must land where the focus-local (10, 5) lands in the
    // root, i.e. root offset (100, 80) + focus offset (-30, 40) + (10, 5).
    auto offset = paint->GetGeometryNode()->GetFrameOffset();
    auto paintTransform = Matrix4::CreateTranslate(100 + offset.GetX(), 80 + offset.GetY(), 0) *
        paint->GetRenderContext()->GetTransformMatrixValue(Matrix4::CreateIdentity());
    auto mappedTopLeft = paintTransform * Point(mapped.Left(), mapped.Top());
    auto focusTopLeft = Matrix4::CreateTranslate(70, 120, 0) * Point(10, 5);
    EXPECT_NEAR(mappedTopLeft.GetX(), focusTopLeft.GetX(), PAINT_CORNER_TOLERANCE);
    EXPECT_NEAR(mappedTopLeft.GetY(), focusTopLeft.GetY(), PAINT_CORNER_TOLERANCE);
}

/**
 * @tc.name: PaintLayoutResponseRegionMirrorKeepsScalePositive
 * @tc.desc: A mirrored ancestor must not flip the response region through the mapping.
 * @tc.type: FUNC
 */
HWTEST_F(AccessibilityFocusPaintNodeTestNg, PaintLayoutResponseRegionMirrorKeepsScalePositive, TestSize.Level1)
{
    auto root = CreateFocusTestNode("root", RectF(100, 80, 2000, 2000));
    auto parentMatrix = Matrix4::CreateTranslate(800, 800, 0) * Matrix4::CreateScale(-1, 1, 1) *
        Matrix4::CreateTranslate(-800, -800, 0);
    auto parent = CreateFocusTestNode("parent", RectF(800, 800, 500, 500), parentMatrix);
    parent->MountToParent(root);
    auto focus = CreateFocusTestNode("focus", RectF(30, 40, 100, 60));
    focus->MountToParent(parent);
    auto paint = CreateFocusTestPaint(focus, root);
    auto pattern = paint->GetPattern<AccessibilityFocusPaintNodePattern>();
    // Reflection lives in the render matrix; the baked scale stays positive, so the mapping
    // itself must remain the identity instead of flipping the rect.
    auto mapped = pattern->MapFocusRectToPaintLocal(RectT<int32_t>(10, 5, 120, 70));
    EXPECT_EQ(mapped, RectT<int32_t>(10, 5, 120, 70));

    // Cross-check: the mapped top-left lands where the focus-local rect lands after the
    // mirrored parent transform. The parent operator's conjugation cancels with its offset
    // translation, so the full chain is root + parentMatrix + parent offset + focus offset.
    auto offset = paint->GetGeometryNode()->GetFrameOffset();
    auto paintTransform = Matrix4::CreateTranslate(100 + offset.GetX(), 80 + offset.GetY(), 0) *
        paint->GetRenderContext()->GetTransformMatrixValue(Matrix4::CreateIdentity());
    auto focusTransform = Matrix4::CreateTranslate(100, 80, 0) * parentMatrix *
        Matrix4::CreateTranslate(800, 800, 0) * Matrix4::CreateTranslate(30, 40, 0);
    auto mappedTopLeft = paintTransform * Point(mapped.Left(), mapped.Top());
    auto focusTopLeft = focusTransform * Point(10, 5);
    EXPECT_NEAR(mappedTopLeft.GetX(), focusTopLeft.GetX(), PAINT_CORNER_TOLERANCE);
    EXPECT_NEAR(mappedTopLeft.GetY(), focusTopLeft.GetY(), PAINT_CORNER_TOLERANCE);
}
/**
 * @tc.name: PaintLayoutOrdinaryWindow
 * @tc.desc: Preserve ordinary window geometry, opacity and the focus node's own layout.
 * @tc.type: FUNC
 */
HWTEST_F(AccessibilityFocusPaintNodeTestNg, PaintLayoutOrdinaryWindow, TestSize.Level1)
{
    constexpr double focusOpacity = 0.5;
    auto root = CreateFocusTestNode("root", RectF(0, 0, 600, 400));
    auto focus = CreateFocusTestNode("focus", RectF(30, 40, 100, 60));
    focus->GetRenderContext()->UpdateOpacity(focusOpacity);
    focus->MountToParent(root);
    auto paint = CreateFocusTestPaint(focus, root);
    EXPECT_EQ(paint->GetGeometryNode()->GetFrameOffset(), OffsetF(30, 40));
    EXPECT_EQ(paint->GetGeometryNode()->GetFrameSize(), SizeF(100, 60));
    EXPECT_TRUE(paint->GetRenderContext()->GetTransformMatrixValue(Matrix4::CreateIdentity()).IsIdentityMatrix());
    EXPECT_NEAR(paint->GetRenderContext()->GetOpacityValue(), focusOpacity, PAINT_CORNER_TOLERANCE);
    EXPECT_EQ(focus->GetGeometryNode()->GetFrameOffset(), OffsetF(30, 40));
    EXPECT_EQ(focus->GetGeometryNode()->GetFrameSize(), SizeF(100, 60));
}

/**
 * @tc.name: PaintLayoutCollapsedRoot
 * @tc.desc: Root's zero scale is inherited without attempting to invert a singular matrix.
 * @tc.type: FUNC
 */
HWTEST_F(AccessibilityFocusPaintNodeTestNg, PaintLayoutCollapsedRoot, TestSize.Level1)
{
    auto root = CreateFocusTestNode("root", RectF(100, 80, 600, 400), Matrix4::CreateScale(0, 2, 1));
    auto focus = CreateFocusTestNode("focus", RectF(30, 40, 100, 60));
    focus->MountToParent(root);
    auto paint = CreateFocusTestPaint(focus, root);
    EXPECT_EQ(paint->GetGeometryNode()->GetFrameOffset(), OffsetF(30, 40));
    EXPECT_EQ(paint->GetGeometryNode()->GetFrameSize(), SizeF(100, 60));
    EXPECT_TRUE(paint->GetRenderContext()->GetTransformMatrixValue(Matrix4::CreateIdentity()).IsIdentityMatrix());
}
} // namespace OHOS::Ace::NG
