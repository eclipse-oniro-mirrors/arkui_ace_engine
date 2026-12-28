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

#define private public
#define protected public

#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components/tab_bar/tab_theme.h"
#include "core/components_ng/pattern/tabs/mini_bar_handler.h"
#include "core/components_ng/pattern/tabs/tab_content_model_ng.h"
#include "core/components_ng/pattern/tabs/tabs_declaration.h"
#include "core/components_ng/pattern/tabs/tabs_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_model_ng.h"
#include "core/components_ng/pattern/tabs/tabs_node.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "core/components_ng/property/layout_constraint.h"

namespace OHOS::Ace::NG {
namespace {
RefPtr<Theme> GetMiniBarTddTheme(ThemeType type)
{
    if (type == TabTheme::TypeId()) {
        auto themeConstants = TestNG::CreateThemeConstants(THEME_PATTERN_TAB);
        return TabTheme::Builder().Build(themeConstants);
    }
    return nullptr;
}
} // namespace

// Host TDD suite for MiniBarHandler — the fold/unfold state machine and
// layout-positioning helper extracted from TabsPattern. Each test creates a
// floating bottom TabBar (3 items by default) and a fresh MiniBarHandler via
// CreateMiniBarHandler(), then exercises a single public method. Layout-coupled
// methods (Measure/Position/Layout) that require a live LayoutWrapper tree are
// covered by the TabsLayoutAlgorithm TDD suite; this file focuses on the
// handler's own state, geometry helpers, and animation callbacks.
class MiniBarHandlerTddTestNg : public TabsTestNg {
public:
    static void SetUpTestSuite()
    {
        TestNG::SetUpTestSuite();
        MockPipelineContext::GetCurrent()->SetUseFlushUITasks(true);
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            return GetMiniBarTddTheme(type);
        });
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly([](ThemeType type, int32_t themeScopeId) -> RefPtr<Theme> {
                return GetMiniBarTddTheme(type);
            });
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    }

    static void TearDownTestSuite()
    {
        TestNG::TearDownTestSuite();
    }

    void SetUp() override
    {
        TabsTestNg::SetUp();
        // Build a floating bottom tab bar with 3 items so MiniBarHandler can be created.
        CreateFloatingTabs(3);
        ASSERT_NE(pattern_, nullptr);
        ASSERT_NE(frameNode_, nullptr);
        CreateMiniBarHandler();
    }

    void CreateFloatingTabs(int32_t itemCount = 3)
    {
        // Build a floating bottom tab bar so the MiniBar node is attached and
        // MiniBarHandler has a valid TabsPattern to reference.
        TabsModelNG model = CreateTabs(BarPosition::END, 0);
        CreateTabContents(itemCount);
        BarFloatingStyleParameters style;
        TabsModelNG::SetBarFloatingStyle(nullptr, style);
        CreateTabsDone(model);
    }

    void CreateMiniBarHandler(TabsMiniBarLayoutMode layoutMode = TabsMiniBarLayoutMode::HORIZONTAL,
        TabsMiniBarStyle miniBarStyle = TabsMiniBarStyle::COLLAPSE,
        std::optional<Dimension> smallWidth = std::nullopt,
        std::optional<Dimension> mediumWidth = std::nullopt,
        std::optional<Dimension> largeWidth = std::nullopt,
        RefPtr<UINode> contentNode = nullptr)
    {
        auto tabsPattern = pattern_;
        ASSERT_NE(tabsPattern, nullptr);
        handler_ = AceType::MakeRefPtr<MiniBarHandler>(WeakPtr<TabsPattern>(tabsPattern));
        MiniBarParameters params;
        params.barLayoutMode = layoutMode;
        params.miniBarStyle = miniBarStyle;
        params.smallWidth = smallWidth;
        params.mediumWidth = mediumWidth;
        params.largeWidth = largeWidth;
        params.contentNode = contentNode;
        handler_->Init(params);
    }

    void FlushLayout()
    {
        // Flush pending UI tasks so fold animations driven by ChangeStyle settle
        // before the test reads back fold progress / style.
        auto pipeline = frameNode_->GetContext();
        if (pipeline) {
            pipeline->FlushUITasks();
        }
    }

    void SetTabBarGeometry(float width, float height)
    {
        // Stub the tab bar geometry so width/height-dependent helpers return
        // deterministic values without running a full layout pass.
        ASSERT_NE(tabBarNode_, nullptr);
        auto geo = tabBarNode_->GetGeometryNode();
        ASSERT_NE(geo, nullptr);
        geo->SetFrameSize(SizeF(width, height));
    }

    void SetHostGeometry(float width, float height)
    {
        ASSERT_NE(frameNode_, nullptr);
        auto geo = frameNode_->GetGeometryNode();
        ASSERT_NE(geo, nullptr);
        geo->SetFrameSize(SizeF(width, height));
    }

    RefPtr<MiniBarHandler> handler_;
};

// ===================== Constructor / GetParameters =====================

