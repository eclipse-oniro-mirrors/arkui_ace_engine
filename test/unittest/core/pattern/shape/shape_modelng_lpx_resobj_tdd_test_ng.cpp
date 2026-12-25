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

#ifndef ACE_HOST_PRODUCT
// Keep the private/protected access hack for device builds; host builds use -fno-access-control instead.
#define private public
#define protected public
#endif
#include <memory>
#include <optional>
#include <vector>

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/base/image/mock_pixel_map.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_resource_adapter_v2.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/geometry/dimension.h"
#include "base/geometry/ng/image_mesh.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/common/container.h"
#include "core/common/resource/resource_object.h"
#include "core/common/resource/resource_parse_utils.h"
#include "core/components/common/properties/color.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/shape/shape_container_paint_property.h"
#include "core/components_ng/pattern/shape/shape_container_pattern.h"
#include "core/components_ng/pattern/shape/shape_model_ng.h"
#include "core/components_ng/pattern/shape/shape_paint_property.h"
#include "core/components_v2/inspector/inspector_constants.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t ID_DIM_VIEWPORT_TOP = 2121;
constexpr int32_t ID_DIM_VIEWPORT_WIDTH = 2122;
constexpr int32_t ID_DIM_VIEWPORT_HEIGHT = 2123;
constexpr int32_t ID_DIM_DASH_ARRAY = 2124;
constexpr int32_t ID_DIM_NEGATIVE_STROKE_WIDTH = 2125;
constexpr double VIEWPORT_LEFT_LPX_VALUE = 11.0;
constexpr double VIEWPORT_TOP_LPX_VALUE = 12.0;
constexpr double VIEWPORT_WIDTH_LPX_VALUE = 13.0;
constexpr double VIEWPORT_HEIGHT_LPX_VALUE = 14.0;
constexpr double VIEWPORT_LEFT_VP_VALUE = 21.0;
constexpr double VIEWPORT_TOP_VP_VALUE = 22.0;
constexpr double VIEWPORT_WIDTH_VP_VALUE = 23.0;
constexpr double VIEWPORT_HEIGHT_VP_VALUE = 24.0;
constexpr double MOCK_VIEWPORT_TOP = 32.0;
constexpr double MOCK_VIEWPORT_WIDTH = 33.0;
constexpr double MOCK_VIEWPORT_HEIGHT = 34.0;
constexpr double FALLBACK_TOP_VALUE = 42.0;
constexpr double FALLBACK_WIDTH_VALUE = 43.0;
constexpr double FALLBACK_HEIGHT_VALUE = 44.0;
constexpr double PRESET_VIEWBOX_LEFT = 51.0;
constexpr double PRESET_VIEWBOX_TOP = 52.0;
constexpr double PRESET_VIEWBOX_WIDTH = 53.0;
constexpr double PRESET_VIEWBOX_HEIGHT = 54.0;
constexpr double PRESET_DASH_FIRST = 61.0;
constexpr double PRESET_DASH_SECOND = 62.0;
constexpr double DASH_SEGMENT_FIRST = 63.0;
constexpr double DASH_SEGMENT_SECOND = 64.0;
constexpr double MOCK_DASH_VALUE = 71.0;
constexpr double NEGATIVE_STROKE_WIDTH_RESOURCE = -2.0;
constexpr int32_t MESH_COLUMN_COUNT = 2;
constexpr int32_t MESH_ROW_COUNT = 1;
constexpr double STROKE_DASH_ARRAY_FIRST = 1.5;
constexpr double STROKE_DASH_ARRAY_SECOND = 2.5;
constexpr double STROKE_DASH_OFFSET_VALUE = 7.5;
constexpr int32_t STROKE_LINE_CAP_VALUE = 2;
constexpr int32_t STROKE_LINE_JOIN_VALUE = 1;
constexpr double STROKE_MITER_LIMIT_VALUE = 6.25;
constexpr double FILL_OPACITY_VALUE = 0.7;
constexpr double STROKE_OPACITY_VALUE = 0.8;
constexpr double STROKE_WIDTH_VALUE = 9.5;
constexpr int32_t STROKE_LINE_CAP_DEFAULT = 0;
constexpr int32_t STROKE_LINE_JOIN_DEFAULT = 0;
constexpr double STROKE_MITER_LIMIT_DEFAULT = 4.0;
constexpr double OPACITY_DEFAULT = 1.0;
const Color STROKE_TEST_COLOR = Color(0xFF123456);
const Color FILL_TEST_COLOR = Color(0xFF654321);
const std::vector<float> IMAGE_MESH_VALUE = { 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f };

// Restores g_isConfigChangePerform even when an ASSERT aborts the case body.
class ConfigChangePerformGuard {
public:
    explicit ConfigChangePerformGuard(bool enabled) : backup_(g_isConfigChangePerform)
    {
        g_isConfigChangePerform = enabled;
    }
    ~ConfigChangePerformGuard()
    {
        g_isConfigChangePerform = backup_;
    }
    ConfigChangePerformGuard(const ConfigChangePerformGuard&) = delete;
    ConfigChangePerformGuard& operator=(const ConfigChangePerformGuard&) = delete;

private:
    bool backup_ = false;
};

// Restores the MockContainer api target version on scope exit.
class ApiVersionGuard {
public:
    explicit ApiVersionGuard(int32_t targetVersion) : backup_(MockContainer::Current()->GetApiTargetVersion())
    {
        MockContainer::Current()->SetApiTargetVersion(targetVersion);
    }
    ~ApiVersionGuard()
    {
        MockContainer::Current()->SetApiTargetVersion(backup_);
    }
    ApiVersionGuard(const ApiVersionGuard&) = delete;
    ApiVersionGuard& operator=(const ApiVersionGuard&) = delete;

private:
    int32_t backup_ = 0;
};

struct ShapeContainerNodeBundle {
    RefPtr<FrameNode> frameNode;
    RefPtr<ShapeContainerPattern> pattern;
    RefPtr<ShapeContainerPaintProperty> paintProperty;
};

// ShapeModelNG::Create leaves the node on the ViewStack, so the stack is drained by Finish
// inside the helper.
ShapeContainerNodeBundle CreateShapeContainerNodeBundle()
{
    ShapeContainerNodeBundle bundle;
    ShapeModelNG().Create();
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    bundle.frameNode = AceType::DynamicCast<FrameNode>(element);
    EXPECT_NE(bundle.frameNode, nullptr);
    if (bundle.frameNode) {
        bundle.paintProperty = bundle.frameNode->GetPaintProperty<ShapeContainerPaintProperty>();
        bundle.pattern = bundle.frameNode->GetPattern<ShapeContainerPattern>();
    }
    EXPECT_NE(bundle.paintProperty, nullptr);
    EXPECT_NE(bundle.pattern, nullptr);
    return bundle;
}

// Node stays on the ViewStack so the ViewStack-flavoured model setters resolve it as the main frame.
RefPtr<FrameNode> CreateShapeOnStack()
{
    ShapeModelNG().Create();
    auto element = ViewStackProcessor::GetInstance()->GetMainElementNode();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    EXPECT_NE(frameNode, nullptr);
    return frameNode;
}

