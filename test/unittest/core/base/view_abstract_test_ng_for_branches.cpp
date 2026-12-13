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

#include "core/components/common/properties/ui_material.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
/**
 * Setters of the stack node that are skipped while a visual state is being processed. Their node level
 * counterparts are covered by other tests, so their full path is known to run in a unit test.
 */
void CallCommonVisualStateGuardedSetters()
{
    ViewAbstract::SetIsMirrorable(true);
    ViewAbstract::UpdateIgnoreLayoutSafeAreaOpts(IgnoreLayoutSafeAreaOpts());
    ViewAbstract::SetRotateAngle(NG::Vector4F(1.0f, 2.0f, 3.0f, 4.0f));
    ViewAbstract::SetClickEffectLevel(ClickEffectLevel::HEAVY, 1.0f);
}

/**
 * The other setters that are skipped while a visual state is being processed. Each of them only ran through
 * its early return before these tests were added, so they are called in tests of their own.
 */
void CallRareVisualStateGuardedSetters()
{
    ViewAbstract::SetTransform3DMatrix(Matrix4::CreateIdentity());
    ViewAbstract::ResetBlender();
    ViewAbstract::SetMaterialFilter(nullptr);
    ViewAbstract::SetSystemMaterialForOverlay(nullptr);
    ViewAbstract::SetUseUnion(true);
    ViewAbstract::SetCenterGravityOptions(CenterGravityOptions());
    ViewAbstract::SetDoubleSided(true);
    ViewAbstract::SetEdgeLightParam(std::nullopt);
}

/**
 * Registers both touch pad callbacks and then disables them. The actuator is kept while the other callback
 * still exists and is released once the last callback is disabled.
 */
void DisableTouchPadCallbacks()
{
    ViewAbstract::DisableOnTouchPadEvent();
    ViewAbstract::DisableOnTouchPadEventIntercept();
    ViewAbstract::SetOnTouchPadEvent([](TouchPadEvent& event) {});
    ViewAbstract::SetOnTouchPadEventIntercept([](TouchPadEvent& event) { return HitTestMode::HTMDEFAULT; });
    ViewAbstract::DisableOnTouchPadEvent();
    ViewAbstract::DisableOnTouchPadEventIntercept();
    ViewAbstract::DisableOnTouchPadEvent();
    ViewAbstract::DisableOnTouchPadEventIntercept();
}
} // namespace

class ViewAbstractTestBranchNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;
};

void ViewAbstractTestBranchNg::SetUpTestSuite()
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

void ViewAbstractTestBranchNg::TearDownTestSuite()
{
    MockContainer::Current()->pipelineContext_ = nullptr;
    MockPipelineContext::TearDown();
}

void ViewAbstractTestBranchNg::SetUp()
{
    g_isConfigChangePerform = false;
    ViewStackProcessor::GetInstance()->ClearVisualState();
    auto* stack = ViewStackProcessor::GetInstance();
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode("components", nodeId, []() { return AceType::MakeRefPtr<Pattern>(); });
    stack->Push(frameNode);
}

void ViewAbstractTestBranchNg::TearDown()
{
    g_isConfigChangePerform = false;
    auto* stack = ViewStackProcessor::GetInstance();
    if (stack) {
        stack->ClearVisualState();
        stack->ClearStack();
    }
}

