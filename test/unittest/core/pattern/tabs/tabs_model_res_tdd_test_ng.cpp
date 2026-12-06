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

#include "gtest/gtest.h"
#include "tabs_test_ng.h"

#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/core/common/mock_resource_adapter_v2.h"

#include "core/common/container.h"
#include "core/common/resource/resource_parse_utils.h"
#include "core/components_ng/base/view_abstract.h"
#include "core/components_ng/pattern/tabs/tab_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_model_ng.h"
#include "core/components_ng/pattern/tabs/tabs_node.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "ui/properties/ui_material_enums.h"

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t RES_ID_1 = 101;
constexpr int32_t RES_ID_2 = 102;

// FLOAT type + mocked Dimension data drives ParseResDimension(Vp/NG) success.
RefPtr<ResourceObject> MakeDimResObj(int32_t resId, const Dimension& dim)
{
    AddMockResourceData(static_cast<uint32_t>(resId), dim);
    std::vector<ResourceObjectParams> params;
    return AceType::MakeRefPtr<ResourceObject>(
        resId, static_cast<int32_t>(ResourceType::FLOAT), params, "", "", Container::CurrentIdSafely());
}

// COLOR type + mocked Color data drives ParseResColor success.
RefPtr<ResourceObject> MakeColorResObj(int32_t resId, const Color& color)
{
    AddMockResourceData(static_cast<uint32_t>(resId), color);
    std::vector<ResourceObjectParams> params;
    return AceType::MakeRefPtr<ResourceObject>(
        resId, static_cast<int32_t>(ResourceType::COLOR), params, "", "", Container::CurrentIdSafely());
}

// STRING type drives ParseResMedia/ParseResString; empty string makes ParseResColor fail.
RefPtr<ResourceObject> MakeStringResObj(int32_t resId, const std::string& str)
{
    AddMockResourceData(static_cast<uint32_t>(resId), str);
    std::vector<ResourceObjectParams> params;
    return AceType::MakeRefPtr<ResourceObject>(
        resId, static_cast<int32_t>(ResourceType::STRING), params, "", "", Container::CurrentIdSafely());
}
} // namespace

class TabsModelResTddTestNg : public TabsTestNg {
public:
    void SetUp() override
    {
        TabsTestNg::SetUp();
        ResetMockResourceData();
    }
    void TearDown() override
    {
        ResetMockResourceData();
        g_isConfigChangePerform = false;
        // ViewAbstract::SetVibrancyMode is skipped on UiMaterialLevel::SMOOTH (the test-env
        // default); restore it so a level injected by a test cannot leak into later tests.
        g_uiMaterialLevel = UiMaterialLevel::DEFAULT;
        TabsTestNg::TearDown();
    }
};