// GetPaintPropertyPtr goes through the CastComponentPtr static_cast fast path which does not
// runtime-check the type, so the generic paint property of a bare Column node would be
// mis-cast to a non-null pointer; nulling it keeps the setters a safe no-op on the Column node.
RefPtr<FrameNode> CreateColumnFrameNode()
{
    auto nodeId = ViewStackProcessor::GetInstance()->ClaimNodeId();
    auto frameNode = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, nodeId, AceType::MakeRefPtr<NG::Pattern>());
    EXPECT_NE(frameNode, nullptr);
    if (frameNode) {
        frameNode->paintProperty_ = nullptr;
    }
    return frameNode;
}

RefPtr<ResourceObject> CreateInvalidResObj()
{
    return AceType::MakeRefPtr<ResourceObject>("", "", 0);
}

RefPtr<ResourceObject> CreateFloatResObj(int32_t resId)
{
    std::vector<ResourceObjectParams> params;
    return AceType::MakeRefPtr<ResourceObject>(
        resId, static_cast<int32_t>(ResourceType::FLOAT), params, "", "", Container::CurrentIdSafely());
}

bool HasResObjKey(const RefPtr<ShapeContainerPattern>& pattern, const std::string& key)
{
    return pattern && pattern->resourceMgr_ && pattern->resourceMgr_->resMap_.count(key) > 0;
}

ShapeViewBox MakePresetViewBox()
{
    ShapeViewBox viewBox;
    viewBox.SetLeft(Dimension(PRESET_VIEWBOX_LEFT));
    viewBox.SetTop(Dimension(PRESET_VIEWBOX_TOP));
    viewBox.SetWidth(Dimension(PRESET_VIEWBOX_WIDTH));
    viewBox.SetHeight(Dimension(PRESET_VIEWBOX_HEIGHT));
    return viewBox;
}
} // namespace

class ShapeModelngLpxResobjTddTestNg : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp();
    }

    static void TearDownTestSuite()
    {
        MockContainer::TearDown();
        MockPipelineContext::TearDown();
    }
};

/**
 * @tc.name: ShapeModelViewPortLpxBattery001
 * @tc.desc: Test the function 'SetViewPort' of the class 'ShapeModelNG' when each viewport
 *           dimension uses the LPX unit.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelngLpxResobjTddTestNg, ShapeModelViewPortLpxBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the model and a shape node on the ViewStack.
     * @tc.expected: All pointer is non-null and no LPX attribute is registered.
     */
    ShapeModelNG model;
    auto frameNode = CreateShapeOnStack();
    ASSERT_NE(frameNode, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<ShapeContainerPaintProperty>();
    EXPECT_NE(paintProperty, nullptr);
    EXPECT_EQ(frameNode->lpxAttributes_.size(), 0u);

    /**
     * @tc.steps2: When the left dimension uses the LPX unit, call the function SetViewPort.
     * @tc.expected: Only the left LPX attribute is registered and the viewBox is written.
     */
    model.SetViewPort(Dimension(VIEWPORT_LEFT_LPX_VALUE, DimensionUnit::LPX), Dimension(VIEWPORT_TOP_VP_VALUE),
        Dimension(VIEWPORT_WIDTH_VP_VALUE), Dimension(VIEWPORT_HEIGHT_VP_VALUE));
    EXPECT_TRUE(frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_LEFT) > 0);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_TOP), 0u);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_WIDTH), 0u);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_HEIGHT), 0u);
    EXPECT_TRUE(paintProperty->HasShapeViewBox());
    EXPECT_EQ(paintProperty->GetShapeViewBoxValue().Left().Unit(), DimensionUnit::LPX);
    EXPECT_DOUBLE_EQ(paintProperty->GetShapeViewBoxValue().Left().Value(), VIEWPORT_LEFT_LPX_VALUE);
    EXPECT_DOUBLE_EQ(paintProperty->GetShapeViewBoxValue().Top().Value(), VIEWPORT_TOP_VP_VALUE);

    /**
     * @tc.steps3: When the top dimension uses the LPX unit, call the function SetViewPort.
     * @tc.expected: Only the top LPX attribute is registered and the viewBox top uses the
     *               LPX value.
     */
    model.SetViewPort(Dimension(VIEWPORT_LEFT_VP_VALUE), Dimension(VIEWPORT_TOP_LPX_VALUE, DimensionUnit::LPX),
        Dimension(VIEWPORT_WIDTH_VP_VALUE), Dimension(VIEWPORT_HEIGHT_VP_VALUE));
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_LEFT), 0u);
    EXPECT_TRUE(frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_TOP) > 0);
    EXPECT_EQ(paintProperty->GetShapeViewBoxValue().Top().Unit(), DimensionUnit::LPX);
    EXPECT_DOUBLE_EQ(paintProperty->GetShapeViewBoxValue().Top().Value(), VIEWPORT_TOP_LPX_VALUE);

    /**
     * @tc.steps4: When the width dimension uses the LPX unit, call the function SetViewPort.
     * @tc.expected: Only the width LPX attribute is registered and the viewBox width uses
     *               the LPX value.
     */
    model.SetViewPort(Dimension(VIEWPORT_LEFT_VP_VALUE), Dimension(VIEWPORT_TOP_VP_VALUE),
        Dimension(VIEWPORT_WIDTH_LPX_VALUE, DimensionUnit::LPX), Dimension(VIEWPORT_HEIGHT_VP_VALUE));
    EXPECT_TRUE(frameNode->lpxAttributes_.count(LpxAttribute::LPX_WIDTH) > 0);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_TOP), 0u);
    EXPECT_EQ(paintProperty->GetShapeViewBoxValue().Width().Unit(), DimensionUnit::LPX);
    EXPECT_DOUBLE_EQ(paintProperty->GetShapeViewBoxValue().Width().Value(), VIEWPORT_WIDTH_LPX_VALUE);

    /**
     * @tc.steps5: When the height dimension uses the LPX unit, call the function SetViewPort.
     * @tc.expected: Only the height LPX attribute is registered and the viewBox height uses
     *               the LPX value.
     */
    model.SetViewPort(Dimension(VIEWPORT_LEFT_VP_VALUE), Dimension(VIEWPORT_TOP_VP_VALUE),
        Dimension(VIEWPORT_WIDTH_VP_VALUE), Dimension(VIEWPORT_HEIGHT_LPX_VALUE, DimensionUnit::LPX));
    EXPECT_TRUE(frameNode->lpxAttributes_.count(LpxAttribute::LPX_HEIGHT) > 0);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_WIDTH), 0u);
    EXPECT_EQ(paintProperty->GetShapeViewBoxValue().Height().Unit(), DimensionUnit::LPX);
    EXPECT_DOUBLE_EQ(paintProperty->GetShapeViewBoxValue().Height().Value(), VIEWPORT_HEIGHT_LPX_VALUE);
    EXPECT_DOUBLE_EQ(paintProperty->GetShapeViewBoxValue().Left().Value(), VIEWPORT_LEFT_VP_VALUE);

    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: ShapeModelViewStackColumnCastFalseBattery001
 * @tc.desc: Test the functions 'SetViewPort/InitBox' of the class 'ShapeModelNG' when the
 *           main frame node is a Column node without a shape paint property.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelngLpxResobjTddTestNg, ShapeModelViewStackColumnCastFalseBattery001, TestSize.Level1)
{
    ShapeModelNG model;
    /**
     * @tc.steps1: When the main frame node is a Column node with a nulled paint property,
     *             call the function SetViewPort.
     * @tc.expected: The paint property pointer stays null.
     */
    {
        auto columnFrameNode = CreateColumnFrameNode();
        ASSERT_NE(columnFrameNode, nullptr);
        ViewStackProcessor::GetInstance()->Push(columnFrameNode);
        model.SetViewPort(Dimension(VIEWPORT_LEFT_VP_VALUE), Dimension(VIEWPORT_TOP_VP_VALUE),
            Dimension(VIEWPORT_WIDTH_VP_VALUE), Dimension(VIEWPORT_HEIGHT_VP_VALUE));
        EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapeContainerPaintProperty>(), nullptr);
        ViewStackProcessor::GetInstance()->Finish();
    }
    /**
     * @tc.steps2: When the main frame node is a shape node, call the function SetViewPort.
     * @tc.expected: The ShapeViewBox is written.
     */
    {
        auto shapeFrameNode = CreateShapeOnStack();
        ASSERT_NE(shapeFrameNode, nullptr);
        model.SetViewPort(Dimension(VIEWPORT_LEFT_VP_VALUE), Dimension(VIEWPORT_TOP_VP_VALUE),
            Dimension(VIEWPORT_WIDTH_VP_VALUE), Dimension(VIEWPORT_HEIGHT_VP_VALUE));
        auto shapePaintProperty = shapeFrameNode->GetPaintProperty<ShapeContainerPaintProperty>();
        EXPECT_NE(shapePaintProperty, nullptr);
        EXPECT_TRUE(shapePaintProperty->HasShapeViewBox());
        EXPECT_DOUBLE_EQ(shapePaintProperty->GetShapeViewBoxValue().Left().Value(), VIEWPORT_LEFT_VP_VALUE);
        ViewStackProcessor::GetInstance()->Finish();
    }

    /**
     * @tc.steps3: When the main frame node is a Column node with a nulled paint property
     *             under api version fourteen, call the function InitBox.
     * @tc.expected: The paint property pointer stays null.
     */
    {
        ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));
        auto columnFrameNode = CreateColumnFrameNode();
        ASSERT_NE(columnFrameNode, nullptr);
        ViewStackProcessor::GetInstance()->Push(columnFrameNode);
        auto mockPixelMap = AceType::MakeRefPtr<NiceMock<MockPixelMap>>();
        model.InitBox(mockPixelMap);
        EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapeContainerPaintProperty>(), nullptr);
        ViewStackProcessor::GetInstance()->Finish();
    }
    /**
     * @tc.steps4: When the main frame node is a shape node under api version fourteen, call
     *             the function InitBox.
     * @tc.expected: The PixelMapInfo is written.
     */
    {
        ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));
        auto shapeFrameNode = CreateShapeOnStack();
        ASSERT_NE(shapeFrameNode, nullptr);
        auto mockPixelMap = AceType::MakeRefPtr<NiceMock<MockPixelMap>>();
        model.InitBox(mockPixelMap);
        auto shapePaintProperty = shapeFrameNode->GetPaintProperty<ShapeContainerPaintProperty>();
        EXPECT_NE(shapePaintProperty, nullptr);
        EXPECT_TRUE(shapePaintProperty->HasPixelMapInfo());
        ViewStackProcessor::GetInstance()->Finish();
    }
}

