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

#include "test/unittest/core/base/view_abstract_test_ng.h"

#include "test/mock/adapter/ohos/osal/mock_system_properties.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
RefPtr<FrameNode> MakeChildNode()
{
    auto* stack = ViewStackProcessor::GetInstance();
    return FrameNode::CreateFrameNode("child", stack->ClaimNodeId(), AceType::MakeRefPtr<Pattern>());
}

/**
 * The position, offset and mark anchor setters that take resource objects exist as a node variant and a
 * stack variant, both are driven through this signature.
 */
using ResourceSetter = std::function<void(FrameNode*, OffsetT<Dimension>&, const RefPtr<ResourceObject>&)>;

void SetPositionXByNode(FrameNode* frameNode, OffsetT<Dimension>& value, const RefPtr<ResourceObject>& resObj)
{
    ViewAbstract::SetPositionX(frameNode, value, resObj);
}

void SetPositionXByStack(FrameNode* /*frameNode*/, OffsetT<Dimension>& value, const RefPtr<ResourceObject>& resObj)
{
    ViewAbstract::SetPositionX(value, resObj);
}

void SetPositionYByNode(FrameNode* frameNode, OffsetT<Dimension>& value, const RefPtr<ResourceObject>& resObj)
{
    ViewAbstract::SetPositionY(frameNode, value, resObj);
}

void SetPositionYByStack(FrameNode* /*frameNode*/, OffsetT<Dimension>& value, const RefPtr<ResourceObject>& resObj)
{
    ViewAbstract::SetPositionY(value, resObj);
}

void SetOffsetXByNode(FrameNode* frameNode, OffsetT<Dimension>& value, const RefPtr<ResourceObject>& resObj)
{
    ViewAbstract::SetOffsetX(frameNode, value, resObj);
}

void SetOffsetXByStack(FrameNode* /*frameNode*/, OffsetT<Dimension>& value, const RefPtr<ResourceObject>& resObj)
{
    ViewAbstract::SetOffsetX(value, resObj);
}

void SetOffsetYByNode(FrameNode* frameNode, OffsetT<Dimension>& value, const RefPtr<ResourceObject>& resObj)
{
    ViewAbstract::SetOffsetY(frameNode, value, resObj);
}

void SetOffsetYByStack(FrameNode* /*frameNode*/, OffsetT<Dimension>& value, const RefPtr<ResourceObject>& resObj)
{
    ViewAbstract::SetOffsetY(value, resObj);
}

void MarkAnchorXByNode(FrameNode* frameNode, OffsetT<Dimension>& value, const RefPtr<ResourceObject>& resObj)
{
    ViewAbstract::MarkAnchorX(frameNode, value, resObj);
}

void MarkAnchorXByStack(FrameNode* /*frameNode*/, OffsetT<Dimension>& value, const RefPtr<ResourceObject>& resObj)
{
    ViewAbstract::MarkAnchorX(value, resObj);
}

void MarkAnchorYByNode(FrameNode* frameNode, OffsetT<Dimension>& value, const RefPtr<ResourceObject>& resObj)
{
    ViewAbstract::MarkAnchorY(frameNode, value, resObj);
}

void MarkAnchorYByStack(FrameNode* /*frameNode*/, OffsetT<Dimension>& value, const RefPtr<ResourceObject>& resObj)
{
    ViewAbstract::MarkAnchorY(value, resObj);
}

/**
 * Calls the setter with a null resource object, which must register nothing, then with a resource object and
 * triggers the registered update callback on a cache miss, on a cache hit and with an RTL layout direction.
 */
void RunResourceSetter(const ResourceSetter& setter)
{
    auto resObj = AceType::MakeRefPtr<ResourceObject>("", "", -1);
    auto* stack = ViewStackProcessor::GetInstance();
    auto child = MakeChildNode();
    ASSERT_NE(child, nullptr);
    OffsetT<Dimension> value = { Dimension(1.0, DimensionUnit::PX), Dimension(2.0, DimensionUnit::PX) };
    // the stack variant reads the top node of the stack
    stack->ClearStack();
    stack->Push(child);
    setter(AceType::RawPtr(child), value, nullptr);
    setter(AceType::RawPtr(child), value, resObj);
    auto pattern = child->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnColorModeChange(0);
    pattern->OnColorModeChange(0);
    ViewAbstract::SetLayoutDirection(AceType::RawPtr(child), TextDirection::RTL);
    pattern->OnColorModeChange(0);
    stack->ClearStack();
}
} // namespace

class ViewAbstractTestResourceNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;
};

void ViewAbstractTestResourceNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->pipelineContext_ = PipelineBase::GetCurrentContext();
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    PipelineBase::GetCurrentContext()->SetThemeManager(themeManager);
    PipelineBase::GetCurrentContext()->SetEventManager(AceType::MakeRefPtr<EventManager>());
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<PopupTheme>()));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(AceType::MakeRefPtr<PopupTheme>()));
}

void ViewAbstractTestResourceNg::TearDownTestSuite()
{
    MockContainer::Current()->pipelineContext_ = nullptr;
    MockPipelineContext::TearDown();
}

void ViewAbstractTestResourceNg::SetUp()
{
    auto* stack = ViewStackProcessor::GetInstance();
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode("components", nodeId, []() { return AceType::MakeRefPtr<Pattern>(); });
    stack->Push(frameNode);
}

void ViewAbstractTestResourceNg::TearDown()
{
    auto* stack = ViewStackProcessor::GetInstance();
    if (stack) {
        stack->ClearStack();
    }
}

/**
 * @tc.name: ViewAbstractResourceTest001
 * @tc.desc: The update callback of SetPositionX covers cache miss and cache hit
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestResourceNg, ViewAbstractResourceTest001, TestSize.Level1)
{
    RunResourceSetter(SetPositionXByNode);
    RunResourceSetter(SetPositionXByStack);
}

/**
 * @tc.name: ViewAbstractResourceTest002
 * @tc.desc: The update callback of SetPositionY covers cache miss and cache hit
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestResourceNg, ViewAbstractResourceTest002, TestSize.Level1)
{
    RunResourceSetter(SetPositionYByNode);
    RunResourceSetter(SetPositionYByStack);
}

/**
 * @tc.name: ViewAbstractResourceTest003
 * @tc.desc: The update callback of SetOffsetX covers cache miss and cache hit
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestResourceNg, ViewAbstractResourceTest003, TestSize.Level1)
{
    RunResourceSetter(SetOffsetXByNode);
    RunResourceSetter(SetOffsetXByStack);
}

/**
 * @tc.name: ViewAbstractResourceTest004
 * @tc.desc: The update callback of SetOffsetY covers cache miss and cache hit
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestResourceNg, ViewAbstractResourceTest004, TestSize.Level1)
{
    RunResourceSetter(SetOffsetYByNode);
    RunResourceSetter(SetOffsetYByStack);
}

/**
 * @tc.name: ViewAbstractResourceTest005
 * @tc.desc: The update callback of MarkAnchorX covers cache miss, cache hit and both layout directions
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestResourceNg, ViewAbstractResourceTest005, TestSize.Level1)
{
    RunResourceSetter(MarkAnchorXByNode);
    RunResourceSetter(MarkAnchorXByStack);
}

/**
 * @tc.name: ViewAbstractResourceTest006
 * @tc.desc: The update callback of MarkAnchorY covers cache miss, cache hit and both layout directions
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestResourceNg, ViewAbstractResourceTest006, TestSize.Level1)
{
    RunResourceSetter(MarkAnchorYByNode);
    RunResourceSetter(MarkAnchorYByStack);
}

/**
 * @tc.name: ViewAbstractResourceTest008
 * @tc.desc: CheckLocalizedEdgeWidths maps start and end edges by layout direction and fills the missing edge
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestResourceNg, ViewAbstractResourceTest008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. LTR with the start and top edges set
     * @tc.expected: start is mapped to left and the missing right edge is filled with zero
     */
    BorderWidthProperty ltrWidth;
    ltrWidth.startDimen = Dimension(5.0, DimensionUnit::PX);
    ltrWidth.topDimen = Dimension(6.0, DimensionUnit::PX);
    ViewAbstract::CheckLocalizedEdgeWidths(ltrWidth, TextDirection::LTR);
    EXPECT_TRUE(ltrWidth.multiValued);
    ASSERT_NE(ltrWidth.leftDimen, std::nullopt);
    EXPECT_EQ(ltrWidth.leftDimen->Value(), 5.0f);
    ASSERT_NE(ltrWidth.rightDimen, std::nullopt);
    EXPECT_EQ(ltrWidth.rightDimen->Value(), 0.0f);
    ASSERT_NE(ltrWidth.topDimen, std::nullopt);
    EXPECT_EQ(ltrWidth.topDimen->Value(), 6.0f);
    EXPECT_EQ(ltrWidth.bottomDimen, std::nullopt);
    EXPECT_EQ(ltrWidth.endDimen, std::nullopt);

    /**
     * @tc.steps: step2. RTL with the end and bottom edges set
     * @tc.expected: end is mapped to left and the missing right edge is filled with zero
     */
    BorderWidthProperty rtlWidth;
    rtlWidth.endDimen = Dimension(7.0, DimensionUnit::PX);
    rtlWidth.bottomDimen = Dimension(8.0, DimensionUnit::PX);
    ViewAbstract::CheckLocalizedEdgeWidths(rtlWidth, TextDirection::RTL);
    EXPECT_TRUE(rtlWidth.multiValued);
    ASSERT_NE(rtlWidth.leftDimen, std::nullopt);
    EXPECT_EQ(rtlWidth.leftDimen->Value(), 7.0f);
    ASSERT_NE(rtlWidth.rightDimen, std::nullopt);
    EXPECT_EQ(rtlWidth.rightDimen->Value(), 0.0f);
    ASSERT_NE(rtlWidth.bottomDimen, std::nullopt);
    EXPECT_EQ(rtlWidth.bottomDimen->Value(), 8.0f);
    EXPECT_EQ(rtlWidth.topDimen, std::nullopt);
    EXPECT_EQ(rtlWidth.startDimen, std::nullopt);

    /**
     * @tc.steps: step3. LTR with the start and end edges set
     * @tc.expected: start is mapped to left, end is mapped to right and both keep their value
     */
    BorderWidthProperty bothWidth;
    bothWidth.startDimen = Dimension(5.0, DimensionUnit::PX);
    bothWidth.endDimen = Dimension(9.0, DimensionUnit::PX);
    ViewAbstract::CheckLocalizedEdgeWidths(bothWidth, TextDirection::LTR);
    ASSERT_NE(bothWidth.leftDimen, std::nullopt);
    EXPECT_EQ(bothWidth.leftDimen->Value(), 5.0f);
    ASSERT_NE(bothWidth.rightDimen, std::nullopt);
    EXPECT_EQ(bothWidth.rightDimen->Value(), 9.0f);

    /**
     * @tc.steps: step4. only the right edge is set
     * @tc.expected: the missing left edge is filled with zero
     */
    BorderWidthProperty rightWidth;
    rightWidth.rightDimen = Dimension(9.0, DimensionUnit::PX);
    ViewAbstract::CheckLocalizedEdgeWidths(rightWidth, TextDirection::LTR);
    ASSERT_NE(rightWidth.leftDimen, std::nullopt);
    EXPECT_EQ(rightWidth.leftDimen->Value(), 0.0f);
    ASSERT_NE(rightWidth.rightDimen, std::nullopt);
    EXPECT_EQ(rightWidth.rightDimen->Value(), 9.0f);

    /**
     * @tc.steps: step5. no edge is set
     * @tc.expected: nothing is filled in
     */
    BorderWidthProperty emptyWidth;
    ViewAbstract::CheckLocalizedEdgeWidths(emptyWidth, TextDirection::LTR);
    EXPECT_TRUE(emptyWidth.multiValued);
    EXPECT_EQ(emptyWidth.leftDimen, std::nullopt);
    EXPECT_EQ(emptyWidth.rightDimen, std::nullopt);
}