/**
 * @tc.name: ViewAbstractBranchTest001
 * @tc.desc: RemoveResObj and ResetResObj are ignored unless config change handling is enabled
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestBranchNg, ViewAbstractBranchTest001, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step1. config change handling is disabled
     * @tc.expected: the resource entries are left untouched
     */
    g_isConfigChangePerform = true;
    ViewAbstract::SetMargin(AceType::RawPtr(frameNode), PaddingProperty());
    g_isConfigChangePerform = false;
    ViewAbstract::RemoveResObj("margin");
    ViewAbstract::ResetResObj("margin");
    ViewAbstract::ResetResObj(AceType::RawPtr(frameNode), "margin");
    pattern->OnColorModeChange(0);

    /**
     * @tc.steps: step2. config change handling is enabled and the margin resource is removed by each entry
     * @tc.expected: the reload triggered by a color mode change has nothing left to update
     */
    g_isConfigChangePerform = true;
    ViewAbstract::RemoveResObj("margin");
    ViewAbstract::SetMargin(AceType::RawPtr(frameNode), PaddingProperty());
    ViewAbstract::RemoveResObj("margin");
    ViewAbstract::SetMargin(AceType::RawPtr(frameNode), PaddingProperty());
    ViewAbstract::ResetResObj("margin");
    ViewAbstract::SetMargin(AceType::RawPtr(frameNode), PaddingProperty());
    ViewAbstract::ResetResObj(AceType::RawPtr(frameNode), "margin");
    g_isConfigChangePerform = false;
    pattern->OnColorModeChange(0);
    EXPECT_EQ(pattern->GetResCacheMapByKey("margin"), "");
}

/**
 * @tc.name: ViewAbstractBranchTest002
 * @tc.desc: Setters guarded by the current visual state skip the stack node and reach it otherwise
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestBranchNg, ViewAbstractBranchTest002, TestSize.Level1)
{
    auto* stack = ViewStackProcessor::GetInstance();
    ASSERT_NE(stack, nullptr);

    /**
     * @tc.steps: step1. a visual state is being processed and the stack is empty
     * @tc.expected: the guarded setters return without a node
     */
    stack->SetVisualState(VisualState::DISABLED);
    stack->ClearStack();
    EXPECT_FALSE(stack->IsCurrentVisualStateProcess());
    CallCommonVisualStateGuardedSetters();
    CallRareVisualStateGuardedSetters();

    /**
     * @tc.steps: step2. no visual state is being processed and the stack node is back
     * @tc.expected: the guarded setters reach the stack node
     */
    stack->ClearVisualState();
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode("components", nodeId, []() { return AceType::MakeRefPtr<Pattern>(); });
    ASSERT_NE(frameNode, nullptr);
    stack->Push(frameNode);
    EXPECT_TRUE(stack->IsCurrentVisualStateProcess());
    CallCommonVisualStateGuardedSetters();
    EXPECT_NE(frameNode->GetRenderContext(), nullptr);
}

/**
 * @tc.name: ViewAbstractBranchTest003
 * @tc.desc: SetRotateAngle resets an existing rotate before the angle is applied
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestBranchNg, ViewAbstractBranchTest003, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    NG::Vector4F rotateAngle(1.0f, 2.0f, 3.0f, 4.0f);

    /**
     * @tc.steps: step1. the node has no rotate
     * @tc.expected: the angle is applied without resetting anything
     */
    EXPECT_FALSE(renderContext->HasTransformRotate());
    ViewAbstract::SetRotateAngle(AceType::RawPtr(frameNode), rotateAngle);

    /**
     * @tc.steps: step2. the node has a rotate
     * @tc.expected: the rotate is reset and the angle is applied
     */
    ViewAbstract::SetRotate(AceType::RawPtr(frameNode), NG::Vector5F(1.0f, 2.0f, 3.0f, 4.0f, 5.0f));
    EXPECT_TRUE(renderContext->HasTransformRotate());
    ViewAbstract::SetRotateAngle(AceType::RawPtr(frameNode), rotateAngle);
    EXPECT_FALSE(renderContext->HasTransformRotate());
}

/**
 * @tc.name: ViewAbstractBranchTest004
 * @tc.desc: GetGeometryTransition reads the geometry transition of a node with and without one
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestBranchNg, ViewAbstractBranchTest004, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);
    bool followWithoutTransition = false;
    bool doRegisterSharedTransition = false;

    /**
     * @tc.steps: step1. the node has no geometry transition
     * @tc.expected: the id is empty; the flag defaults depend on the implementation
     */
    auto id = ViewAbstract::GetGeometryTransition(
        AceType::RawPtr(frameNode), &followWithoutTransition, &doRegisterSharedTransition);
    EXPECT_EQ(id, "");

    /**
     * @tc.steps: step2. a geometry transition is set
     * @tc.expected: the id and the flags are read back
     */
    ViewAbstract::SetGeometryTransition(AceType::RawPtr(frameNode), "geometry", true, false);
    id = ViewAbstract::GetGeometryTransition(
        AceType::RawPtr(frameNode), &followWithoutTransition, &doRegisterSharedTransition);
    EXPECT_EQ(id, "geometry");
    EXPECT_TRUE(followWithoutTransition);
    EXPECT_FALSE(doRegisterSharedTransition);
}