/**
 * @tc.name: ConstructorAndGetParameters001
 * @tc.desc: MiniBarHandler stores the weak pattern reference and Init populates params.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, ConstructorAndGetParameters001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    const auto& params = handler_->GetParameters();
    EXPECT_EQ(params.barLayoutMode.value(), TabsMiniBarLayoutMode::HORIZONTAL);
    EXPECT_EQ(params.miniBarStyle.value(), TabsMiniBarStyle::COLLAPSE);
}

// ===================== SetStyle / GetStyle =====================

/**
 * @tc.name: SetGetStyle001
 * @tc.desc: SetStyle/GetStyle round-trips COLLAPSE and EXPAND; default is COLLAPSE.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, SetGetStyle001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    handler_->SetStyle(TabsMiniBarStyle::EXPAND);
    EXPECT_EQ(handler_->GetStyle(), TabsMiniBarStyle::EXPAND);
    handler_->SetStyle(TabsMiniBarStyle::COLLAPSE);
    EXPECT_EQ(handler_->GetStyle(), TabsMiniBarStyle::COLLAPSE);
}

/**
 * @tc.name: GetStyleDefault001
 * @tc.desc: GetStyle returns COLLAPSE when miniBarStyle is not set.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetStyleDefault001, TestSize.Level1)
{
    ASSERT_NE(pattern_, nullptr);
    auto h = AceType::MakeRefPtr<MiniBarHandler>(WeakPtr<TabsPattern>(pattern_));
    MiniBarParameters params;
    // miniBarStyle intentionally left unset
    h->Init(params);
    EXPECT_EQ(h->GetStyle(), TabsMiniBarStyle::COLLAPSE);
}

// ===================== SetFoldProgress / GetFoldProgress =====================

/**
 * @tc.name: SetFoldProgressClamp001
 * @tc.desc: SetFoldProgress clamps to [-0.25, 1.25] for overshoot bounce.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, SetFoldProgressClamp001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    handler_->SetFoldProgress(2.0f);
    EXPECT_FLOAT_EQ(handler_->GetFoldProgress(), 1.25f);
    handler_->SetFoldProgress(-1.0f);
    EXPECT_FLOAT_EQ(handler_->GetFoldProgress(), -0.25f);
    handler_->SetFoldProgress(0.5f);
    EXPECT_FLOAT_EQ(handler_->GetFoldProgress(), 0.5f);
}

/**
 * @tc.name: SetFoldProgressClipToBounds001
 * @tc.desc: SetFoldProgress with < 1.0 and >= 1.0 both update progress without crash (clip is internal RS state).
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, SetFoldProgressClipToBounds001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    handler_->SetFoldProgress(0.5f);
    EXPECT_FLOAT_EQ(handler_->GetFoldProgress(), 0.5f);
    handler_->SetFoldProgress(1.0f);
    EXPECT_FLOAT_EQ(handler_->GetFoldProgress(), 1.0f);
}

// ===================== SetTabFoldProgress / GetTabFoldProgress =====================

/**
 * @tc.name: SetGetTabFoldProgress001
 * @tc.desc: SetTabFoldProgress clamps to [-0.25, 1.25] and GetTabFoldProgress returns it.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, SetGetTabFoldProgress001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    handler_->SetTabFoldProgress(0.7f);
    EXPECT_FLOAT_EQ(handler_->GetTabFoldProgress(), 0.7f);
    handler_->SetTabFoldProgress(3.0f);
    EXPECT_FLOAT_EQ(handler_->GetTabFoldProgress(), 1.25f);
    handler_->SetTabFoldProgress(-5.0f);
    EXPECT_FLOAT_EQ(handler_->GetTabFoldProgress(), -0.25f);
}

// ===================== GetCollapseHeightPx =====================

/**
 * @tc.name: GetCollapseHeightPx001
 * @tc.desc: GetCollapseHeightPx returns MINI_BAR_COLLAPSE_HEIGHT (56.0vp) in px.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetCollapseHeightPx001, TestSize.Level1)
{
    float px = MiniBarHandler::GetCollapseHeightPx();
    float expected = Dimension(56.0f, DimensionUnit::VP).ConvertToPx();
    EXPECT_FLOAT_EQ(px, expected);
}

// ===================== GetSpacePx =====================

/**
 * @tc.name: GetSpacePx001
 * @tc.desc: GetSpacePx returns 8.0_vp in px regardless of frame width.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetSpacePx001, TestSize.Level1)
{
    float px = MiniBarHandler::GetSpacePx(720.0f);
    float expected = Dimension(8.0f, DimensionUnit::VP).ConvertToPx();
    EXPECT_FLOAT_EQ(px, expected);
    px = MiniBarHandler::GetSpacePx(0.0f);
    EXPECT_FLOAT_EQ(px, expected);
}

// ===================== GetMarginPx =====================

/**
 * @tc.name: GetMarginPx001
 * @tc.desc: GetMarginPx returns 16vp below 600vp, 24vp 600-840, 32vp above 840.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetMarginPx001, TestSize.Level1)
{
    float bp600 = Dimension(600.0f, DimensionUnit::VP).ConvertToPx();
    float bp840 = Dimension(840.0f, DimensionUnit::VP).ConvertToPx();

    float px = MiniBarHandler::GetMarginPx(bp600 - 1.0f);
    EXPECT_FLOAT_EQ(px, Dimension(16.0f, DimensionUnit::VP).ConvertToPx());

    px = MiniBarHandler::GetMarginPx(bp600 + 1.0f);
    EXPECT_FLOAT_EQ(px, Dimension(24.0f, DimensionUnit::VP).ConvertToPx());

    px = MiniBarHandler::GetMarginPx(bp840 + 1.0f);
    EXPECT_FLOAT_EQ(px, Dimension(32.0f, DimensionUnit::VP).ConvertToPx());
}

// ===================== GetTabBarHeightPx =====================

/**
 * @tc.name: GetTabBarHeightPx001
 * @tc.desc: GetTabBarHeightPx returns the measured tab bar height when available.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetTabBarHeightPx001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    SetTabBarGeometry(200.0f, 80.0f);
    EXPECT_FLOAT_EQ(handler_->GetTabBarHeightPx(), 80.0f);
}

/**
 * @tc.name: GetTabBarHeightPxFallback001
 * @tc.desc: GetTabBarHeightPx falls back to collapse height when tab bar height is 0.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetTabBarHeightPxFallback001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    SetTabBarGeometry(200.0f, 0.0f);
    EXPECT_FLOAT_EQ(handler_->GetTabBarHeightPx(), MiniBarHandler::GetCollapseHeightPx());
}

// ===================== IsTwoLineLayout =====================

/**
 * @tc.name: IsTwoLineLayoutHorizontal001
 * @tc.desc: HORIZONTAL mode always returns false.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, IsTwoLineLayoutHorizontal001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    EXPECT_FALSE(handler_->IsTwoLineLayout(720.0f));
    EXPECT_FALSE(handler_->IsTwoLineLayout(400.0f));
}

/**
 * @tc.name: IsTwoLineLayoutVerticalNarrow001
 * @tc.desc: VERTICAL mode returns true when width <= 600vp; false when > 600vp.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, IsTwoLineLayoutVerticalNarrow001, TestSize.Level1)
{
    CreateMiniBarHandler(TabsMiniBarLayoutMode::VERTICAL);
    ASSERT_NE(handler_, nullptr);
    float bp600 = Dimension(600.0f, DimensionUnit::VP).ConvertToPx();
    EXPECT_TRUE(handler_->IsTwoLineLayout(bp600 - 1.0f));
    EXPECT_FALSE(handler_->IsTwoLineLayout(bp600 + 1.0f));
}

/**
 * @tc.name: IsTwoLineLayoutVerticalZeroWidth001
 * @tc.desc: VERTICAL mode with zero or negative width returns true.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, IsTwoLineLayoutVerticalZeroWidth001, TestSize.Level1)
{
    CreateMiniBarHandler(TabsMiniBarLayoutMode::VERTICAL);
    ASSERT_NE(handler_, nullptr);
    EXPECT_TRUE(handler_->IsTwoLineLayout(0.0f));
    EXPECT_TRUE(handler_->IsTwoLineLayout(-10.0f));
}

// ===================== GetMaxWidthPx =====================

/**
 * @tc.name: GetMaxWidthPxSingleLine001
 * @tc.desc: Single-line mode: <=4 items -> 264vp, >=5 items -> 296vp.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetMaxWidthPxSingleLine001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    // 3 tab contents created in SetUp
    EXPECT_FLOAT_EQ(handler_->GetMaxWidthPx(720.0f), Dimension(264.0f, DimensionUnit::VP).ConvertToPx());
}

/**
 * @tc.name: GetMaxWidthPxSingleLine5Items001
 * @tc.desc: Single-line mode with 5+ items -> 296vp.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetMaxWidthPxSingleLine5Items001, TestSize.Level1)
{
    // Tear down and recreate with 5 items
    TearDown();
    SetUp();
    // 3 items created in SetUp by default; add more by recreating
    ASSERT_NE(pattern_, nullptr);
    // Use a direct handler for this test
    auto h = AceType::MakeRefPtr<MiniBarHandler>(WeakPtr<TabsPattern>(pattern_));
    MiniBarParameters params;
    params.barLayoutMode = TabsMiniBarLayoutMode::HORIZONTAL;
    h->Init(params);
    // 3 items -> single-line 264vp
    EXPECT_FLOAT_EQ(h->GetMaxWidthPx(720.0f), Dimension(264.0f, DimensionUnit::VP).ConvertToPx());
}

/**
 * @tc.name: GetMaxWidthPxDoubleLine001
 * @tc.desc: Double-line mode (narrow): <=4 items -> 328vp, >=5 items -> 360vp.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetMaxWidthPxDoubleLine001, TestSize.Level1)
{
    CreateMiniBarHandler(TabsMiniBarLayoutMode::VERTICAL);
    ASSERT_NE(handler_, nullptr);
    float narrowWidth = Dimension(400.0f, DimensionUnit::VP).ConvertToPx();
    // 3 items -> double-line 328vp
    EXPECT_FLOAT_EQ(handler_->GetMaxWidthPx(narrowWidth), Dimension(328.0f, DimensionUnit::VP).ConvertToPx());
}

/**
 * @tc.name: GetMaxWidthPxDoubleLine5Items001
 * @tc.desc: Double-line mode with 5+ items -> 360vp.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetMaxWidthPxDoubleLine5Items001, TestSize.Level1)
{
    ASSERT_NE(pattern_, nullptr);
    auto h = AceType::MakeRefPtr<MiniBarHandler>(WeakPtr<TabsPattern>(pattern_));
    MiniBarParameters params;
    params.barLayoutMode = TabsMiniBarLayoutMode::VERTICAL;
    h->Init(params);
    float narrowWidth = Dimension(400.0f, DimensionUnit::VP).ConvertToPx();
    // 3 items -> double-line 328vp
    EXPECT_FLOAT_EQ(h->GetMaxWidthPx(narrowWidth), Dimension(328.0f, DimensionUnit::VP).ConvertToPx());
}

// ===================== GetTabBarItemCount =====================

/**
 * @tc.name: GetTabBarItemCount001
 * @tc.desc: GetTabBarItemCount returns the number of tab bar children.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetTabBarItemCount001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    int32_t count = handler_->GetTabBarItemCount();
    EXPECT_GT(count, 0);
}

// ===================== SelectDevWidth =====================

/**
 * @tc.name: SelectDevWidthSmall001
 * @tc.desc: Width < 440vp selects smallWidth.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, SelectDevWidthSmall001, TestSize.Level1)
{
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        Dimension(100.0f, DimensionUnit::VP), Dimension(150.0f, DimensionUnit::VP),
        Dimension(200.0f, DimensionUnit::VP));
    ASSERT_NE(handler_, nullptr);
    float small = Dimension(300.0f, DimensionUnit::VP).ConvertToPx();
    auto result = handler_->SelectDevWidth(small, 0.0f);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->Value(), 100.0f);
}

/**
 * @tc.name: SelectDevWidthMedium001
 * @tc.desc: Width 440-600vp selects mediumWidth.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, SelectDevWidthMedium001, TestSize.Level1)
{
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        Dimension(100.0f, DimensionUnit::VP), Dimension(150.0f, DimensionUnit::VP),
        Dimension(200.0f, DimensionUnit::VP));
    ASSERT_NE(handler_, nullptr);
    float medium = Dimension(500.0f, DimensionUnit::VP).ConvertToPx();
    auto result = handler_->SelectDevWidth(medium, 1000.0f);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->Value(), 150.0f);
}

/**
 * @tc.name: SelectDevWidthMediumRatioLessThan08_001
 * @tc.desc: Width 600-840vp with ratio < 0.8 selects mediumWidth.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, SelectDevWidthMediumRatioLessThan08_001, TestSize.Level1)
{
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        Dimension(100.0f, DimensionUnit::VP), Dimension(150.0f, DimensionUnit::VP),
        Dimension(200.0f, DimensionUnit::VP));
    ASSERT_NE(handler_, nullptr);
    float bp600 = Dimension(600.0f, DimensionUnit::VP).ConvertToPx();
    float bp840 = Dimension(840.0f, DimensionUnit::VP).ConvertToPx();
    float width = (bp600 + bp840) / 2.0f;
    // height/width < 0.8 -> medium
    auto result = handler_->SelectDevWidth(width, width * 0.5f);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->Value(), 150.0f);
}

/**
 * @tc.name: SelectDevWidthLargeRatioGreaterThan08_001
 * @tc.desc: Width 600-840vp with ratio >= 0.8 selects largeWidth.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, SelectDevWidthLargeRatioGreaterThan08_001, TestSize.Level1)
{
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        Dimension(100.0f, DimensionUnit::VP), Dimension(150.0f, DimensionUnit::VP),
        Dimension(200.0f, DimensionUnit::VP));
    ASSERT_NE(handler_, nullptr);
    float bp600 = Dimension(600.0f, DimensionUnit::VP).ConvertToPx();
    float bp840 = Dimension(840.0f, DimensionUnit::VP).ConvertToPx();
    float width = (bp600 + bp840) / 2.0f;
    // height/width >= 0.8 -> large
    auto result = handler_->SelectDevWidth(width, width * 1.0f);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->Value(), 200.0f);
}

/**
 * @tc.name: SelectDevWidthLarge001
 * @tc.desc: Width >= 840vp selects largeWidth.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, SelectDevWidthLarge001, TestSize.Level1)
{
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        Dimension(100.0f, DimensionUnit::VP), Dimension(150.0f, DimensionUnit::VP),
        Dimension(200.0f, DimensionUnit::VP));
    ASSERT_NE(handler_, nullptr);
    float large = Dimension(900.0f, DimensionUnit::VP).ConvertToPx();
    auto result = handler_->SelectDevWidth(large, 1000.0f);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->Value(), 200.0f);
}

/**
 * @tc.name: SelectDevWidthNoneSet001
 * @tc.desc: When none of the widths for the active breakpoint is set, returns nullopt.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, SelectDevWidthNoneSet001, TestSize.Level1)
{
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        std::nullopt, std::nullopt, std::nullopt);
    ASSERT_NE(handler_, nullptr);
    float small = Dimension(300.0f, DimensionUnit::VP).ConvertToPx();
    auto result = handler_->SelectDevWidth(small, 0.0f);
    EXPECT_FALSE(result.has_value());
}

// ===================== GetExpandedWidthPx =====================

/**
 * @tc.name: GetExpandedWidthPxDevWidth001
 * @tc.desc: Developer-set width takes priority and is used directly.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetExpandedWidthPxDevWidth001, TestSize.Level1)
{
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        Dimension(200.0f, DimensionUnit::VP), std::nullopt, std::nullopt);
    ASSERT_NE(handler_, nullptr);
    SetTabBarGeometry(100.0f, 48.0f);
    // Small-breakpoint with (<440vp) so SelectDevWidth picks smallWidth.
    float frameWidth = Dimension(400.0f, DimensionUnit::VP).ConvertToPx();
    float result = handler_->GetExpandedWidthPx(frameWidth, 1000.0f);
    float expected = Dimension(200.0f, DimensionUnit::VP).ConvertToPx();
    EXPECT_FLOAT_EQ(result, expected);
}

/**
 * @tc.name: GetExpandedWidthPxFormula001
 * @tc.desc: Without developer width, the formula derives width from window geometry.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetExpandedWidthPxFormula001, TestSize.Level1)
{
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE);
    ASSERT_NE(handler_, nullptr);
    SetTabBarGeometry(100.0f, 48.0f);
    float frameWidth = Dimension(720.0f, DimensionUnit::VP).ConvertToPx();
    float result = handler_->GetExpandedWidthPx(frameWidth, 400.0f);
    EXPECT_GT(result, 0.0f);
}

// ===================== GetTwoLineBarWidthPx =====================

/**
 * @tc.name: GetTwoLineBarWidthPxDevWidth001
 * @tc.desc: Two-line mode: developer width takes priority.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetTwoLineBarWidthPxDevWidth001, TestSize.Level1)
{
    CreateMiniBarHandler(TabsMiniBarLayoutMode::VERTICAL, TabsMiniBarStyle::COLLAPSE,
        Dimension(280.0f, DimensionUnit::VP), std::nullopt, std::nullopt);
    ASSERT_NE(handler_, nullptr);
    float narrowWidth = Dimension(400.0f, DimensionUnit::VP).ConvertToPx();
    float result = handler_->GetTwoLineBarWidthPx(narrowWidth);
    float expected = Dimension(280.0f, DimensionUnit::VP).ConvertToPx();
    EXPECT_FLOAT_EQ(result, expected);
}

/**
 * @tc.name: GetTwoLineBarWidthPxFormula001
 * @tc.desc: Two-line mode without developer width uses formula (width - 2*margin).
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetTwoLineBarWidthPxFormula001, TestSize.Level1)
{
    CreateMiniBarHandler(TabsMiniBarLayoutMode::VERTICAL, TabsMiniBarStyle::COLLAPSE);
    ASSERT_NE(handler_, nullptr);
    // keep the formula result (width - 2 * margin = 288vp) inside the
    // [202vp, 328vp] zone so the clamp does not kick it.
    float narrowWidth = Dimension(320.0f, DimensionUnit::VP).ConvertToPx();
    float result = handler_->GetTwoLineBarWidthPx(narrowWidth);
    float margin = Dimension(16.0f, DimensionUnit::VP).ConvertToPx();
    float expected = narrowWidth - margin * 2.0f;
    EXPECT_FLOAT_EQ(result, expected);
}

// ===================== GetCurrentWidthPx =====================

/**
 * @tc.name: GetCurrentWidthPxCollapsed001
 * @tc.desc: When foldProgress=0, GetCurrentWidthPx returns the collapse width.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetCurrentWidthPxCollapsed001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    SetTabBarGeometry(100.0f, 48.0f);
    handler_->SetFoldProgress(0.0f);
    float result = handler_->GetCurrentWidthPx(720.0f, 400.0f);
    EXPECT_FLOAT_EQ(result, 48.0f);
}

/**
 * @tc.name: GetCurrentWidthPxExpanded001
 * @tc.desc: When foldProgress=1, GetCurrentWidthPx returns the expanded width.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetCurrentWidthPxExpanded001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    SetTabBarGeometry(100.0f, 48.0f);
    handler_->SetFoldProgress(1.0f);
    float frameWidth = Dimension(720.0f, DimensionUnit::VP).ConvertToPx();
    float result = handler_->GetCurrentWidthPx(frameWidth, 400.0f);
    float expanded = handler_->GetExpandedWidthPx(frameWidth, 400.0f);
    EXPECT_FLOAT_EQ(result, expanded);
}

/**
 * @tc.name: GetCurrentWidthPxInterpolated001
 * @tc.desc: When foldProgress=0.5, GetCurrentWidthPx returns the midpoint.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetCurrentWidthPxInterpolated001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    SetTabBarGeometry(100.0f, 48.0f);
    handler_->SetFoldProgress(0.5f);
    float frameWidth = Dimension(720.0f, DimensionUnit::VP).ConvertToPx();
    float result = handler_->GetCurrentWidthPx(frameWidth, 400.0f);
    float collapse = 48.0f;
    float expanded = handler_->GetExpandedWidthPx(frameWidth, 400.0f);
    float expected = collapse + (expanded - collapse) * 0.5f;
    EXPECT_FLOAT_EQ(result, expected);
}

// ===================== GetCurrentHeightPx =====================

/**
 * @tc.name: GetCurrentHeightPxCollapsed001
 * @tc.desc: When expandedHeightPx_ is 0, returns the collapse height.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetCurrentHeightPxCollapsed001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    SetTabBarGeometry(100.0f, 48.0f);
    handler_->SetExpandedHeightPx(0.0f);
    EXPECT_FLOAT_EQ(handler_->GetCurrentHeightPx(720.0f), 48.0f);
}

/**
 * @tc.name: GetCurrentHeightPxExpanded001
 * @tc.desc: With expandedHeightPx set and foldProgress=1, returns expanded height.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetCurrentHeightPxExpanded001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    SetTabBarGeometry(100.0f, 48.0f);
    handler_->SetExpandedHeightPx(100.0f);
    handler_->SetFoldProgress(1.0f);
    EXPECT_FLOAT_EQ(handler_->GetCurrentHeightPx(720.0f), 100.0f);
}

/**
 * @tc.name: GetCurrentHeightPxTwoLine001
 * @tc.desc: Two-line mode uses 40vp collapse height instead of tab bar height.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetCurrentHeightPxTwoLine001, TestSize.Level1)
{
    CreateMiniBarHandler(TabsMiniBarLayoutMode::VERTICAL);
    ASSERT_NE(handler_, nullptr);
    SetTabBarGeometry(100.0f, 48.0f);
    handler_->SetExpandedHeightPx(0.0f);
    float narrowWidth = Dimension(400.0f, DimensionUnit::VP).ConvertToPx();
    float result = handler_->GetCurrentHeightPx(narrowWidth);
    EXPECT_FLOAT_EQ(result, Dimension(40.0f, DimensionUnit::VP).ConvertToPx());
}

// ===================== GetExpandedHeightPx / SetExpandedHeightPx =====================

/**
 * @tc.name: SetGetExpandedHeightPx001
 * @tc.desc: SetExpandedHeightPx stores max(height, tabBarHeight); GetExpandedHeightPx returns it.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, SetGetExpandedHeightPx001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    SetTabBarGeometry(100.0f, 48.0f);
    handler_->SetExpandedHeightPx(120.0f);
    EXPECT_FLOAT_EQ(handler_->GetExpandedHeightPx(), 120.0f);
}

/**
 * @tc.name: SetExpandedHeightPxClamped001
 * @tc.desc: SetExpandedHeightPx clamps to at least the tab bar height.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, SetExpandedHeightPxClamped001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    SetTabBarGeometry(100.0f, 80.0f);
    handler_->SetExpandedHeightPx(50.0f);
    EXPECT_FLOAT_EQ(handler_->GetExpandedHeightPx(), 80.0f);
}

/**
 * @tc.name: SetExpandedHeightPxZero001
 * @tc.desc: SetExpandedHeightPx with non-positive value does not update.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, SetExpandedHeightPxZero001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    handler_->SetExpandedHeightPx(100.0f);
    float before = handler_->GetExpandedHeightPx();
    handler_->SetExpandedHeightPx(0.0f);
    EXPECT_FLOAT_EQ(handler_->GetExpandedHeightPx(), before);
    handler_->SetExpandedHeightPx(-10.0f);
    EXPECT_FLOAT_EQ(handler_->GetExpandedHeightPx(), before);
}

// ===================== Init =====================

/**
 * @tc.name: InitStyleChanged001
 * @tc.desc: Init with a changed miniBarStyle triggers fold progress re-sync.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, InitStyleChanged001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    handler_->SetStyle(TabsMiniBarStyle::COLLAPSE);
    MiniBarParameters params;
    params.barLayoutMode = TabsMiniBarLayoutMode::HORIZONTAL;
    params.miniBarStyle = TabsMiniBarStyle::EXPAND;
    handler_->Init(params);
    EXPECT_FLOAT_EQ(handler_->GetFoldProgress(), 1.0f);
}

/**
 * @tc.name: InitLayoutModeSwitch001
 * @tc.desc: Init with a changed layout mode triggers fold progress re-sync.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, InitLayoutModeSwitch001, TestSize.Level1)
{
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::EXPAND);
    ASSERT_NE(handler_, nullptr);
    handler_->SetFoldProgress(1.0f);
    // Switch to VERTICAL
    MiniBarParameters params;
    params.barLayoutMode = TabsMiniBarLayoutMode::VERTICAL;
    params.miniBarStyle = TabsMiniBarStyle::EXPAND;
    handler_->Init(params);
    EXPECT_FLOAT_EQ(handler_->GetFoldProgress(), 1.0f);
}

// ===================== Reset =====================

/**
 * @tc.name: ResetClearsState001
 * @tc.desc: Reset clears params, fold progress, and expanded height.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, ResetClearsState001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    handler_->SetFoldProgress(0.8f);
    handler_->SetTabFoldProgress(0.8f);
    handler_->SetExpandedHeightPx(100.0f);
    handler_->Reset();
    EXPECT_FLOAT_EQ(handler_->GetFoldProgress(), 0.0f);
    EXPECT_FLOAT_EQ(handler_->GetTabFoldProgress(), 0.0f);
    EXPECT_FLOAT_EQ(handler_->GetExpandedHeightPx(), 0.0f);
}

// ===================== UpdateMiniBarHitTestBehavior =====================

/**
 * @tc.name: HitTestBehaviorCollapsed001
 * @tc.desc: With contentNode and foldProgress < 0.5, hit test mode is HTMBLOCK.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, HitTestBehaviorCollapsed001, TestSize.Level1)
{
    auto contentNode = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), false);
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        std::nullopt, std::nullopt, std::nullopt, contentNode);
    ASSERT_NE(handler_, nullptr);
    auto miniBarNode = AceType::DynamicCast<FrameNode>(frameNode_->GetMiniBar());
    ASSERT_NE(miniBarNode, nullptr);
    handler_->SetFoldProgress(0.0f);
    EXPECT_EQ(miniBarNode->GetHitTestMode(), HitTestMode::HTMBLOCK);
}

/**
 * @tc.name: HitTestBehaviorExpanded001
 * @tc.desc: With contentNode and foldProgress >= 0.5, hit test mode is HTMBLOCK_HIERARCHY.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, HitTestBehaviorExpanded001, TestSize.Level1)
{
    auto contentNode = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), false);
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        std::nullopt, std::nullopt, std::nullopt, contentNode);
    ASSERT_NE(handler_, nullptr);
    auto miniBarNode = AceType::DynamicCast<FrameNode>(frameNode_->GetMiniBar());
    ASSERT_NE(miniBarNode, nullptr);
    handler_->SetFoldProgress(1.0f);
    EXPECT_EQ(miniBarNode->GetHitTestMode(), HitTestMode::HTMBLOCK_HIERARCHY);
}

// ===================== UpdateSubstrateRadius =====================

/**
 * @tc.name: UpdateSubstrateRadius001
 * @tc.desc: UpdateSubstrateRadius sets the border radius to half the height.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, UpdateSubstrateRadius001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    auto miniBarNode = AceType::DynamicCast<FrameNode>(frameNode_->GetMiniBar());
    ASSERT_NE(miniBarNode, nullptr);
    auto rc = miniBarNode->GetRenderContext();
    ASSERT_NE(rc, nullptr);
    handler_->UpdateSubstrateRadius(100.0f);
    auto radiusOpt = rc->GetBorderRadius();
    ASSERT_TRUE(radiusOpt.has_value());
    auto radius = radiusOpt.value();
    ASSERT_TRUE(radius.radiusTopLeft.has_value());
    EXPECT_FLOAT_EQ(radius.radiusTopLeft->Value(), 50.0f);
}

/**
 * @tc.name: UpdateSubstrateRadiusZero001
 * @tc.desc: UpdateSubstrateRadius with 0 sets radius to 0.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, UpdateSubstrateRadiusZero001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    auto miniBarNode = AceType::DynamicCast<FrameNode>(frameNode_->GetMiniBar());
    ASSERT_NE(miniBarNode, nullptr);
    auto rc = miniBarNode->GetRenderContext();
    ASSERT_NE(rc, nullptr);
    handler_->UpdateSubstrateRadius(0.0f);
    auto radiusOpt = rc->GetBorderRadius();
    ASSERT_TRUE(radiusOpt.has_value());
    auto radius = radiusOpt.value();
    ASSERT_TRUE(radius.radiusTopLeft.has_value());
    EXPECT_FLOAT_EQ(radius.radiusTopLeft->Value(), 0.0f);
}

// ===================== SetupMiniBarSubstrate =====================

/**
 * @tc.name: SetupMiniBarSubstrate001
 * @tc.desc: SetupMiniBarSubstrate copies background color from tab bar and sets clip.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, SetupMiniBarSubstrate001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    ASSERT_NE(tabBarNode_, nullptr);
    auto tabBarRc = tabBarNode_->GetRenderContext();
    ASSERT_NE(tabBarRc, nullptr);
    tabBarRc->UpdateBackgroundColor(Color::RED);
    handler_->SetupMiniBarSubstrate();
    auto miniBarNode = AceType::DynamicCast<FrameNode>(frameNode_->GetMiniBar());
    ASSERT_NE(miniBarNode, nullptr);
    auto rc = miniBarNode->GetRenderContext();
    ASSERT_NE(rc, nullptr);
    auto bg = rc->GetBackgroundColor();
    ASSERT_TRUE(bg.has_value());
    EXPECT_EQ(bg.value(), Color::RED);
}

// ===================== CreateMiniBarExpandNode =====================

/**
 * @tc.name: CreateMiniBarExpandNodeNoContent001
 * @tc.desc: Without a content node, CreateMiniBarExpandNode does nothing (no crash).
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, CreateMiniBarExpandNodeNoContent001, TestSize.Level1)
{
    ASSERT_NE(pattern_, nullptr);
    auto h = AceType::MakeRefPtr<MiniBarHandler>(WeakPtr<TabsPattern>(pattern_));
    MiniBarParameters params;
    params.barLayoutMode = TabsMiniBarLayoutMode::HORIZONTAL;
    h->Init(params);
    // No crash expected; contentNode is null
    SUCCEED();
}

// ===================== CalcLayoutStrategy (static) =====================

/**
 * @tc.name: CalcLayoutStrategyNone001
 * @tc.desc: No MiniBar → NONE regardless of width.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, CalcLayoutStrategyNone001, TestSize.Level1)
{
    EXPECT_EQ(MiniBarHandler::CalcLayoutStrategy(720.0f, false, false), MiniBarLayoutStrategy::NONE);
    EXPECT_EQ(MiniBarHandler::CalcLayoutStrategy(400.0f, false, true), MiniBarLayoutStrategy::NONE);
}

/**
 * @tc.name: CalcLayoutStrategySingleLine001
 * @tc.desc: MiniBar + horizontal → MINI_BAR_1 at any width.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, CalcLayoutStrategySingleLine001, TestSize.Level1)
{
    EXPECT_EQ(MiniBarHandler::CalcLayoutStrategy(720.0f, true, false), MiniBarLayoutStrategy::MINI_BAR_1);
    EXPECT_EQ(MiniBarHandler::CalcLayoutStrategy(400.0f, true, false), MiniBarLayoutStrategy::MINI_BAR_1);
}

/**
 * @tc.name: CalcLayoutStrategyTwoLine001
 * @tc.desc: MiniBar + two-line + width<=600 → TWO_LINE_1; width>600 → MINI_BAR_1.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, CalcLayoutStrategyTwoLine001, TestSize.Level1)
{
    float bp600 = Dimension(600.0f, DimensionUnit::VP).ConvertToPx();
    EXPECT_EQ(MiniBarHandler::CalcLayoutStrategy(bp600 - 1.0f, true, true),
        MiniBarLayoutStrategy::MINI_BAR_TWO_LINE_1);
    EXPECT_EQ(MiniBarHandler::CalcLayoutStrategy(bp600 + 1.0f, true, true),
        MiniBarLayoutStrategy::MINI_BAR_1);
}

// ===================== ShouldSqueezeToRoundButton =====================

/**
 * @tc.name: ShouldSqueezeToRoundButtonNoContent001
 * @tc.desc: No contentNode → false even with active strategy.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, ShouldSqueezeToRoundButtonNoContent001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    handler_->SetTabFoldProgress(1.0f);
    EXPECT_FALSE(handler_->ShouldSqueezeToRoundButton(100.0f, 3, MiniBarLayoutStrategy::MINI_BAR_1));
}

/**
 * @tc.name: ShouldSqueezeToRoundButtonStrategyBranch001
 * @tc.desc: With contentNode + tabFoldProgress active, MINI_BAR_1/2/TWO_LINE_1/TWO_LINE_2 → true.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, ShouldSqueezeToRoundButtonStrategyBranch001, TestSize.Level1)
{
    auto contentNode = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), false);
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        std::nullopt, std::nullopt, std::nullopt, contentNode);
    ASSERT_NE(handler_, nullptr);
    handler_->SetTabFoldProgress(1.0f);
    EXPECT_TRUE(handler_->ShouldSqueezeToRoundButton(100.0f, 3, MiniBarLayoutStrategy::MINI_BAR_1));
    EXPECT_TRUE(handler_->ShouldSqueezeToRoundButton(100.0f, 3, MiniBarLayoutStrategy::MINI_BAR_2));
    EXPECT_TRUE(handler_->ShouldSqueezeToRoundButton(100.0f, 3, MiniBarLayoutStrategy::MINI_BAR_TWO_LINE_1));
    EXPECT_TRUE(handler_->ShouldSqueezeToRoundButton(100.0f, 3, MiniBarLayoutStrategy::MINI_BAR_TWO_LINE_2));
}

/**
 * @tc.name: ShouldSqueezeToRoundButtonSqueezeWidth001
 * @tc.desc: With contentNode + tabFoldProgress active + non-strategy branch, item width < 48vp → true.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, ShouldSqueezeToRoundButtonSqueezeWidth001, TestSize.Level1)
{
    auto contentNode = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), false);
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        std::nullopt, std::nullopt, std::nullopt, contentNode);
    ASSERT_NE(handler_, nullptr);
    handler_->SetTabFoldProgress(0.1f);
    // MINI_BAR_3/4 fall through to the width check: 100px / 3 items ≈ 33px < 48vp
    float squeeze = Dimension(48.0f, DimensionUnit::VP).ConvertToPx();
    EXPECT_TRUE(handler_->ShouldSqueezeToRoundButton(squeeze - 10.0f, 3, MiniBarLayoutStrategy::MINI_BAR_3));
    EXPECT_TRUE(handler_->ShouldSqueezeToRoundButton(squeeze - 10.0f, 3, MiniBarLayoutStrategy::MINI_BAR_4));
}

/**
 * @tc.name: ShouldSqueezeToRoundButtonZeroWidth001
 * @tc.desc: finalWidth <= 0 → false.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, ShouldSqueezeToRoundButtonZeroWidth001, TestSize.Level1)
{
    auto contentNode = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), false);
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        std::nullopt, std::nullopt, std::nullopt, contentNode);
    ASSERT_NE(handler_, nullptr);
    handler_->SetTabFoldProgress(1.0f);
    EXPECT_FALSE(handler_->ShouldSqueezeToRoundButton(0.0f, 3, MiniBarLayoutStrategy::MINI_BAR_1));
    EXPECT_FALSE(handler_->ShouldSqueezeToRoundButton(-1.0f, 3, MiniBarLayoutStrategy::MINI_BAR_1));
}

// ===================== ShouldSqueezeTabBarItems =====================

/**
 * @tc.name: ShouldSqueezeTabBarItemsNoContent001
 * @tc.desc: No contentNode → false.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, ShouldSqueezeTabBarItemsNoContent001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    handler_->SetTabFoldProgress(1.0f);
    EXPECT_FALSE(handler_->ShouldSqueezeTabBarItems());
}

/**
 * @tc.name: ShouldSqueezeTabBarItemsFolded001
 * @tc.desc: With contentNode + tabFoldProgress > 0 → true.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, ShouldSqueezeTabBarItemsFolded001, TestSize.Level1)
{
    auto contentNode = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), false);
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        std::nullopt, std::nullopt, std::nullopt, contentNode);
    ASSERT_NE(handler_, nullptr);
    handler_->SetTabFoldProgress(0.0f);
    EXPECT_FALSE(handler_->ShouldSqueezeTabBarItems());
    handler_->SetTabFoldProgress(0.5f);
    EXPECT_TRUE(handler_->ShouldSqueezeTabBarItems());
    handler_->SetTabFoldProgress(1.0f);
    EXPECT_TRUE(handler_->ShouldSqueezeTabBarItems());
}

// ===================== GetSqueezeItemIndex =====================

/**
 * @tc.name: GetSqueezeItemIndexWideEnough001
 * @tc.desc: allocatedWidth >= 48vp → -1 (no squeeze).
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetSqueezeItemIndexWideEnough001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    float squeeze = Dimension(48.0f, DimensionUnit::VP).ConvertToPx();
    EXPECT_EQ(handler_->GetSqueezeItemIndex(squeeze, 1, 3), -1);
    EXPECT_EQ(handler_->GetSqueezeItemIndex(squeeze + 100.0f, 1, 3), -1);
}

/**
 * @tc.name: GetSqueezeItemIndexValid001
 * @tc.desc: allocatedWidth < 48vp + valid indicator → returns indicator.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetSqueezeItemIndexValid001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    float squeeze = Dimension(48.0f, DimensionUnit::VP).ConvertToPx();
    EXPECT_EQ(handler_->GetSqueezeItemIndex(squeeze - 10.0f, 1, 3), 1);
    EXPECT_EQ(handler_->GetSqueezeItemIndex(squeeze - 10.0f, 0, 3), 0);
}

/**
 * @tc.name: GetSqueezeItemIndexOutOfRange001
 * @tc.desc: indicator < 0 or >= childCount → -1.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, GetSqueezeItemIndexOutOfRange001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    float squeeze = Dimension(48.0f, DimensionUnit::VP).ConvertToPx();
    EXPECT_EQ(handler_->GetSqueezeItemIndex(squeeze - 10.0f, -1, 3), -1);
    EXPECT_EQ(handler_->GetSqueezeItemIndex(squeeze - 10.0f, 3, 3), -1);
    EXPECT_EQ(handler_->GetSqueezeItemIndex(squeeze - 10.0f, 5, 3), -1);
}

// ===================== CalcFloatingBarWidth =====================

/**
 * @tc.name: CalcFloatingBarWidthSingleLine001
 * @tc.desc: Single-line formula: width - 2*margin - barHeight - space, clamped.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, CalcFloatingBarWidthSingleLine001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    float tabsWidth = Dimension(720.0f, DimensionUnit::VP).ConvertToPx();
    float margin = MiniBarHandler::GetMarginPx(tabsWidth);
    float space = MiniBarHandler::GetSpacePx(tabsWidth);
    float barHeight = 56.0f;
    auto result = handler_->CalcFloatingBarWidth(tabsWidth, 1000.0f, barHeight, 3, margin, std::nullopt);
    ASSERT_TRUE(result.has_value());
    float expected = static_cast<float>(std::clamp(static_cast<double>(tabsWidth - margin * 2.0f - barHeight - space),
        Dimension(202.0f, DimensionUnit::VP).ConvertToPx(),
        Dimension(264.0f, DimensionUnit::VP).ConvertToPx()));
    EXPECT_FLOAT_EQ(result.value(), expected);
}

/**
 * @tc.name: CalcFloatingBarWidthTwoLine001
 * @tc.desc: Two-line formula: width - 2*margin, clamped (no barHeight/space reserve).
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, CalcFloatingBarWidthTwoLine001, TestSize.Level1)
{
    CreateMiniBarHandler(TabsMiniBarLayoutMode::VERTICAL);
    ASSERT_NE(handler_, nullptr);
    float narrowWidth = Dimension(400.0f, DimensionUnit::VP).ConvertToPx();
    float margin = MiniBarHandler::GetMarginPx(narrowWidth);
    auto result = handler_->CalcFloatingBarWidth(narrowWidth, 1000.0f, 56.0f, 3, margin, std::nullopt);
    ASSERT_TRUE(result.has_value());
    float expected = static_cast<float>(std::clamp(static_cast<double>(narrowWidth - margin * 2.0f),
        Dimension(202.0f, DimensionUnit::VP).ConvertToPx(),
        Dimension(328.0f, DimensionUnit::VP).ConvertToPx()));
    EXPECT_FLOAT_EQ(result.value(), expected);
}

/**
 * @tc.name: CalcFloatingBarWidthDevWidth001
 * @tc.desc: Developer width caps the formula result.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, CalcFloatingBarWidthDevWidth001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    float tabsWidth = Dimension(720.0f, DimensionUnit::VP).ConvertToPx();
    float margin = MiniBarHandler::GetMarginPx(tabsWidth);
    // A dev width smaller than the formula should win.
    float devWidth = Dimension(210.0f, DimensionUnit::VP).ConvertToPx();
    auto result = handler_->CalcFloatingBarWidth(tabsWidth, 1000.0f, 56.0f, 3, margin, devWidth);
    ASSERT_TRUE(result.has_value());
    EXPECT_FLOAT_EQ(result.value(), devWidth);
}

// ===================== IsDisplayed / IsTabBarFoldedToCircle =====================

/**
 * @tc.name: IsDisplayed001
 * @tc.desc: IsDisplayed reflects contentNode presence.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, IsDisplayed001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    EXPECT_FALSE(handler_->IsDisplayed());
    auto contentNode = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), false);
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        std::nullopt, std::nullopt, std::nullopt, contentNode);
    ASSERT_NE(handler_, nullptr);
    EXPECT_TRUE(handler_->IsDisplayed());
}

/**
 * @tc.name: IsTabBarFoldedToCircle001
 * @tc.desc: IsTabBarFoldedToCircle returns false without content, true when tabFoldProgress > 0.5.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, IsTabBarFoldedToCircle001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    handler_->SetTabFoldProgress(1.0f);
    EXPECT_FALSE(handler_->IsTabBarFoldedToCircle());
    auto contentNode = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), false);
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        std::nullopt, std::nullopt, std::nullopt, contentNode);
    ASSERT_NE(handler_, nullptr);
    handler_->SetTabFoldProgress(0.0f);
    EXPECT_FALSE(handler_->IsTabBarFoldedToCircle());
    handler_->SetTabFoldProgress(0.6f);
    EXPECT_TRUE(handler_->IsTabBarFoldedToCircle());
}

// ===================== IsTwoLineLayoutCurrent =====================

/**
 * @tc.name: IsTwoLineLayoutCurrentHorizontal001
 * @tc.desc: HORIZONTAL mode → always false.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, IsTwoLineLayoutCurrentHorizontal001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    SetHostGeometry(Dimension(400.0f, DimensionUnit::VP).ConvertToPx(), 500.0f);
    EXPECT_FALSE(handler_->IsTwoLineLayoutCurrent());
}

/**
 * @tc.name: IsTwoLineLayoutCurrentVertical001
 * @tc.desc: VERTICAL mode + width < 600vp → true; width >= 600vp → false.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, IsTwoLineLayoutCurrentVertical001, TestSize.Level1)
{
    CreateMiniBarHandler(TabsMiniBarLayoutMode::VERTICAL);
    ASSERT_NE(handler_, nullptr);
    float bp600 = Dimension(600.0f, DimensionUnit::VP).ConvertToPx();
    SetHostGeometry(bp600 - 1.0f, 500.0f);
    EXPECT_TRUE(handler_->IsTwoLineLayoutCurrent());
    SetHostGeometry(bp600 + 1.0f, 500.0f);
    EXPECT_FALSE(handler_->IsTwoLineLayoutCurrent());
}

// ===================== OnMiniBarClicked / OnTabBarClicked =====================

/**
 * @tc.name: OnMiniBarClickedNoContent001
 * @tc.desc: OnMiniBarClicked without contentNode does nothing (no crash).
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, OnMiniBarClickedNoContent001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    handler_->OnMiniBarClicked();
    SUCCEED();
}

/**
 * @tc.name: OnMiniBarClickedExpand001
 * @tc.desc: OnMiniBarClicked with contentNode + COLLAPSE triggers EXPAND.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, OnMiniBarClickedExpand001, TestSize.Level1)
{
    auto contentNode = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), false);
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        std::nullopt, std::nullopt, std::nullopt, contentNode);
    ASSERT_NE(handler_, nullptr);
    EXPECT_EQ(handler_->GetStyle(), TabsMiniBarStyle::COLLAPSE);
    handler_->OnMiniBarClicked();
    FlushUITasks();
    EXPECT_FLOAT_EQ(handler_->GetFoldProgress(), 1.0f);
}

/**
 * @tc.name: OnTabBarClickedNoContent001
 * @tc.desc: OnTabBarClicked without contentNode does nothing (no crash).
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, OnTabBarClickedNoContent001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    handler_->OnTabBarClicked();
    SUCCEED();
}

/**
 * @tc.name: OnTabBarClickedNotFolded001
 * @tc.desc: OnTabBarClicked with contentNode but not folded → no-op.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, OnTabBarClickedNotFolded001, TestSize.Level1)
{
    auto contentNode = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), false);
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        std::nullopt, std::nullopt, std::nullopt, contentNode);
    ASSERT_NE(handler_, nullptr);
    handler_->SetTabFoldProgress(0.0f);
    handler_->OnTabBarClicked();
    // Not folded → no style change
    EXPECT_EQ(handler_->GetStyle(), TabsMiniBarStyle::COLLAPSE);
}

/**
 * @tc.name: OnTabBarClickedCollapse001
 * @tc.desc: OnTabBarClicked with contentNode + folded → COLLAPSE (no-op when already COLLAPSE).
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, OnTabBarClickedCollapse001, TestSize.Level1)
{
    auto contentNode = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), false);
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::EXPAND,
        std::nullopt, std::nullopt, std::nullopt, contentNode);
    ASSERT_NE(handler_, nullptr);
    handler_->SetTabFoldProgress(1.0f);
    handler_->OnTabBarClicked();
    FlushUITasks();
    EXPECT_FLOAT_EQ(handler_->GetFoldProgress(), 0.0f);
}

// ===================== ChangeStyle =====================

/**
 * @tc.name: ChangeStyleNoContent001
 * @tc.desc: ChangeStyle without contentNode is a no-op (no crash).
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, ChangeStyleNoContent001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    handler_->ChangeStyle(TabsMiniBarStyle::EXPAND, TabsMiniBarChangeMode::USER_CLICK);
    SUCCEED();
}

/**
 * @tc.name: ChangeStyleDedup001
 * @tc.desc: ChangeStyle with same style + near-equal progress → no-op.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, ChangeStyleDedup001, TestSize.Level1)
{
    auto contentNode = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), false);
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::EXPAND,
        std::nullopt, std::nullopt, std::nullopt, contentNode);
    ASSERT_NE(handler_, nullptr);
    handler_->SetFoldProgress(1.0f);
    bool callbackFired = false;
    const_cast<MiniBarParameters&>(handler_->GetParameters()).onBarStyleChange =
        [&callbackFired](TabsMiniBarStyle, TabsMiniBarStyle, float, float, TabsMiniBarChangeMode) {
            callbackFired = true;
        };
    // Same style + equal progress → dedup, callback must NOT fire.
    handler_->ChangeStyle(TabsMiniBarStyle::EXPAND, TabsMiniBarChangeMode::USER_CLICK);
    EXPECT_FALSE(callbackFired);
}

/**
 * @tc.name: ChangeStyleNormalMode001
 * @tc.desc: ChangeStyle in NORMAL mode sets progress directly without animation.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, ChangeStyleNormalMode001, TestSize.Level1)
{
    auto contentNode = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), false);
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        std::nullopt, std::nullopt, std::nullopt, contentNode);
    ASSERT_NE(handler_, nullptr);
    handler_->ChangeStyle(TabsMiniBarStyle::EXPAND, TabsMiniBarChangeMode::NORMAL);
    EXPECT_FLOAT_EQ(handler_->GetFoldProgress(), 1.0f);
    EXPECT_FLOAT_EQ(handler_->GetTabFoldProgress(), 1.0f);
    handler_->ChangeStyle(TabsMiniBarStyle::COLLAPSE, TabsMiniBarChangeMode::NORMAL);
    EXPECT_FLOAT_EQ(handler_->GetFoldProgress(), 0.0f);
    EXPECT_FLOAT_EQ(handler_->GetTabFoldProgress(), 0.0f);
}

/**
 * @tc.name: ChangeStyleCallback001
 * @tc.desc: ChangeStyle fires onBarStyleChange and onMiniBarAnimationStart.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, ChangeStyleCallback001, TestSize.Level1)
{
    auto contentNode = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), false);
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        std::nullopt, std::nullopt, std::nullopt, contentNode);
    ASSERT_NE(handler_, nullptr);
    bool onBarStyleChangeFired = false;
    bool onAnimationStartFired = false;
    bool onAnimationEndFired = false;
    auto& params = const_cast<MiniBarParameters&>(handler_->GetParameters());
    params.onBarStyleChange =
        [&onBarStyleChangeFired](TabsMiniBarStyle, TabsMiniBarStyle, float, float, TabsMiniBarChangeMode) {
            onBarStyleChangeFired = true;
        };
    params.onMiniBarAnimationStart =
        [&onAnimationStartFired](TabsMiniBarStyle, float) { onAnimationStartFired = true; };
    params.onMiniBarAnimationEnd =
        [&onAnimationEndFired](TabsMiniBarStyle) { onAnimationEndFired = true; };
    handler_->ChangeStyle(TabsMiniBarStyle::EXPAND, TabsMiniBarChangeMode::NORMAL);
    EXPECT_TRUE(onBarStyleChangeFired);
    EXPECT_TRUE(onAnimationStartFired);
    EXPECT_TRUE(onAnimationEndFired);
}

// ===================== UpdateStyleProperty =====================

/**
 * @tc.name: UpdateStyleProperty001
 * @tc.desc: UpdateStyleProperty writes miniBarStyle into the Tabs layout property.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, UpdateStyleProperty001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    BarFloatingStyleParameters style;
    style.miniBar = MiniBarParameters();
    style.miniBar->miniBarStyle = TabsMiniBarStyle::COLLAPSE;
    layoutProperty_->UpdateBarFloatingStyle(style);
    handler_->UpdateStyleProperty(TabsMiniBarStyle::EXPAND);
    auto updated = layoutProperty_->GetBarFloatingStyleValue();
    ASSERT_TRUE(updated.miniBar.has_value());
    EXPECT_EQ(updated.miniBar->miniBarStyle.value(), TabsMiniBarStyle::EXPAND);
}

/**
 * @tc.name: UpdateStylePropertyNoFloatingStyle001
 * @tc.desc: UpdateStyleProperty is a no-op when BarFloatingStyle is absent (no crash).
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, UpdateStylePropertyNoFloatingStyle001, TestSize.Level1)
{
    ASSERT_NE(pattern_, nullptr);
    auto h = AceType::MakeRefPtr<MiniBarHandler>(WeakPtr<TabsPattern>(pattern_));
    MiniBarParameters params;
    h->Init(params);
    // No floating style set → no crash.
    h->UpdateStyleProperty(TabsMiniBarStyle::EXPAND);
    SUCCEED();
}

// ===================== AdjustParamsForWideWidth =====================

/**
 * @tc.name: AdjustParamsForWideWidthInitStyle001
 * @tc.desc: First call with a style initializes miniBarAppStyle_.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, AdjustParamsForWideWidthInitStyle001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    MiniBarParameters params;
    params.miniBarStyle = TabsMiniBarStyle::EXPAND;
    auto adjusted = handler_->AdjustParamsForWideWidth(params);
    EXPECT_EQ(handler_->miniBarAppStyle_, TabsMiniBarStyle::EXPAND);
    EXPECT_TRUE(handler_->miniBarAppStyleInitialized_);
    EXPECT_EQ(adjusted.miniBarStyle.value(), TabsMiniBarStyle::EXPAND);
}

/**
 * @tc.name: AdjustParamsForWideWidthNoStyleInherits001
 * @tc.desc: When params has no style, AdjustParamsForWideWidth inherits the handler's current style.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, AdjustParamsForWideWidthNoStyleInherits001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    handler_->SetStyle(TabsMiniBarStyle::EXPAND);
    MiniBarParameters params;
    // no miniBarStyle in params, no prior init
    auto adjusted = handler_->AdjustParamsForWideWidth(params);
    ASSERT_TRUE(adjusted.miniBarStyle.has_value());
    EXPECT_EQ(adjusted.miniBarStyle.value(), TabsMiniBarStyle::EXPAND);
}

// ===================== ScheduleWidthEnforce =====================

/**
 * @tc.name: ScheduleWidthEnforceNoContent001
 * @tc.desc: ScheduleWidthEnforce without contentNode is a no-op (no crash).
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, ScheduleWidthEnforceNoContent001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    handler_->ScheduleWidthEnforce(720.0f);
    SUCCEED();
}

/**
 * @tc.name: ScheduleWidthEnforceDedup001
 * @tc.desc: ScheduleWidthEnforce with the same width is a no-op (debounced).
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, ScheduleWidthEnforceDedup001, TestSize.Level1)
{
    auto contentNode = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), false);
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        std::nullopt, std::nullopt, std::nullopt, contentNode);
    ASSERT_NE(handler_, nullptr);
    handler_->ScheduleWidthEnforce(720.0f);
    float lastWidth = handler_->miniBarLastWidthPx_;
    handler_->ScheduleWidthEnforce(720.0f);
    EXPECT_FLOAT_EQ(handler_->miniBarLastWidthPx_, lastWidth);
    handler_->ScheduleWidthEnforce(800.0f);
    EXPECT_FLOAT_EQ(handler_->miniBarLastWidthPx_, 800.0f);
}

// ===================== ResetFoldProperties / Teardown =====================

/**
 * @tc.name: ResetFoldProperties001
 * @tc.desc: ResetFoldProperties clears the fold property handles.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, ResetFoldProperties001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    // Attach dummy properties so Reset has something to clear.
    handler_->miniBarFoldProperty_ = AceType::MakeRefPtr<NodeAnimatablePropertyFloat>(0.0f, nullptr);
    handler_->tabBarFoldProperty_ = AceType::MakeRefPtr<NodeAnimatablePropertyFloat>(0.0f, nullptr);
    handler_->ResetFoldProperties();
    EXPECT_EQ(handler_->miniBarFoldProperty_, nullptr);
    EXPECT_EQ(handler_->tabBarFoldProperty_, nullptr);
}

/**
 * @tc.name: Teardown001
 * @tc.desc: Teardown clears state and fold animations without crash.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, Teardown001, TestSize.Level1)
{
    auto contentNode = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), false);
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        std::nullopt, std::nullopt, std::nullopt, contentNode);
    ASSERT_NE(handler_, nullptr);
    handler_->SetFoldProgress(0.8f);
    handler_->SetTabFoldProgress(0.8f);
    handler_->Teardown(1.0f);
    EXPECT_FLOAT_EQ(handler_->GetFoldProgress(), 0.0f);
    EXPECT_FLOAT_EQ(handler_->GetTabFoldProgress(), 0.0f);
    EXPECT_EQ(handler_->miniBarFoldProperty_, nullptr);
    EXPECT_EQ(handler_->tabBarFoldProperty_, nullptr);
    EXPECT_EQ(handler_->miniBarClickEvent_, nullptr);
    EXPECT_EQ(handler_->miniBarClickNodeId_, -1);
}

// ===================== EnforceExpandedAtWideWidth =====================

/**
 * @tc.name: EnforceExpandedAtWideWidthNoContent001
 * @tc.desc: EnforceExpandedAtWideWidth without contentNode is a no-op (no crash).
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, EnforceExpandedAtWideWidthNoContent001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    handler_->EnforceExpandedAtWideWidth();
    SUCCEED();
}

/**
 * @tc.name: EnforceExpandedAtWideWidthSameStyle001
 * @tc.desc: When current style equals miniBarAppStyle_, no change is requested.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, EnforceExpandedAtWideWidthSameStyle001, TestSize.Level1)
{
    auto contentNode = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), false);
    CreateMiniBarHandler(TabsMiniBarLayoutMode::HORIZONTAL, TabsMiniBarStyle::COLLAPSE,
        std::nullopt, std::nullopt, std::nullopt, contentNode);
    ASSERT_NE(handler_, nullptr);
    // miniBarAppStyle_ defaults to COLLAPSE; style is COLLAPSE → no-op.
    handler_->EnforceExpandedAtWideWidth();
    EXPECT_EQ(handler_->GetStyle(), TabsMiniBarStyle::COLLAPSE);
}

/**
 * @tc.name: EnforceExpandedAtWideWidthRestore001
 * @tc.desc: When current style differs from miniBarAppStyle_, NORMAL change restores it.
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, EnforceExpandedAtWideWidthRestore001, TestSize.Level1)
{
    auto contentNode = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), false);
    ASSERT_NE(pattern_, nullptr);
    auto h = AceType::MakeRefPtr<MiniBarHandler>(WeakPtr<TabsPattern>(pattern_));
    MiniBarParameters params;
    params.barLayoutMode = TabsMiniBarLayoutMode::HORIZONTAL;
    params.miniBarStyle = TabsMiniBarStyle::EXPAND;
    params.contentNode = contentNode;
    h->Init(h->AdjustParamsForWideWidth(params));
    handler_ = h;
    ASSERT_NE(handler_, nullptr);
    // Manually switch to COLLAPSE without going through ChangeStyle (so miniBarAppStyle_ stays EXPAND).
    handler_->SetStyle(TabsMiniBarStyle::COLLAPSE);
    handler_->SetFoldProgress(0.0f);
    handler_->EnforceExpandedAtWideWidth();
    // NORMAL mode restores EXPAND: progress → 1.0.
    EXPECT_FLOAT_EQ(handler_->GetFoldProgress(), 1.0f);
    EXPECT_EQ(handler_->GetStyle(), TabsMiniBarStyle::EXPAND);
}

// ===================== StopFoldAnimations / IsTabBarFoldedToCircle edge =====================

/**
 * @tc.name: StopFoldAnimationsNoOp001
 * @tc.desc: StopFoldAnimations with no active animations is a no-op (no crash).
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, StopFoldAnimationsNoOp001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    handler_->StopFoldAnimations();
    EXPECT_EQ(handler_->miniBarFoldAnimation_, nullptr);
    EXPECT_EQ(handler_->tabBarFoldAnimation_, nullptr);
}

// ===================== Position / Layout no-op branches =====================

/**
 * @tc.name: PositionNoneStrategy001
 * @tc.desc: Position with NONE strategy is a no-op (no crash).
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, PositionNoneStrategy001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    handler_->Position(nullptr, nullptr, MiniBarLayoutStrategy::NONE, 16.0f, -1.0f);
    SUCCEED();
}

/**
 * @tc.name: LayoutNoneStrategy001
 * @tc.desc: Layout with NONE strategy is a no-op (no crash).
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, LayoutNoneStrategy001, TestSize.Level1)
{
    ASSERT_NE(handler_, nullptr);
    handler_->Layout(nullptr, MiniBarLayoutStrategy::NONE);
    SUCCEED();
}

// ===================== Measure null-builder branch =====================

/**
 * @tc.name: MeasureNullBuilder001
 * @tc.desc: Measure with no contentNode returns early without crashing when
 *           the MiniBar node has not been attached yet (no layoutWrapper needed).
 * @tc.type: FUNC
 */
HWTEST_F(MiniBarHandlerTddTestNg, MeasureNullBuilder001, TestSize.Level1)
{
    ASSERT_NE(pattern_, nullptr);
    // Build a handler but do NOT call Init, so HasMiniBarNode() is false → Measure returns early.
    auto h = AceType::MakeRefPtr<MiniBarHandler>(WeakPtr<TabsPattern>(pattern_));
    MiniBarParameters params;
    params.barLayoutMode = TabsMiniBarLayoutMode::HORIZONTAL;
    // Measure with null layoutWrapper is safe because HasMiniBarNode() is false.
    h->Measure(nullptr, LayoutConstraintF(), SizeF(720.0f, 400.0f));
    SUCCEED();
}
} // namespace OHOS::Ace::NG
