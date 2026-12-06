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
#include "core/components/tab_bar/tab_theme.h"
#include "core/components_ng/pattern/tabs/tab_content_model_ng.h"
#include "core/components_ng/pattern/tabs/tab_content_node.h"
#include "core/components_ng/pattern/tabs/tab_content_pattern.h"

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t RES_ID_1 = 201;
constexpr int32_t RES_ID_2 = 202;
constexpr int32_t RES_ID_3 = 203;
constexpr int32_t RES_ID_4 = 204;

RefPtr<ResourceObject> MakeDimResObj(int32_t resId, const Dimension& dim)
{
    AddMockResourceData(static_cast<uint32_t>(resId), dim);
    std::vector<ResourceObjectParams> params;
    return AceType::MakeRefPtr<ResourceObject>(
        resId, static_cast<int32_t>(ResourceType::FLOAT), params, "", "", Container::CurrentIdSafely());
}

RefPtr<ResourceObject> MakeStringResObj(int32_t resId, const std::string& str)
{
    AddMockResourceData(static_cast<uint32_t>(resId), str);
    std::vector<ResourceObjectParams> params;
    return AceType::MakeRefPtr<ResourceObject>(
        resId, static_cast<int32_t>(ResourceType::STRING), params, "", "", Container::CurrentIdSafely());
}
} // namespace

class TabContentModelResTddTestNg : public TabsTestNg {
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
        TabsTestNg::TearDown();
    }

protected:
    // Creates a standalone TabContent and caches its node/pattern for assertions.
    void PrepareTabContent()
    {
        CreateTabContent();
        tcNode_ = ViewStackProcessor::GetInstance()->GetMainFrameNode();
        auto tabContentNode = AceType::DynamicCast<TabContentNode>(tcNode_);
        ASSERT_NE(tabContentNode, nullptr);
        tcPattern_ = tabContentNode->GetPattern<TabContentPattern>();
        ASSERT_NE(tcPattern_, nullptr);
    }
    FrameNode* tcNode_ = nullptr;
    RefPtr<TabContentPattern> tcPattern_;
};