/**
 * @tc.name: ViewAbstractResourceTest009
 * @tc.desc: CheckLocalizedBorderColor maps start and end colors by layout direction
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestResourceNg, ViewAbstractResourceTest009, TestSize.Level1)
{
    /**
     * @tc.steps: step1. LTR with the start, end and top colors set
     * @tc.expected: start is mapped to left and end is mapped to right
     */
    NG::BorderColorProperty ltrColor;
    ltrColor.startColor = Color(0xff111111);
    ltrColor.endColor = Color(0xff222222);
    ltrColor.topColor = Color(0xff333333);
    ViewAbstract::CheckLocalizedBorderColor(ltrColor, TextDirection::LTR);
    EXPECT_EQ(ltrColor.leftColor, Color(0xff111111));
    EXPECT_EQ(ltrColor.rightColor, Color(0xff222222));
    EXPECT_EQ(ltrColor.topColor, Color(0xff333333));
    EXPECT_EQ(ltrColor.bottomColor, std::nullopt);
    EXPECT_EQ(ltrColor.startColor, Color(0xff111111));
    EXPECT_EQ(ltrColor.endColor, Color(0xff222222));

    /**
     * @tc.steps: step2. RTL with the start, end and bottom colors set
     * @tc.expected: start is mapped to right and end is mapped to left
     */
    NG::BorderColorProperty rtlColor;
    rtlColor.startColor = Color(0xff444444);
    rtlColor.endColor = Color(0xff555555);
    rtlColor.bottomColor = Color(0xff666666);
    ViewAbstract::CheckLocalizedBorderColor(rtlColor, TextDirection::RTL);
    EXPECT_EQ(rtlColor.leftColor, Color(0xff555555));
    EXPECT_EQ(rtlColor.rightColor, Color(0xff444444));
    EXPECT_EQ(rtlColor.topColor, std::nullopt);
    EXPECT_EQ(rtlColor.bottomColor, Color(0xff666666));
    EXPECT_EQ(rtlColor.startColor, Color(0xff444444));
    EXPECT_EQ(rtlColor.endColor, Color(0xff555555));
}