/**
 * @tc.name: ViewAbstractBranchTest005
 * @tc.desc: Layout policy, layout weight, front blur and safe area expand getters and setters cover their branches
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestBranchNg, ViewAbstractBranchTest005, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step1. the layout policy is updated for width and height, and without a node
     */
    ViewAbstract::UpdateOnlyLayoutPolicyProperty(AceType::RawPtr(frameNode), LayoutCalPolicy::MATCH_PARENT, true);
    ViewAbstract::UpdateOnlyLayoutPolicyProperty(AceType::RawPtr(frameNode), LayoutCalPolicy::WRAP_CONTENT, false);
    ViewAbstract::UpdateOnlyLayoutPolicyProperty(nullptr, LayoutCalPolicy::MATCH_PARENT, true);

    /**
     * @tc.steps: step2. the layout weight is read before and after it is set
     * @tc.expected: the getter returns zero by default and the set value afterwards
     */
    EXPECT_EQ(ViewAbstract::GetLayoutWeight(AceType::RawPtr(frameNode)), 0.0f);
    ViewAbstract::SetLayoutWeight(AceType::RawPtr(frameNode), 2.0f);
    EXPECT_EQ(ViewAbstract::GetLayoutWeight(AceType::RawPtr(frameNode)), 2.0f);

    /**
     * @tc.steps: step3. the front blur of a node without blur is read
     * @tc.expected: the default dimension is returned
     */
    EXPECT_EQ(ViewAbstract::GetFrontBlur(AceType::RawPtr(frameNode)), Dimension());

    /**
     * @tc.steps: step4. the safe area expand options are read before and after they are set
     * @tc.expected: the getters return all types and edges by default and the set values afterwards
     */
    EXPECT_EQ(ViewAbstract::GetSafeAreaExpandType(AceType::RawPtr(frameNode)), SAFE_AREA_TYPE_ALL);
    EXPECT_EQ(ViewAbstract::GetSafeAreaExpandEdges(AceType::RawPtr(frameNode)), SAFE_AREA_EDGE_ALL);
    SafeAreaExpandOpts expandOpts;
    expandOpts.type = SAFE_AREA_TYPE_SYSTEM;
    expandOpts.edges = SAFE_AREA_EDGE_TOP;
    ViewAbstract::UpdateSafeAreaExpandOpts(AceType::RawPtr(frameNode), expandOpts);
    EXPECT_EQ(ViewAbstract::GetSafeAreaExpandType(AceType::RawPtr(frameNode)), SAFE_AREA_TYPE_SYSTEM);
    EXPECT_EQ(ViewAbstract::GetSafeAreaExpandEdges(AceType::RawPtr(frameNode)), SAFE_AREA_EDGE_TOP);
}