/**
 * @tc.name: ShapeModelResobjConfigChangeGateBattery001
 * @tc.desc: Test the function 'SetViewPort' of the class 'ShapeModelNG' with the resource
 *           array when config change performing is enabled or disabled.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelngLpxResobjTddTestNg, ShapeModelResobjConfigChangeGateBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the dimension array and the resource object array.
     * @tc.expected: The arrays are prepared.
     */
    std::vector<Dimension> dimArray = { Dimension(VIEWPORT_LEFT_VP_VALUE), Dimension(VIEWPORT_TOP_VP_VALUE),
        Dimension(VIEWPORT_WIDTH_VP_VALUE), Dimension(VIEWPORT_HEIGHT_VP_VALUE) };
    std::vector<RefPtr<ResourceObject>> resObjArray = { CreateFloatResObj(ID_DIM_VIEWPORT_TOP),
        CreateFloatResObj(ID_DIM_VIEWPORT_WIDTH), CreateFloatResObj(ID_DIM_VIEWPORT_HEIGHT),
        CreateFloatResObj(ID_DIM_VIEWPORT_TOP) };

    /**
     * @tc.steps2: When config change performing is enabled, call the function SetViewPort
     *             with the resource array.
     * @tc.expected: The 'ShapeViewPort' resource key is registered.
     */
    {
        ConfigChangePerformGuard performGuard(true);
        ShapeModelNG model;
        auto frameNode = CreateShapeOnStack();
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
        EXPECT_NE(pattern, nullptr);
        model.SetViewPort(dimArray, resObjArray);
        EXPECT_TRUE(HasResObjKey(pattern, "ShapeViewPort"));
        ViewStackProcessor::GetInstance()->Finish();
    }

    /**
     * @tc.steps3: When config change performing is disabled, call the function SetViewPort
     *             with the resource array.
     * @tc.expected: The 'ShapeViewPort' resource key is not registered.
     */
    {
        ConfigChangePerformGuard performGuard(false);
        ShapeModelNG model;
        auto frameNode = CreateShapeOnStack();
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
        EXPECT_NE(pattern, nullptr);
        model.SetViewPort(dimArray, resObjArray);
        EXPECT_FALSE(HasResObjKey(pattern, "ShapeViewPort"));
        ViewStackProcessor::GetInstance()->Finish();
    }
}

/**
 * @tc.name: ShapeModelResobjConfigChangeGateBattery002
 * @tc.desc: Test the function 'SetStrokeDashArray' of the class 'ShapeModelNG' with the
 *           resource array when config change performing is enabled or disabled.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelngLpxResobjTddTestNg, ShapeModelResobjConfigChangeGateBattery002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the dash segments and the dash resource object array.
     * @tc.expected: The arrays are prepared.
     */
    std::vector<Ace::Dimension> dashSegments = { Dimension(DASH_SEGMENT_FIRST) };
    std::vector<RefPtr<ResourceObject>> dashResObjs = { CreateFloatResObj(ID_DIM_DASH_ARRAY) };

    /**
     * @tc.steps2: When config change performing is enabled, call the function
     *             SetStrokeDashArray with the resource array.
     * @tc.expected: The 'ShapeStrokeDashArray' resource key is registered.
     */
    {
        ConfigChangePerformGuard performGuard(true);
        ShapeModelNG model;
        auto frameNode = CreateShapeOnStack();
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
        EXPECT_NE(pattern, nullptr);
        model.SetStrokeDashArray(dashSegments, dashResObjs);
        EXPECT_TRUE(HasResObjKey(pattern, "ShapeStrokeDashArray"));
        ViewStackProcessor::GetInstance()->Finish();
    }

    /**
     * @tc.steps3: When config change performing is disabled, call the function
     *             SetStrokeDashArray with the resource array.
     * @tc.expected: The 'ShapeStrokeDashArray' resource key is not registered.
     */
    {
        ConfigChangePerformGuard performGuard(false);
        ShapeModelNG model;
        auto frameNode = CreateShapeOnStack();
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
        EXPECT_NE(pattern, nullptr);
        model.SetStrokeDashArray(dashSegments, dashResObjs);
        EXPECT_FALSE(HasResObjKey(pattern, "ShapeStrokeDashArray"));
        ViewStackProcessor::GetInstance()->Finish();
    }
}

