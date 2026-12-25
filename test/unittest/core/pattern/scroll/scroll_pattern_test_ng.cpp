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
#include "scroll_test_ng.h"

#include "core/components_ng/pattern/scrollable/scrollable_utils.h"
#include "test/mock/frameworks/core/components_ng/render/mock_render_context.h"

namespace OHOS::Ace::NG {

namespace {
class ScrollToPatternProbe : public ScrollPattern {
public:
    bool UpdateCurrentOffset(float offset, int32_t source) override
    {
        updateOffset_ = offset;
        updateSource_ = source;
        return true;
    }

    float updateOffset_ = 0.0f;
    int32_t updateSource_ = -1;
};
} // namespace

void ScrollPatternTestNg::SetUp() {}

void ScrollPatternTestNg::TearDown() {}

/**
 * @tc.name: ScrollPatternTestNg001
 * @tc.desc: Test OnDirtyLayoutWrapperSwap
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, ScrollPatternTestNg001, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    DirtySwapConfig dirtySwapConfig;
    dirtySwapConfig.skipLayout = false;
    dirtySwapConfig.skipMeasure = false;
    auto frameNode =
        FrameNode::CreateFrameNode(V2::NAVIGATION_CONTENT_ETS_TAG, 1, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(frameNode, nullptr);
    auto layoutWrapper = frameNode->CreateLayoutWrapper(true, true);
    ASSERT_NE(layoutWrapper, nullptr);
    auto result = scrollPattern->OnDirtyLayoutWrapperSwap(layoutWrapper, dirtySwapConfig);
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: ScrollPatternTestNg002
 * @tc.desc: Test OnDirtyLayoutWrapperSwap
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, ScrollPatternTestNg002, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    DirtySwapConfig dirtySwapConfig;
    dirtySwapConfig.skipLayout = false;
    dirtySwapConfig.skipMeasure = true;
    auto frameNode =
        FrameNode::CreateFrameNode(V2::NAVIGATION_CONTENT_ETS_TAG, 1, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(frameNode, nullptr);
    auto layoutWrapper = frameNode->CreateLayoutWrapper(true, true);
    ASSERT_NE(layoutWrapper, nullptr);
    auto result = scrollPattern->OnDirtyLayoutWrapperSwap(layoutWrapper, dirtySwapConfig);
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: ScrollPatternTestNg003
 * @tc.desc: Test OnDirtyLayoutWrapperSwap
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, ScrollPatternTestNg003, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    DirtySwapConfig dirtySwapConfig;
    dirtySwapConfig.skipLayout = true;
    dirtySwapConfig.skipMeasure = false;
    auto frameNode =
        FrameNode::CreateFrameNode(V2::NAVIGATION_CONTENT_ETS_TAG, 1, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(frameNode, nullptr);
    auto layoutWrapper = frameNode->CreateLayoutWrapper(true, true);
    ASSERT_NE(layoutWrapper, nullptr);
    auto result = scrollPattern->OnDirtyLayoutWrapperSwap(layoutWrapper, dirtySwapConfig);
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: ScrollPatternTestNg004
 * @tc.desc: Test OnDirtyLayoutWrapperSwap
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, ScrollPatternTestNg004, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    DirtySwapConfig dirtySwapConfig;
    dirtySwapConfig.skipLayout = true;
    dirtySwapConfig.skipMeasure = true;
    auto frameNode =
        FrameNode::CreateFrameNode(V2::NAVIGATION_CONTENT_ETS_TAG, 1, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(frameNode, nullptr);
    auto layoutWrapper = frameNode->CreateLayoutWrapper(true, true);
    ASSERT_NE(layoutWrapper, nullptr);
    auto result = scrollPattern->OnDirtyLayoutWrapperSwap(layoutWrapper, dirtySwapConfig);
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: ScrollPatternTestNg005
 * @tc.desc: Test OnDirtyLayoutWrapperSwap
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, ScrollPatternTestNg005, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::SCROLL_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    auto layoutWrapper = frameNode->CreateLayoutWrapper(true, true);
    ASSERT_NE(layoutWrapper, nullptr);
    scrollPattern->AddScrollEvent();
    auto scrollable = scrollPattern->GetScrollable();
    ASSERT_NE(scrollable, nullptr);
    scrollable->dragUpdateDelta_ = 10.0;
    DirtySwapConfig dirtySwapConfig;
    dirtySwapConfig.skipLayout = false;
    dirtySwapConfig.skipMeasure = false;
    auto result = scrollPattern->OnDirtyLayoutWrapperSwap(layoutWrapper, dirtySwapConfig);
    EXPECT_EQ(result, false);
    EXPECT_FALSE(scrollable->dragUpdateDelta_.has_value());
    auto paintProperty = scrollPattern->GetPaintProperty<ScrollablePaintProperty>();
    EXPECT_NE(paintProperty, nullptr);
    paintProperty->UpdateFadingEdge(true);
    result = scrollPattern->OnDirtyLayoutWrapperSwap(layoutWrapper, dirtySwapConfig);
    EXPECT_EQ(result, true);
    paintProperty->ResetFadingEdge();
    dirtySwapConfig.frameSizeChange = true;
    result = scrollPattern->OnDirtyLayoutWrapperSwap(layoutWrapper, dirtySwapConfig);
    EXPECT_EQ(result, false);
    dirtySwapConfig.contentSizeChange = true;
    paintProperty->UpdateContentClip(ContentClip(ContentClipMode::DEFAULT, nullptr));
    result = scrollPattern->OnDirtyLayoutWrapperSwap(layoutWrapper, dirtySwapConfig);
    EXPECT_EQ(result, true);
    dirtySwapConfig.frameSizeChange = false;
    paintProperty->ResetContentClip();
    result = scrollPattern->OnDirtyLayoutWrapperSwap(layoutWrapper, dirtySwapConfig);
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: OnModifyDone001
 * @tc.desc: Test OnDirtyLayoutWrapperSwap 1,1
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, OnModifyDone001, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = AceType::MakeRefPtr<FrameNode>(V2::GAUGE_ETS_TAG, -1, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    scrollPattern->AttachToFrameNode(frameNode);
    auto host = scrollPattern->GetHost();
    ASSERT_NE(host, nullptr);
    auto overlayNode_ = host->GetOverlayNode();
    ASSERT_EQ(overlayNode_, nullptr);
    auto paintProperty = host->GetPaintProperty<ScrollablePaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateFadingEdge(scrollPattern->CreateNodePaintMethod());
    scrollPattern->OnModifyDone();
    EXPECT_NE(host->overlayNode_, nullptr);
}

/**
 * @tc.name: OnModifyDone001
 * @tc.desc: Test GetChildrenExpandedSize
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetChildrenExpandedSize001, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    scrollPattern->axis_ = Axis::VERTICAL;
    scrollPattern->viewPort_.AddWidth(10.0f);
    auto result = scrollPattern->GetChildrenExpandedSize();
    SizeF sizeF;
    EXPECT_NE(sizeF.Width(), result.Width());
}

/**
 * @tc.name: OnModifyDone002
 * @tc.desc: Test GetChildrenExpandedSize
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetChildrenExpandedSize002, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    scrollPattern->axis_ = Axis::VERTICAL;
    scrollPattern->viewPort_.AddWidth(10.0f);
    auto result = scrollPattern->GetChildrenExpandedSize();
    SizeF sizeF;
    EXPECT_NE(sizeF.Width(), result.Width());
}

/**
 * @tc.name: OnModifyDone003
 * @tc.desc: Test GetChildrenExpandedSize
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetChildrenExpandedSize003, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    scrollPattern->axis_ = Axis::NONE;
    auto result = scrollPattern->GetChildrenExpandedSize();
    SizeF sizeF;
    EXPECT_EQ(sizeF.Width(), result.Width());
}

/**
 * @tc.name: StartSnapAnimation001
 * @tc.desc: Test OnDirtyLayoutWrapperSwap
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, StartSnapAnimation001, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    SnapAnimationOptions options;
    options.fromScrollBar = true;
    auto scrollBar = scrollPattern->GetScrollBar();
    scrollBar = nullptr;
    auto result = scrollPattern->StartSnapAnimation(options);
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: StartSnapAnimation002
 * @tc.desc: Test OnDirtyLayoutWrapperSwap
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, StartSnapAnimation002, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto scrollBar_ = AceType::MakeRefPtr<ScrollBar>(DisplayMode::OFF, ShapeMode::DEFAULT);
    ASSERT_NE(scrollBar_, nullptr);
    SnapAnimationOptions options;
    options.fromScrollBar = true;
    scrollPattern->scrollBar_ = scrollBar_;
    auto scrollBar = scrollPattern->GetScrollBar();
    ASSERT_NE(scrollBar, nullptr);
    auto driving = scrollBar->IsDriving();
    driving = true;
    auto result = scrollPattern->StartSnapAnimation(options);
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: StartSnapAnimation003
 * @tc.desc: Test OnDirtyLayoutWrapperSwap
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, StartSnapAnimation003, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto scrollBar_ = AceType::MakeRefPtr<ScrollBar>(DisplayMode::OFF, ShapeMode::DEFAULT);
    ASSERT_NE(scrollBar_, nullptr);
    SnapAnimationOptions options;
    options.fromScrollBar = true;
    scrollPattern->scrollBar_ = scrollBar_;
    auto scrollBar = scrollPattern->GetScrollBar();
    ASSERT_NE(scrollBar, nullptr);
    auto driving = scrollBar->IsDriving();
    driving = false;
    auto result = scrollPattern->StartSnapAnimation(options);
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: StartSnapAnimation004
 * @tc.desc: Test OnDirtyLayoutWrapperSwap
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, StartSnapAnimation004, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    SnapAnimationOptions options;
    options.fromScrollBar = false;
    auto scrollBar = scrollPattern->GetScrollBar();
    scrollBar = nullptr;
    auto result = scrollPattern->StartSnapAnimation(options);
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: StartSnapAnimation005
 * @tc.desc: Test OnDirtyLayoutWrapperSwap
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, StartSnapAnimation005, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto scrollBar_ = AceType::MakeRefPtr<ScrollBar>(DisplayMode::OFF, ShapeMode::DEFAULT);
    ASSERT_NE(scrollBar_, nullptr);
    SnapAnimationOptions options;
    options.fromScrollBar = false;
    scrollPattern->scrollBar_ = scrollBar_;
    auto scrollBar = scrollPattern->GetScrollBar();
    ASSERT_NE(scrollBar, nullptr);
    auto driving = scrollBar->IsDriving();
    driving = true;
    auto result = scrollPattern->StartSnapAnimation(options);
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: StartSnapAnimation006
 * @tc.desc: Test OnDirtyLayoutWrapperSwap
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, StartSnapAnimation006, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto scrollBar_ = AceType::MakeRefPtr<ScrollBar>(DisplayMode::OFF, ShapeMode::DEFAULT);
    ASSERT_NE(scrollBar_, nullptr);
    SnapAnimationOptions options;
    options.fromScrollBar = false;
    scrollPattern->scrollBar_ = scrollBar_;
    auto scrollBar = scrollPattern->GetScrollBar();
    ASSERT_NE(scrollBar, nullptr);
    auto driving = scrollBar->IsDriving();
    driving = false;
    auto result = scrollPattern->StartSnapAnimation(options);
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: StartSnapAnimation007
 * @tc.desc: Test OnDirtyLayoutWrapperSwap
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, StartSnapAnimation007, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    SnapAnimationOptions options;
    options.fromScrollBar = true;
    auto scrollBarProxy = scrollPattern->GetScrollBarProxy();
    scrollBarProxy = nullptr;
    auto result = scrollPattern->StartSnapAnimation(options);
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: StartSnapAnimation008
 * @tc.desc: Test OnDirtyLayoutWrapperSwap
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, StartSnapAnimation008, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto scrollBarProxy_ = AceType::MakeRefPtr<NG::ScrollBarProxy>();
    ASSERT_NE(scrollBarProxy_, nullptr);
    scrollPattern->SetScrollBarProxy(scrollBarProxy_);
    SnapAnimationOptions options;
    options.fromScrollBar = true;
    auto scrollBarProxy = scrollPattern->GetScrollBarProxy();
    ASSERT_NE(scrollBarProxy, nullptr);
    auto driving = scrollBarProxy->IsScrollSnapTrigger();
    driving = true;
    auto result = scrollPattern->StartSnapAnimation(options);
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: StartSnapAnimation009
 * @tc.desc: Test OnDirtyLayoutWrapperSwap
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, StartSnapAnimation009, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto scrollBarProxy_ = AceType::MakeRefPtr<NG::ScrollBarProxy>();
    ASSERT_NE(scrollBarProxy_, nullptr);
    scrollPattern->SetScrollBarProxy(scrollBarProxy_);
    SnapAnimationOptions options;
    options.fromScrollBar = true;
    auto scrollBarProxy = scrollPattern->GetScrollBarProxy();
    ASSERT_NE(scrollBarProxy, nullptr);
    auto driving = scrollBarProxy->IsScrollSnapTrigger();
    driving = false;
    auto result = scrollPattern->StartSnapAnimation(options);
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: StartSnapAnimation010
 * @tc.desc: Test OnDirtyLayoutWrapperSwap
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, StartSnapAnimation010, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    SnapAnimationOptions options;
    options.fromScrollBar = false;
    auto scrollBarProxy = scrollPattern->GetScrollBarProxy();
    scrollBarProxy = nullptr;
    auto result = scrollPattern->StartSnapAnimation(options);
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: StartSnapAnimation011
 * @tc.desc: Test OnDirtyLayoutWrapperSwap
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, StartSnapAnimation011, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto scrollBarProxy_ = AceType::MakeRefPtr<NG::ScrollBarProxy>();
    ASSERT_NE(scrollBarProxy_, nullptr);
    scrollPattern->SetScrollBarProxy(scrollBarProxy_);
    SnapAnimationOptions options;
    options.fromScrollBar = false;
    auto scrollBarProxy = scrollPattern->GetScrollBarProxy();
    ASSERT_NE(scrollBarProxy, nullptr);
    auto driving = scrollBarProxy->IsScrollSnapTrigger();
    driving = true;
    auto result = scrollPattern->StartSnapAnimation(options);
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: StartSnapAnimation012
 * @tc.desc: Test OnDirtyLayoutWrapperSwap
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, StartSnapAnimation012, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto scrollBarProxy_ = AceType::MakeRefPtr<NG::ScrollBarProxy>();
    ASSERT_NE(scrollBarProxy_, nullptr);
    scrollPattern->SetScrollBarProxy(scrollBarProxy_);
    SnapAnimationOptions options;
    options.fromScrollBar = false;
    auto scrollBarProxy = scrollPattern->GetScrollBarProxy();
    ASSERT_NE(scrollBarProxy, nullptr);
    auto driving = scrollBarProxy->IsScrollSnapTrigger();
    driving = false;
    auto result = scrollPattern->StartSnapAnimation(options);
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: NeedScrollSnapToSide001
 * @tc.desc: Test NeedScrollSnapToSide
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, NeedScrollSnapToSide001, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    layoutProperty->UpdateScrollSnapAlign(ScrollSnapAlign::START);
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    Dimension dimension(2.F);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 1.0f, 9.0f, 4.0f };
    scrollPattern->currentOffset_ = 2.0f;
    scrollPattern->enableSnapToSide_ = { false, true };
    auto result = scrollPattern->NeedScrollSnapToSide(-2.0f);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: NeedScrollSnapToSide002
 * @tc.desc: Test NeedScrollSnapToSide
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, NeedScrollSnapToSide002, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    layoutProperty->UpdateScrollSnapAlign(ScrollSnapAlign::START);
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    Dimension dimension(2.F);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 1.0f, 9.0f, 4.0f };
    scrollPattern->currentOffset_ = 2.0f;
    scrollPattern->enableSnapToSide_ = { true, true };
    auto result = scrollPattern->NeedScrollSnapToSide(-2.0f);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: NeedScrollSnapToSide003
 * @tc.desc: Test NeedScrollSnapToSide
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, NeedScrollSnapToSide003, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    layoutProperty->UpdateScrollSnapAlign(ScrollSnapAlign::START);
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    Dimension dimension(2.F);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 1.0f, 9.0f, 4.0f };
    scrollPattern->currentOffset_ = 2.0f;
    scrollPattern->enableSnapToSide_ = { false, true };
    auto result = scrollPattern->NeedScrollSnapToSide(2.0f);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: NeedScrollSnapToSide004
 * @tc.desc: Test NeedScrollSnapToSide
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, NeedScrollSnapToSide004, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    layoutProperty->UpdateScrollSnapAlign(ScrollSnapAlign::START);
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    Dimension dimension(2.F);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 5.0f, 9.0f, 4.0f };
    scrollPattern->currentOffset_ = 2.0f;
    scrollPattern->enableSnapToSide_ = { false, true };
    auto result = scrollPattern->NeedScrollSnapToSide(2.0f);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: NeedScrollSnapToSide005
 * @tc.desc: Test NeedScrollSnapToSide
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, NeedScrollSnapToSide005, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    layoutProperty->UpdateScrollSnapAlign(ScrollSnapAlign::START);
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    Dimension dimension(2.F);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 3.0f, 9.0f, 4.0f };
    scrollPattern->currentOffset_ = 2.0f;
    scrollPattern->enableSnapToSide_ = { false, true };
    auto result = scrollPattern->NeedScrollSnapToSide(2.0f);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: NeedScrollSnapToSide006
 * @tc.desc: Test NeedScrollSnapToSide
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, NeedScrollSnapToSide006, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    layoutProperty->UpdateScrollSnapAlign(ScrollSnapAlign::START);
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    Dimension dimension(2.F);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 3.0f, 3.0f, 4.0f };
    scrollPattern->currentOffset_ = 2.0f;
    scrollPattern->enableSnapToSide_ = { true, false };
    auto result = scrollPattern->NeedScrollSnapToSide(2.0f);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: NeedScrollSnapToSide007
 * @tc.desc: Test NeedScrollSnapToSide
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, NeedScrollSnapToSide007, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    layoutProperty->UpdateScrollSnapAlign(ScrollSnapAlign::START);
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    Dimension dimension(2.F);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 5.0f, 5.0f, 4.0f };
    scrollPattern->currentOffset_ = 2.0f;
    scrollPattern->enableSnapToSide_ = { true, false };
    auto result = scrollPattern->NeedScrollSnapToSide(2.0f);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: NeedScrollSnapToSide008
 * @tc.desc: Test NeedScrollSnapToSide
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, NeedScrollSnapToSide008, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    layoutProperty->UpdateScrollSnapAlign(ScrollSnapAlign::START);
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    Dimension dimension(2.F);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 1.0f, 1.0f, 4.0f };
    scrollPattern->currentOffset_ = 2.0f;
    scrollPattern->enableSnapToSide_ = { true, false };
    auto result = scrollPattern->NeedScrollSnapToSide(2.0f);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: NeedScrollSnapToSide009
 * @tc.desc: Test NeedScrollSnapToSide
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, NeedScrollSnapToSide009, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    layoutProperty->UpdateScrollSnapAlign(ScrollSnapAlign::START);
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    Dimension dimension(2.F);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 1.0f, 1.0f, 4.0f };
    scrollPattern->currentOffset_ = 2.0f;
    scrollPattern->enableSnapToSide_ = { true, false };
    auto result = scrollPattern->NeedScrollSnapToSide(-2.0f);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: CaleSnapOffsetsByPaginations001
 * @tc.desc: Test CaleSnapOffsetsByPaginations
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, CaleSnapOffsetsByPaginations001, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    SizeF viewPort(2.0f, 4.0f);
    scrollPattern->viewPort_ = viewPort;
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    frameNode->layoutProperty_ = layoutProperty;
    SizeF viewPortExtent(4.0f, 8.0f);
    scrollPattern->viewPortExtent_ = viewPortExtent;
    scrollPattern->scrollableDistance_ = -2.0f;
    Dimension dimension(2.0f);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 3.0f, 4.0f, 5.0f };
    scrollPattern->CaleSnapOffsetsByPaginations(ScrollSnapAlign::START);
    EXPECT_EQ(*(scrollPattern->snapOffsets_.rbegin()), 2.0f);
}

/**
 * @tc.name: CaleSnapOffsetsByPaginations002
 * @tc.desc: Test CaleSnapOffsetsByPaginations
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, CaleSnapOffsetsByPaginations002, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    SizeF viewPort(2.0f, 4.0f);
    scrollPattern->viewPort_ = viewPort;
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    frameNode->layoutProperty_ = layoutProperty;
    SizeF viewPortExtent(4.0f, 8.0f);
    scrollPattern->viewPortExtent_ = viewPortExtent;
    scrollPattern->scrollableDistance_ = 4.0f;
    Dimension dimension(2.0f);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 3.0f, 4.0f, 5.0f };
    scrollPattern->CaleSnapOffsetsByPaginations(ScrollSnapAlign::CENTER);
    EXPECT_EQ(*(scrollPattern->snapOffsets_.rbegin()), -4.0f);
    EXPECT_EQ(*(scrollPattern->snapOffsets_.rbegin() + 1), -3.0f);
}

/**
 * @tc.name: CaleSnapOffsetsByPaginations003
 * @tc.desc: Test CaleSnapOffsetsByPaginations
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, CaleSnapOffsetsByPaginations003, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    SizeF viewPort(2.0f, 4.0f);
    scrollPattern->viewPort_ = viewPort;
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    frameNode->layoutProperty_ = layoutProperty;
    SizeF viewPortExtent(4.0f, 8.0f);
    scrollPattern->viewPortExtent_ = viewPortExtent;
    scrollPattern->scrollableDistance_ = -2.0f;
    Dimension dimension(2.0f);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 3.0f, 4.0f, 5.0f };
    scrollPattern->CaleSnapOffsetsByPaginations(ScrollSnapAlign::END);
    EXPECT_EQ(*(scrollPattern->snapOffsets_.rbegin()), 2.0f);
}

/**
 * @tc.name: CaleSnapOffsetsByPaginations004
 * @tc.desc: Test CaleSnapOffsetsByPaginations
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, CaleSnapOffsetsByPaginations004, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    SizeF viewPort(2.0f, 4.0f);
    scrollPattern->viewPort_ = viewPort;
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    frameNode->layoutProperty_ = layoutProperty;
    SizeF viewPortExtent(4.0f, 8.0f);
    scrollPattern->viewPortExtent_ = viewPortExtent;
    scrollPattern->scrollableDistance_ = -2.0f;
    Dimension dimension(2.0f);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 3.0f, 4.0f, 5.0f };
    scrollPattern->CaleSnapOffsetsByPaginations(ScrollSnapAlign::NONE);
    EXPECT_EQ(*(scrollPattern->snapOffsets_.rbegin()), 2.0f);
}

/**
 * @tc.name: GetScrollPagingStatusDumpInfo001
 * @tc.desc: Test GetScrollPagingStatusDumpInfo
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetScrollPagingStatusDumpInfo001, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    ScrollPagingStatus enablePagingStatus = ScrollPagingStatus::NONE;
    scrollPattern->SetEnablePaging(enablePagingStatus);
    auto json = JsonUtil::Create(true);
    scrollPattern->GetScrollPagingStatusDumpInfo(json);
    EXPECT_EQ(json->GetString("enablePaging"), "ScrollPagingStatus::NONE");
}

/**
 * @tc.name: GetScrollPagingStatusDumpInfo002
 * @tc.desc: Test GetScrollPagingStatusDumpInfo
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetScrollPagingStatusDumpInfo002, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    ScrollPagingStatus enablePagingStatus = ScrollPagingStatus::INVALID;
    scrollPattern->SetEnablePaging(enablePagingStatus);
    auto json = JsonUtil::Create(true);
    scrollPattern->GetScrollPagingStatusDumpInfo(json);
    EXPECT_EQ(json->GetString("enablePaging"), "ScrollPagingStatus::INVALID");
}

/**
 * @tc.name: GetScrollPagingStatusDumpInfo003
 * @tc.desc: Test GetScrollPagingStatusDumpInfo
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetScrollPagingStatusDumpInfo003, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    ScrollPagingStatus enablePagingStatus = ScrollPagingStatus::VALID;
    scrollPattern->SetEnablePaging(enablePagingStatus);
    auto json = JsonUtil::Create(true);
    scrollPattern->GetScrollPagingStatusDumpInfo(json);
    EXPECT_EQ(json->GetString("enablePaging"), "ScrollPagingStatus::VALID");
}

/**
 * @tc.name: GetScrollPagingStatusDumpInfo004
 * @tc.desc: Test GetScrollPagingStatusDumpInfo
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetScrollPagingStatusDumpInfo004, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    int32_t number = 6;
    ScrollPagingStatus enablePagingStatus = static_cast<ScrollPagingStatus>(number);
    scrollPattern->SetEnablePaging(enablePagingStatus);
    auto json = JsonUtil::Create(true);
    scrollPattern->GetScrollPagingStatusDumpInfo(json);
    EXPECT_EQ(json->GetString("enablePaging"), "");
}

/**
 * @tc.name: GetScrollSnapAlignDumpInfo001
 * @tc.desc: Test GetScrollSnapAlignDumpInfo
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetScrollSnapAlignDumpInfo001, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    layoutProperty->UpdateScrollSnapAlign(ScrollSnapAlign::NONE);
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    auto json = JsonUtil::Create(true);
    scrollPattern->GetScrollSnapAlignDumpInfo(json);
    EXPECT_EQ(json->GetString("snapAlign"), "ScrollSnapAlign::NONE");
}

/**
 * @tc.name: GetScrollSnapAlignDumpInfo002
 * @tc.desc: Test GetScrollSnapAlignDumpInfo
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetScrollSnapAlignDumpInfo002, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    layoutProperty->UpdateScrollSnapAlign(ScrollSnapAlign::START);
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    auto json = JsonUtil::Create(true);
    scrollPattern->GetScrollSnapAlignDumpInfo(json);
    EXPECT_EQ(json->GetString("snapAlign"), "ScrollSnapAlign::START");
}

/**
 * @tc.name: GetScrollSnapAlignDumpInfo003
 * @tc.desc: Test GetScrollSnapAlignDumpInfo
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetScrollSnapAlignDumpInfo003, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    layoutProperty->UpdateScrollSnapAlign(ScrollSnapAlign::CENTER);
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    auto json = JsonUtil::Create(true);
    scrollPattern->GetScrollSnapAlignDumpInfo(json);
    EXPECT_EQ(json->GetString("snapAlign"), "ScrollSnapAlign::CENTER");
}

/**
 * @tc.name: GetScrollSnapAlignDumpInfo004
 * @tc.desc: Test GetScrollSnapAlignDumpInfo
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetScrollSnapAlignDumpInfo004, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    layoutProperty->UpdateScrollSnapAlign(ScrollSnapAlign::END);
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    auto json = JsonUtil::Create(true);
    scrollPattern->GetScrollSnapAlignDumpInfo(json);
    EXPECT_EQ(json->GetString("snapAlign"), "ScrollSnapAlign::END");
}

/**
 * @tc.name: GetScrollSnapAlignDumpInfo005
 * @tc.desc: Test GetScrollSnapAlignDumpInfo
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetScrollSnapAlignDumpInfo005, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    int32_t number = 6;
    layoutProperty->UpdateScrollSnapAlign(static_cast<ScrollSnapAlign>(number));
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    auto json = JsonUtil::Create(true);
    scrollPattern->GetScrollSnapAlignDumpInfo(json);
    EXPECT_EQ(json->GetString("snapAlign"), "");
}

/**
 * @tc.name: GetChildrenExpandedSize01
 * @tc.desc: Test GetChildrenExpandedSize
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetChildrenExpandedSize01, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::SCROLL_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    frameNode->layoutProperty_ = layoutProperty;
    SizeF viewPort(2.0f, 4.0f);
    scrollPattern->viewPort_ = viewPort;
    SizeF viewPortExtent(1.0f, 3.0f);
    scrollPattern->viewPortExtent_ = viewPortExtent;
    scrollPattern->axis_ = Axis::VERTICAL;
    auto result = scrollPattern->GetChildrenExpandedSize();
    EXPECT_EQ(result.Width(), 2.0f);
    EXPECT_EQ(result.Height(), 3.0f);
}

/**
 * @tc.name: GetChildrenExpandedSize02
 * @tc.desc: Test GetChildrenExpandedSize
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetChildrenExpandedSize02, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::SCROLL_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    frameNode->layoutProperty_ = layoutProperty;
    SizeF viewPort(2.0f, 4.0f);
    scrollPattern->viewPort_ = viewPort;
    SizeF viewPortExtent_(1.0f, 3.0f);
    scrollPattern->viewPortExtent_ = viewPortExtent_;
    scrollPattern->axis_ = Axis::FREE;
    auto result = scrollPattern->GetChildrenExpandedSize();
    EXPECT_EQ(result.Width(), 1.0f);
    EXPECT_EQ(result.Height(), 3.0f);
}

/**
 * @tc.name: GetChildrenExpandedSize03
 * @tc.desc: Test GetChildrenExpandedSize
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetChildrenExpandedSize03, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::SCROLL_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    frameNode->layoutProperty_ = layoutProperty;
    SizeF viewPort(2.0f, 4.0f);
    scrollPattern->viewPort_ = viewPort;
    SizeF viewPortExtent_(1.0f, 3.0f);
    scrollPattern->viewPortExtent_ = viewPortExtent_;
    scrollPattern->axis_ = Axis::HORIZONTAL;
    SizeF sizeF = scrollPattern->GetChildrenExpandedSize();
    EXPECT_EQ(sizeF.Width(), 1.0f);
    EXPECT_EQ(sizeF.Height(), 4.0f);
}

/**
 * @tc.name: GetChildrenExpandedSize04
 * @tc.desc: Test GetChildrenExpandedSize
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetChildrenExpandedSize04, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::SCROLL_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    frameNode->layoutProperty_ = layoutProperty;
    SizeF viewPort(2.0f, 4.0f);
    scrollPattern->viewPort_ = viewPort;
    SizeF viewPortExtent_(1.0f, 3.0f);
    scrollPattern->viewPortExtent_ = viewPortExtent_;
    scrollPattern->axis_ = Axis::NONE;
    SizeF sizeF = scrollPattern->GetChildrenExpandedSize();
    EXPECT_EQ(sizeF.Width(), 0.0f);
    EXPECT_EQ(sizeF.Height(), 0.0f);
}


/**
 * @tc.name: CaleSnapOffsetsByInterval001
 * @tc.desc: Test CaleSnapOffsetsByInterval
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, CaleSnapOffsetsByInterval001, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::SCROLL_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    SizeF viewPort(2.0f, 4.0f);
    scrollPattern->viewPort_ = viewPort;
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    int32_t number = 6;
    layoutProperty->UpdateScrollSnapAlign(static_cast<ScrollSnapAlign>(number));
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    Dimension intervalSize(2.0f, DimensionUnit::PERCENT);
    scrollPattern->intervalSize_ = intervalSize;
    SizeF viewPortExtent(4.0f, 8.0f);
    scrollPattern->viewPortExtent_ = viewPortExtent;
    scrollPattern->scrollableDistance_ = -2.0f;
    Dimension dimension(2.0f);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 3.0f, 4.0f, 5.0f };
    scrollPattern->CaleSnapOffsetsByInterval(ScrollSnapAlign::START, frameNode);
    EXPECT_EQ(*(scrollPattern->snapOffsets_.rbegin()), 0.0f);
}

/**
 * @tc.name: CaleSnapOffsetsByInterval002
 * @tc.desc: Test CaleSnapOffsetsByInterval
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, CaleSnapOffsetsByInterval002, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::SCROLL_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    SizeF viewPort(2.0f, 4.0f);
    scrollPattern->viewPort_ = viewPort;
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    int32_t number = 6;
    layoutProperty->UpdateScrollSnapAlign(static_cast<ScrollSnapAlign>(number));
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    Dimension intervalSize(2.0f, DimensionUnit::PERCENT);
    scrollPattern->intervalSize_ = intervalSize;
    SizeF viewPortExtent(4.0f, 8.0f);
    scrollPattern->viewPortExtent_ = viewPortExtent;
    scrollPattern->scrollableDistance_ = -2.0f;
    Dimension dimension(2.0f);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 3.0f, 4.0f, 5.0f };
    scrollPattern->CaleSnapOffsetsByInterval(ScrollSnapAlign::CENTER, frameNode);
    EXPECT_EQ(*(scrollPattern->snapOffsets_.rbegin()), -2.0f);
}

/**
 * @tc.name: CaleSnapOffsetsByInterval003
 * @tc.desc: Test CaleSnapOffsetsByInterval
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, CaleSnapOffsetsByInterval003, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::SCROLL_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    SizeF viewPort(2.0f, 4.0f);
    scrollPattern->viewPort_ = viewPort;
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    int32_t number = 6;
    layoutProperty->UpdateScrollSnapAlign(static_cast<ScrollSnapAlign>(number));
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    Dimension intervalSize(2.0f, DimensionUnit::PERCENT);
    scrollPattern->intervalSize_ = intervalSize;
    SizeF viewPortExtent(4.0f, 8.0f);
    scrollPattern->viewPortExtent_ = viewPortExtent;
    scrollPattern->scrollableDistance_ = -2.0f;
    Dimension dimension(2.0f);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 3.0f, 4.0f, 5.0f };
    scrollPattern->CaleSnapOffsetsByInterval(ScrollSnapAlign::END, frameNode);
    EXPECT_EQ(*(scrollPattern->snapOffsets_.rbegin()), -4.0f);
}

/**
 * @tc.name: CaleSnapOffsetsByInterval004
 * @tc.desc: Test CaleSnapOffsetsByInterval
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, CaleSnapOffsetsByInterval004, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::SCROLL_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    SizeF viewPort(5.0f, 1.0f);
    scrollPattern->viewPort_ = viewPort;
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    int32_t number = 6;
    layoutProperty->UpdateScrollSnapAlign(static_cast<ScrollSnapAlign>(number));
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    Dimension intervalSize(2.0f, DimensionUnit::PERCENT);
    scrollPattern->intervalSize_ = intervalSize;
    SizeF viewPortExtent(4.0f, 8.0f);
    scrollPattern->viewPortExtent_ = viewPortExtent;
    scrollPattern->scrollableDistance_ = 2.0f;
    Dimension dimension(2.0f);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 3.0f, 4.0f, 5.0f };
    scrollPattern->CaleSnapOffsetsByInterval(ScrollSnapAlign::NONE, frameNode);
    EXPECT_EQ(*(scrollPattern->snapOffsets_.rbegin()), -2.0f);
}

/**
 * @tc.name: CaleSnapOffsetsByInterval005
 * @tc.desc: Test CaleSnapOffsetsByInterval
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, CaleSnapOffsetsByInterval005, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::SCROLL_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    SizeF viewPort(5.0f, 1.0f);
    scrollPattern->viewPort_ = viewPort;
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    int32_t number = 6;
    layoutProperty->UpdateScrollSnapAlign(static_cast<ScrollSnapAlign>(number));
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    Dimension intervalSize(2.0f, DimensionUnit::PERCENT);
    scrollPattern->intervalSize_ = intervalSize;
    SizeF viewPortExtent(-4.0f, 8.0f);
    scrollPattern->viewPortExtent_ = viewPortExtent;
    scrollPattern->scrollableDistance_ = 10.0f;
    Dimension dimension(2.0f);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 3.0f, 4.0f, 5.0f };
    scrollPattern->CaleSnapOffsetsByInterval(ScrollSnapAlign::START, frameNode);
    EXPECT_EQ(*(scrollPattern->snapOffsets_.rbegin()), -8.0f);
}

/**
 * @tc.name: CaleSnapOffsetsByInterval006
 * @tc.desc: Test CaleSnapOffsetsByInterval
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, CaleSnapOffsetsByInterval006, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::SCROLL_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    SizeF viewPort(5.0f, 1.0f);
    scrollPattern->viewPort_ = viewPort;
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    int32_t number = 6;
    layoutProperty->UpdateScrollSnapAlign(static_cast<ScrollSnapAlign>(number));
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    Dimension intervalSize(2.0f, DimensionUnit::PERCENT);
    scrollPattern->intervalSize_ = intervalSize;
    SizeF viewPortExtent(-4.0f, 8.0f);
    scrollPattern->viewPortExtent_ = viewPortExtent;
    scrollPattern->scrollableDistance_ = 5.0f;
    Dimension dimension(2.0f);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 3.0f, 4.0f, 5.0f };
    scrollPattern->CaleSnapOffsetsByInterval(ScrollSnapAlign::START, frameNode);
    EXPECT_EQ(*(scrollPattern->snapOffsets_.rbegin()), -4.0f);
}

/**
 * @tc.name: CaleSnapOffsetsByInterval007
 * @tc.desc: Test CaleSnapOffsetsByInterval
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, CaleSnapOffsetsByInterval007, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::SCROLL_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    SizeF viewPort(5.0f, 1.0f);
    scrollPattern->viewPort_ = viewPort;
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    int32_t number = 6;
    layoutProperty->UpdateScrollSnapAlign(static_cast<ScrollSnapAlign>(number));
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    Dimension intervalSize(2.0f, DimensionUnit::PERCENT);
    scrollPattern->intervalSize_ = intervalSize;
    SizeF viewPortExtent(-4.0f, 1.0f);
    scrollPattern->viewPortExtent_ = viewPortExtent;
    scrollPattern->scrollableDistance_ = 5.0f;
    Dimension dimension(2.0f);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 3.0f, 4.0f, 5.0f };
    scrollPattern->CaleSnapOffsetsByInterval(ScrollSnapAlign::START, frameNode);
    EXPECT_EQ(*(scrollPattern->snapOffsets_.rbegin()), 0.0f);
}

/**
 * @tc.name: CaleSnapOffsetsByInterval008
 * @tc.desc: Test CaleSnapOffsetsByInterval
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, CaleSnapOffsetsByInterval008, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::SCROLL_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    SizeF viewPort(5.0f, 1.0f);
    scrollPattern->viewPort_ = viewPort;
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    int32_t number = 6;
    layoutProperty->UpdateScrollSnapAlign(static_cast<ScrollSnapAlign>(number));
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    Dimension intervalSize(2.0f, DimensionUnit::PERCENT);
    scrollPattern->intervalSize_ = intervalSize;
    SizeF viewPortExtent(-4.0f, -1.0f);
    scrollPattern->viewPortExtent_ = viewPortExtent;
    scrollPattern->scrollableDistance_ = -1.0f;
    Dimension dimension(2.0f);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 3.0f, 4.0f, 5.0f };
    scrollPattern->CaleSnapOffsetsByInterval(ScrollSnapAlign::CENTER, frameNode);
    EXPECT_EQ(*(scrollPattern->snapOffsets_.rbegin()), -0.5f);
}

/**
 * @tc.name: CaleSnapOffsetsByInterval009
 * @tc.desc: Test CaleSnapOffsetsByInterval
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, CaleSnapOffsetsByInterval009, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::SCROLL_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    SizeF viewPort(5.0f, 1.0f);
    scrollPattern->viewPort_ = viewPort;
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    int32_t number = 6;
    layoutProperty->UpdateScrollSnapAlign(static_cast<ScrollSnapAlign>(number));
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    Dimension intervalSize(2.0f, DimensionUnit::PERCENT);
    scrollPattern->intervalSize_ = intervalSize;
    SizeF viewPortExtent(-4.0f, 1.0f);
    scrollPattern->viewPortExtent_ = viewPortExtent;
    scrollPattern->scrollableDistance_ = 1.0f;
    Dimension dimension(2.0f);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 3.0f, 4.0f, 5.0f };
    scrollPattern->CaleSnapOffsetsByInterval(ScrollSnapAlign::END, frameNode);
    EXPECT_EQ(*(scrollPattern->snapOffsets_.rbegin()), -1.0f);
}

/**
 * @tc.name: CaleSnapOffsetsByInterval010
 * @tc.desc: Test CaleSnapOffsetsByInterval
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, CaleSnapOffsetsByInterval010, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::SCROLL_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    SizeF viewPort(5.0f, 1.0f);
    scrollPattern->viewPort_ = viewPort;
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    int32_t number = 0;
    layoutProperty->UpdateScrollSnapAlign(static_cast<ScrollSnapAlign>(number));
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    Dimension intervalSize(2.0f, DimensionUnit::PERCENT);
    scrollPattern->intervalSize_ = intervalSize;
    SizeF viewPortExtent(-4.0f, 1.0f);
    scrollPattern->viewPortExtent_ = viewPortExtent;
    scrollPattern->scrollableDistance_ = 1.0f;
    Dimension dimension(2.0f);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 3.0f, 4.0f, 5.0f };
    ScrollPagingStatus enablePagingStatus = ScrollPagingStatus::VALID;
    scrollPattern->SetEnablePaging(enablePagingStatus);
    scrollPattern->CaleSnapOffsetsByInterval(ScrollSnapAlign::NONE, frameNode);
    EXPECT_EQ(*(scrollPattern->snapOffsets_.rbegin()), -1.0f);
}

/**
 * @tc.name: CaleSnapOffsetsByInterval011
 * @tc.desc: Test CaleSnapOffsetsByInterval
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, CaleSnapOffsetsByInterval011, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::SCROLL_ETS_TAG, 2, scrollPattern);
    ASSERT_NE(frameNode, nullptr);
    SizeF viewPort(5.0f, 1.0f);
    scrollPattern->viewPort_ = viewPort;
    auto layoutProperty = AceType::MakeRefPtr<ScrollLayoutProperty>();
    int32_t number = 0;
    layoutProperty->UpdateScrollSnapAlign(static_cast<ScrollSnapAlign>(number));
    frameNode->layoutProperty_ = layoutProperty;
    scrollPattern->frameNode_ = frameNode;
    Dimension intervalSize(2.0f, DimensionUnit::PERCENT);
    scrollPattern->intervalSize_ = intervalSize;
    SizeF viewPortExtent(-4.0f, 1.0f);
    scrollPattern->viewPortExtent_ = viewPortExtent;
    scrollPattern->scrollableDistance_ = 0.0f;
    Dimension dimension(2.0f);
    scrollPattern->snapPaginations_ = { dimension };
    scrollPattern->snapOffsets_ = { 2.0f, 3.0f, 4.0f, 5.0f };
    ScrollPagingStatus enablePagingStatus = ScrollPagingStatus::VALID;
    scrollPattern->SetEnablePaging(enablePagingStatus);
    scrollPattern->CaleSnapOffsetsByInterval(ScrollSnapAlign::NONE, frameNode);
    EXPECT_EQ(*(scrollPattern->snapOffsets_.rbegin()), 0.0f);
}

/**
 * @tc.name: GetPagingDelta001
 * @tc.desc: Test GetPagingDelta
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetPagingDelta001, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto result = scrollPattern->GetPagingDelta(2.0f, 3.0f, 4.0f);
    EXPECT_EQ(result, 4.0f);
}

/**
 * @tc.name: GetPagingDelta002
 * @tc.desc: Test GetPagingDelta
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetPagingDelta002, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto result = scrollPattern->GetPagingDelta(1.0f, 3.0f, 5.0f);
    EXPECT_EQ(result, 0.0f);
}

/**
 * @tc.name: GetPagingDelta003
 * @tc.desc: Test GetPagingDelta
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetPagingDelta003, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto result = scrollPattern->GetPagingDelta(1.0f, 1300.0f, 5.0f);
    EXPECT_EQ(result, 5.0f);
}

/**
 * @tc.name: GetPagingDelta004
 * @tc.desc: Test GetPagingDelta
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetPagingDelta004, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto result = scrollPattern->GetPagingDelta(2.0f, 1300.0f, 3.0f);
    EXPECT_EQ(result, 3.0f);
}

/**
 * @tc.name: GetPagingDelta005
 * @tc.desc: Test GetPagingDelta
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetPagingDelta005, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto result = scrollPattern->GetPagingDelta(2.0f, 3.0f, 3.0f);
    EXPECT_EQ(result, 3.0f);
}

/**
 * @tc.name: GetPagingDelta006
 * @tc.desc: Test GetPagingDelta
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetPagingDelta006, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto result = scrollPattern->GetPagingDelta(2.0f, -3.0f, 3.0f);
    EXPECT_EQ(result, 3.0f);
}

/**
 * @tc.name: GetPagingDelta007
 * @tc.desc: Test GetPagingDelta
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetPagingDelta007, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto result = scrollPattern->GetPagingDelta(-1.0f, 1300.0f, 3.0f);
    EXPECT_EQ(result, 0.0f);
}

/**
 * @tc.name: GetPagingDelta008
 * @tc.desc: Test GetPagingDelta
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, GetPagingDelta008, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    auto result = scrollPattern->GetPagingDelta(-1.0f, 1300.0f, -4.0f);
    EXPECT_EQ(result, 0.0f);
}

/**
 * @tc.name: DoJump001
 * @tc.desc: Test DoJump
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, DoJump001, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    scrollPattern->axis_ = Axis::HORIZONTAL;
    scrollPattern->currentOffset_ = 0.0f;
    scrollPattern->scrollableDistance_ = 1.0f;
    scrollPattern->canStayOverScroll_ = false;
    scrollPattern->DoJump(0.0f, SCROLL_FROM_JUMP);
    EXPECT_FALSE(scrollPattern->GetCanStayOverScroll());
    scrollPattern->canStayOverScroll_ = true;
    scrollPattern->DoJump(0.0f, SCROLL_FROM_JUMP);
    EXPECT_TRUE(scrollPattern->GetCanStayOverScroll());
    scrollPattern->DoJump(10.0f, SCROLL_FROM_JUMP);

    scrollPattern->currentOffset_ = 1.0f;
    scrollPattern->axis_ = Axis::VERTICAL;
    scrollPattern->DoJump(1000.0f, SCROLL_FROM_JUMP);
    EXPECT_TRUE(scrollPattern->IsOutOfBoundary());
}

/**
 * @tc.name: ValidateOffset01
 * @tc.desc: Test ValidateOffset
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, ValidateOffset01, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    scrollPattern->axis_ = Axis::NONE;
    auto result = scrollPattern->ValidateOffset(4.0, 1.0f);
    EXPECT_EQ(result, 1.0f);
}

/**
 * @tc.name: ValidateOffset02
 * @tc.desc: Test ValidateOffset
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, ValidateOffset02, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    float scrollableDistance = 2.0f;
    scrollPattern->scrollableDistance_ = scrollableDistance;
    scrollPattern->axis_ = Axis::HORIZONTAL;
    auto result = scrollPattern->ValidateOffset(4.0, 2.0f);
    EXPECT_EQ(result, 0.0f);
}

/**
 * @tc.name: ValidateOffset09
 * @tc.desc: Test ValidateOffset
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, ValidateOffset09, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    scrollPattern->axis_ = Axis::NONE;
    scrollPattern->currentOffset_ = 2.0f;
    scrollPattern->ValidateOffset(4.0, 2.0f);
    EXPECT_EQ(scrollPattern->currentOffset_, 2.0f);
}

/**
 * @tc.name: ValidateOffset10
 * @tc.desc: Test ValidateOffset
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, ValidateOffset10, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollPattern>();
    ASSERT_NE(scrollPattern, nullptr);
    float scrollableDistance = 2.0f;
    scrollPattern->scrollableDistance_ = scrollableDistance;
    scrollPattern->axis_ = Axis::HORIZONTAL;
    scrollPattern->currentOffset_ = 1.0f;
    scrollPattern->ValidateOffset(4.0, 2.0f);
    EXPECT_EQ(scrollPattern->currentOffset_, 1.0f);
}

/**
 * @tc.name: ScrollTo_001
 * @tc.desc: ScrollTo reports a residual over-scroll at the start boundary.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, ScrollTo_001, TestSize.Level2)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollToPatternProbe>();
    ASSERT_NE(scrollPattern, nullptr);
    scrollPattern->scrollableDistance_ = 100.0;
    scrollPattern->canStayOverScroll_ = false;
    scrollPattern->animateOverScrollStart_ = true;

    scrollPattern->ScrollTo(-10.0f);

    EXPECT_NEAR(scrollPattern->updateOffset_, 10.0f, 0.001f);
    EXPECT_EQ(scrollPattern->updateSource_, SCROLL_FROM_JUMP);
    EXPECT_FALSE(scrollPattern->GetCanStayOverScroll());
}

/**
 * @tc.name: ScrollTo_002
 * @tc.desc: ScrollTo reports a residual over-scroll at the end boundary.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, ScrollTo_002, TestSize.Level2)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollToPatternProbe>();
    ASSERT_NE(scrollPattern, nullptr);
    scrollPattern->scrollableDistance_ = 100.0;
    scrollPattern->canStayOverScroll_ = false;
    scrollPattern->animateOverScrollEnd_ = true;

    scrollPattern->ScrollTo(110.0f);

    EXPECT_NEAR(scrollPattern->updateOffset_, -110.0f, 0.001f);
    EXPECT_EQ(scrollPattern->updateSource_, SCROLL_FROM_JUMP);
    EXPECT_FALSE(scrollPattern->GetCanStayOverScroll());
}

/**
 * @tc.name: ScrollTo_003
 * @tc.desc: ScrollTo reports the normal path when no residual over-scroll exists.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, ScrollTo_003, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollToPatternProbe>();
    ASSERT_NE(scrollPattern, nullptr);
    scrollPattern->scrollableDistance_ = 100.0;
    scrollPattern->canStayOverScroll_ = false;

    scrollPattern->ScrollTo(50.0f);

    EXPECT_NEAR(scrollPattern->updateOffset_, -50.0f, 0.001f);
    EXPECT_EQ(scrollPattern->updateSource_, SCROLL_FROM_JUMP);
    EXPECT_FALSE(scrollPattern->GetCanStayOverScroll());
}

/**
 * @tc.name: ScrollTo_004
 * @tc.desc: ScrollTo reports the normal path when canStayOverScroll is enabled.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, ScrollTo_004, TestSize.Level2)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollToPatternProbe>();
    ASSERT_NE(scrollPattern, nullptr);
    scrollPattern->scrollableDistance_ = 100.0;
    scrollPattern->canStayOverScroll_ = true;
    scrollPattern->animateOverScrollStart_ = true;

    scrollPattern->ScrollTo(-10.0f);

    EXPECT_NEAR(scrollPattern->updateOffset_, 10.0f, 0.001f);
    EXPECT_EQ(scrollPattern->updateSource_, SCROLL_FROM_JUMP);
    EXPECT_TRUE(scrollPattern->GetCanStayOverScroll());
}

/**
 * @tc.name: ScrollTo_005
 * @tc.desc: ScrollTo detects residual end over-scroll when the scrollable distance is not positive.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, ScrollTo_005, TestSize.Level2)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollToPatternProbe>();
    ASSERT_NE(scrollPattern, nullptr);
    scrollPattern->scrollableDistance_ = 0.0;
    scrollPattern->canStayOverScroll_ = false;
    scrollPattern->animateOverScrollEnd_ = true;

    scrollPattern->ScrollTo(10.0f);

    EXPECT_NEAR(scrollPattern->updateOffset_, -10.0f, 0.001f);
    EXPECT_EQ(scrollPattern->updateSource_, SCROLL_FROM_JUMP);
    EXPECT_FALSE(scrollPattern->GetCanStayOverScroll());
}

/**
 * @tc.name: ScrollTo_006
 * @tc.desc: ScrollTo does not report residual end over-scroll at an exact zero target offset.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, ScrollTo_006, TestSize.Level2)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollToPatternProbe>();
    ASSERT_NE(scrollPattern, nullptr);
    scrollPattern->scrollableDistance_ = 0.0;
    scrollPattern->currentOffset_ = 1.0;
    scrollPattern->canStayOverScroll_ = false;
    scrollPattern->animateOverScrollEnd_ = true;

    scrollPattern->ScrollTo(0.0f);

    EXPECT_NEAR(scrollPattern->updateOffset_, -1.0f, 0.001f);
    EXPECT_EQ(scrollPattern->updateSource_, SCROLL_FROM_JUMP);
    EXPECT_FALSE(scrollPattern->GetCanStayOverScroll());
}

/**
 * @tc.name: ScrollTo_007
 * @tc.desc: ScrollTo detects residual end over-scroll when the scrollable distance is negative.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, ScrollTo_007, TestSize.Level2)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollToPatternProbe>();
    ASSERT_NE(scrollPattern, nullptr);
    scrollPattern->scrollableDistance_ = -1.0;
    scrollPattern->canStayOverScroll_ = false;
    scrollPattern->animateOverScrollEnd_ = true;

    scrollPattern->ScrollTo(10.0f);

    EXPECT_NEAR(scrollPattern->updateOffset_, 0.0f, 0.001f);
    EXPECT_EQ(scrollPattern->updateSource_, -1);
    EXPECT_FALSE(scrollPattern->GetCanStayOverScroll());
}

/**
 * @tc.name: ScrollTo_008
 * @tc.desc: ScrollTo evaluates a positive target without a residual start over-scroll flag.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, ScrollTo_008, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollToPatternProbe>();
    ASSERT_NE(scrollPattern, nullptr);
    scrollPattern->scrollableDistance_ = 100.0;
    scrollPattern->canStayOverScroll_ = false;

    scrollPattern->ScrollTo(-10.0f);

    EXPECT_NEAR(scrollPattern->updateOffset_, 10.0f, 0.001f);
    EXPECT_EQ(scrollPattern->updateSource_, SCROLL_FROM_JUMP);
    EXPECT_FALSE(scrollPattern->GetCanStayOverScroll());
}

/**
 * @tc.name: ScrollTo_009
 * @tc.desc: ScrollTo evaluates a target beyond the end without a residual end over-scroll flag.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, ScrollTo_009, TestSize.Level1)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollToPatternProbe>();
    ASSERT_NE(scrollPattern, nullptr);
    scrollPattern->scrollableDistance_ = 100.0;
    scrollPattern->canStayOverScroll_ = false;

    scrollPattern->ScrollTo(110.0f);

    EXPECT_NEAR(scrollPattern->updateOffset_, -110.0f, 0.001f);
    EXPECT_EQ(scrollPattern->updateSource_, SCROLL_FROM_JUMP);
    EXPECT_FALSE(scrollPattern->GetCanStayOverScroll());
}

/**
 * @tc.name: ScrollTo_010
 * @tc.desc: ScrollTo does not detect over-scroll for a zero target with negative scrollable distance.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, ScrollTo_010, TestSize.Level2)
{
    auto scrollPattern = AceType::MakeRefPtr<ScrollToPatternProbe>();
    ASSERT_NE(scrollPattern, nullptr);
    scrollPattern->scrollableDistance_ = -1.0;
    scrollPattern->currentOffset_ = 1.0;
    scrollPattern->canStayOverScroll_ = false;
    scrollPattern->animateOverScrollEnd_ = true;

    scrollPattern->ScrollTo(0.0f);

    EXPECT_NEAR(scrollPattern->updateOffset_, 0.0f, 0.001f);
    EXPECT_EQ(scrollPattern->updateSource_, -1);
    EXPECT_FALSE(scrollPattern->GetCanStayOverScroll());
}

/**
 * @tc.name: FocusScrollCenterPaintBounds001
 * @tc.desc: Center the paint bounds within asymmetric padding and preserve fractional offsets.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, FocusScrollCenterPaintBounds001, TestSize.Level1)
{
    auto scroll = FrameNode::CreateFrameNode(V2::SCROLL_ETS_TAG, -1, AceType::MakeRefPtr<ScrollPattern>());
    auto owner = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, -1, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(scroll, nullptr);
    ASSERT_NE(owner, nullptr);
    scroll->GetGeometryNode()->SetFrameSize({ 300.0f, 400.0f });
    scroll->GetGeometryNode()->SetFrameOffset({ 20.0f, 30.0f });
    PaddingPropertyF padding;
    padding.left = 10.0f;
    padding.right = 30.0f;
    padding.top = 20.0f;
    padding.bottom = 60.0f;
    scroll->GetGeometryNode()->UpdatePaddingWithBorder(padding);

    auto scrollRenderContext = AceType::MakeRefPtr<MockRenderContext>();
    scrollRenderContext->SetPaintRectWithTransform(RectF(20.0f, 30.0f, 300.0f, 400.0f));
    scroll->renderContext_ = scrollRenderContext;
    owner->GetGeometryNode()->SetFrameSize({ 130.0f, 70.0f });
    owner->GetGeometryNode()->SetFrameOffset({ 30.0f, 90.0f });
    auto ownerRenderContext = AceType::MakeRefPtr<MockRenderContext>();
    ownerRenderContext->SetPaintRectWithTransform(RectF(30.0f, 100.0f, 80.0f, 40.0f));
    owner->renderContext_ = ownerRenderContext;
    scroll->AddChild(owner);

    // In Scroll's local coordinates the content center is (140, 180) and the paint center is (70, 120).
    FocusMoveOffsetParam param { Axis::VERTICAL, ScrollAlign::CENTER, FocusScrollMode::ALWAYS };
    EXPECT_EQ(ScrollableUtils::GetFocusMoveOffset(scroll, owner, param), 60.0f);
    param.axis = Axis::HORIZONTAL;
    EXPECT_EQ(ScrollableUtils::GetFocusMoveOffset(scroll, owner, param), 70.0f);
    MoveOffsetParam legacyParam { true, 0.0f, 0.0f, false };
    EXPECT_FLOAT_EQ(ScrollableUtils::GetMoveOffset(scroll, owner, legacyParam), 0.0f);

    param.axis = Axis::VERTICAL;
    ownerRenderContext->SetPaintRectWithTransform(RectF(30.0f, 159.5f, 80.0f, 40.0f));
    EXPECT_EQ(ScrollableUtils::GetFocusMoveOffset(scroll, owner, param), 0.5f);
    ownerRenderContext->SetPaintRectWithTransform(RectF(30.0f, 160.5f, 80.0f, 40.0f));
    EXPECT_EQ(ScrollableUtils::GetFocusMoveOffset(scroll, owner, param), -0.5f);
    ownerRenderContext->SetPaintRectWithTransform(RectF(30.0f, 159.25f, 80.0f, 40.0f));
    EXPECT_EQ(ScrollableUtils::GetFocusMoveOffset(scroll, owner, param), 0.75f);
}

/**
 * @tc.name: FocusScrollHorizontalAlignment001
 * @tc.desc: Use layout-effective offsets and mirror START and END in horizontal RTL.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollTestNg, FocusScrollHorizontalAlignment001, TestSize.Level1)
{
    auto model = CreateScroll();
    model.SetAxis(Axis::HORIZONTAL);
    layoutProperty_->UpdateLayoutDirection(TextDirection::RTL);
    ScrollableModelNG::SetContentStartOffset(20.0f);
    ScrollableModelNG::SetContentEndOffset(30.0f);
    CreateContent();
    CreateContentChild();
    CreateScrollDone();

    EXPECT_EQ(pattern_->GetContentStartOffset(), 20.0f);
    EXPECT_EQ(pattern_->GetContentEndOffset(), 30.0f);
    ASSERT_TRUE(pattern_->IsReverse());
    ASSERT_EQ(frameNode_->GetGeometryNode()->GetPaddingSize().Width(), 240.0f);
    auto content = GetChildFrameNode(frameNode_, 0);
    ASSERT_NE(content, nullptr);
    auto owner = GetChildFrameNode(content, 0);
    ASSERT_NE(owner, nullptr);
    auto scrollPaint = AceType::MakeRefPtr<MockRenderContext>();
    auto contentPaint = AceType::MakeRefPtr<MockRenderContext>();
    auto ownerPaint = AceType::MakeRefPtr<MockRenderContext>();
    frameNode_->renderContext_ = scrollPaint;
    content->renderContext_ = contentPaint;
    owner->renderContext_ = ownerPaint;
    scrollPaint->SetPaintRectWithTransform(RectF(0.0f, 0.0f, 240.0f, 400.0f));
    contentPaint->SetPaintRectWithTransform(RectF(0.0f, 0.0f, 1000.0f, 400.0f));
    ownerPaint->SetPaintRectWithTransform(RectF(55.0f, 0.0f, 80.0f, 40.0f));

    FocusMoveOffsetParam param { Axis::HORIZONTAL, ScrollAlign::START, FocusScrollMode::ALWAYS,
        pattern_->IsReverse(), pattern_->GetContentStartOffset(), pattern_->GetContentEndOffset() };
    EXPECT_EQ(ScrollableUtils::GetFocusMoveOffset(frameNode_, owner, param), 85.0f);
    param.align = ScrollAlign::CENTER;
    EXPECT_EQ(ScrollableUtils::GetFocusMoveOffset(frameNode_, owner, param), 25.0f);
    param.align = ScrollAlign::END;
    EXPECT_EQ(ScrollableUtils::GetFocusMoveOffset(frameNode_, owner, param), -25.0f);

    param.mode = FocusScrollMode::WHEN_NEEDED;
    EXPECT_FALSE(ScrollableUtils::GetFocusMoveOffset(frameNode_, owner, param).has_value());
    ownerPaint->SetPaintRectWithTransform(RectF(20.0f, 0.0f, 80.0f, 40.0f));
    EXPECT_EQ(ScrollableUtils::GetFocusMoveOffset(frameNode_, owner, param), 10.0f);

    ownerPaint->SetPaintRectWithTransform(RectF(55.0f, 0.0f, 80.0f, 40.0f));
    param.mode = FocusScrollMode::ALWAYS;
    param.isReverse = false;
    param.align = ScrollAlign::START;
    EXPECT_EQ(ScrollableUtils::GetFocusMoveOffset(frameNode_, owner, param), -35.0f);
    param.align = ScrollAlign::END;
    EXPECT_EQ(ScrollableUtils::GetFocusMoveOffset(frameNode_, owner, param), 75.0f);
}

/**
 * @tc.name: FocusScrollInvalidGeometry001
 * @tc.desc: Reject degenerate, unmeasurable and nonfinite geometry without returning a usable delta.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollPatternTestNg, FocusScrollInvalidGeometry001, TestSize.Level1)
{
    auto scroll = FrameNode::CreateFrameNode(V2::SCROLL_ETS_TAG, -1, AceType::MakeRefPtr<ScrollPattern>());
    auto owner = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, -1, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(scroll, nullptr);
    ASSERT_NE(owner, nullptr);
    auto scrollPaint = AceType::MakeRefPtr<MockRenderContext>();
    scrollPaint->SetPaintRectWithTransform(RectF(0.0f, 0.0f, 240.0f, 400.0f));
    scroll->renderContext_ = scrollPaint;
    auto ownerPaint = AceType::MakeRefPtr<MockRenderContext>();
    owner->renderContext_ = ownerPaint;
    scroll->AddChild(owner);

    FocusMoveOffsetParam param { Axis::VERTICAL, ScrollAlign::CENTER, FocusScrollMode::ALWAYS };
    ownerPaint->SetPaintRectWithTransform(RectF(0.0f, 3.0f, 80.0f, 2.0f));
    scroll->GetGeometryNode()->SetFrameSize({ 240.0f, 10.0f });
    EXPECT_FALSE(ScrollableUtils::GetFocusMoveOffset(scroll, owner, param).has_value());
    scroll->GetGeometryNode()->SetFrameSize({ 240.0f, 9.0f });
    EXPECT_FALSE(ScrollableUtils::GetFocusMoveOffset(scroll, owner, param).has_value());
    scroll->GetGeometryNode()->SetFrameSize({ 240.0f, 0.0f });
    EXPECT_FALSE(ScrollableUtils::GetFocusMoveOffset(scroll, owner, param).has_value());
    scroll->GetGeometryNode()->SetFrameSize({ 240.0f, 400.0f });
    EXPECT_EQ(ScrollableUtils::GetFocusMoveOffset(scroll, owner, param), 196.0f);

    const float infinity = std::numeric_limits<float>::infinity();
    ownerPaint->SetPaintRectWithTransform(RectF(0.0f, infinity, 80.0f, 2.0f));
    EXPECT_FALSE(ScrollableUtils::GetFocusMoveOffset(scroll, owner, param).has_value());
    ownerPaint->SetPaintRectWithTransform(RectF(0.0f, 3.0f, 80.0f, infinity));
    EXPECT_FALSE(ScrollableUtils::GetFocusMoveOffset(scroll, owner, param).has_value());
    ownerPaint->SetPaintRectWithTransform(RectF(0.0f, 3.0f, 80.0f, 2.0f));
    param.contentStartOffset = std::numeric_limits<float>::quiet_NaN();
    EXPECT_FALSE(ScrollableUtils::GetFocusMoveOffset(scroll, owner, param).has_value());
    param.contentStartOffset = 0.0f;
    EXPECT_FALSE(ScrollableUtils::GetFocusMoveOffset(scroll, nullptr, param).has_value());
    param.axis = Axis::FREE;
    EXPECT_FALSE(ScrollableUtils::GetFocusMoveOffset(scroll, owner, param).has_value());
}

} // namespace OHOS::Ace::NG
