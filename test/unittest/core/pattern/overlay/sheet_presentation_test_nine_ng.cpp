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
#include <optional>
#include <string>

#include "gtest/gtest.h"

#define private public
#define protected public

#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/interfaces/inner_api/ui_session/mock_ui_session_manager.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components_ng/base/view_abstract_model_ng.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/manager/safe_area/safe_area_manager.h"
#include "core/components_ng/pattern/scroll/scroll_pattern.h"
#include "core/components_ng/pattern/scrollable/scrollable_paint_property.h"
#include "core/components_ng/pattern/sheet/sheet_presentation_pattern.h"
#include "core/components_ng/pattern/sheet/sheet_style.h"
#include "core/components_ng/pattern/sheet/sheet_theme.h"
#include "core/components_ng/pattern/sheet/bridge/sheet_pattern_inner_modifier.h"
#include "core/components/common/properties/ui_material.h"
#include "core/components_ng/pattern/sheet/sheet_presentation_layout_algorithm.h"
#include "core/components_ng/pattern/sheet/sheet_manager.h"
#include "core/components_ng/pattern/sheet/sheet_view.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "base/image/image_color_filter.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {
const std::string MESSAGE = "hello world";
} // namespace

class SheetPresentationTestNineNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override
    {
        savedMaterialLevel_ = g_uiMaterialLevel;
    }
    void TearDown() override
    {
        // Always restore the global material level, even when an ASSERT aborts the test body.
        g_uiMaterialLevel = savedMaterialLevel_;
    }

private:
    UiMaterialLevel savedMaterialLevel_ = UiMaterialLevel::DEFAULT;
};

void SheetPresentationTestNineNg::SetUpTestCase()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    auto safeAreaManager = AceType::MakeRefPtr<SafeAreaManager>();
    MockPipelineContext::GetCurrent()->safeAreaManager_ = safeAreaManager;
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
        if (type == SheetTheme::TypeId()) {
            auto sheetTheme = AceType::MakeRefPtr<SheetTheme>();
            return sheetTheme;
        } else {
            return nullptr;
        }
    });
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly([](ThemeType type, int32_t) -> RefPtr<Theme> {
        if (type == SheetTheme::TypeId()) {
            auto sheetTheme = AceType::MakeRefPtr<SheetTheme>();
            return sheetTheme;
        } else {
            return nullptr;
        }
    });
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
}

void SheetPresentationTestNineNg::TearDownTestCase()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