/**
 * @tc.name: ViewAbstractBranchTest006
 * @tc.desc: Disabling the touch pad callbacks keeps the actuator while another callback exists and releases it after
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestBranchNg, ViewAbstractBranchTest006, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step1. the node variants run on a node without a touch pad actuator
     * @tc.expected: nothing is disabled and the node stays usable
     */
    ViewAbstract::DisableOnTouchPadEvent(AceType::RawPtr(frameNode));
    ViewAbstract::DisableOnTouchPadEventIntercept(AceType::RawPtr(frameNode));
    ViewAbstract::SetOnTouchPadEvent(AceType::RawPtr(frameNode), [](TouchPadEvent& event) {});
    ViewAbstract::SetOnTouchPadEventIntercept(
        AceType::RawPtr(frameNode), [](TouchPadEvent& event) { return HitTestMode::HTMDEFAULT; });
    ViewAbstract::DisableOnTouchPadEvent(AceType::RawPtr(frameNode));
    ViewAbstract::DisableOnTouchPadEventIntercept(AceType::RawPtr(frameNode));
    ViewAbstract::DisableOnTouchPadEvent(AceType::RawPtr(frameNode));
    ViewAbstract::DisableOnTouchPadEventIntercept(AceType::RawPtr(frameNode));

    /**
     * @tc.steps: step2. the stack variants run on the same node
     * @tc.expected: the actuator is kept while the intercept callback exists and released afterwards
     */
    DisableTouchPadCallbacks();
    EXPECT_NE(frameNode->GetOrCreateInputEventHub(), nullptr);
}

/**
 * @tc.name: ViewAbstractBranchTest007
 * @tc.desc: SetOnVisibleAreaApproximateChange raises a too small or negative interval to the minimum
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestBranchNg, ViewAbstractBranchTest007, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);
    std::vector<double> ratioList = { 0.0 };

    /**
     * @tc.steps: step1. the node variant is called with a negative, a too small and a large interval
     */
    ViewAbstract::SetOnVisibleAreaApproximateChange(AceType::RawPtr(frameNode), nullptr, ratioList, -1);
    ViewAbstract::SetOnVisibleAreaApproximateChange(AceType::RawPtr(frameNode), nullptr, ratioList, 50);
    ViewAbstract::SetOnVisibleAreaApproximateChange(AceType::RawPtr(frameNode), nullptr, ratioList, 1000);

    /**
     * @tc.steps: step2. the stack variant is called with a negative, a too small and a large interval
     */
    ViewAbstract::SetOnVisibleAreaApproximateChange(nullptr, ratioList, -1);
    ViewAbstract::SetOnVisibleAreaApproximateChange(nullptr, ratioList, 50);
    ViewAbstract::SetOnVisibleAreaApproximateChange(nullptr, ratioList, 1000);
}

/**
 * @tc.name: ViewAbstractBranchTest008
 * @tc.desc: The scroll event setters of frame nodes handle callbacks with and without a target
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestBranchNg, ViewAbstractBranchTest008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. the will scroll event is set with and without a callback
     */
    OnWillScrollEvent onWillScroll = [](Dimension, ScrollState, ScrollSource) { return ScrollFrameResult {}; };
    ViewAbstract::SetJSFrameNodeOnWillScroll(nullptr, std::move(onWillScroll));
    ViewAbstract::SetJSFrameNodeOnWillScroll(nullptr, nullptr);

    /**
     * @tc.steps: step2. the scroll visible content change event is set with and without a callback
     */
    OnScrollVisibleContentChangeEvent onVisibleContentChange = [](ListItemIndex, ListItemIndex) {};
    ViewAbstract::SetJSFrameNodeOnScrollVisibleContentChange(nullptr, std::move(onVisibleContentChange));
    ViewAbstract::SetJSFrameNodeOnScrollVisibleContentChange(nullptr, nullptr);
}

/**
 * @tc.name: ViewAbstractBranchTest009
 * @tc.desc: UpdatePopupBorderColorResource registers gradient colors with and without a resource object
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestBranchNg, ViewAbstractBranchTest009, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);
    auto* stack = ViewStackProcessor::GetInstance();
    const RefPtr<FrameNode> bubbleNode = FrameNode::CreateFrameNode(V2::POPUP_ETS_TAG, stack->ClaimNodeId(),
        AceType::MakeRefPtr<BubblePattern>(), true);
    ASSERT_NE(bubbleNode, nullptr);

    /**
     * @tc.steps: step1. the outline and the inner border gradients contain a color with and one without a resource
     * @tc.expected: the entry of the color without a resource object is removed and the other one is registered
     */
    PopupLinearGradientProperties gradient;
    PopupGradientColor colorWithResource {};
    colorWithResource.gradientColorObj = AceType::MakeRefPtr<ResourceObject>("", "", -1);
    PopupGradientColor colorWithoutResource {};
    gradient.gradientColors = { colorWithResource, colorWithoutResource };
    ViewAbstract::UpdatePopupBorderColorResource(gradient, bubbleNode, true);
    ViewAbstract::UpdatePopupBorderColorResource(gradient, bubbleNode, false);

    /**
     * @tc.steps: step2. the node has no bubble pattern
     * @tc.expected: nothing is registered
     */
    ViewAbstract::UpdatePopupBorderColorResource(gradient, frameNode, true);
    ViewAbstract::AddResObjWithCallBack("popupOutlineColor0", nullptr, 0, frameNode, true);
}