/**
 * @tc.name: ShapeModelViewPortResobjLambdaBattery001
 * @tc.desc: Test the function 'SetViewPort' of the class 'ShapeModelNG' with a dimension
 *           array shorter than four on reload.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelngLpxResobjTddTestNg, ShapeModelViewPortResobjLambdaBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_DIM_VIEWPORT_TOP, Dimension(MOCK_VIEWPORT_TOP));
    AddMockResourceData(ID_DIM_VIEWPORT_WIDTH, Dimension(MOCK_VIEWPORT_WIDTH));
    AddMockResourceData(ID_DIM_VIEWPORT_HEIGHT, Dimension(MOCK_VIEWPORT_HEIGHT));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the dimension array is shorter than four, call the function
     *             SetViewPort with the resource array and reload the resources.
     * @tc.expected: The preset viewBox is kept.
     */
    auto bundle = CreateShapeContainerNodeBundle();
    ASSERT_NE(bundle.pattern, nullptr);
    bundle.paintProperty->UpdateShapeViewBox(MakePresetViewBox());
    std::vector<Dimension> shortDims = { Dimension(1.0), Dimension(2.0), Dimension(3.0) };
    std::vector<RefPtr<ResourceObject>> shortResObjs = { CreateFloatResObj(ID_DIM_VIEWPORT_TOP),
        CreateFloatResObj(ID_DIM_VIEWPORT_WIDTH), CreateFloatResObj(ID_DIM_VIEWPORT_HEIGHT) };
    ShapeModelNG::SetViewPort(AceType::RawPtr(bundle.frameNode), shortDims, shortResObjs);
    ASSERT_NE(bundle.pattern->resourceMgr_, nullptr);
    bundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_TRUE(bundle.paintProperty->HasShapeViewBox());
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetShapeViewBoxValue().Left().Value(), PRESET_VIEWBOX_LEFT);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetShapeViewBoxValue().Top().Value(), PRESET_VIEWBOX_TOP);
}

/**
 * @tc.name: ShapeModelViewPortResobjLambdaBattery002
 * @tc.desc: Test the function 'SetViewPort' of the class 'ShapeModelNG' with a resource array
 *           longer than the dimension array on reload.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelngLpxResobjTddTestNg, ShapeModelViewPortResobjLambdaBattery002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_DIM_VIEWPORT_TOP, Dimension(MOCK_VIEWPORT_TOP));
    AddMockResourceData(ID_DIM_VIEWPORT_WIDTH, Dimension(MOCK_VIEWPORT_WIDTH));
    AddMockResourceData(ID_DIM_VIEWPORT_HEIGHT, Dimension(MOCK_VIEWPORT_HEIGHT));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the resource array is longer than the dimension array, call the
     *             function SetViewPort and reload the resources.
     * @tc.expected: The preset viewBox is kept.
     */
    auto bundle = CreateShapeContainerNodeBundle();
    ASSERT_NE(bundle.pattern, nullptr);
    bundle.paintProperty->UpdateShapeViewBox(MakePresetViewBox());
    std::vector<Dimension> fourDims = { Dimension(1.0), Dimension(2.0), Dimension(3.0), Dimension(4.0) };
    std::vector<RefPtr<ResourceObject>> fiveResObjs = { CreateFloatResObj(ID_DIM_VIEWPORT_TOP),
        CreateFloatResObj(ID_DIM_VIEWPORT_WIDTH), CreateFloatResObj(ID_DIM_VIEWPORT_HEIGHT),
        CreateFloatResObj(ID_DIM_VIEWPORT_TOP), nullptr };
    ShapeModelNG::SetViewPort(AceType::RawPtr(bundle.frameNode), fourDims, fiveResObjs);
    ASSERT_NE(bundle.pattern->resourceMgr_, nullptr);
    bundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetShapeViewBoxValue().Left().Value(), PRESET_VIEWBOX_LEFT);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetShapeViewBoxValue().Height().Value(), PRESET_VIEWBOX_HEIGHT);
}

/**
 * @tc.name: ShapeModelViewPortResobjLambdaBattery003
 * @tc.desc: Test the function 'SetViewPort' of the class 'ShapeModelNG' with a null first
 *           resource object and an LPX left dimension on reload.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelngLpxResobjTddTestNg, ShapeModelViewPortResobjLambdaBattery003, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_DIM_VIEWPORT_TOP, Dimension(MOCK_VIEWPORT_TOP));
    AddMockResourceData(ID_DIM_VIEWPORT_WIDTH, Dimension(MOCK_VIEWPORT_WIDTH));
    AddMockResourceData(ID_DIM_VIEWPORT_HEIGHT, Dimension(MOCK_VIEWPORT_HEIGHT));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the first resource object is null and the left dimension uses the
     *             LPX unit, call the function SetViewPort and reload the resources.
     * @tc.expected: The left keeps the LPX value, the others use the mock values and only
     *               the left LPX attribute is registered.
     */
    auto bundle = CreateShapeContainerNodeBundle();
    ASSERT_NE(bundle.pattern, nullptr);
    std::vector<Dimension> leftLpxDims = { Dimension(VIEWPORT_LEFT_LPX_VALUE, DimensionUnit::LPX),
        Dimension(FALLBACK_TOP_VALUE), Dimension(FALLBACK_WIDTH_VALUE), Dimension(FALLBACK_HEIGHT_VALUE) };
    std::vector<RefPtr<ResourceObject>> nullFirstResObjs = { nullptr, CreateFloatResObj(ID_DIM_VIEWPORT_TOP),
        CreateFloatResObj(ID_DIM_VIEWPORT_WIDTH), CreateFloatResObj(ID_DIM_VIEWPORT_HEIGHT) };
    ShapeModelNG::SetViewPort(AceType::RawPtr(bundle.frameNode), leftLpxDims, nullFirstResObjs);
    ASSERT_NE(bundle.pattern->resourceMgr_, nullptr);
    bundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_TRUE(bundle.paintProperty->HasShapeViewBox());
    EXPECT_EQ(bundle.paintProperty->GetShapeViewBoxValue().Left().Unit(), DimensionUnit::LPX);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetShapeViewBoxValue().Left().Value(), VIEWPORT_LEFT_LPX_VALUE);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetShapeViewBoxValue().Top().Value(), MOCK_VIEWPORT_TOP);
    EXPECT_TRUE(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_LEFT) > 0);
    EXPECT_EQ(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_TOP), 0u);
    EXPECT_EQ(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_WIDTH), 0u);
    EXPECT_EQ(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_HEIGHT), 0u);
}