/**
 * @tc.name: ViewAbstractResourceTest010
 * @tc.desc: CheckLocalizedBorderRadiuses maps start and end corners by layout direction
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestResourceNg, ViewAbstractResourceTest010, TestSize.Level1)
{
    /**
     * @tc.steps: step1. LTR with every start and end corner set
     * @tc.expected: the start corners are mapped to the left corners and the end corners to the right corners
     */
    BorderRadiusProperty ltrRadius;
    ltrRadius.radiusTopStart = Dimension(5.0, DimensionUnit::PX);
    ltrRadius.radiusTopEnd = Dimension(6.0, DimensionUnit::PX);
    ltrRadius.radiusBottomStart = Dimension(7.0, DimensionUnit::PX);
    ltrRadius.radiusBottomEnd = Dimension(8.0, DimensionUnit::PX);
    ViewAbstract::CheckLocalizedBorderRadiuses(ltrRadius, TextDirection::LTR);
    ASSERT_NE(ltrRadius.radiusTopLeft, std::nullopt);
    EXPECT_EQ(ltrRadius.radiusTopLeft->Value(), 5.0f);
    ASSERT_NE(ltrRadius.radiusTopRight, std::nullopt);
    EXPECT_EQ(ltrRadius.radiusTopRight->Value(), 6.0f);
    ASSERT_NE(ltrRadius.radiusBottomLeft, std::nullopt);
    EXPECT_EQ(ltrRadius.radiusBottomLeft->Value(), 7.0f);
    ASSERT_NE(ltrRadius.radiusBottomRight, std::nullopt);
    EXPECT_EQ(ltrRadius.radiusBottomRight->Value(), 8.0f);

    /**
     * @tc.steps: step2. RTL with every start and end corner set
     * @tc.expected: the start corners are mapped to the right corners and the end corners to the left corners
     */
    BorderRadiusProperty rtlRadius;
    rtlRadius.radiusTopStart = Dimension(5.0, DimensionUnit::PX);
    rtlRadius.radiusTopEnd = Dimension(6.0, DimensionUnit::PX);
    rtlRadius.radiusBottomStart = Dimension(7.0, DimensionUnit::PX);
    rtlRadius.radiusBottomEnd = Dimension(8.0, DimensionUnit::PX);
    ViewAbstract::CheckLocalizedBorderRadiuses(rtlRadius, TextDirection::RTL);
    ASSERT_NE(rtlRadius.radiusTopRight, std::nullopt);
    EXPECT_EQ(rtlRadius.radiusTopRight->Value(), 5.0f);
    ASSERT_NE(rtlRadius.radiusTopLeft, std::nullopt);
    EXPECT_EQ(rtlRadius.radiusTopLeft->Value(), 6.0f);
    ASSERT_NE(rtlRadius.radiusBottomRight, std::nullopt);
    EXPECT_EQ(rtlRadius.radiusBottomRight->Value(), 7.0f);
    ASSERT_NE(rtlRadius.radiusBottomLeft, std::nullopt);
    EXPECT_EQ(rtlRadius.radiusBottomLeft->Value(), 8.0f);
}