/**
 * @tc.name: SheetTitleBarHoverModeSafeAreaPadding001
 * @tc.desc: Verify SheetTitleBarHoverMode enum contains SAFE_AREA_PADDING=2 (AC-1).
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, SheetTitleBarHoverModeSafeAreaPadding001, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    EXPECT_EQ(static_cast<int32_t>(SheetTitleBarHoverMode::STANDARD), 0);
    EXPECT_EQ(static_cast<int32_t>(SheetTitleBarHoverMode::STACK), 1);
    EXPECT_EQ(static_cast<int32_t>(SheetTitleBarHoverMode::SAFE_AREA_PADDING), 2);
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: SafeAreaPaddingScrollClipMode001
 * @tc.desc: SAFE_AREA_PADDING mode sets ContentClipMode::SAFE_AREA on scroll (AC-2a).
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, SafeAreaPaddingScrollClipMode001, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    auto builder = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<LinearLayoutPattern>(true));
    auto callback = [](const std::string&) {};
    SheetStyle style;
    style.isTitleBuilder = true;
    style.sheetTitle = MESSAGE;
    style.titleBarHoverMode = SheetTitleBarHoverMode::SAFE_AREA_PADDING;
    auto sheetNode = SheetView::CreateSheetPage(0, "", builder, builder, std::move(callback), style);
    ASSERT_NE(sheetNode, nullptr);
    auto sheetPattern = sheetNode->GetPattern<SheetPresentationPattern>();
    ASSERT_NE(sheetPattern, nullptr);
    auto scrollNode = sheetPattern->GetSheetScrollNode();
    ASSERT_NE(scrollNode, nullptr);
    auto paintProps = scrollNode->GetPaintProperty<ScrollablePaintProperty>();
    ASSERT_NE(paintProps, nullptr);
    auto contentClip = paintProps->GetContentClip();
    ASSERT_TRUE(contentClip.has_value());
    EXPECT_EQ(contentClip->first, ContentClipMode::SAFE_AREA);
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: SafeAreaPaddingScrollClipMode002
 * @tc.desc: STANDARD mode does not set SAFE_AREA clip on scroll (AC-4).
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, SafeAreaPaddingScrollClipMode002, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    /**
     * @tc.steps: step1. create sheet node and set style.
     */
    auto builder = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<LinearLayoutPattern>(true));
    auto callback = [](const std::string&) {};
    SheetStyle style;
    style.isTitleBuilder = true;
    style.sheetTitle = MESSAGE;
    style.titleBarHoverMode = SheetTitleBarHoverMode::STANDARD;
    auto sheetNode = SheetView::CreateSheetPage(0, "", builder, builder, std::move(callback), style);
    ASSERT_NE(sheetNode, nullptr);
    auto sheetPattern = sheetNode->GetPattern<SheetPresentationPattern>();
    ASSERT_NE(sheetPattern, nullptr);
    auto scrollNode = sheetPattern->GetSheetScrollNode();
    ASSERT_NE(scrollNode, nullptr);
    auto paintProps = scrollNode->GetPaintProperty<ScrollablePaintProperty>();
    ASSERT_NE(paintProps, nullptr);
    /**
     * @tc.steps: step2. GetContentClip.
     * @tc.expected: contentClip has value.
     */
    auto contentClip = paintProps->GetContentClip();
    ASSERT_FALSE(contentClip.has_value());
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: SafeAreaPaddingDragBarZIndex001
 * @tc.desc: SAFE_AREA_PADDING mode keeps dragBar zIndex raised after UpdateDragBarStatus.
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, SafeAreaPaddingDragBarZIndex001, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    auto builder = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<LinearLayoutPattern>(true));
    auto callback = [](const std::string&) {};
    SheetStyle style;
    style.isTitleBuilder = true;
    style.sheetTitle = MESSAGE;
    style.titleBarHoverMode = SheetTitleBarHoverMode::SAFE_AREA_PADDING;
    auto sheetNode = SheetView::CreateSheetPage(0, "", builder, builder, std::move(callback), style);
    ASSERT_NE(sheetNode, nullptr);
    auto sheetPattern = sheetNode->GetPattern<SheetPresentationPattern>();
    ASSERT_NE(sheetPattern, nullptr);
    auto dragBarNode = sheetPattern->GetDragBarNode();
    ASSERT_NE(dragBarNode, nullptr);
    // Simulate the per-layout path (OnDirtyLayoutWrapperSwap -> DirtyLayoutProcess), which must not
    // clobber the raised zIndex back to 0 in SAFE_AREA_PADDING mode.
    sheetPattern->UpdateDragBarStatus();
    EXPECT_EQ(dragBarNode->GetRenderContext()->GetZIndex().value_or(0), 0);
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: SafeAreaPaddingDragBarZIndex002
 * @tc.desc: STANDARD mode keeps dragBar zIndex at 0 after UpdateDragBarStatus.
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, SafeAreaPaddingDragBarZIndex002, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    auto builder = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<LinearLayoutPattern>(true));
    auto callback = [](const std::string&) {};
    SheetStyle style;
    style.isTitleBuilder = true;
    style.sheetTitle = MESSAGE;
    style.titleBarHoverMode = SheetTitleBarHoverMode::STANDARD;
    auto sheetNode = SheetView::CreateSheetPage(0, "", builder, builder, std::move(callback), style);
    ASSERT_NE(sheetNode, nullptr);
    auto sheetPattern = sheetNode->GetPattern<SheetPresentationPattern>();
    ASSERT_NE(sheetPattern, nullptr);
    auto dragBarNode = sheetPattern->GetDragBarNode();
    ASSERT_NE(dragBarNode, nullptr);
    sheetPattern->UpdateDragBarStatus();
    EXPECT_EQ(dragBarNode->GetRenderContext()->GetZIndex().value_or(0), 0);
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: ApplySheetImmersiveStrategyDefaults001
 * @tc.desc: Strategy set, no explicit hoverMode → default SAFE_AREA_PADDING (AC-3a).
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, ApplySheetImmersiveStrategyDefaults001, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    pipeline->ApplyDefaultImmersiveStrategy({ImmersiveStrategy::BIND_SHEET_EXPAND_SAFE_AREA});
    SheetStyle sheetStyle;
    ViewAbstractModelNG model;
    model.ApplySheetImmersiveStrategyDefaults(pipeline, sheetStyle);
    EXPECT_EQ(sheetStyle.titleBarHoverMode.value_or(SheetTitleBarHoverMode::STANDARD),
        SheetTitleBarHoverMode::SAFE_AREA_PADDING);
    EXPECT_FALSE(sheetStyle.titleBarBackgroundBlur.has_value());
    pipeline->ApplyDefaultImmersiveStrategy({});
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: ApplySheetImmersiveStrategyDefaults002
 * @tc.desc: Strategy not set, no explicit hoverMode → stays nullopt (AC-3d).
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, ApplySheetImmersiveStrategyDefaults002, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    pipeline->ApplyDefaultImmersiveStrategy({});
    SheetStyle sheetStyle;
    ViewAbstractModelNG model;
    model.ApplySheetImmersiveStrategyDefaults(pipeline, sheetStyle);
    EXPECT_FALSE(sheetStyle.titleBarHoverMode.has_value());
    EXPECT_FALSE(sheetStyle.titleBarBackgroundBlur.has_value());
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: ApplySheetImmersiveStrategyDefaults003
 * @tc.desc: Strategy set, explicit hoverMode=STACK → preserved, not overridden (AC-3e).
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, ApplySheetImmersiveStrategyDefaults003, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    pipeline->ApplyDefaultImmersiveStrategy({ImmersiveStrategy::BIND_SHEET_EXPAND_SAFE_AREA});
    SheetStyle sheetStyle;
    sheetStyle.titleBarHoverMode = SheetTitleBarHoverMode::STACK;
    ViewAbstractModelNG model;
    model.ApplySheetImmersiveStrategyDefaults(pipeline, sheetStyle);
    EXPECT_EQ(sheetStyle.titleBarHoverMode.value(), SheetTitleBarHoverMode::STACK);
    EXPECT_FALSE(sheetStyle.titleBarBackgroundBlur.has_value());
    pipeline->ApplyDefaultImmersiveStrategy({});
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: SheetUpdateBackgroundColorIfNoMaterialColor001
 * @tc.desc: Verify SheetUpdateBackgroundColorIfNoMaterialColor updates the sheet background color with the theme
 *           color when no material color is configured, and keeps the existing color when a material color is set.
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, SheetUpdateBackgroundColorIfNoMaterialColor001, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    auto callback = [](const std::string&) {};
    auto sheetNode = FrameNode::CreateFrameNode("Sheet", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<SheetPresentationPattern>(0, "SheetPresentation", std::move(callback)));
    ASSERT_NE(sheetNode, nullptr);
    auto* sheetPatternModifier = InnerModifier::GetSheetPatternInnerModifier();
    ASSERT_NE(sheetPatternModifier, nullptr);
    auto renderContext = sheetNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    auto sheetTheme = AceType::MakeRefPtr<SheetTheme>();
    const Color themeColor(0xff123456);
    sheetTheme->sheetBackgoundColor_ = themeColor;
    SheetStyle sheetStyle;

    /**
     * @tc.steps: step1. systemMaterial is null -> background color is updated to the theme color.
     * @tc.expected: background color equals sheetTheme->GetSheetBackgoundColor().
     */
    renderContext->UpdateBackgroundColor(Color::RED);
    sheetPatternModifier->sheetUpdateBackgroundColorIfNoMaterialColor(sheetNode, sheetStyle, sheetTheme);
    auto backgroundColor = renderContext->GetBackgroundColor();
    ASSERT_TRUE(backgroundColor.has_value());
    EXPECT_EQ(backgroundColor.value(), themeColor);

    /**
     * @tc.steps: step2. immersiveOptions exists but materialColor has no value -> updated to the theme color.
     * @tc.expected: background color eauals sheetTheme->GetSheetBackgoundColor().
     */
    auto material = AceType::MakeRefPtr<UiMaterial>();
    sheetStyle.systemMaterial = material;
    ImmersiveOptions options;
    material->SetImmersiveOptions(options);
    renderContext->UpdateBackgroundColor(Color::RED);
    sheetPatternModifier->sheetUpdateBackgroundColorIfNoMaterialColor(sheetNode, sheetStyle, sheetTheme);
    backgroundColor = renderContext->GetBackgroundColor();
    ASSERT_TRUE(backgroundColor.has_value());
    EXPECT_EQ(backgroundColor.value(), themeColor);

    /**
     * @tc.steps: step3. materialColor has a value -> background color is not overwritten.
     * @tc.expected: background color keeps the previous value.
     */
    options.materialColor = Color::BLUE;
    material->SetImmersiveOptions(options);
    renderContext->UpdateBackgroundColor(Color::RED);
    sheetPatternModifier->sheetUpdateBackgroundColorIfNoMaterialColor(sheetNode, sheetStyle, sheetTheme);
    backgroundColor = renderContext->GetBackgroundColor();
    ASSERT_TRUE(backgroundColor.has_value());
    EXPECT_EQ(backgroundColor.value(), Color::RED);

    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: UpdateColorFilterEffect001
 * @tc.desc: UpdateColorFilterEffect with a valid 20-element matrix sets FrontColorFilterEffect on the host node.
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, UpdateColorFilterEffect001, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    auto callback = [](const std::string&) {};
    auto sheetNode = FrameNode::CreateFrameNode("Sheet", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<SheetPresentationPattern>(0, "SheetPresentation", std::move(callback)));
    ASSERT_NE(sheetNode, nullptr);
    auto sheetPattern = sheetNode->GetPattern<SheetPresentationPattern>();
    ASSERT_NE(sheetPattern, nullptr);
    auto renderContext = sheetNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    std::vector<float> matrix(ImageColorFilter::COLOR_FILTER_MATRIX_SIZE, 0.5f);
    matrix[0] = 1.0f;
    matrix[6] = 1.0f;
    matrix[12] = 1.0f;
    matrix[18] = 0.25f;
    SheetStyle sheetStyle;
    sheetStyle.colorFilterEffect = matrix;

    sheetPattern->UpdateColorFilterEffect(sheetStyle);

    EXPECT_TRUE(renderContext->HasFrontColorFilterEffect());
    auto value = renderContext->GetFrontColorFilterEffect();
    ASSERT_TRUE(value.has_value());
    EXPECT_EQ(value.value().size(), ImageColorFilter::COLOR_FILTER_MATRIX_SIZE);
    EXPECT_EQ(value.value()[0], 1.0f);
    EXPECT_EQ(value.value()[18], 0.25f);
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: UpdateColorFilterEffect002
 * @tc.desc: UpdateColorFilterEffect with nullopt resets FrontColorFilterEffect on the host node.
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, UpdateColorFilterEffect002, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    auto callback = [](const std::string&) {};
    auto sheetNode = FrameNode::CreateFrameNode("Sheet", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<SheetPresentationPattern>(0, "SheetPresentation", std::move(callback)));
    ASSERT_NE(sheetNode, nullptr);
    auto sheetPattern = sheetNode->GetPattern<SheetPresentationPattern>();
    ASSERT_NE(sheetPattern, nullptr);
    auto renderContext = sheetNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    // step1: set a valid matrix first to ensure the property is present.
    std::vector<float> matrix(ImageColorFilter::COLOR_FILTER_MATRIX_SIZE, 0.5f);
    SheetStyle setStyle;
    setStyle.colorFilterEffect = matrix;
    sheetPattern->UpdateColorFilterEffect(setStyle);
    ASSERT_TRUE(renderContext->HasFrontColorFilterEffect());

    // step2: sheetStyle without colorFilterEffect triggers reset.
    SheetStyle resetStyle;
    sheetPattern->UpdateColorFilterEffect(resetStyle);

    EXPECT_FALSE(renderContext->HasFrontColorFilterEffect());
    auto value = renderContext->GetFrontColorFilterEffect();
    EXPECT_FALSE(value.has_value());
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: IsCenterLargeStyle001
 * @tc.desc: IsCenterLargeStyle returns true when sheetStyle_.sheetType is SHEET_CENTER_LARGE.
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, IsCenterLargeStyle001, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    SheetPopupInfo popupInfo;
    auto algo = AceType::MakeRefPtr<SheetPresentationLayoutAlgorithm>(SheetType::SHEET_CENTER, popupInfo);
    ASSERT_NE(algo, nullptr);
    algo->sheetStyle_.sheetType = SheetType::SHEET_CENTER_LARGE;
    /**
     * @tc.steps: step1. Set sheetStyle_.sheetType to SHEET_CENTER_LARGE.
     * @tc.expected: IsCenterLargeStyle returns true.
     */
    EXPECT_TRUE(algo->IsCenterLargeStyle());
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: IsCenterLargeStyle002
 * @tc.desc: IsCenterLargeStyle returns false when sheetStyle_.sheetType is SHEET_CENTER.
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, IsCenterLargeStyle002, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    SheetPopupInfo popupInfo;
    auto algo = AceType::MakeRefPtr<SheetPresentationLayoutAlgorithm>(SheetType::SHEET_CENTER, popupInfo);
    ASSERT_NE(algo, nullptr);
    algo->sheetStyle_.sheetType = SheetType::SHEET_CENTER;
    /**
     * @tc.steps: step1. Set sheetStyle_.sheetType to SHEET_CENTER (not SHEET_CENTER_LARGE).
     * @tc.expected: IsCenterLargeStyle returns false.
     */
    EXPECT_FALSE(algo->IsCenterLargeStyle());
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: IsCenterLargeStyle003
 * @tc.desc: IsCenterLargeStyle returns false when sheetStyle_.sheetType has no value.
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, IsCenterLargeStyle003, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    SheetPopupInfo popupInfo;
    auto algo = AceType::MakeRefPtr<SheetPresentationLayoutAlgorithm>(SheetType::SHEET_CENTER, popupInfo);
    ASSERT_NE(algo, nullptr);
    /**
     * @tc.steps: step1. Leave sheetStyle_.sheetType without value.
     * @tc.expected: IsCenterLargeStyle returns false.
     */
    EXPECT_FALSE(algo->IsCenterLargeStyle());
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: GetWidthByScreenSizeTypeCenterLarge001
 * @tc.desc: GetWidthByScreenSizeType returns sheetMaxWidth_*0.85 for SHEET_CENTER_LARGE.
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, GetWidthByScreenSizeTypeCenterLarge001, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    auto callback = [](const std::string&) {};
    auto sheetNode = FrameNode::CreateFrameNode(V2::SHEET_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<SheetPresentationPattern>(0, "SheetPresentation", std::move(callback)));
    ASSERT_NE(sheetNode, nullptr);
    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        sheetNode, sheetNode->GetGeometryNode(), sheetNode->GetLayoutProperty());

    SheetPopupInfo popupInfo;
    auto algo = AceType::MakeRefPtr<SheetPresentationLayoutAlgorithm>(SheetType::SHEET_CENTER, popupInfo);
    ASSERT_NE(algo, nullptr);
    algo->sheetMaxWidth_ = 1000.0f;
    algo->sheetType_ = SheetType::SHEET_CENTER;
    algo->sheetStyle_.sheetType = SheetType::SHEET_CENTER_LARGE;
    algo->sheetStyle_.width.reset();

    /**
     * @tc.steps: step1. Call GetWidthByScreenSizeType with SHEET_CENTER_LARGE sheetStyle.
     * @tc.expected: width equals sheetMaxWidth_ * SHEET_CENTER_LARGE_RATIO (1000*0.85=850).
     */
    float width = algo->GetWidthByScreenSizeType(1200.0f, Referenced::RawPtr(layoutWrapper));
    EXPECT_FLOAT_EQ(width, 1000.0f * SHEET_CENTER_LARGE_RATIO);
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: GetWidthByScreenSizeTypeCenterLarge002
 * @tc.desc: GetWidthByScreenSizeType returns GetCenterDefaultWidth for SHEET_CENTER (not LARGE).
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, GetWidthByScreenSizeTypeCenterLarge002, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    auto callback = [](const std::string&) {};
    auto sheetNode = FrameNode::CreateFrameNode(V2::SHEET_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<SheetPresentationPattern>(0, "SheetPresentation", std::move(callback)));
    ASSERT_NE(sheetNode, nullptr);
    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        sheetNode, sheetNode->GetGeometryNode(), sheetNode->GetLayoutProperty());

    SheetPopupInfo popupInfo;
    auto algo = AceType::MakeRefPtr<SheetPresentationLayoutAlgorithm>(SheetType::SHEET_CENTER, popupInfo);
    ASSERT_NE(algo, nullptr);
    algo->sheetMaxWidth_ = 1000.0f;
    algo->sheetType_ = SheetType::SHEET_CENTER;
    algo->sheetStyle_.sheetType = SheetType::SHEET_CENTER;
    algo->sheetStyle_.width.reset();

    /**
     * @tc.steps: step1. Call GetWidthByScreenSizeType with SHEET_CENTER (not LARGE).
     * @tc.expected: width equals GetCenterDefaultWidth, not sheetMaxWidth_*ratio.
     */
    float width = algo->GetWidthByScreenSizeType(1200.0f, Referenced::RawPtr(layoutWrapper));
    float expectedDefault = algo->GetCenterDefaultWidth(sheetNode);
    EXPECT_FLOAT_EQ(width, expectedDefault);
    EXPECT_NE(width, 1000.0f * SHEET_CENTER_LARGE_RATIO);
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: GetHeightBySheetStyleCenterLarge001
 * @tc.desc: GetHeightBySheetStyle returns sheetMaxHeight_*0.85 for SHEET_CENTER_LARGE with MEDIUM/LARGE mode.
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, GetHeightBySheetStyleCenterLarge001, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    auto callback = [](const std::string&) {};
    auto sheetNode = FrameNode::CreateFrameNode(V2::SHEET_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<SheetPresentationPattern>(0, "SheetPresentation", std::move(callback)));
    ASSERT_NE(sheetNode, nullptr);
    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        sheetNode, sheetNode->GetGeometryNode(), sheetNode->GetLayoutProperty());

    SheetPopupInfo popupInfo;
    auto algo = AceType::MakeRefPtr<SheetPresentationLayoutAlgorithm>(SheetType::SHEET_CENTER, popupInfo);
    ASSERT_NE(algo, nullptr);
    algo->sheetMaxHeight_ = 1000.0f;
    algo->sheetType_ = SheetType::SHEET_CENTER;
    algo->sheetStyle_.sheetType = SheetType::SHEET_CENTER_LARGE;
    algo->sheetStyle_.sheetHeight.sheetMode = SheetMode::LARGE;
    algo->sheetStyle_.sheetHeight.height.reset();

    /**
     * @tc.steps: step1. Call GetHeightBySheetStyle with SHEET_CENTER_LARGE and isMediumOrLargeMode=true.
     * @tc.expected: height equals sheetMaxHeight_ * SHEET_CENTER_LARGE_RATIO (1000*0.85=850).
     */
    float height = algo->GetHeightBySheetStyle(2000.0f, 1200.0f, Referenced::RawPtr(layoutWrapper));
    EXPECT_FLOAT_EQ(height, 1000.0f * SHEET_CENTER_LARGE_RATIO);
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: GetHeightBySheetStyleCenterLarge002
 * @tc.desc: GetHeightBySheetStyle returns SHEET_BIG_WINDOW_HEIGHT for SHEET_CENTER with MEDIUM/LARGE mode.
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, GetHeightBySheetStyleCenterLarge002, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    auto callback = [](const std::string&) {};
    auto sheetNode = FrameNode::CreateFrameNode(V2::SHEET_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<SheetPresentationPattern>(0, "SheetPresentation", std::move(callback)));
    ASSERT_NE(sheetNode, nullptr);
    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        sheetNode, sheetNode->GetGeometryNode(), sheetNode->GetLayoutProperty());

    SheetPopupInfo popupInfo;
    auto algo = AceType::MakeRefPtr<SheetPresentationLayoutAlgorithm>(SheetType::SHEET_CENTER, popupInfo);
    ASSERT_NE(algo, nullptr);
    algo->sheetMaxHeight_ = 1000.0f;
    algo->sheetType_ = SheetType::SHEET_CENTER;
    algo->sheetStyle_.sheetType = SheetType::SHEET_CENTER;
    algo->sheetStyle_.sheetHeight.sheetMode = SheetMode::LARGE;
    algo->sheetStyle_.sheetHeight.height.reset();

    /**
     * @tc.steps: step1. Call GetHeightBySheetStyle with SHEET_CENTER (not LARGE) and isMediumOrLargeMode=true.
     * @tc.expected: height equals SHEET_BIG_WINDOW_HEIGHT.ConvertToPx(), not sheetMaxHeight_*ratio.
     */
    float height = algo->GetHeightBySheetStyle(2000.0f, 1200.0f, Referenced::RawPtr(layoutWrapper));
    float expectedBigWindow = SHEET_BIG_WINDOW_HEIGHT.ConvertToPx();
    EXPECT_FLOAT_EQ(height, expectedBigWindow);
    EXPECT_NE(height, 1000.0f * SHEET_CENTER_LARGE_RATIO);
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: GetHeightBySheetStyleCenterLarge003
 * @tc.desc: GetHeightBySheetStyle returns sheetMaxHeight_*0.85 for SHEET_CENTER_LARGE in else branch.
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, GetHeightBySheetStyleCenterLarge003, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    auto callback = [](const std::string&) {};
    auto sheetNode = FrameNode::CreateFrameNode(V2::SHEET_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<SheetPresentationPattern>(0, "SheetPresentation", std::move(callback)));
    ASSERT_NE(sheetNode, nullptr);
    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        sheetNode, sheetNode->GetGeometryNode(), sheetNode->GetLayoutProperty());

    SheetPopupInfo popupInfo;
    auto algo = AceType::MakeRefPtr<SheetPresentationLayoutAlgorithm>(SheetType::SHEET_CENTER, popupInfo);
    ASSERT_NE(algo, nullptr);
    algo->sheetMaxHeight_ = 1000.0f;
    algo->sheetType_ = SheetType::SHEET_CENTER;
    algo->sheetStyle_.sheetType = SheetType::SHEET_CENTER_LARGE;
    algo->sheetStyle_.sheetHeight.sheetMode = SheetMode::AUTO;
    algo->sheetStyle_.sheetHeight.height.reset();

    /**
     * @tc.steps: step1. Call GetHeightBySheetStyle with SHEET_CENTER_LARGE and no height/mode (else branch).
     * @tc.expected: height equals sheetMaxHeight_ * SHEET_CENTER_LARGE_RATIO (1000*0.85=850).
     */
    float height = algo->GetHeightBySheetStyle(2000.0f, 1200.0f, Referenced::RawPtr(layoutWrapper));
    EXPECT_FLOAT_EQ(height, 1000.0f * SHEET_CENTER_LARGE_RATIO);
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: GetHeightBySheetStyleCenterLarge004
 * @tc.desc: GetHeightBySheetStyle returns SHEET_BIG_WINDOW_HEIGHT for SHEET_CENTER in else branch.
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, GetHeightBySheetStyleCenterLarge004, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    auto callback = [](const std::string&) {};
    auto sheetNode = FrameNode::CreateFrameNode(V2::SHEET_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<SheetPresentationPattern>(0, "SheetPresentation", std::move(callback)));
    ASSERT_NE(sheetNode, nullptr);
    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        sheetNode, sheetNode->GetGeometryNode(), sheetNode->GetLayoutProperty());

    SheetPopupInfo popupInfo;
    auto algo = AceType::MakeRefPtr<SheetPresentationLayoutAlgorithm>(SheetType::SHEET_CENTER, popupInfo);
    ASSERT_NE(algo, nullptr);
    algo->sheetMaxHeight_ = 1000.0f;
    algo->sheetType_ = SheetType::SHEET_CENTER;
    algo->sheetStyle_.sheetType = SheetType::SHEET_CENTER;
    algo->sheetStyle_.sheetHeight.sheetMode = SheetMode::AUTO;
    algo->sheetStyle_.sheetHeight.height.reset();

    /**
     * @tc.steps: step1. Call GetHeightBySheetStyle with SHEET_CENTER (not LARGE) and no height/mode (else branch).
     * @tc.expected: height equals SHEET_BIG_WINDOW_HEIGHT.ConvertToPx(), not sheetMaxHeight_*ratio.
     */
    float height = algo->GetHeightBySheetStyle(2000.0f, 1200.0f, Referenced::RawPtr(layoutWrapper));
    float expectedBigWindow = SHEET_BIG_WINDOW_HEIGHT.ConvertToPx();
    EXPECT_FLOAT_EQ(height, expectedBigWindow);
    EXPECT_NE(height, 1000.0f * SHEET_CENTER_LARGE_RATIO);
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: UpdateSheetTypeCenterLarge001
 * @tc.desc: UpdateSheetType converts SHEET_CENTER_LARGE to SHEET_CENTER.
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, UpdateSheetTypeCenterLarge001, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    auto container = Container::Current();
    ASSERT_NE(container, nullptr);
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN));

    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto windowManager = pipeline->GetWindowManager();
    ASSERT_NE(windowManager, nullptr);
    windowManager->SetWidthBreakpointCallback([]() { return WidthBreakpoint::WIDTH_LG; });
    windowManager->SetHeightBreakpointCallback([]() { return HeightBreakpoint::HEIGHT_LG; });

    auto callback = [](const std::string&) {};
    auto sheetNode = FrameNode::CreateFrameNode(V2::SHEET_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<SheetPresentationPattern>(0, "SheetPresentation", std::move(callback)));
    ASSERT_NE(sheetNode, nullptr);
    auto pattern = sheetNode->GetPattern<SheetPresentationPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = AceType::DynamicCast<SheetPresentationProperty>(sheetNode->GetLayoutProperty());
    ASSERT_NE(layoutProperty, nullptr);

    SheetStyle sheetStyle;
    sheetStyle.sheetType = SheetType::SHEET_CENTER_LARGE;
    layoutProperty->propSheetStyle_ = sheetStyle;
    pattern->sheetType_ = SheetType::SHEET_BOTTOM;

    /**
     * @tc.steps: step1. Set sheetStyle.sheetType to SHEET_CENTER_LARGE and call UpdateSheetType.
     * @tc.expected: sheetType_ becomes SHEET_CENTER (converted from SHEET_CENTER_LARGE).
     */
    pattern->UpdateSheetType();
    EXPECT_EQ(pattern->sheetType_, SheetType::SHEET_CENTER);

    windowManager->SetWidthBreakpointCallback(nullptr);
    windowManager->SetHeightBreakpointCallback(nullptr);
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: UpdateSheetTypeCenterLarge002
 * @tc.desc: UpdateSheetType does not change sheetType_ when type stays SHEET_CENTER.
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, UpdateSheetTypeCenterLarge002, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    auto container = Container::Current();
    ASSERT_NE(container, nullptr);
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN));

    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto windowManager = pipeline->GetWindowManager();
    ASSERT_NE(windowManager, nullptr);
    windowManager->SetWidthBreakpointCallback([]() { return WidthBreakpoint::WIDTH_LG; });
    windowManager->SetHeightBreakpointCallback([]() { return HeightBreakpoint::HEIGHT_LG; });

    auto callback = [](const std::string&) {};
    auto sheetNode = FrameNode::CreateFrameNode(V2::SHEET_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<SheetPresentationPattern>(0, "SheetPresentation", std::move(callback)));
    ASSERT_NE(sheetNode, nullptr);
    auto pattern = sheetNode->GetPattern<SheetPresentationPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = AceType::DynamicCast<SheetPresentationProperty>(sheetNode->GetLayoutProperty());
    ASSERT_NE(layoutProperty, nullptr);

    SheetStyle sheetStyle;
    sheetStyle.sheetType = SheetType::SHEET_CENTER_LARGE;
    layoutProperty->propSheetStyle_ = sheetStyle;
    pattern->sheetType_ = SheetType::SHEET_CENTER;

    /**
     * @tc.steps: step1. Set sheetStyle.sheetType to SHEET_CENTER_LARGE but sheetType_ already SHEET_CENTER.
     * @tc.expected: sheetType_ stays SHEET_CENTER, typeChanged_ stays false (no type switch).
     */
    pattern->UpdateSheetType();
    EXPECT_EQ(pattern->sheetType_, SheetType::SHEET_CENTER);
    EXPECT_FALSE(pattern->typeChanged_);

    windowManager->SetWidthBreakpointCallback(nullptr);
    windowManager->SetHeightBreakpointCallback(nullptr);
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: UpdateSheetWhenSheetTypeChangedCenterLarge001
 * @tc.desc: UpdateSheetWhenSheetTypeChanged converts SHEET_CENTER_LARGE to SHEET_CENTER.
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, UpdateSheetWhenSheetTypeChangedCenterLarge001, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    auto container = Container::Current();
    ASSERT_NE(container, nullptr);
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN));

    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto windowManager = pipeline->GetWindowManager();
    ASSERT_NE(windowManager, nullptr);
    windowManager->SetWidthBreakpointCallback([]() { return WidthBreakpoint::WIDTH_LG; });
    windowManager->SetHeightBreakpointCallback([]() { return HeightBreakpoint::HEIGHT_LG; });

    auto callback = [](const std::string&) {};
    auto sheetNode = FrameNode::CreateFrameNode(V2::SHEET_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<SheetPresentationPattern>(0, "SheetPresentation", std::move(callback)));
    ASSERT_NE(sheetNode, nullptr);
    auto pattern = sheetNode->GetPattern<SheetPresentationPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = AceType::DynamicCast<SheetPresentationProperty>(sheetNode->GetLayoutProperty());
    ASSERT_NE(layoutProperty, nullptr);

    SheetStyle sheetStyle;
    sheetStyle.sheetType = SheetType::SHEET_CENTER_LARGE;
    layoutProperty->propSheetStyle_ = sheetStyle;
    pattern->sheetType_ = SheetType::SHEET_BOTTOM;

    /**
     * @tc.steps: step1. Set sheetStyle.sheetType to SHEET_CENTER_LARGE and call UpdateSheetWhenSheetTypeChanged.
     * @tc.expected: sheetType_ becomes SHEET_CENTER (converted from SHEET_CENTER_LARGE).
     */
    pattern->UpdateSheetWhenSheetTypeChanged();
    EXPECT_EQ(pattern->sheetType_, SheetType::SHEET_CENTER);

    windowManager->SetWidthBreakpointCallback(nullptr);
    windowManager->SetHeightBreakpointCallback(nullptr);
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: UpdateSheetWhenSheetTypeChangedCenterLarge002
 * @tc.desc: UpdateSheetWhenSheetTypeChanged does not change when type stays SHEET_CENTER.
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, UpdateSheetWhenSheetTypeChangedCenterLarge002, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    auto container = Container::Current();
    ASSERT_NE(container, nullptr);
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN));

    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto windowManager = pipeline->GetWindowManager();
    ASSERT_NE(windowManager, nullptr);
    windowManager->SetWidthBreakpointCallback([]() { return WidthBreakpoint::WIDTH_LG; });
    windowManager->SetHeightBreakpointCallback([]() { return HeightBreakpoint::HEIGHT_LG; });

    auto callback = [](const std::string&) {};
    auto sheetNode = FrameNode::CreateFrameNode(V2::SHEET_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<SheetPresentationPattern>(0, "SheetPresentation", std::move(callback)));
    ASSERT_NE(sheetNode, nullptr);
    auto pattern = sheetNode->GetPattern<SheetPresentationPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = AceType::DynamicCast<SheetPresentationProperty>(sheetNode->GetLayoutProperty());
    ASSERT_NE(layoutProperty, nullptr);

    SheetStyle sheetStyle;
    sheetStyle.sheetType = SheetType::SHEET_CENTER_LARGE;
    layoutProperty->propSheetStyle_ = sheetStyle;
    pattern->sheetType_ = SheetType::SHEET_CENTER;

    /**
     * @tc.steps: step1. Set sheetStyle.sheetType to SHEET_CENTER_LARGE but sheetType_ already SHEET_CENTER.
     * @tc.expected: sheetType_ stays SHEET_CENTER, typeChanged_ stays false (no type switch).
     */
    pattern->UpdateSheetWhenSheetTypeChanged();
    EXPECT_EQ(pattern->sheetType_, SheetType::SHEET_CENTER);
    EXPECT_FALSE(pattern->typeChanged_);

    windowManager->SetWidthBreakpointCallback(nullptr);
    windowManager->SetHeightBreakpointCallback(nullptr);
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: FireOnTypeDidChangeCenterLarge001
 * @tc.desc: FireOnTypeDidChange restores SHEET_CENTER_LARGE when sheetType_ is SHEET_CENTER and sheetStyle is
 * CENTER_LARGE.
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, FireOnTypeDidChangeCenterLarge001, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    auto callback = [](const std::string&) {};
    auto sheetNode = FrameNode::CreateFrameNode(V2::SHEET_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<SheetPresentationPattern>(0, "SheetPresentation", std::move(callback)));
    ASSERT_NE(sheetNode, nullptr);
    auto pattern = sheetNode->GetPattern<SheetPresentationPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = AceType::DynamicCast<SheetPresentationProperty>(sheetNode->GetLayoutProperty());
    ASSERT_NE(layoutProperty, nullptr);

    SheetStyle sheetStyle;
    sheetStyle.sheetType = SheetType::SHEET_CENTER_LARGE;
    layoutProperty->propSheetStyle_ = sheetStyle;
    pattern->sheetType_ = SheetType::SHEET_CENTER;
    pattern->preType_ = -1;

    /**
     * @tc.steps: step1. Set sheetType_ to SHEET_CENTER and sheetStyle.sheetType to SHEET_CENTER_LARGE.
     * @tc.expected: preType_ equals SHEET_CENTER_LARGE after FireOnTypeDidChange.
     */
    pattern->FireOnTypeDidChange();
    EXPECT_EQ(pattern->preType_, static_cast<int32_t>(SheetType::SHEET_CENTER_LARGE));
    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: UpdateTitleBarVibrancyDynamicReset001
 * @tc.desc: Switching titleBarVibrancyMode to undefined clears the previously applied vibrancy to DISABLED.
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, UpdateTitleBarVibrancyDynamicReset001, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    g_uiMaterialLevel = UiMaterialLevel::EXQUISITE;

    auto builder = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<LinearLayoutPattern>(true));
    auto callback = [](const std::string&) {};
    SheetStyle style;
    style.isTitleBuilder = false;
    style.sheetTitle = MESSAGE;
    style.titleBarVibrancyMode = VibrancyMode::BRIGHTEN;
    auto sheetNode = SheetView::CreateSheetPage(0, "", builder, builder, std::move(callback), style);
    ASSERT_NE(sheetNode, nullptr);
    auto sheetPattern = sheetNode->GetPattern<SheetPresentationPattern>();
    ASSERT_NE(sheetPattern, nullptr);
    auto titleNode = sheetPattern->GetTitleBuilderNode();
    ASSERT_NE(titleNode, nullptr);
    auto renderContext = titleNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    /**
     * @tc.steps: step1. Apply a valid vibrancy mode.
     * @tc.expected: title node render context stores BRIGHTEN.
     */
    sheetPattern->UpdateTitleBarVibrancy(style);
    EXPECT_TRUE(renderContext->HasVibrancyMode());
    EXPECT_EQ(renderContext->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::BRIGHTEN);
    EXPECT_TRUE(sheetPattern->hasSetTitleBarVibrancyMode_);

    /**
     * @tc.steps: step2. Switch titleBarVibrancyMode to undefined.
     * @tc.expected: previous vibrancy is cleared to DISABLED.
     */
    style.titleBarVibrancyMode.reset();
    sheetPattern->UpdateTitleBarVibrancy(style);
    EXPECT_TRUE(renderContext->HasVibrancyMode());
    EXPECT_EQ(renderContext->GetVibrancyModeValue(VibrancyMode::BRIGHTEN), VibrancyMode::DISABLED);
    EXPECT_FALSE(sheetPattern->hasSetTitleBarVibrancyMode_);

    SheetPresentationTestNineNg::TearDownTestCase();
}