/**
 * @tc.name: ShapeModelViewPortResobjLambdaBattery004
 * @tc.desc: Test the function 'SetViewPort' of the class 'ShapeModelNG' with a null second
 *           resource object and an LPX top dimension on reload.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelngLpxResobjTddTestNg, ShapeModelViewPortResobjLambdaBattery004, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_DIM_VIEWPORT_TOP, Dimension(MOCK_VIEWPORT_TOP));
    AddMockResourceData(ID_DIM_VIEWPORT_WIDTH, Dimension(MOCK_VIEWPORT_WIDTH));
    AddMockResourceData(ID_DIM_VIEWPORT_HEIGHT, Dimension(MOCK_VIEWPORT_HEIGHT));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the second resource object is null and the top dimension uses the
     *             LPX unit, call the function SetViewPort and reload the resources.
     * @tc.expected: The top keeps the LPX value and only the top LPX attribute is
     *               registered.
     */
    auto bundle = CreateShapeContainerNodeBundle();
    ASSERT_NE(bundle.pattern, nullptr);
    std::vector<Dimension> topLpxDims = { Dimension(VIEWPORT_LEFT_VP_VALUE),
        Dimension(VIEWPORT_TOP_LPX_VALUE, DimensionUnit::LPX), Dimension(FALLBACK_WIDTH_VALUE),
        Dimension(FALLBACK_HEIGHT_VALUE) };
    std::vector<RefPtr<ResourceObject>> nullSecondResObjs = { CreateFloatResObj(ID_DIM_VIEWPORT_TOP), nullptr,
        CreateFloatResObj(ID_DIM_VIEWPORT_WIDTH), CreateFloatResObj(ID_DIM_VIEWPORT_HEIGHT) };
    ShapeModelNG::SetViewPort(AceType::RawPtr(bundle.frameNode), topLpxDims, nullSecondResObjs);
    bundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_EQ(bundle.paintProperty->GetShapeViewBoxValue().Top().Unit(), DimensionUnit::LPX);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetShapeViewBoxValue().Top().Value(), VIEWPORT_TOP_LPX_VALUE);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetShapeViewBoxValue().Left().Value(), MOCK_VIEWPORT_TOP);
    EXPECT_TRUE(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_TOP) > 0);
    EXPECT_EQ(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_LEFT), 0u);
}

/**
 * @tc.name: ShapeModelViewPortResobjLambdaBattery005
 * @tc.desc: Test the function 'SetViewPort' of the class 'ShapeModelNG' with a null third
 *           resource object and an LPX width dimension on reload.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelngLpxResobjTddTestNg, ShapeModelViewPortResobjLambdaBattery005, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_DIM_VIEWPORT_TOP, Dimension(MOCK_VIEWPORT_TOP));
    AddMockResourceData(ID_DIM_VIEWPORT_WIDTH, Dimension(MOCK_VIEWPORT_WIDTH));
    AddMockResourceData(ID_DIM_VIEWPORT_HEIGHT, Dimension(MOCK_VIEWPORT_HEIGHT));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the third resource object is null and the width dimension uses the
     *             LPX unit, call the function SetViewPort and reload the resources.
     * @tc.expected: The width keeps the LPX value and only the width LPX attribute is
     *               registered.
     */
    auto bundle = CreateShapeContainerNodeBundle();
    ASSERT_NE(bundle.pattern, nullptr);
    std::vector<Dimension> widthLpxDims = { Dimension(VIEWPORT_LEFT_VP_VALUE), Dimension(FALLBACK_TOP_VALUE),
        Dimension(VIEWPORT_WIDTH_LPX_VALUE, DimensionUnit::LPX), Dimension(FALLBACK_HEIGHT_VALUE) };
    std::vector<RefPtr<ResourceObject>> nullThirdResObjs = { CreateFloatResObj(ID_DIM_VIEWPORT_TOP),
        CreateFloatResObj(ID_DIM_VIEWPORT_WIDTH), nullptr, CreateFloatResObj(ID_DIM_VIEWPORT_HEIGHT) };
    ShapeModelNG::SetViewPort(AceType::RawPtr(bundle.frameNode), widthLpxDims, nullThirdResObjs);
    bundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_EQ(bundle.paintProperty->GetShapeViewBoxValue().Width().Unit(), DimensionUnit::LPX);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetShapeViewBoxValue().Width().Value(), VIEWPORT_WIDTH_LPX_VALUE);
    EXPECT_TRUE(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_WIDTH) > 0);
    EXPECT_EQ(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_HEIGHT), 0u);
}

/**
 * @tc.name: ShapeModelViewPortResobjLambdaBattery006
 * @tc.desc: Test the function 'SetViewPort' of the class 'ShapeModelNG' with a null fourth
 *           resource object and an LPX height dimension on reload.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelngLpxResobjTddTestNg, ShapeModelViewPortResobjLambdaBattery006, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_DIM_VIEWPORT_TOP, Dimension(MOCK_VIEWPORT_TOP));
    AddMockResourceData(ID_DIM_VIEWPORT_WIDTH, Dimension(MOCK_VIEWPORT_WIDTH));
    AddMockResourceData(ID_DIM_VIEWPORT_HEIGHT, Dimension(MOCK_VIEWPORT_HEIGHT));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the fourth resource object is null and the height dimension uses the
     *             LPX unit, call the function SetViewPort and reload the resources.
     * @tc.expected: The height keeps the LPX value and only the height LPX attribute is
     *               registered.
     */
    auto bundle = CreateShapeContainerNodeBundle();
    ASSERT_NE(bundle.pattern, nullptr);
    std::vector<Dimension> heightLpxDims = { Dimension(VIEWPORT_LEFT_VP_VALUE), Dimension(FALLBACK_TOP_VALUE),
        Dimension(FALLBACK_WIDTH_VALUE), Dimension(VIEWPORT_HEIGHT_LPX_VALUE, DimensionUnit::LPX) };
    std::vector<RefPtr<ResourceObject>> nullFourthResObjs = { CreateFloatResObj(ID_DIM_VIEWPORT_TOP),
        CreateFloatResObj(ID_DIM_VIEWPORT_WIDTH), CreateFloatResObj(ID_DIM_VIEWPORT_HEIGHT), nullptr };
    ShapeModelNG::SetViewPort(AceType::RawPtr(bundle.frameNode), heightLpxDims, nullFourthResObjs);
    bundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_EQ(bundle.paintProperty->GetShapeViewBoxValue().Height().Unit(), DimensionUnit::LPX);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetShapeViewBoxValue().Height().Value(), VIEWPORT_HEIGHT_LPX_VALUE);
    EXPECT_TRUE(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_HEIGHT) > 0);
    EXPECT_EQ(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_WIDTH), 0u);
}