/**
 * @tc.name: SetBarOverlapModeBranches001
 * @tc.desc: SetBarOverlapMode sets overlap mode and injects COMPONENT_THICK blur only for STACK/SAFE_AREA_PADDING.
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelResTddTestNg, SetBarOverlapModeBranches001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    auto* node = AceType::RawPtr(frameNode_);

    TabsModelNG::SetBarOverlapMode(node, BarOverlapMode::STACK);
    EXPECT_EQ(layoutProperty_->GetBarOverlapModeValue(), BarOverlapMode::STACK);
    EXPECT_EQ(pattern_->GetBarBlurStyleOption().blurStyle, BlurStyle::COMPONENT_THICK);

    TabsModelNG::SetBarOverlapMode(node, BarOverlapMode::SAFE_AREA_PADDING);
    EXPECT_EQ(layoutProperty_->GetBarOverlapModeValue(), BarOverlapMode::SAFE_AREA_PADDING);
    EXPECT_EQ(pattern_->GetBarBlurStyleOption().blurStyle, BlurStyle::COMPONENT_THICK);

    TabsModelNG::SetBarOverlapMode(node, BarOverlapMode::STANDARD);
    EXPECT_EQ(layoutProperty_->GetBarOverlapModeValue(), BarOverlapMode::STANDARD);
    EXPECT_EQ(pattern_->GetBarBlurStyleOption().blurStyle, BlurStyle::NO_MATERIAL);
}

/**
 * @tc.name: SidebarDimensionSetters001
 * @tc.desc: SetSidebarWidth/SetMaxSidebarWidth/SetMinContentWidth set on value, reset on nullopt.
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelResTddTestNg, SidebarDimensionSetters001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    auto* node = AceType::RawPtr(frameNode_);

    TabsModelNG::SetSidebarWidth(node, Dimension(120.0, DimensionUnit::VP));
    EXPECT_TRUE(pattern_->hasSidebarWidth_);
    EXPECT_TRUE(layoutProperty_->GetSidebarWidth().has_value());
    EXPECT_DOUBLE_EQ(layoutProperty_->GetSidebarWidthValue().Value(), 120.0);
    TabsModelNG::SetSidebarWidth(node, std::nullopt);
    EXPECT_FALSE(layoutProperty_->HasSidebarWidth());

    TabsModelNG::SetMaxSidebarWidth(node, Dimension(300.0, DimensionUnit::VP));
    EXPECT_DOUBLE_EQ(layoutProperty_->GetMaxSidebarWidthValue().Value(), 300.0);
    TabsModelNG::SetMaxSidebarWidth(node, std::nullopt);
    EXPECT_FALSE(layoutProperty_->HasMaxSidebarWidth());

    TabsModelNG::SetMinContentWidth(node, Dimension(80.0, DimensionUnit::VP));
    EXPECT_DOUBLE_EQ(layoutProperty_->GetMinContentWidthValue().Value(), 80.0);
    TabsModelNG::SetMinContentWidth(node, std::nullopt);
    EXPECT_FALSE(layoutProperty_->HasMinContentWidth());
}

/**
 * @tc.name: SetSidebarBackgroundBlurStyleBranches001
 * @tc.desc: SetSidebarBackgroundBlurStyle stores given style or default when nullopt.
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelResTddTestNg, SetSidebarBackgroundBlurStyleBranches001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    auto* node = AceType::RawPtr(frameNode_);

    TabsModelNG::SetSidebarBackgroundBlurStyle(node, BlurStyle::COMPONENT_THIN);
    EXPECT_TRUE(pattern_->hasSidebarBlurStyle_);
    EXPECT_EQ(pattern_->GetSidebarBlurStyleOption().blurStyle, BlurStyle::COMPONENT_THIN);

    TabsModelNG::SetSidebarBackgroundBlurStyle(node, std::nullopt);
    EXPECT_EQ(pattern_->GetSidebarBlurStyleOption().blurStyle, BlurStyle::NO_MATERIAL);
}

/**
 * @tc.name: SetTabBarActiveItemVibrancyBranches001
 * @tc.desc: Non-disabled mode applies vibrancy to active index; DISABLED clears it.
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelResTddTestNg, SetTabBarActiveItemVibrancyBranches001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    auto* node = AceType::RawPtr(frameNode_);
    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(child0, nullptr);
    auto rc0 = child0->GetRenderContext();
    ASSERT_NE(rc0, nullptr);

    // ViewAbstract::SetVibrancyMode is a no-op when UiMaterialLevel is SMOOTH, and the
    // test environment defaults to SMOOTH. Force a non-SMOOTH level so the vibrancy
    // write reaches the render context (restored in TearDown).
    g_uiMaterialLevel = UiMaterialLevel::GENTLE;
    TabsModelNG::SetTabBarActiveItemVibrancy(node, VibrancyMode::BRIGHTEN);
    EXPECT_EQ(layoutProperty_->GetActivedVibrancyModeValue(), VibrancyMode::BRIGHTEN);
    EXPECT_EQ(rc0->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::BRIGHTEN);

    TabsModelNG::SetTabBarActiveItemVibrancy(node, VibrancyMode::DISABLED);
    EXPECT_EQ(layoutProperty_->GetActivedVibrancyModeValue(), VibrancyMode::DISABLED);
    EXPECT_EQ(rc0->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
}

/**
 * @tc.name: HandleDividerStrokeWidthBranches001
 * @tc.desc: Valid vp sets strokeWidth; negative value resets it to default.
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelResTddTestNg, HandleDividerStrokeWidthBranches001, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    auto* node = AceType::RawPtr(frameNode_);

    // The reload callback reads the existing Divider property via the no-arg
    // GetDividerValue(), which throws on an empty optional; seed a value first.
    TabsModelNG::SetDivider(node, TabsItemDivider());

    TabsModelNG::HandleDividerStrokeWidth(node, MakeDimResObj(RES_ID_1, Dimension(12.0, DimensionUnit::VP)));
    ASSERT_NE(pattern_->resourceMgr_, nullptr);
    pattern_->resourceMgr_->ReloadResources();
    EXPECT_DOUBLE_EQ(layoutProperty_->GetDividerValue().strokeWidth.Value(), 12.0);
    EXPECT_EQ(layoutProperty_->GetDividerValue().strokeWidth.Unit(), DimensionUnit::VP);

    TabsModelNG::HandleDividerStrokeWidth(node, MakeDimResObj(RES_ID_2, Dimension(-5.0, DimensionUnit::VP)));
    pattern_->resourceMgr_->ReloadResources();
    EXPECT_EQ(layoutProperty_->GetDividerValue().strokeWidth.Unit(), DimensionUnit::PX);
    EXPECT_DOUBLE_EQ(layoutProperty_->GetDividerValue().strokeWidth.Value(), 0.0);
}

/**
 * @tc.name: HandleDividerColorBranches001
 * @tc.desc: Parsed color marks user-set; unparseable falls back to theme and clears user flag.
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelResTddTestNg, HandleDividerColorBranches001, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    auto* node = AceType::RawPtr(frameNode_);

    // Seed the Divider property: the reload callback's no-arg GetDividerValue()
    // throws on an empty optional.
    TabsModelNG::SetDivider(node, TabsItemDivider());

    TabsModelNG::HandleDividerColor(node, MakeColorResObj(RES_ID_1, Color::RED));
    pattern_->resourceMgr_->ReloadResources();
    EXPECT_EQ(layoutProperty_->GetDividerValue().color, Color::RED);
    EXPECT_TRUE(layoutProperty_->GetDividerColorSetByUserValue());

    // STRING type resolving to empty string -> ParseResColor fails -> theme color + not-by-user.
    TabsModelNG::HandleDividerColor(node, MakeStringResObj(RES_ID_2, ""));
    pattern_->resourceMgr_->ReloadResources();
    EXPECT_FALSE(layoutProperty_->GetDividerColorSetByUserValue());
}

/**
 * @tc.name: HandleDividerMarginBranches001
 * @tc.desc: Start/End margin set on valid vp, reset on percent/negative.
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelResTddTestNg, HandleDividerMarginBranches001, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    auto* node = AceType::RawPtr(frameNode_);

    // Seed the Divider property: the reload callback's no-arg GetDividerValue()
    // throws on an empty optional.
    TabsModelNG::SetDivider(node, TabsItemDivider());

    TabsModelNG::HandleDividerStartMargin(node, MakeDimResObj(RES_ID_1, Dimension(8.0, DimensionUnit::VP)));
    pattern_->resourceMgr_->ReloadResources();
    EXPECT_DOUBLE_EQ(layoutProperty_->GetDividerValue().startMargin.Value(), 8.0);

    TabsModelNG::HandleDividerStartMargin(node, MakeDimResObj(RES_ID_2, Dimension(50.0, DimensionUnit::PERCENT)));
    pattern_->resourceMgr_->ReloadResources();
    EXPECT_EQ(layoutProperty_->GetDividerValue().startMargin.Unit(), DimensionUnit::PX);

    TabsModelNG::HandleDividerEndMargin(node, MakeDimResObj(RES_ID_1, Dimension(9.0, DimensionUnit::VP)));
    pattern_->resourceMgr_->ReloadResources();
    EXPECT_DOUBLE_EQ(layoutProperty_->GetDividerValue().endMargin.Value(), 9.0);

    TabsModelNG::HandleDividerEndMargin(node, MakeDimResObj(RES_ID_2, Dimension(-1.0, DimensionUnit::VP)));
    pattern_->resourceMgr_->ReloadResources();
    EXPECT_EQ(layoutProperty_->GetDividerValue().endMargin.Unit(), DimensionUnit::PX);
}

/**
 * @tc.name: HandleSidebarTitleBarIconSuccess001
 * @tc.desc: ParseResMedia success stores icon on sidebar title bar options.
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelResTddTestNg, HandleSidebarTitleBarIconSuccess001, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    auto* node = AceType::RawPtr(frameNode_);

    TabsModelNG::HandleSidebarTitleBarIcon(node, MakeStringResObj(RES_ID_1, "icon.png"));
    pattern_->resourceMgr_->ReloadResources();
    ASSERT_TRUE(pattern_->sidebarTitleBarOptions_.icon.has_value());
    EXPECT_EQ(pattern_->sidebarTitleBarOptions_.icon.value(), "icon.png");
}

/**
 * @tc.name: CreateWithResourceObjDispatch001
 * @tc.desc: Static CreateWithResourceObj dispatches DIVIDER_STROKE_WIDTH to its handler.
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelResTddTestNg, CreateWithResourceObjDispatch001, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    auto* node = AceType::RawPtr(frameNode_);

    // Seed the Divider property: the reload callback's no-arg GetDividerValue()
    // throws on an empty optional.
    TabsModelNG::SetDivider(node, TabsItemDivider());

    TabsModelNG::CreateWithResourceObj(
        node, TabJsResType::DIVIDER_STROKE_WIDTH, MakeDimResObj(RES_ID_1, Dimension(15.0, DimensionUnit::VP)));
    pattern_->resourceMgr_->ReloadResources();
    EXPECT_DOUBLE_EQ(layoutProperty_->GetDividerValue().strokeWidth.Value(), 15.0);
}

/**
 * @tc.name: CreateWithResourceObjInstance001
 * @tc.desc: Instance overload reads MainFrameNode and dispatches by resource type.
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelResTddTestNg, CreateWithResourceObjInstance001, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    // Seed the Divider property: the reload callback's no-arg GetDividerValue()
    // throws on an empty optional.
    TabsModelNG::SetDivider(AceType::RawPtr(frameNode_), TabsItemDivider());
    // MainFrameNode is the tabs node before contents are created.
    model.CreateWithResourceObj(
        TabJsResType::DIVIDER_STROKE_WIDTH, MakeDimResObj(RES_ID_1, Dimension(20.0, DimensionUnit::VP)));
    ASSERT_NE(pattern_->resourceMgr_, nullptr);
    pattern_->resourceMgr_->ReloadResources();
    EXPECT_DOUBLE_EQ(layoutProperty_->GetDividerValue().strokeWidth.Value(), 20.0);
    CreateTabContents(2);
    CreateTabsDone(model);
}

/**
 * @tc.name: CreateWithSidebarResourceObjBranches001
 * @tc.desc: Early-returns when ConfigChangePerform off; registers SIDEBAR_WIDTH handler when on.
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelResTddTestNg, CreateWithSidebarResourceObjBranches001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    auto* node = AceType::RawPtr(frameNode_);

    // ConfigChangePerform off -> early return, nothing registered.
    g_isConfigChangePerform = false;
    TabsModelNG::CreateWithSidebarResourceObj(
        node, TabJsResType::SIDEBAR_WIDTH, MakeDimResObj(RES_ID_1, Dimension(140.0, DimensionUnit::VP)));
    EXPECT_FALSE(layoutProperty_->HasSidebarWidth());

    // ConfigChangePerform on -> SIDEBAR_WIDTH dispatches to HandleSidebarWidth.
    g_isConfigChangePerform = true;
    TabsModelNG::CreateWithSidebarResourceObj(
        node, TabJsResType::SIDEBAR_WIDTH, MakeDimResObj(RES_ID_1, Dimension(140.0, DimensionUnit::VP)));
    pattern_->resourceMgr_->ReloadResources();
    ASSERT_TRUE(layoutProperty_->GetSidebarWidth().has_value());
    EXPECT_DOUBLE_EQ(layoutProperty_->GetSidebarWidthValue().Value(), 140.0);
}

/**
 * @tc.name: ProcessDimensionWithResourceObjBranches001
 * @tc.desc: Non-null resObj registers and fills BarFloatingStyle field; null removes it.
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelResTddTestNg, ProcessDimensionWithResourceObjBranches001, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    TabsModelNG model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    auto* node = AceType::RawPtr(frameNode_);

    TabsModelNG::ProcessDimensionWithResourceObj(
        node, "smallBarWidth", MakeDimResObj(RES_ID_1, Dimension(60.0, DimensionUnit::VP)));
    pattern_->resourceMgr_->ReloadResources();
    ASSERT_TRUE(layoutProperty_->GetBarFloatingStyle().has_value());
    ASSERT_TRUE(layoutProperty_->GetBarFloatingStyleValue().smallBarWidth.has_value());
    EXPECT_DOUBLE_EQ(layoutProperty_->GetBarFloatingStyleValue().smallBarWidth->Value(), 60.0);

    // null resObj -> RemoveResObj path, registered key cleared.
    ASSERT_NE(pattern_->resourceMgr_, nullptr);
    EXPECT_EQ(pattern_->resourceMgr_->resMap_.count("tabs.smallBarWidth"), 1);
    TabsModelNG::ProcessDimensionWithResourceObj(node, "smallBarWidth", nullptr);
    EXPECT_TRUE(pattern_->resourceMgr_ == nullptr ||
        pattern_->resourceMgr_->resMap_.count("tabs.smallBarWidth") == 0);
}

/**
 * @tc.name: ProcessTopDimensionWithResourceObjBranches001
 * @tc.desc: Non-null resObj registers and fills BarTopFloatingStyle.barWidth; null removes it.
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelResTddTestNg, ProcessTopDimensionWithResourceObjBranches001, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    auto* node = AceType::RawPtr(frameNode_);

    TabsModelNG::ProcessTopDimensionWithResourceObj(
        node, "barWidth", MakeDimResObj(RES_ID_1, Dimension(200.0, DimensionUnit::VP)));
    pattern_->resourceMgr_->ReloadResources();
    ASSERT_TRUE(layoutProperty_->GetBarTopFloatingStyle().has_value());
    ASSERT_TRUE(layoutProperty_->GetBarTopFloatingStyleValue().barWidth.has_value());
    EXPECT_DOUBLE_EQ(layoutProperty_->GetBarTopFloatingStyleValue().barWidth->Value(), 200.0);

    ASSERT_NE(pattern_->resourceMgr_, nullptr);
    EXPECT_EQ(pattern_->resourceMgr_->resMap_.count("tabs.top.barWidth"), 1);
    TabsModelNG::ProcessTopDimensionWithResourceObj(node, "barWidth", nullptr);
    EXPECT_TRUE(pattern_->resourceMgr_ == nullptr ||
        pattern_->resourceMgr_->resMap_.count("tabs.top.barWidth") == 0);
}

/**
 * @tc.name: ProcessTopColorWithResourceObjBranches001
 * @tc.desc: Parsed color sets maskColor; unparseable clears it to nullopt.
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelResTddTestNg, ProcessTopColorWithResourceObjBranches001, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    auto* node = AceType::RawPtr(frameNode_);

    TabsModelNG::ProcessTopColorWithResourceObj(node, "maskColor", MakeColorResObj(RES_ID_1, Color::BLUE));
    pattern_->resourceMgr_->ReloadResources();
    ASSERT_TRUE(layoutProperty_->GetBarTopFloatingStyle().has_value());
    ASSERT_TRUE(layoutProperty_->GetBarTopFloatingStyleValue().maskColor.has_value());
    EXPECT_EQ(layoutProperty_->GetBarTopFloatingStyleValue().maskColor.value(), Color::BLUE);

    // Empty STRING -> ParseResColor fails -> maskColor reset to nullopt.
    TabsModelNG::ProcessTopColorWithResourceObj(node, "maskColor", MakeStringResObj(RES_ID_2, ""));
    pattern_->resourceMgr_->ReloadResources();
    EXPECT_FALSE(layoutProperty_->GetBarTopFloatingStyleValue().maskColor.has_value());
}
} // namespace OHOS::Ace::NG