/**
 * @tc.name: SetPaddingNodeBranches001
 * @tc.desc: SetPadding(node, padding) stores provided edges; absent edges stay nullopt.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelResTddTestNg, SetPaddingNodeBranches001, TestSize.Level1)
{
    PrepareTabContent();
    ASSERT_NE(tcPattern_, nullptr);
    PaddingProperty padding;
    padding.left = NG::CalcLength(Dimension(10.0, DimensionUnit::VP));
    padding.right = NG::CalcLength(Dimension(20.0, DimensionUnit::VP));
    padding.top = NG::CalcLength(Dimension(30.0, DimensionUnit::VP));
    padding.bottom = NG::CalcLength(Dimension(40.0, DimensionUnit::VP));
    TabContentModelNG::SetPadding(tcNode_, padding);
    ASSERT_TRUE(tcPattern_->GetPadding().left.has_value());
    EXPECT_DOUBLE_EQ(tcPattern_->GetPadding().left.value().GetDimension().Value(), 10.0);
    EXPECT_DOUBLE_EQ(tcPattern_->GetPadding().right.value().GetDimension().Value(), 20.0);
    EXPECT_DOUBLE_EQ(tcPattern_->GetPadding().top.value().GetDimension().Value(), 30.0);
    EXPECT_DOUBLE_EQ(tcPattern_->GetPadding().bottom.value().GetDimension().Value(), 40.0);

    // Only left provided -> has_value() false branch for the other three edges.
    PaddingProperty leftOnly;
    leftOnly.left = NG::CalcLength(Dimension(5.0, DimensionUnit::VP));
    TabContentModelNG::SetPadding(tcNode_, leftOnly);
    EXPECT_DOUBLE_EQ(tcPattern_->GetPadding().left.value().GetDimension().Value(), 5.0);
    EXPECT_FALSE(tcPattern_->GetPadding().right.has_value());
}

/**
 * @tc.name: SetSidebarSectionValidation001
 * @tc.desc: Out-of-range titleStyle falls back to STANDARD; valid style is preserved.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelResTddTestNg, SetSidebarSectionValidation001, TestSize.Level1)
{
    PrepareTabContent();
    ASSERT_NE(tcPattern_, nullptr);
    SidebarSection section;
    section.title = "Group";
    section.titleStyle = static_cast<SidebarSectionTitleStyle>(5); // out of range
    TabContentModelNG::SetSidebarSection(tcNode_, section);
    auto stored = tcPattern_->GetSidebarSection();
    ASSERT_TRUE(stored.has_value());
    EXPECT_EQ(stored->titleStyle, SidebarSectionTitleStyle::STANDARD);
    EXPECT_EQ(stored->title, "Group");

    SidebarSection emphasized;
    emphasized.title = "G2";
    emphasized.titleStyle = SidebarSectionTitleStyle::EMPHASIZED;
    TabContentModelNG::SetSidebarSection(tcNode_, emphasized);
    EXPECT_EQ(tcPattern_->GetSidebarSection()->titleStyle, SidebarSectionTitleStyle::EMPHASIZED);
}

/**
 * @tc.name: SidebarSectionTitleResource001
 * @tc.desc: resourceTitleObject registers a resource whose reload rewrites the section title.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelResTddTestNg, SidebarSectionTitleResource001, TestSize.Level1)
{
    PrepareTabContent();
    ASSERT_NE(tcPattern_, nullptr);
    SidebarSection section;
    section.title = "Original";
    section.resourceTitleObject = MakeStringResObj(RES_ID_1, "NewTitle");
    TabContentModelNG::SetSidebarSection(tcNode_, section);
    ASSERT_NE(tcPattern_->resourceMgr_, nullptr);
    tcPattern_->resourceMgr_->ReloadResources();
    auto stored = tcPattern_->GetSidebarSection();
    ASSERT_TRUE(stored.has_value());
    EXPECT_EQ(stored->title, "NewTitle");
}

/**
 * @tc.name: CreateIndicatorResObjSuccess001
 * @tc.desc: Valid dimension resources populate indicator height/width/borderRadius/marginTop.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelResTddTestNg, CreateIndicatorResObjSuccess001, TestSize.Level1)
{
    PrepareTabContent();
    ASSERT_NE(tcPattern_, nullptr);
    auto resObj = MakeDimResObj(RES_ID_1, Dimension(7.0, DimensionUnit::VP));
    TabContentModelNG::CreateIndicatorHeightWithResourceObj(tcNode_, resObj);
    TabContentModelNG::CreateIndicatorWidthWithResourceObj(tcNode_, resObj);
    TabContentModelNG::CreateIndicatorBorderRadiusWithResourceObj(tcNode_, resObj);
    TabContentModelNG::CreateIndicatorMarginTopWithResourceObj(tcNode_, resObj);
    tcPattern_->resourceMgr_->ReloadResources();
    const auto& indicator = tcPattern_->GetIndicatorStyle();
    EXPECT_DOUBLE_EQ(indicator.height.Value(), 7.0);
    EXPECT_DOUBLE_EQ(indicator.width.Value(), 7.0);
    EXPECT_DOUBLE_EQ(indicator.borderRadius.Value(), 7.0);
    EXPECT_DOUBLE_EQ(indicator.marginTop.Value(), 7.0);
}

/**
 * @tc.name: CreateIndicatorResObjDefault001
 * @tc.desc: Negative dimension resources fall back to defaults/theme values.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelResTddTestNg, CreateIndicatorResObjDefault001, TestSize.Level1)
{
    PrepareTabContent();
    ASSERT_NE(tcPattern_, nullptr);
    auto tabTheme = tcNode_->GetTheme<TabTheme>(true);
    ASSERT_NE(tabTheme, nullptr);
    auto negRes = MakeDimResObj(RES_ID_2, Dimension(-1.0, DimensionUnit::VP));
    TabContentModelNG::CreateIndicatorHeightWithResourceObj(tcNode_, negRes);
    TabContentModelNG::CreateIndicatorWidthWithResourceObj(tcNode_, negRes);
    TabContentModelNG::CreateIndicatorBorderRadiusWithResourceObj(tcNode_, negRes);
    TabContentModelNG::CreateIndicatorMarginTopWithResourceObj(tcNode_, negRes);
    tcPattern_->resourceMgr_->ReloadResources();
    const auto& indicator = tcPattern_->GetIndicatorStyle();
    EXPECT_EQ(indicator.width, 0.0_vp);
    EXPECT_EQ(indicator.borderRadius, 0.0_vp);
    EXPECT_EQ(indicator.height, tabTheme->GetActiveIndicatorWidth());
    EXPECT_EQ(indicator.marginTop, tabTheme->GetSubTabIndicatorGap());
}

/**
 * @tc.name: CreateBoardStyleBorderRadiusResObj001
 * @tc.desc: Valid radius stored; negative radius falls back to theme focus indicator radius.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelResTddTestNg, CreateBoardStyleBorderRadiusResObj001, TestSize.Level1)
{
    PrepareTabContent();
    ASSERT_NE(tcPattern_, nullptr);
    auto tabTheme = tcNode_->GetTheme<TabTheme>(true);
    ASSERT_NE(tabTheme, nullptr);
    TabContentModelNG::CreateBoardStyleBorderRadiusWithResourceObj(
        tcNode_, MakeDimResObj(RES_ID_1, Dimension(6.0, DimensionUnit::VP)));
    tcPattern_->resourceMgr_->ReloadResources();
    EXPECT_DOUBLE_EQ(tcPattern_->GetBoardStyle().borderRadius.Value(), 6.0);

    TabContentModelNG::CreateBoardStyleBorderRadiusWithResourceObj(
        tcNode_, MakeDimResObj(RES_ID_2, Dimension(-2.0, DimensionUnit::VP)));
    tcPattern_->resourceMgr_->ReloadResources();
    EXPECT_EQ(tcPattern_->GetBoardStyle().borderRadius, tabTheme->GetFocusIndicatorRadius());
}

/**
 * @tc.name: CreatePaddingWithResourceObjSuccess001
 * @tc.desc: Valid non-negative vp resource sets all four padding edges.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelResTddTestNg, CreatePaddingWithResourceObjSuccess001, TestSize.Level1)
{
    PrepareTabContent();
    ASSERT_NE(tcPattern_, nullptr);
    TabContentModelNG::CreatePaddingWithResourceObj(
        tcNode_, MakeDimResObj(RES_ID_1, Dimension(11.0, DimensionUnit::VP)));
    tcPattern_->resourceMgr_->ReloadResources();
    const auto& padding = tcPattern_->GetPadding();
    EXPECT_DOUBLE_EQ(padding.left.value().GetDimension().Value(), 11.0);
    EXPECT_DOUBLE_EQ(padding.right.value().GetDimension().Value(), 11.0);
    EXPECT_DOUBLE_EQ(padding.top.value().GetDimension().Value(), 11.0);
    EXPECT_DOUBLE_EQ(padding.bottom.value().GetDimension().Value(), 11.0);
}

/**
 * @tc.name: CreatePaddingLeftRightResObj001
 * @tc.desc: Left/right use parsed value when valid, theme padding otherwise (sub vs bottom style).
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelResTddTestNg, CreatePaddingLeftRightResObj001, TestSize.Level1)
{
    PrepareTabContent();
    ASSERT_NE(tcPattern_, nullptr);
    auto tabTheme = tcNode_->GetTheme<TabTheme>(true);
    ASSERT_NE(tabTheme, nullptr);
    // Valid values (distinct ids so mock dimension data does not collide).
    TabContentModelNG::CreatePaddingLeftWithResourceObj(
        tcNode_, MakeDimResObj(RES_ID_1, Dimension(13.0, DimensionUnit::VP)), true, false);
    TabContentModelNG::CreatePaddingRightWithResourceObj(
        tcNode_, MakeDimResObj(RES_ID_3, Dimension(14.0, DimensionUnit::VP)), true, false);
    tcPattern_->resourceMgr_->ReloadResources();
    EXPECT_DOUBLE_EQ(tcPattern_->GetPadding().left.value().GetDimension().Value(), 13.0);
    EXPECT_DOUBLE_EQ(tcPattern_->GetPadding().right.value().GetDimension().Value(), 14.0);

    // Invalid (negative) -> theme defaults; isSubTabStyle true vs false.
    TabContentModelNG::CreatePaddingLeftWithResourceObj(
        tcNode_, MakeDimResObj(RES_ID_2, Dimension(-1.0, DimensionUnit::VP)), true, false);
    TabContentModelNG::CreatePaddingRightWithResourceObj(
        tcNode_, MakeDimResObj(RES_ID_2, Dimension(-1.0, DimensionUnit::VP)), false, false);
    tcPattern_->resourceMgr_->ReloadResources();
    EXPECT_EQ(tcPattern_->GetPadding().left.value().GetDimension(), tabTheme->GetSubTabHorizontalPadding());
    EXPECT_EQ(tcPattern_->GetPadding().right.value().GetDimension(), tabTheme->GetBottomTabHorizontalPadding());
}

/**
 * @tc.name: CreatePaddingTopBottomResObj001
 * @tc.desc: Top/bottom use parsed value when valid, 0_vp for non-sub style otherwise.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelResTddTestNg, CreatePaddingTopBottomResObj001, TestSize.Level1)
{
    PrepareTabContent();
    ASSERT_NE(tcPattern_, nullptr);
    TabContentModelNG::CreatePaddingTopWithResourceObj(
        tcNode_, MakeDimResObj(RES_ID_1, Dimension(15.0, DimensionUnit::VP)), false, false);
    TabContentModelNG::CreatePaddingBottomWithResourceObj(
        tcNode_, MakeDimResObj(RES_ID_4, Dimension(16.0, DimensionUnit::VP)), false, false);
    tcPattern_->resourceMgr_->ReloadResources();
    EXPECT_DOUBLE_EQ(tcPattern_->GetPadding().top.value().GetDimension().Value(), 15.0);
    EXPECT_DOUBLE_EQ(tcPattern_->GetPadding().bottom.value().GetDimension().Value(), 16.0);

    // Invalid (negative) with isSubTabStyle=false -> both default to 0_vp.
    TabContentModelNG::CreatePaddingTopWithResourceObj(
        tcNode_, MakeDimResObj(RES_ID_2, Dimension(-1.0, DimensionUnit::VP)), false, false);
    TabContentModelNG::CreatePaddingBottomWithResourceObj(
        tcNode_, MakeDimResObj(RES_ID_2, Dimension(-1.0, DimensionUnit::VP)), false, false);
    tcPattern_->resourceMgr_->ReloadResources();
    EXPECT_EQ(tcPattern_->GetPadding().top.value().GetDimension(), 0.0_vp);
    EXPECT_EQ(tcPattern_->GetPadding().bottom.value().GetDimension(), 0.0_vp);
}
} // namespace OHOS::Ace::NG