/**
 * @tc.name: ShapeModelStrokeDashArrayResobjLambdaBattery001
 * @tc.desc: Test the function 'SetStrokeDashArray' of the class 'ShapeModelNG' with a
 *           resource array longer than the dash array on reload.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelngLpxResobjTddTestNg, ShapeModelStrokeDashArrayResobjLambdaBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_DIM_DASH_ARRAY, Dimension(MOCK_DASH_VALUE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the resource array is longer than the dash array, call the function
     *             SetStrokeDashArray and reload the resources.
     * @tc.expected: The preset dash array is kept.
     */
    auto bundle = CreateShapeContainerNodeBundle();
    ASSERT_NE(bundle.pattern, nullptr);
    bundle.paintProperty->UpdateStrokeDashArray({ Dimension(PRESET_DASH_FIRST), Dimension(PRESET_DASH_SECOND) });
    std::vector<Ace::Dimension> oneSegment = { Dimension(DASH_SEGMENT_FIRST) };
    std::vector<RefPtr<ResourceObject>> twoResObjs = { CreateFloatResObj(ID_DIM_DASH_ARRAY),
        CreateFloatResObj(ID_DIM_DASH_ARRAY) };
    ShapeModelNG::SetStrokeDashArray(AceType::RawPtr(bundle.frameNode), oneSegment, twoResObjs);
    ASSERT_NE(bundle.pattern->resourceMgr_, nullptr);
    bundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_EQ(bundle.paintProperty->GetStrokeDashArrayValue().size(), 2u);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeDashArrayValue()[0].Value(), PRESET_DASH_FIRST);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeDashArrayValue()[1].Value(), PRESET_DASH_SECOND);
}

/**
 * @tc.name: ShapeModelStrokeDashArrayResobjLambdaBattery002
 * @tc.desc: Test the function 'SetStrokeDashArray' of the class 'ShapeModelNG' with both the
 *           dash array and the resource array empty on reload.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelngLpxResobjTddTestNg, ShapeModelStrokeDashArrayResobjLambdaBattery002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_DIM_DASH_ARRAY, Dimension(MOCK_DASH_VALUE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When both arrays are empty, call the function SetStrokeDashArray and
     *             reload the resources.
     * @tc.expected: The dash array is cleared to empty.
     */
    auto bundle = CreateShapeContainerNodeBundle();
    ASSERT_NE(bundle.pattern, nullptr);
    bundle.paintProperty->UpdateStrokeDashArray({ Dimension(PRESET_DASH_FIRST) });
    std::vector<Ace::Dimension> emptySegments;
    std::vector<RefPtr<ResourceObject>> emptyResObjs;
    ShapeModelNG::SetStrokeDashArray(AceType::RawPtr(bundle.frameNode), emptySegments, emptyResObjs);
    ASSERT_NE(bundle.pattern->resourceMgr_, nullptr);
    bundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_TRUE(bundle.paintProperty->HasStrokeDashArray());
    EXPECT_EQ(bundle.paintProperty->GetStrokeDashArrayValue().size(), 0u);
}

/**
 * @tc.name: ShapeModelStrokeDashArrayResobjLambdaBattery003
 * @tc.desc: Test the function 'SetStrokeDashArray' of the class 'ShapeModelNG' with a
 *           resource array containing a null item on reload.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelngLpxResobjTddTestNg, ShapeModelStrokeDashArrayResobjLambdaBattery003, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_DIM_DASH_ARRAY, Dimension(MOCK_DASH_VALUE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the resource array contains a null item, call the function
     *             SetStrokeDashArray and reload the resources.
     * @tc.expected: The dash value of the null item keeps the input value and the other
     *               one uses the mock value.
     */
    auto bundle = CreateShapeContainerNodeBundle();
    ASSERT_NE(bundle.pattern, nullptr);
    std::vector<Ace::Dimension> twoSegments = { Dimension(DASH_SEGMENT_FIRST), Dimension(DASH_SEGMENT_SECOND) };
    std::vector<RefPtr<ResourceObject>> nullSecond = { CreateFloatResObj(ID_DIM_DASH_ARRAY), nullptr };
    ShapeModelNG::SetStrokeDashArray(AceType::RawPtr(bundle.frameNode), twoSegments, nullSecond);
    bundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_EQ(bundle.paintProperty->GetStrokeDashArrayValue().size(), 2u);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeDashArrayValue()[0].Value(), MOCK_DASH_VALUE);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeDashArrayValue()[1].Value(), DASH_SEGMENT_SECOND);
}

/**
 * @tc.name: ShapeModelStrokeDashArrayResobjLambdaBattery004
 * @tc.desc: Test the function 'SetStrokeDashArray' of the class 'ShapeModelNG' with a
 *           resource object that fails to parse on reload.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelngLpxResobjTddTestNg, ShapeModelStrokeDashArrayResobjLambdaBattery004, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_DIM_DASH_ARRAY, Dimension(MOCK_DASH_VALUE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the resource object fails to parse, call the function
     *             SetStrokeDashArray and reload the resources.
     * @tc.expected: The dash array is cleared to empty.
     */
    auto bundle = CreateShapeContainerNodeBundle();
    ASSERT_NE(bundle.pattern, nullptr);
    bundle.paintProperty->UpdateStrokeDashArray({ Dimension(PRESET_DASH_FIRST) });
    std::vector<Ace::Dimension> parseFailSegments = { Dimension(DASH_SEGMENT_FIRST) };
    std::vector<RefPtr<ResourceObject>> parseFailResObjs = { CreateInvalidResObj() };
    ShapeModelNG::SetStrokeDashArray(AceType::RawPtr(bundle.frameNode), parseFailSegments, parseFailResObjs);
    bundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_TRUE(bundle.paintProperty->HasStrokeDashArray());
    EXPECT_EQ(bundle.paintProperty->GetStrokeDashArrayValue().size(), 0u);
}

/**
 * @tc.name: ShapeModelStrokeWidthResobjNegativeClamp001
 * @tc.desc: Test the function 'SetStrokeWidth' of the class 'ShapeModelNG' with a negative
 *           resource value on reload.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelngLpxResobjTddTestNg, ShapeModelStrokeWidthResobjNegativeClamp001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data with a negative value and enable config
     *             change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_DIM_NEGATIVE_STROKE_WIDTH, Dimension(NEGATIVE_STROKE_WIDTH_RESOURCE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the parsed resource value is negative, call the function
     *             SetStrokeWidth and reload the resources.
     * @tc.expected: The stroke width is clamped to 1.0 vp.
     */
    auto bundle = CreateShapeContainerNodeBundle();
    ASSERT_NE(bundle.pattern, nullptr);
    ShapeModelNG::SetStrokeWidth(AceType::RawPtr(bundle.frameNode), CreateFloatResObj(ID_DIM_NEGATIVE_STROKE_WIDTH));
    ASSERT_NE(bundle.pattern->resourceMgr_, nullptr);
    bundle.pattern->resourceMgr_->ReloadResources();

    EXPECT_TRUE(bundle.paintProperty->HasStrokeWidth());
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeWidthValue().Value(), 1.0);
    EXPECT_EQ(bundle.paintProperty->GetStrokeWidthValue().Unit(), DimensionUnit::VP);
}