/**
 * @tc.name: ViewAbstractResourceTest011
 * @tc.desc: CheckLocalizedMarginOrPadding maps start and end edges by layout direction and fills the missing edge
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestResourceNg, ViewAbstractResourceTest011, TestSize.Level1)
{
    /**
     * @tc.steps: step1. LTR with the start and top edges set
     * @tc.expected: start is mapped to left and the missing right edge is filled with zero
     */
    PaddingProperty ltrPadding;
    ltrPadding.start = CalcLength(Dimension(5.0, DimensionUnit::PX));
    ltrPadding.top = CalcLength(Dimension(6.0, DimensionUnit::PX));
    ViewAbstract::CheckLocalizedMarginOrPadding(ltrPadding, TextDirection::LTR);
    ASSERT_NE(ltrPadding.left, std::nullopt);
    EXPECT_EQ(ltrPadding.left.value().GetDimension().Value(), 5.0f);
    ASSERT_NE(ltrPadding.right, std::nullopt);
    EXPECT_EQ(ltrPadding.right.value().GetDimension().Value(), 0.0f);
    ASSERT_NE(ltrPadding.top, std::nullopt);
    EXPECT_EQ(ltrPadding.top.value().GetDimension().Value(), 6.0f);
    EXPECT_EQ(ltrPadding.bottom, std::nullopt);
    EXPECT_EQ(ltrPadding.end, std::nullopt);

    /**
     * @tc.steps: step2. RTL with the end and bottom edges set
     * @tc.expected: end is mapped to left and the missing right edge is filled with zero
     */
    PaddingProperty rtlPadding;
    rtlPadding.end = CalcLength(Dimension(7.0, DimensionUnit::PX));
    rtlPadding.bottom = CalcLength(Dimension(8.0, DimensionUnit::PX));
    ViewAbstract::CheckLocalizedMarginOrPadding(rtlPadding, TextDirection::RTL);
    ASSERT_NE(rtlPadding.left, std::nullopt);
    EXPECT_EQ(rtlPadding.left.value().GetDimension().Value(), 7.0f);
    ASSERT_NE(rtlPadding.right, std::nullopt);
    EXPECT_EQ(rtlPadding.right.value().GetDimension().Value(), 0.0f);
    ASSERT_NE(rtlPadding.bottom, std::nullopt);
    EXPECT_EQ(rtlPadding.bottom.value().GetDimension().Value(), 8.0f);
    EXPECT_EQ(rtlPadding.top, std::nullopt);
    EXPECT_EQ(rtlPadding.start, std::nullopt);

    /**
     * @tc.steps: step3. LTR with the start and end edges set
     * @tc.expected: start is mapped to left, end is mapped to right and both keep their value
     */
    PaddingProperty bothPadding;
    bothPadding.start = CalcLength(Dimension(5.0, DimensionUnit::PX));
    bothPadding.end = CalcLength(Dimension(9.0, DimensionUnit::PX));
    ViewAbstract::CheckLocalizedMarginOrPadding(bothPadding, TextDirection::LTR);
    ASSERT_NE(bothPadding.left, std::nullopt);
    EXPECT_EQ(bothPadding.left.value().GetDimension().Value(), 5.0f);
    ASSERT_NE(bothPadding.right, std::nullopt);
    EXPECT_EQ(bothPadding.right.value().GetDimension().Value(), 9.0f);

    /**
     * @tc.steps: step4. only the right edge is set
     * @tc.expected: the missing left edge is filled with zero
     */
    PaddingProperty rightPadding;
    rightPadding.right = CalcLength(Dimension(9.0, DimensionUnit::PX));
    ViewAbstract::CheckLocalizedMarginOrPadding(rightPadding, TextDirection::LTR);
    ASSERT_NE(rightPadding.left, std::nullopt);
    EXPECT_EQ(rightPadding.left.value().GetDimension().Value(), 0.0f);
    ASSERT_NE(rightPadding.right, std::nullopt);
    EXPECT_EQ(rightPadding.right.value().GetDimension().Value(), 9.0f);

    /**
     * @tc.steps: step5. no edge is set
     * @tc.expected: nothing is filled in
     */
    PaddingProperty emptyPadding;
    ViewAbstract::CheckLocalizedMarginOrPadding(emptyPadding, TextDirection::LTR);
    EXPECT_EQ(emptyPadding.left, std::nullopt);
    EXPECT_EQ(emptyPadding.right, std::nullopt);
}