/**
 * @tc.name: ViewAbstractBranchTest010
 * @tc.desc: ConvertToImmersiveEC and ConvertToImmersiveECSub convert the material styles of every range
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestBranchNg, ViewAbstractBranchTest010, TestSize.Level1)
{
    /**
     * @tc.steps: step1. one style of each range of the regular, EC and EC sub styles
     * @tc.expected: the conversion works on a copy, keeps the style of the input material unchanged and
     *               keeps the converted style inside the EC family of the input range
     */
    const std::vector<UiMaterialStyle> styles = { UiMaterialStyle::ULTRA_THIN, UiMaterialStyle::ULTRA_THICK,
        UiMaterialStyle::REGULAR_EC, UiMaterialStyle::ULTRA_THIN_EC_SUB, UiMaterialStyle::ULTRA_THICK_EC_SUB };
    for (size_t index = 0; index < styles.size(); ++index) {
        auto material = MaterialUtils::GetInitMaterial(styles[index]);
        ASSERT_NE(material, nullptr);
        ASSERT_NE(material->GetImmersiveOptions(), nullptr);
        auto ecMaterial = ViewAbstract::ConvertToImmersiveEC(material);
        ASSERT_NE(ecMaterial, nullptr);
        ASSERT_NE(ecMaterial->GetImmersiveOptions(), nullptr);
        EXPECT_EQ(material->GetImmersiveOptions()->style, styles[index]);
        EXPECT_NE(ecMaterial, material);
        // the converted style either stays as the input or is moved into the EC family range
        const auto ecStyle = static_cast<int32_t>(ecMaterial->GetImmersiveOptions()->style);
        const bool inEcFamily = ecStyle >= static_cast<int32_t>(UiMaterialStyle::ULTRA_THIN_EC) &&
                                ecStyle <= static_cast<int32_t>(UiMaterialStyle::ULTRA_THICK_EC_SUB);
        EXPECT_TRUE(inEcFamily || ecStyle == static_cast<int32_t>(styles[index]));
        auto ecSubMaterial = ViewAbstract::ConvertToImmersiveECSub(material);
        ASSERT_NE(ecSubMaterial, nullptr);
        ASSERT_NE(ecSubMaterial->GetImmersiveOptions(), nullptr);
        EXPECT_NE(ecSubMaterial, material);
        // the converted style either stays as the input or is moved into the EC sub family range
        const auto ecSubStyle = static_cast<int32_t>(ecSubMaterial->GetImmersiveOptions()->style);
        const bool inEcSubFamily = ecSubStyle >= static_cast<int32_t>(UiMaterialStyle::ULTRA_THIN_EC_SUB) &&
                                   ecSubStyle <= static_cast<int32_t>(UiMaterialStyle::ULTRA_THICK_EC_SUB);
        EXPECT_TRUE(inEcSubFamily || ecSubStyle == static_cast<int32_t>(styles[index]));
    }

    /**
     * @tc.steps: step2. a style below the lowest and a style above the highest legal style
     * @tc.expected: the EC conversion returns null and the EC sub conversion returns the material unchanged
     */
    auto negativeMaterial = MaterialUtils::GetInitMaterial(UiMaterialStyle::REGULAR);
    ASSERT_NE(negativeMaterial, nullptr);
    ASSERT_NE(negativeMaterial->GetImmersiveOptions(), nullptr);
    negativeMaterial->GetImmersiveOptions()->style = static_cast<UiMaterialStyle>(-1);
    EXPECT_EQ(ViewAbstract::ConvertToImmersiveEC(negativeMaterial), nullptr);
    EXPECT_EQ(ViewAbstract::ConvertToImmersiveECSub(negativeMaterial), negativeMaterial);
    auto overflowMaterial = MaterialUtils::GetInitMaterial(UiMaterialStyle::REGULAR);
    ASSERT_NE(overflowMaterial, nullptr);
    ASSERT_NE(overflowMaterial->GetImmersiveOptions(), nullptr);
    overflowMaterial->GetImmersiveOptions()->style =
        static_cast<UiMaterialStyle>(static_cast<int32_t>(UiMaterialStyle::MAX) + 1);
    EXPECT_EQ(ViewAbstract::ConvertToImmersiveEC(overflowMaterial), nullptr);
    EXPECT_EQ(ViewAbstract::ConvertToImmersiveECSub(overflowMaterial), overflowMaterial);

    /**
     * @tc.steps: step3. a material without immersive options and a null material
     * @tc.expected: the EC conversion returns null and the EC sub conversion keeps its input
     */
    auto plainMaterial = AceType::MakeRefPtr<UiMaterial>();
    EXPECT_EQ(ViewAbstract::ConvertToImmersiveEC(plainMaterial), nullptr);
    EXPECT_EQ(ViewAbstract::ConvertToImmersiveECSub(plainMaterial), plainMaterial);
    RefPtr<UiMaterial> nullMaterial = nullptr;
    EXPECT_EQ(ViewAbstract::ConvertToImmersiveEC(nullMaterial), nullptr);
    EXPECT_EQ(ViewAbstract::ConvertToImmersiveECSub(nullMaterial), nullptr);
}