/**
 * @tc.name: ShapeModelStaticViewPortLpxFrameNodeBattery001
 * @tc.desc: Test the function 'SetViewPort' of the class 'ShapeModelNG' with per-dimension
 *           LPX attributes on a shape node and a Column node.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelngLpxResobjTddTestNg, ShapeModelStaticViewPortLpxFrameNodeBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    auto bundle = CreateShapeContainerNodeBundle();
    ASSERT_NE(bundle.frameNode, nullptr);
    ASSERT_NE(bundle.paintProperty, nullptr);

    /**
     * @tc.steps2: When the left dimension uses the LPX unit, call the function SetViewPort.
     * @tc.expected: Only the left LPX attribute is registered and the viewBox left uses
     *               the LPX unit.
     */
    ShapeModelNG::SetViewPort(AceType::RawPtr(bundle.frameNode), Dimension(VIEWPORT_LEFT_LPX_VALUE, DimensionUnit::LPX),
        Dimension(VIEWPORT_TOP_VP_VALUE), Dimension(VIEWPORT_WIDTH_VP_VALUE), Dimension(VIEWPORT_HEIGHT_VP_VALUE));
    EXPECT_TRUE(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_LEFT) > 0);
    EXPECT_EQ(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_TOP), 0u);
    EXPECT_EQ(bundle.paintProperty->GetShapeViewBoxValue().Left().Unit(), DimensionUnit::LPX);

    /**
     * @tc.steps3: When the top dimension uses the LPX unit, call the function SetViewPort.
     * @tc.expected: Only the top LPX attribute is registered.
     */
    ShapeModelNG::SetViewPort(AceType::RawPtr(bundle.frameNode), Dimension(VIEWPORT_LEFT_VP_VALUE),
        Dimension(VIEWPORT_TOP_LPX_VALUE, DimensionUnit::LPX), Dimension(VIEWPORT_WIDTH_VP_VALUE),
        Dimension(VIEWPORT_HEIGHT_VP_VALUE));
    EXPECT_TRUE(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_TOP) > 0);
    EXPECT_EQ(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_LEFT), 0u);

    /**
     * @tc.steps4: When the width dimension uses the LPX unit, call the function SetViewPort.
     * @tc.expected: Only the width LPX attribute is registered.
     */
    ShapeModelNG::SetViewPort(AceType::RawPtr(bundle.frameNode), Dimension(VIEWPORT_LEFT_VP_VALUE),
        Dimension(VIEWPORT_TOP_VP_VALUE), Dimension(VIEWPORT_WIDTH_LPX_VALUE, DimensionUnit::LPX),
        Dimension(VIEWPORT_HEIGHT_VP_VALUE));
    EXPECT_TRUE(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_WIDTH) > 0);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetShapeViewBoxValue().Width().Value(), VIEWPORT_WIDTH_LPX_VALUE);

    /**
     * @tc.steps5: When the height dimension uses the LPX unit, call the function SetViewPort.
     * @tc.expected: Only the height LPX attribute is registered.
     */
    ShapeModelNG::SetViewPort(AceType::RawPtr(bundle.frameNode), Dimension(VIEWPORT_LEFT_VP_VALUE),
        Dimension(VIEWPORT_TOP_VP_VALUE), Dimension(VIEWPORT_WIDTH_VP_VALUE),
        Dimension(VIEWPORT_HEIGHT_LPX_VALUE, DimensionUnit::LPX));
    EXPECT_TRUE(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_HEIGHT) > 0);
    EXPECT_EQ(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_WIDTH), 0u);
    EXPECT_EQ(bundle.frameNode->lpxAttributes_.size(), 1u);

    /**
     * @tc.steps6: When the frameNode is a Column node with a nulled paint property, call
     *             the function SetViewPort.
     * @tc.expected: The paint property pointer stays null and the shape node viewBox is
     *               kept.
     */
    auto columnFrameNode = CreateColumnFrameNode();
    ASSERT_NE(columnFrameNode, nullptr);
    ShapeModelNG::SetViewPort(AceType::RawPtr(columnFrameNode), Dimension(VIEWPORT_LEFT_VP_VALUE),
        Dimension(VIEWPORT_TOP_VP_VALUE), Dimension(VIEWPORT_WIDTH_VP_VALUE), Dimension(VIEWPORT_HEIGHT_VP_VALUE));
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapeContainerPaintProperty>(), nullptr);
    EXPECT_TRUE(bundle.paintProperty->HasShapeViewBox());
}