/**
 * @tc.name: UpdateTitleBarVibrancyNeverSet001
 * @tc.desc: When titleBarVibrancyMode is never set, vibrancy is not applied to avoid extra render cost.
 * @tc.type: FUNC
 */
HWTEST_F(SheetPresentationTestNineNg, UpdateTitleBarVibrancyNeverSet001, TestSize.Level1)
{
    SheetPresentationTestNineNg::SetUpTestCase();
    g_uiMaterialLevel = UiMaterialLevel::EXQUISITE;

    auto builder = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<LinearLayoutPattern>(true));
    auto callback = [](const std::string&) {};
    SheetStyle style;
    style.isTitleBuilder = false;
    style.sheetTitle = MESSAGE;
    auto sheetNode = SheetView::CreateSheetPage(0, "", builder, builder, std::move(callback), style);
    ASSERT_NE(sheetNode, nullptr);
    auto sheetPattern = sheetNode->GetPattern<SheetPresentationPattern>();
    ASSERT_NE(sheetPattern, nullptr);
    auto titleNode = sheetPattern->GetTitleBuilderNode();
    ASSERT_NE(titleNode, nullptr);
    auto renderContext = titleNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    sheetPattern->UpdateTitleBarVibrancy(style);
    EXPECT_FALSE(renderContext->HasVibrancyMode());
    EXPECT_FALSE(sheetPattern->hasSetTitleBarVibrancyMode_);

    SheetPresentationTestNineNg::TearDownTestCase();
}
} // namespace OHOS::Ace::NG