/**
 * @tc.name: ViewAbstractResourceTest012
 * @tc.desc: CheckPositionOrOffsetLocalizedEdges leaves edges without start and end untouched and maps them otherwise
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestResourceNg, ViewAbstractResourceTest012, TestSize.Level1)
{
    /**
     * @tc.steps: step1. neither start nor end is set
     * @tc.expected: the edges are left untouched
     */
    EdgesParam plainEdges;
    plainEdges.left = Dimension(3.0, DimensionUnit::PX);
    plainEdges.top = Dimension(4.0, DimensionUnit::PX);
    ViewAbstract::CheckPositionOrOffsetLocalizedEdges(plainEdges, TextDirection::LTR);
    EXPECT_EQ(plainEdges.left, Dimension(3.0, DimensionUnit::PX));
    EXPECT_EQ(plainEdges.top, Dimension(4.0, DimensionUnit::PX));
    EXPECT_EQ(plainEdges.right, std::nullopt);

    /**
     * @tc.steps: step2. LTR with the start, top and right edges set
     * @tc.expected: start is mapped to left and top is kept
     */
    EdgesParam ltrEdges;
    ltrEdges.start = Dimension(5.0, DimensionUnit::PX);
    ltrEdges.top = Dimension(6.0, DimensionUnit::PX);
    ltrEdges.right = Dimension(9.0, DimensionUnit::PX);
    ViewAbstract::CheckPositionOrOffsetLocalizedEdges(ltrEdges, TextDirection::LTR);
    EXPECT_EQ(ltrEdges.start, Dimension(5.0, DimensionUnit::PX));
    EXPECT_EQ(ltrEdges.left, Dimension(5.0, DimensionUnit::PX));
    EXPECT_EQ(ltrEdges.right, Dimension(9.0, DimensionUnit::PX));
    EXPECT_EQ(ltrEdges.top, Dimension(6.0, DimensionUnit::PX));
    EXPECT_EQ(ltrEdges.bottom, std::nullopt);
    EXPECT_EQ(ltrEdges.end, std::nullopt);

    /**
     * @tc.steps: step3. RTL with the end and bottom edges set
     * @tc.expected: end is mapped to left and bottom is kept
     */
    EdgesParam rtlEdges;
    rtlEdges.end = Dimension(7.0, DimensionUnit::PX);
    rtlEdges.bottom = Dimension(8.0, DimensionUnit::PX);
    ViewAbstract::CheckPositionOrOffsetLocalizedEdges(rtlEdges, TextDirection::RTL);
    EXPECT_EQ(rtlEdges.end, Dimension(7.0, DimensionUnit::PX));
    EXPECT_EQ(rtlEdges.left, Dimension(7.0, DimensionUnit::PX));
    EXPECT_EQ(rtlEdges.right, std::nullopt);
    EXPECT_EQ(rtlEdges.top, std::nullopt);
    EXPECT_EQ(rtlEdges.bottom, Dimension(8.0, DimensionUnit::PX));
    EXPECT_EQ(rtlEdges.start, std::nullopt);
}
} // namespace OHOS::Ace::NG