/**
 * @tc.name: ShapeModelStaticPaintSettersColumnCastFalseBattery001
 * @tc.desc: Test the functions 'SetStrokeDashArray/SetStroke/SetFill/SetStrokeDashOffset/
 *           SetStrokeLineCap/SetStrokeLineJoin/SetStrokeMiterLimit' of the class
 *           'ShapeModelNG' on a shape container node and a Column node with a nulled paint
 *           property.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelngLpxResobjTddTestNg, ShapeModelStaticPaintSettersColumnCastFalseBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a shape container node bundle and a Column node with a nulled
     *             paint property.
     * @tc.expected: All pointer is non-null.
     */
    auto bundle = CreateShapeContainerNodeBundle();
    ASSERT_NE(bundle.frameNode, nullptr);
    ASSERT_NE(bundle.paintProperty, nullptr);
    auto columnFrameNode = CreateColumnFrameNode();
    ASSERT_NE(columnFrameNode, nullptr);

    /**
     * @tc.steps2: Call the function SetStrokeDashArray on the shape node and on the Column
     *             node.
     * @tc.expected: The dash array is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    std::vector<Ace::Dimension> dashArray = { Dimension(STROKE_DASH_ARRAY_FIRST), Dimension(STROKE_DASH_ARRAY_SECOND) };
    ShapeModelNG::SetStrokeDashArray(AceType::RawPtr(bundle.frameNode), dashArray);
    EXPECT_TRUE(bundle.paintProperty->HasStrokeDashArray());
    EXPECT_EQ(bundle.paintProperty->GetStrokeDashArrayValue().size(), 2u);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeDashArrayValue()[0].Value(), STROKE_DASH_ARRAY_FIRST);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeDashArrayValue()[1].Value(), STROKE_DASH_ARRAY_SECOND);
    ShapeModelNG::SetStrokeDashArray(AceType::RawPtr(columnFrameNode), dashArray);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps3: Call the function SetStroke on the shape node and on the Column node.
     * @tc.expected: The stroke color is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeModelNG::SetStroke(AceType::RawPtr(bundle.frameNode), STROKE_TEST_COLOR);
    EXPECT_EQ(bundle.paintProperty->GetStrokeValue(Color::TRANSPARENT), STROKE_TEST_COLOR);
    ShapeModelNG::SetStroke(AceType::RawPtr(columnFrameNode), STROKE_TEST_COLOR);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps4: Call the function SetFill on the shape node and on the Column node.
     * @tc.expected: The fill and the foreground color are written on the shape node and the
     *               Column node paint property pointer stays null.
     */
    ShapeModelNG::SetFill(AceType::RawPtr(bundle.frameNode), FILL_TEST_COLOR);
    EXPECT_EQ(bundle.paintProperty->GetFillValue(Color::TRANSPARENT), FILL_TEST_COLOR);
    const auto& renderContext = bundle.frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_TRUE(renderContext->HasForegroundColor());
    EXPECT_EQ(renderContext->GetForegroundColorValue(Color::TRANSPARENT), FILL_TEST_COLOR);
    ShapeModelNG::SetFill(AceType::RawPtr(columnFrameNode), FILL_TEST_COLOR);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps5: Call the function SetStrokeDashOffset on the shape node and on the Column
     *             node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeModelNG::SetStrokeDashOffset(AceType::RawPtr(bundle.frameNode), Dimension(STROKE_DASH_OFFSET_VALUE));
    EXPECT_TRUE(bundle.paintProperty->HasStrokeDashOffset());
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeDashOffsetValue().Value(), STROKE_DASH_OFFSET_VALUE);
    ShapeModelNG::SetStrokeDashOffset(AceType::RawPtr(columnFrameNode), Dimension(STROKE_DASH_OFFSET_VALUE));
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps6: Call the function SetStrokeLineCap on the shape node and on the Column
     *             node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeModelNG::SetStrokeLineCap(AceType::RawPtr(bundle.frameNode), STROKE_LINE_CAP_VALUE);
    EXPECT_EQ(bundle.paintProperty->GetStrokeLineCapValue(STROKE_LINE_CAP_DEFAULT), STROKE_LINE_CAP_VALUE);
    ShapeModelNG::SetStrokeLineCap(AceType::RawPtr(columnFrameNode), STROKE_LINE_CAP_VALUE);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps7: Call the function SetStrokeLineJoin on the shape node and on the Column
     *             node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeModelNG::SetStrokeLineJoin(AceType::RawPtr(bundle.frameNode), STROKE_LINE_JOIN_VALUE);
    EXPECT_EQ(bundle.paintProperty->GetStrokeLineJoinValue(STROKE_LINE_JOIN_DEFAULT), STROKE_LINE_JOIN_VALUE);
    ShapeModelNG::SetStrokeLineJoin(AceType::RawPtr(columnFrameNode), STROKE_LINE_JOIN_VALUE);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps8: Call the function SetStrokeMiterLimit on the shape node and on the Column
     *             node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeModelNG::SetStrokeMiterLimit(AceType::RawPtr(bundle.frameNode), STROKE_MITER_LIMIT_VALUE);
    EXPECT_DOUBLE_EQ(
        bundle.paintProperty->GetStrokeMiterLimitValue(STROKE_MITER_LIMIT_DEFAULT), STROKE_MITER_LIMIT_VALUE);
    ShapeModelNG::SetStrokeMiterLimit(AceType::RawPtr(columnFrameNode), STROKE_MITER_LIMIT_VALUE);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);
}

/**
 * @tc.name: ShapeModelStaticPaintSettersColumnCastFalseBattery002
 * @tc.desc: Test the functions 'SetFillOpacity/SetStrokeOpacity/SetStrokeWidth/SetAntiAlias/
 *           SetBitmapMesh/InitBox' of the class 'ShapeModelNG' on a shape container node and
 *           a Column node with a nulled paint property.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelngLpxResobjTddTestNg, ShapeModelStaticPaintSettersColumnCastFalseBattery002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a shape container node bundle and a Column node with a nulled
     *             paint property.
     * @tc.expected: All pointer is non-null.
     */
    auto bundle = CreateShapeContainerNodeBundle();
    ASSERT_NE(bundle.frameNode, nullptr);
    ASSERT_NE(bundle.paintProperty, nullptr);
    auto columnFrameNode = CreateColumnFrameNode();
    ASSERT_NE(columnFrameNode, nullptr);

    /**
     * @tc.steps2: Call the function SetFillOpacity on the shape node and on the Column node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeModelNG::SetFillOpacity(AceType::RawPtr(bundle.frameNode), FILL_OPACITY_VALUE);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetFillOpacityValue(OPACITY_DEFAULT), FILL_OPACITY_VALUE);
    ShapeModelNG::SetFillOpacity(AceType::RawPtr(columnFrameNode), FILL_OPACITY_VALUE);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps3: Call the function SetStrokeOpacity on the shape node and on the Column
     *             node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeModelNG::SetStrokeOpacity(AceType::RawPtr(bundle.frameNode), STROKE_OPACITY_VALUE);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeOpacityValue(OPACITY_DEFAULT), STROKE_OPACITY_VALUE);
    ShapeModelNG::SetStrokeOpacity(AceType::RawPtr(columnFrameNode), STROKE_OPACITY_VALUE);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps4: Call the function SetStrokeWidth on the shape node and on the Column
     *             node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeModelNG::SetStrokeWidth(AceType::RawPtr(bundle.frameNode), Dimension(STROKE_WIDTH_VALUE));
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeWidthValue().Value(), STROKE_WIDTH_VALUE);
    ShapeModelNG::SetStrokeWidth(AceType::RawPtr(columnFrameNode), Dimension(STROKE_WIDTH_VALUE));
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps5: Call the function SetAntiAlias on the shape node and on the Column node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeModelNG::SetAntiAlias(AceType::RawPtr(bundle.frameNode), false);
    EXPECT_FALSE(bundle.paintProperty->GetAntiAliasValue(true));
    ShapeModelNG::SetAntiAlias(AceType::RawPtr(columnFrameNode), false);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps6: Call the function SetBitmapMesh on the shape node and on the Column node.
     * @tc.expected: The ImageMesh is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeModelNG::SetBitmapMesh(AceType::RawPtr(bundle.frameNode), IMAGE_MESH_VALUE, MESH_COLUMN_COUNT, MESH_ROW_COUNT);
    EXPECT_TRUE(bundle.paintProperty->HasImageMesh());
    EXPECT_EQ(bundle.paintProperty->GetImageMeshValue().GetColumn(), MESH_COLUMN_COUNT);
    EXPECT_EQ(bundle.paintProperty->GetImageMeshValue().GetRow(), MESH_ROW_COUNT);
    ShapeModelNG::SetBitmapMesh(AceType::RawPtr(columnFrameNode), IMAGE_MESH_VALUE, MESH_COLUMN_COUNT, MESH_ROW_COUNT);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapeContainerPaintProperty>(), nullptr);

    /**
     * @tc.steps7: Call the function InitBox on the shape node and on the Column node.
     * @tc.expected: The PixelMapInfo is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    auto mockPixelMap = AceType::MakeRefPtr<NiceMock<MockPixelMap>>();
    ShapeModelNG::InitBox(AceType::RawPtr(bundle.frameNode), mockPixelMap);
    EXPECT_TRUE(bundle.paintProperty->HasPixelMapInfo());
    EXPECT_EQ(AceType::RawPtr(bundle.paintProperty->GetPixelMapInfoValue().GetPixmap()), AceType::RawPtr(mockPixelMap));
    ShapeModelNG::InitBox(AceType::RawPtr(columnFrameNode), mockPixelMap);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapeContainerPaintProperty>(), nullptr);
}
} // namespace OHOS::Ace::NG