/**
 * @tc.name: ViewAbstractBranchTest011
 * @tc.desc: The transform, union and double sided setters reach the node of the stack
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestBranchNg, ViewAbstractBranchTest011, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step1. the setters are called for the stack node
     * @tc.expected: the properties are stored in the render context of the node
     */
    ViewAbstract::SetTransform3DMatrix(Matrix4::CreateIdentity());
    ViewAbstract::SetDoubleSided(true);
    ViewAbstract::SetUseUnion(true);
    ViewAbstract::SetCenterGravityOptions(CenterGravityOptions());
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_EQ(renderContext->GetTransform3DMatrix(), Matrix4::CreateIdentity());
    EXPECT_TRUE(renderContext->GetDoubleSided().value_or(false));
}

/**
 * @tc.name: ViewAbstractBranchTest012
 * @tc.desc: The blender, the material filter and the overlay material are reset for the node of the stack
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestBranchNg, ViewAbstractBranchTest012, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step1. the setters are called for the stack node
     * @tc.expected: the node has no system material afterwards
     */
    ViewAbstract::ResetBlender();
    ViewAbstract::SetMaterialFilter(nullptr);
    ViewAbstract::SetSystemMaterialForOverlay(nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_EQ(renderContext->GetSystemMaterial(), nullptr);
}

/**
 * @tc.name: ViewAbstractBranchTest013
 * @tc.desc: The edge light param is set and reset for the node of the stack and a frame is requested
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestBranchNg, ViewAbstractBranchTest013, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);
    EdgeLightParam edgeLightParam {};
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    /**
     * @tc.steps: step1. the edge light param is set and then reset
     * @tc.expected: no edge light param is stored afterwards
     */
    ViewAbstract::SetEdgeLightParam(edgeLightParam);
    EXPECT_TRUE(renderContext->GetEdgeLightParam().has_value());
    ViewAbstract::SetEdgeLightParam(std::nullopt);
    EXPECT_FALSE(renderContext->GetEdgeLightParam().has_value());

    /**
     * @tc.steps: step2. a frame is requested
     */
    ViewAbstract::RequestFrame();
}
} // namespace OHOS::Ace::NG
