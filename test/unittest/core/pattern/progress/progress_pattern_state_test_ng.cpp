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

#include "progress_test_ng.h"
#include "core/components/theme/shadow_theme.h"
#include "core/components_ng/pattern/progress/progress_model_ng.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "core/components_ng/event/touch_event.h"
#include "core/common/ace_application_info.h"

#include "test/mock/adapter/ohos/osal/mock_system_properties.h"

#include "core/components_ng/pattern/progress/progress_model_static.h"
#include "core/components_ng/pattern/text/text_layout_property.h"

namespace OHOS::Ace::NG {
namespace {
constexpr double INIT_MIN = 0.0;
constexpr double INIT_CACHED = 0.0;
} // namespace

/**
 * @tc.name: ProgressPatternFocusStyleBattery
 * @tc.desc: Test pattern focus style set clear and focus active update event
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressPatternFocusStyleBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), INIT_MIN, VALUE_OF_PROGRESS,
        INIT_CACHED, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    ASSERT_EQ(frameNode_->GetChildren().size(), 1UL);
    pattern_->progressModifier_ = CreateProgressModifier();
    ASSERT_NE(pattern_->progressModifier_, nullptr);

    pattern_->SetFocusStyle();
    EXPECT_TRUE(pattern_->isFocusScaleSet_);
    EXPECT_TRUE(pattern_->isFocusTextColorSet_);

    pattern_->SetFocusStyle();
    EXPECT_TRUE(pattern_->isFocusScaleSet_);

    pattern_->HandleBlurEvent();
    EXPECT_FALSE(pattern_->isFocusScaleSet_);
    EXPECT_FALSE(pattern_->isFocusTextColorSet_);

    auto textHost = AceType::DynamicCast<FrameNode>(frameNode_->GetChildAtIndex(0));
    ASSERT_NE(textHost, nullptr);
    paintProperty_->UpdateTextColor(FRONT_COLOR);
    pattern_->SetFocusStyle();
    EXPECT_FALSE(pattern_->isFocusTextColorSet_);
    pattern_->HandleBlurEvent();

    pattern_->AddIsFocusActiveUpdateEvent();
    ASSERT_TRUE(pattern_->isFocusActiveUpdateEvent_);
    pattern_->isFocusActiveUpdateEvent_(true);
    EXPECT_TRUE(pattern_->isFocusScaleSet_);
    pattern_->isFocusActiveUpdateEvent_(false);
    EXPECT_FALSE(pattern_->isFocusScaleSet_);
}

/**
 * @tc.name: ProgressPatternVisibleAreaBattery
 * @tc.desc: Test pattern RegisterVisibleAreaChange with sweep effects and loading status
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressPatternVisibleAreaBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ASSERT_NE(paintProperty_, nullptr);

    paintProperty_->UpdateEnableSmoothEffect(false);
    pattern_->hasVisibleChangeRegistered_ = false;
    pattern_->RegisterVisibleAreaChange();
    EXPECT_FALSE(pattern_->hasVisibleChangeRegistered_);

    paintProperty_->UpdateEnableRingScanEffect(true);
    paintProperty_->UpdateProgressStatus(ProgressStatus::LOADING);
    pattern_->hasVisibleChangeRegistered_ = false;
    pattern_->RegisterVisibleAreaChange();
    EXPECT_TRUE(pattern_->hasVisibleChangeRegistered_);
}

/**
 * @tc.name: ProgressPatternColorConfigurationBattery
 * @tc.desc: Test pattern OnThemeScopeUpdate and OnColorConfigurationUpdate with type and user color states
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressPatternColorConfigurationBattery, TestSize.Level1)
{
    OHOS::Ace::g_isConfigChangePerform = true;
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ASSERT_NE(paintProperty_, nullptr);

    paintProperty_->UpdateProgressType(ProgressType::RING);
    pattern_->OnColorConfigurationUpdate();
    EXPECT_TRUE(paintProperty_->HasBackgroundColor());
    paintProperty_->UpdateProgressType(ProgressType::SCALE);
    pattern_->OnColorConfigurationUpdate();
    paintProperty_->UpdateProgressType(ProgressType::CAPSULE);
    pattern_->OnColorConfigurationUpdate();
    paintProperty_->UpdateProgressType(ProgressType::LINEAR);
    pattern_->OnColorConfigurationUpdate();

    OHOS::Ace::g_isConfigChangePerform = false;
}


/**
 * @tc.name: ProgressPatternOnPressBattery
 * @tc.desc: Test pattern OnPress with touch down up and color option states
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressPatternOnPressBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), 0.0, VALUE_OF_PROGRESS,
        0.0, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    ASSERT_EQ(frameNode_->GetChildren().size(), 1UL);
    pattern_->progressModifier_ = CreateProgressModifier();
    ASSERT_NE(pattern_->progressModifier_, nullptr);
    paintProperty_->UpdateBackgroundColor(BG_COLOR);
    paintProperty_->UpdateColor(FRONT_COLOR);
    paintProperty_->UpdateBorderColor(BORDER_COLOR);

    TouchEventInfo downInfo("touch");
    TouchLocationInfo downLocation(0);
    downLocation.SetTouchType(TouchType::DOWN);
    downInfo.AddTouchLocationInfo(std::move(downLocation));
    pattern_->OnPress(downInfo);
    EXPECT_TRUE(paintProperty_->HasBackgroundColor());

    TouchEventInfo upInfo("touch");
    TouchLocationInfo upLocation(0);
    upLocation.SetTouchType(TouchType::UP);
    upInfo.AddTouchLocationInfo(std::move(upLocation));
    pattern_->OnPress(upInfo);
    EXPECT_TRUE(paintProperty_->HasBackgroundColor());
    EXPECT_TRUE(paintProperty_->HasColor());
    EXPECT_TRUE(paintProperty_->HasBorderColor());

    paintProperty_->ResetBackgroundColor();
    paintProperty_->ResetColor();
    paintProperty_->ResetBorderColor();
    pattern_->OnPress(downInfo);
    pattern_->OnPress(upInfo);
    EXPECT_FALSE(paintProperty_->HasBackgroundColor());
    EXPECT_FALSE(paintProperty_->HasColor());
    EXPECT_FALSE(paintProperty_->HasBorderColor());
}

/**
 * @tc.name: ProgressPatternThemeScopeColorBattery
 * @tc.desc: Test pattern OnThemeScopeUpdate and gradient color update under api target version 26
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressPatternThemeScopeColorBattery, TestSize.Level1)
{
    int32_t backupVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    AceApplicationInfo::GetInstance().SetApiTargetVersion(26);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto backupPipelineVersion = pipeline->apiTargetVersion_;
    pipeline->apiTargetVersion_ = 26;
    OHOS::Ace::g_isConfigChangePerform = true;
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ASSERT_NE(paintProperty_, nullptr);
    frameNode_->apiVersion_ = 26;

    paintProperty_->UpdateBackgroundColor(BG_COLOR);
    paintProperty_->UpdateColor(FRONT_COLOR);
    auto retLinear = pattern_->OnThemeScopeUpdate(TOKEN_THEME_ID);
    EXPECT_TRUE(retLinear);

    pattern_->isUserInitiatedColor_ = true;
    pattern_->isUserInitiatedBgColor_ = true;
    paintProperty_->UpdateBorderColorSetByUser(true);
    paintProperty_->UpdateProgressType(ProgressType::RING);
    auto retRing = pattern_->OnThemeScopeUpdate(TOKEN_THEME_ID);
    EXPECT_FALSE(retRing);

    pattern_->isUserInitiatedColor_ = false;
    paintProperty_->UpdateProgressType(ProgressType::MOON);
    auto retMoon = pattern_->OnThemeScopeUpdate(TOKEN_THEME_ID);
    EXPECT_TRUE(retMoon);

    pattern_->isUserInitiatedBgColor_ = true;
    paintProperty_->UpdateProgressType(ProgressType::CAPSULE);
    paintProperty_->ResetBorderColorSetByUser();
    paintProperty_->ResetColor();
    paintProperty_->ResetBackgroundColor();
    auto retCapsule = pattern_->OnThemeScopeUpdate(TOKEN_THEME_ID);
    EXPECT_TRUE(retCapsule);

    paintProperty_->UpdateProgressType(ProgressType::RING);
    pattern_->OnColorConfigurationUpdate();
    paintProperty_->UpdateProgressType(ProgressType::SCALE);
    pattern_->OnColorConfigurationUpdate();
    EXPECT_TRUE(paintProperty_->HasBackgroundColor());

    AceApplicationInfo::GetInstance().SetApiTargetVersion(backupVersion);
    pipeline->apiTargetVersion_ = backupPipelineVersion;
    frameNode_->apiVersion_ = 0;
    OHOS::Ace::g_isConfigChangePerform = false;
}


/**
 * @tc.name: ProgressPatternGradientSideColorBattery
 * @tc.desc: Test pattern gradient side color update under container api target version 26
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressPatternGradientSideColorBattery, TestSize.Level1)
{
    auto container = Container::Current();
    ASSERT_NE(container, nullptr);
    int32_t backupVersion = container->apiTargetVersion_;
    container->apiTargetVersion_ = 26;
    OHOS::Ace::g_isConfigChangePerform = true;
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ASSERT_NE(paintProperty_, nullptr);

    paintProperty_->UpdateProgressType(ProgressType::RING);
    pattern_->OnColorConfigurationUpdate();
    paintProperty_->UpdateProgressType(ProgressType::SCALE);
    pattern_->OnColorConfigurationUpdate();
    EXPECT_TRUE(paintProperty_->HasBackgroundColor());

    container->apiTargetVersion_ = backupVersion;
    OHOS::Ace::g_isConfigChangePerform = false;
}


/**
 * @tc.name: ProgressLayoutCapsulePaddingBattery
 * @tc.desc: Test layout GetChildHeight capsule child padding states via MeasureContent
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressLayoutCapsulePaddingBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), 0.0, VALUE_OF_PROGRESS,
        0.0, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    ASSERT_EQ(frameNode_->GetChildren().size(), 1UL);
    auto wrapper = frameNode_->CreateLayoutWrapper();
    ASSERT_NE(wrapper, nullptr);
    RefPtr<ProgressLayoutAlgorithm> layoutAlgorithm = AceType::MakeRefPtr<ProgressLayoutAlgorithm>();
    LayoutConstraintF constraint;
    constraint.maxSize = SizeF(500.0f, 500.0f);
    constraint.minSize = SizeF(0.0f, 0.0f);
    constraint.percentReference = SizeF(500.0f, 500.0f);

    auto sizeNoPadding = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    ASSERT_TRUE(sizeNoPadding.has_value());
    EXPECT_GT(sizeNoPadding.value().Height(), 0.0f);

    PaddingProperty padding;
    padding.top = CalcLength(10.0_vp);
    layoutProperty_->UpdatePadding(padding);
    auto sizeWithPadding = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    ASSERT_TRUE(sizeWithPadding.has_value());
    EXPECT_GT(sizeWithPadding.value().Height(), 0.0f);
    PaddingProperty emptyPadding;
    layoutProperty_->UpdatePadding(emptyPadding);
}


/**
 * @tc.name: ProgressPatternToJsonFontFamilyBattery
 * @tc.desc: Test pattern ToJsonValue with empty font family and builder func reset
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressPatternToJsonFontFamilyBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), 0.0, VALUE_OF_PROGRESS,
        0.0, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    ASSERT_EQ(frameNode_->GetChildren().size(), 1UL);
    paintProperty_->UpdateProgressType(ProgressType::CAPSULE);

    std::vector<std::string> emptyFamily;
    paintProperty_->UpdateFontFamily(emptyFamily);
    auto json = std::make_unique<JsonValue>();
    ASSERT_NE(json, nullptr);
    pattern_->ToJsonValue(json, filter);

    std::vector<std::string> family = FONT_FAMILY;
    paintProperty_->UpdateFontFamily(family);
    pattern_->ToJsonValue(json, filter);

    ProgressModelNG modelNg;
    modelNg.SetBuilderFunc(AceType::RawPtr(frameNode_), nullptr);
}


/**
 * @tc.name: ProgressPatternThemeScopeGranularBattery
 * @tc.desc: Test pattern OnThemeScopeUpdate with zero scope id scale capsule and full color states
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressPatternThemeScopeGranularBattery, TestSize.Level1)
{
    int32_t backupVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    AceApplicationInfo::GetInstance().SetApiTargetVersion(26);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto backupPipelineVersion = pipeline->apiTargetVersion_;
    pipeline->apiTargetVersion_ = 26;
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ASSERT_NE(paintProperty_, nullptr);
    frameNode_->apiVersion_ = 26;

    auto retZero = pattern_->OnThemeScopeUpdate(0);
    EXPECT_TRUE(retZero);

    paintProperty_->UpdateBackgroundColor(BG_COLOR);
    paintProperty_->UpdateColor(FRONT_COLOR);
    paintProperty_->UpdateProgressType(ProgressType::SCALE);
    pattern_->isUserInitiatedColor_ = true;
    auto retScale = pattern_->OnThemeScopeUpdate(TOKEN_THEME_ID);
    EXPECT_TRUE(retScale);

    paintProperty_->UpdateProgressType(ProgressType::CAPSULE);
    paintProperty_->UpdateBorderColor(BORDER_COLOR);
    auto retCapsuleFull = pattern_->OnThemeScopeUpdate(TOKEN_THEME_ID);
    EXPECT_TRUE(retCapsuleFull);

    pattern_->isUserInitiatedColor_ = false;
    pattern_->isUserInitiatedBgColor_ = true;
    paintProperty_->ResetColor();
    paintProperty_->ResetBackgroundColor();
    auto retCapsuleReset = pattern_->OnThemeScopeUpdate(TOKEN_THEME_ID);
    EXPECT_TRUE(retCapsuleReset);

    paintProperty_->UpdateProgressType(ProgressType::MOON);
    pattern_->isUserInitiatedBgColor_ = false;
    auto retMoonUser = pattern_->OnThemeScopeUpdate(TOKEN_THEME_ID);
    EXPECT_TRUE(retMoonUser);

    AceApplicationInfo::GetInstance().SetApiTargetVersion(backupVersion);
    pipeline->apiTargetVersion_ = backupPipelineVersion;
    frameNode_->apiVersion_ = 0;
}


/**
 * @tc.name: ProgressLayoutConstraintMatrixBattery
 * @tc.desc: Test layout MeasureContent with self ideal size matrix for ring moon linear types
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressLayoutConstraintMatrixBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    auto wrapper = frameNode_->CreateLayoutWrapper();
    ASSERT_NE(wrapper, nullptr);
    RefPtr<ProgressLayoutAlgorithm> layoutAlgorithm = AceType::MakeRefPtr<ProgressLayoutAlgorithm>();

    LayoutConstraintF constraint;
    constraint.maxSize = SizeF(500.0f, 500.0f);
    constraint.minSize = SizeF(0.0f, 0.0f);
    constraint.percentReference = SizeF(500.0f, 500.0f);

    constraint.selfIdealSize.SetWidth(200.0f);
    constraint.selfIdealSize.SetHeight(100.0f);
    auto sizeLinearWide = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    ASSERT_TRUE(sizeLinearWide.has_value());

    constraint.selfIdealSize.SetWidth(100.0f);
    constraint.selfIdealSize.SetHeight(200.0f);
    auto sizeLinearTall = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    ASSERT_TRUE(sizeLinearTall.has_value());

    paintProperty_->UpdateProgressType(ProgressType::RING);
    constraint.selfIdealSize = OptionalSizeF();
    constraint.selfIdealSize.SetHeight(100.0f);
    auto sizeRingHeightOnly = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    ASSERT_TRUE(sizeRingHeightOnly.has_value());

    constraint.selfIdealSize.SetWidth(200.0f);
    auto sizeRingBoth = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    ASSERT_TRUE(sizeRingBoth.has_value());

    paintProperty_->UpdateProgressType(ProgressType::MOON);
    constraint.selfIdealSize = OptionalSizeF();
    constraint.selfIdealSize.SetWidth(200.0f);
    auto sizeMoonWidthOnly = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    ASSERT_TRUE(sizeMoonWidthOnly.has_value());
}


/**
 * @tc.name: ProgressLayoutContentModifierMeasureBattery
 * @tc.desc: Test layout MeasureContent content modifier path under container api target versions
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressLayoutContentModifierMeasureBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    auto wrapper = frameNode_->CreateLayoutWrapper();
    ASSERT_NE(wrapper, nullptr);
    RefPtr<ProgressLayoutAlgorithm> layoutAlgorithm = AceType::MakeRefPtr<ProgressLayoutAlgorithm>();
    LayoutConstraintF constraint;
    constraint.maxSize = SizeF(500.0f, 500.0f);
    constraint.minSize = SizeF(0.0f, 0.0f);
    constraint.percentReference = SizeF(500.0f, 500.0f);
    auto container = Container::Current();
    ASSERT_NE(container, nullptr);
    int32_t backupVersion = container->apiTargetVersion_;

    pattern_->contentModifierNode_ = frameNode_;
    auto sizeDefault = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    EXPECT_FALSE(sizeDefault.has_value());

    container->apiTargetVersion_ = 26;
    auto sizeTarget = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    EXPECT_FALSE(sizeTarget.has_value());
    container->apiTargetVersion_ = backupVersion;
    pattern_->contentModifierNode_ = nullptr;
}

/**
 * @tc.name: ProgressPatternBuilderAndPolicyBattery
 * @tc.desc: Test pattern builder func callbacks and layout policy measure paths
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressPatternBuilderAndPolicyBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ASSERT_NE(pattern_, nullptr);
    ProgressModelNG modelNg;
    ProgressMakeCallback nullCallback = [](const ProgressConfiguration& config) -> RefPtr<FrameNode> {
        return nullptr;
    };
    modelNg.SetBuilderFunc(AceType::RawPtr(frameNode_), std::move(nullCallback));
    ProgressMakeCallback hostCallback = [this](const ProgressConfiguration& config) -> RefPtr<FrameNode> {
        return frameNode_;
    };
    modelNg.SetBuilderFunc(AceType::RawPtr(frameNode_), std::move(hostCallback));
    modelNg.SetBuilderFunc(AceType::RawPtr(frameNode_), nullptr);

    auto wrapper = frameNode_->CreateLayoutWrapper();
    ASSERT_NE(wrapper, nullptr);
    RefPtr<ProgressLayoutAlgorithm> layoutAlgorithm = AceType::MakeRefPtr<ProgressLayoutAlgorithm>();
    LayoutConstraintF constraint;
    constraint.maxSize = SizeF(500.0f, 500.0f);
    constraint.minSize = SizeF(0.0f, 0.0f);
    constraint.percentReference = SizeF(500.0f, 500.0f);

    layoutProperty_->UpdateLayoutPolicyProperty(LayoutCalPolicy::MATCH_PARENT, true);
    layoutProperty_->UpdateLayoutPolicyProperty(LayoutCalPolicy::WRAP_CONTENT, false);
    auto sizeMatchWidth = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    ASSERT_TRUE(sizeMatchWidth.has_value());

    layoutProperty_->UpdateLayoutPolicyProperty(LayoutCalPolicy::WRAP_CONTENT, true);
    layoutProperty_->UpdateLayoutPolicyProperty(LayoutCalPolicy::MATCH_PARENT, false);
    auto sizeMatchHeight = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    ASSERT_TRUE(sizeMatchHeight.has_value());
}


/**
 * @tc.name: ProgressPatternToJsonFastFilterBattery
 * @tc.desc: Test pattern ToJsonValue with id and depth configured inspector filters
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressPatternToJsonFastFilterBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), 0.0, VALUE_OF_PROGRESS,
        0.0, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    ASSERT_EQ(frameNode_->GetChildren().size(), 1UL);
    paintProperty_->UpdateProgressType(ProgressType::CAPSULE);
    auto json = std::make_unique<JsonValue>();
    ASSERT_NE(json, nullptr);

    InspectorFilter idFilter;
    std::string filterIdStr = "progressNode";
    idFilter.SetFilterID(filterIdStr);
    pattern_->ToJsonValue(json, idFilter);

    InspectorFilter depthFilter;
    depthFilter.SetFilterDepth(2);
    pattern_->ToJsonValue(json, depthFilter);

    InspectorFilter attrFilter;
    attrFilter.AddFilterAttr("capsuleStyle");
    pattern_->ToJsonValue(json, attrFilter);
}

/**
 * @tc.name: ProgressLayoutFontScaleBattery
 * @tc.desc: Test layout GetChildHeight font scale padding path with scaled font
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressLayoutFontScaleBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), 0.0, VALUE_OF_PROGRESS,
        0.0, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    ASSERT_EQ(frameNode_->GetChildren().size(), 1UL);
    auto mockPipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(mockPipeline, nullptr);
    ON_CALL(*mockPipeline, GetFontScale()).WillByDefault(Return(3.0f));

    auto wrapper = frameNode_->CreateLayoutWrapper();
    ASSERT_NE(wrapper, nullptr);
    RefPtr<ProgressLayoutAlgorithm> layoutAlgorithm = AceType::MakeRefPtr<ProgressLayoutAlgorithm>();
    LayoutConstraintF constraint;
    constraint.maxSize = SizeF(500.0f, 500.0f);
    constraint.minSize = SizeF(0.0f, 0.0f);
    constraint.percentReference = SizeF(500.0f, 500.0f);
    auto sizeNoPadding = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    ASSERT_TRUE(sizeNoPadding.has_value());
    EXPECT_GT(sizeNoPadding.value().Height(), 0.0f);

    PaddingProperty padding;
    padding.top = CalcLength(10.0_vp);
    layoutProperty_->UpdatePadding(padding);
    auto sizeWithPadding = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    ASSERT_TRUE(sizeWithPadding.has_value());
    EXPECT_GT(sizeWithPadding.value().Height(), 0.0f);
}


/**
 * @tc.name: ProgressPatternToJsonFixedFilterBattery
 * @tc.desc: Test pattern ToJsonValue with filterFixed configured fast inspector filter
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressPatternToJsonFixedFilterBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), 0.0, VALUE_OF_PROGRESS,
        0.0, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    ASSERT_EQ(frameNode_->GetChildren().size(), 1UL);
    paintProperty_->UpdateProgressType(ProgressType::CAPSULE);
    auto json = std::make_unique<JsonValue>();
    ASSERT_NE(json, nullptr);

    InspectorFilter fastFilter;
    fastFilter.filterFixed = 1;
    pattern_->ToJsonValue(json, fastFilter);

    InspectorFilter idOnlyFilter;
    idOnlyFilter.filterFixed = 1;
    std::string filterIdStr = "progressNode";
    idOnlyFilter.SetFilterID(filterIdStr);
    pattern_->ToJsonValue(json, idOnlyFilter);

    paintProperty_->UpdateProgressType(ProgressType::RING);
    pattern_->ToJsonValue(json, fastFilter);
    paintProperty_->UpdateProgressType(ProgressType::LINEAR);
    pattern_->ToJsonValue(json, fastFilter);
}

/**
 * @tc.name: ProgressLayoutFontScalePaddingBattery
 * @tc.desc: Test layout GetChildHeight font scale padding with pipeline fontScale member set
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressLayoutFontScalePaddingBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), 0.0, VALUE_OF_PROGRESS,
        0.0, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    ASSERT_EQ(frameNode_->GetChildren().size(), 1UL);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->fontScale_ = 3.0f;

    auto wrapper = frameNode_->CreateLayoutWrapper();
    ASSERT_NE(wrapper, nullptr);
    RefPtr<ProgressLayoutAlgorithm> layoutAlgorithm = AceType::MakeRefPtr<ProgressLayoutAlgorithm>();
    LayoutConstraintF constraint;
    constraint.maxSize = SizeF(500.0f, 500.0f);
    constraint.minSize = SizeF(0.0f, 0.0f);
    constraint.percentReference = SizeF(500.0f, 500.0f);
    auto sizeNoPadding = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    ASSERT_TRUE(sizeNoPadding.has_value());
    EXPECT_GT(sizeNoPadding.value().Height(), 0.0f);

    PaddingProperty padding;
    padding.top = CalcLength(10.0_vp);
    layoutProperty_->UpdatePadding(padding);
    auto sizeWithPadding = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    ASSERT_TRUE(sizeWithPadding.has_value());
    EXPECT_GT(sizeWithPadding.value().Height(), 0.0f);
    pipeline->fontScale_ = 1.0f;
}


/**
 * @tc.name: ProgressPatternFocusShadowBattery
 * @tc.desc: Test pattern focus shadow style with injected shadow theme and scale preset
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressPatternFocusShadowBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), 0.0, VALUE_OF_PROGRESS,
        0.0, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    ASSERT_EQ(frameNode_->GetChildren().size(), 1UL);
    pattern_->progressModifier_ = CreateProgressModifier();
    ASSERT_NE(pattern_->progressModifier_, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto mockManager = AceType::DynamicCast<MockThemeManager>(pipeline->GetThemeManager());
    ASSERT_NE(mockManager, nullptr);
    auto shadowTheme = AceType::MakeRefPtr<ShadowTheme>();
    ASSERT_NE(shadowTheme, nullptr);
    EXPECT_CALL(*mockManager, GetTheme(ShadowTheme::TypeId())).WillRepeatedly(Return(shadowTheme));

    frameNode_->GetRenderContext()->SetScale(1.0f, 1.0f);
    pattern_->focusShadowStyle_ = ShadowStyle::OuterDefaultMD;
    pattern_->SetFocusStyle();
    EXPECT_TRUE(pattern_->isFocusShadowSet_);

    pattern_->HandleBlurEvent();
    EXPECT_FALSE(pattern_->isFocusShadowSet_);

    pattern_->focusShadowStyle_ = ShadowStyle::None;
    pattern_->SetFocusStyle();
    EXPECT_FALSE(pattern_->isFocusShadowSet_);
    pattern_->HandleBlurEvent();

    pattern_->AddIsFocusActiveUpdateEvent();
    pattern_->AddIsFocusActiveUpdateEvent();
    pattern_->HandleBlurEvent();
}

/**
 * @tc.name: ProgressLayoutCapsuleTypeAlgorithmBattery
 * @tc.desc: Test layout GetChildHeight with algorithm capsule type and scaled font member
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressLayoutCapsuleTypeAlgorithmBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), 0.0, VALUE_OF_PROGRESS,
        0.0, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    ASSERT_EQ(frameNode_->GetChildren().size(), 1UL);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto currentPipeline16 = PipelineContext::GetCurrentContext();
    if (currentPipeline16) {
        currentPipeline16->fontScale_ = 100.0f;
    }
    pipeline->fontScale_ = 100.0f;

    auto wrapper = frameNode_->CreateLayoutWrapper();
    ASSERT_NE(wrapper, nullptr);
    RefPtr<ProgressLayoutAlgorithm> layoutAlgorithm = AceType::MakeRefPtr<ProgressLayoutAlgorithm>();
    layoutAlgorithm->type_ = ProgressType::CAPSULE;
    LayoutConstraintF constraint;
    constraint.maxSize = SizeF(500.0f, 500.0f);
    constraint.minSize = SizeF(0.0f, 0.0f);
    constraint.percentReference = SizeF(500.0f, 500.0f);
    auto sizeNoPadding = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    ASSERT_TRUE(sizeNoPadding.has_value());
    EXPECT_GT(sizeNoPadding.value().Height(), 0.0f);

    PaddingProperty padding;
    padding.top = CalcLength(10.0_vp);
    layoutProperty_->UpdatePadding(padding);
    auto sizeWithPadding = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    ASSERT_TRUE(sizeWithPadding.has_value());
    EXPECT_GT(sizeWithPadding.value().Height(), 0.0f);
    pipeline->fontScale_ = 1.0f;
}

/**
 * @tc.name: ProgressPatternThemeScopeGradientBattery
 * @tc.desc: Test pattern OnThemeScopeUpdate gradient side colors under container version 26
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressPatternThemeScopeGradientBattery, TestSize.Level1)
{
    int32_t backupVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    AceApplicationInfo::GetInstance().SetApiTargetVersion(26);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto backupPipelineVersion = pipeline->apiTargetVersion_;
    pipeline->apiTargetVersion_ = 26;
    auto container = Container::Current();
    ASSERT_NE(container, nullptr);
    auto backupContainerVersion = container->apiTargetVersion_;
    container->apiTargetVersion_ = 26;
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ASSERT_NE(paintProperty_, nullptr);
    frameNode_->apiVersion_ = 26;
    pattern_->isUserInitiatedColor_ = false;

    paintProperty_->UpdateProgressType(ProgressType::RING);
    auto retRing = pattern_->OnThemeScopeUpdate(TOKEN_THEME_ID);
    EXPECT_TRUE(retRing);

    paintProperty_->UpdateProgressType(ProgressType::SCALE);
    auto retScale = pattern_->OnThemeScopeUpdate(TOKEN_THEME_ID);
    EXPECT_TRUE(retScale);

    paintProperty_->UpdateProgressType(ProgressType::MOON);
    auto retMoon = pattern_->OnThemeScopeUpdate(TOKEN_THEME_ID);
    EXPECT_TRUE(retMoon);

    paintProperty_->UpdateProgressType(ProgressType::CAPSULE);
    auto retCapsule = pattern_->OnThemeScopeUpdate(TOKEN_THEME_ID);
    EXPECT_TRUE(retCapsule);

    AceApplicationInfo::GetInstance().SetApiTargetVersion(backupVersion);
    pipeline->apiTargetVersion_ = backupPipelineVersion;
    container->apiTargetVersion_ = backupContainerVersion;
    frameNode_->apiVersion_ = 0;
}

/**
 * @tc.name: ProgressPatternVisibleAreaLinearScanBattery
 * @tc.desc: Test pattern RegisterVisibleAreaChange with linear scan effect enabled
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressPatternVisibleAreaLinearScanBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ASSERT_NE(paintProperty_, nullptr);
    paintProperty_->UpdateEnableSmoothEffect(false);
    paintProperty_->UpdateEnableLinearScanEffect(true);
    pattern_->hasVisibleChangeRegistered_ = false;
    pattern_->RegisterVisibleAreaChange();
    EXPECT_TRUE(pattern_->hasVisibleChangeRegistered_);
}


/**
 * @tc.name: ProgressPatternBuilderFireBattery
 * @tc.desc: Test pattern FireBuilder and BuildContentModifierNode with makeFunc and content node states
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressPatternBuilderFireBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ASSERT_NE(pattern_, nullptr);

    pattern_->contentModifierNode_ = frameNode_;
    pattern_->FireBuilder();
    EXPECT_EQ(pattern_->contentModifierNode_, nullptr);

    pattern_->contentModifierNode_ = frameNode_;
    ProgressMakeCallback hostCallback = [this](const ProgressConfiguration& config) -> RefPtr<FrameNode> {
        return frameNode_;
    };
    pattern_->makeFunc_ = hostCallback;
    pattern_->FireBuilder();
    EXPECT_NE(pattern_->contentModifierNode_, nullptr);

    pattern_->contentModifierNode_ = frameNode_;
    ProgressMakeCallback nullCallback = [](const ProgressConfiguration& config) -> RefPtr<FrameNode> {
        return nullptr;
    };
    pattern_->makeFunc_ = nullCallback;
    pattern_->FireBuilder();
    EXPECT_EQ(pattern_->contentModifierNode_, nullptr);
}

/**
 * @tc.name: ProgressPatternUpdateColorLoadBattery
 * @tc.desc: Test pattern UpdateColor UpdateGradientColor and color mode change load states
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressPatternUpdateColorLoadBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ASSERT_NE(paintProperty_, nullptr);

    pattern_->UpdateColor(FRONT_COLOR, true);
    EXPECT_TRUE(paintProperty_->HasColor());
    pattern_->UpdateColor(FRONT_COLOR, false);

    NG::Gradient gradient;
    pattern_->UpdateGradientColor(gradient, true);
    EXPECT_TRUE(paintProperty_->HasGradientColor());
    pattern_->UpdateGradientColor(gradient, false);

    pattern_->OnColorModeChange(static_cast<uint32_t>(ColorMode::DARK));

    OHOS::Ace::g_isConfigChangePerform = true;
    paintProperty_->UpdateBackgroundColorSetByUser(true);
    pattern_->OnColorConfigurationUpdate();
    OHOS::Ace::g_isConfigChangePerform = false;
}

/**
 * @tc.name: ProgressPatternFocusShadowScaleBattery
 * @tc.desc: Test pattern focus shadow with preset transform scale and back shadow present
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressPatternFocusShadowScaleBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), 0.0, VALUE_OF_PROGRESS,
        0.0, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    ASSERT_EQ(frameNode_->GetChildren().size(), 1UL);
    pattern_->progressModifier_ = CreateProgressModifier();
    ASSERT_NE(pattern_->progressModifier_, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto mockManager = AceType::DynamicCast<MockThemeManager>(pipeline->GetThemeManager());
    ASSERT_NE(mockManager, nullptr);
    auto shadowTheme = AceType::MakeRefPtr<ShadowTheme>();
    ASSERT_NE(shadowTheme, nullptr);
    EXPECT_CALL(*mockManager, GetTheme(ShadowTheme::TypeId())).WillRepeatedly(Return(shadowTheme));

    pattern_->focusShadowStyle_ = ShadowStyle::OuterDefaultMD;
    pattern_->SetFocusStyle();
    EXPECT_TRUE(pattern_->isFocusShadowSet_);

    frameNode_->GetRenderContext()->SetScale(2.0f, 2.0f);
    pattern_->SetFocusStyle();
    EXPECT_TRUE(pattern_->isFocusShadowSet_);

    pattern_->HandleBlurEvent();
    EXPECT_FALSE(pattern_->isFocusShadowSet_);
    pattern_->HandleBlurEvent();
}


/**
 * @tc.name: ProgressLayoutEnvFontScaleBattery
 * @tc.desc: Test layout GetChildHeight padding arms with forced env font scale cache
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressLayoutEnvFontScaleBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), 0.0, VALUE_OF_PROGRESS,
        0.0, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    ASSERT_EQ(frameNode_->GetChildren().size(), 1UL);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto currentPipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(currentPipeline, nullptr);
    currentPipeline->fontScale_ = 100.0f;
    pipeline->fontScale_ = 100.0f;
    layoutProperty_->envReaderCache_.fontScale = { 100.0f, false };

    auto wrapper = frameNode_->CreateLayoutWrapper();
    ASSERT_NE(wrapper, nullptr);
    RefPtr<ProgressLayoutAlgorithm> layoutAlgorithm = AceType::MakeRefPtr<ProgressLayoutAlgorithm>();
    layoutAlgorithm->type_ = ProgressType::CAPSULE;
    LayoutConstraintF constraint;
    constraint.maxSize = SizeF(500.0f, 500.0f);
    constraint.minSize = SizeF(0.0f, 0.0f);
    constraint.percentReference = SizeF(500.0f, 500.0f);

    auto sizeNoPadding = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    ASSERT_TRUE(sizeNoPadding.has_value());
    EXPECT_GT(sizeNoPadding.value().Height(), 0.0f);

    PaddingProperty topPadding;
    topPadding.top = CalcLength(10.0_vp);
    layoutProperty_->UpdatePadding(topPadding);
    auto sizeTopPadding = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    ASSERT_TRUE(sizeTopPadding.has_value());

    PaddingProperty bottomPadding;
    bottomPadding.bottom = CalcLength(10.0_vp);
    layoutProperty_->UpdatePadding(bottomPadding);
    auto sizeBottomPadding = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    ASSERT_TRUE(sizeBottomPadding.has_value());

    PaddingProperty emptyPadding;
    layoutProperty_->UpdatePadding(emptyPadding);
    auto sizeEmptyPadding = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    ASSERT_TRUE(sizeEmptyPadding.has_value());
    pipeline->fontScale_ = 1.0f;
}




/**
 * @tc.name: ProgressPatternFinalStatesBattery
 * @tc.desc: Test pattern update color load with system color change and layout padding retry
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressPatternFinalStatesBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ASSERT_NE(paintProperty_, nullptr);
    auto currentPipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(currentPipeline, nullptr);
    currentPipeline->SetIsSystemColorChange(true);

    pattern_->UpdateColor(FRONT_COLOR, false);
    EXPECT_TRUE(paintProperty_->HasColor());
    pattern_->UpdateGradientColor(NG::Gradient(), false);
    EXPECT_TRUE(paintProperty_->HasGradientColor());
    currentPipeline->SetIsSystemColorChange(false);

    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), 0.0, VALUE_OF_PROGRESS,
        0.0, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    ASSERT_EQ(frameNode_->GetChildren().size(), 1UL);
    currentPipeline->fontScale_ = 100.0f;
    auto wrapper = frameNode_->CreateLayoutWrapper();
    ASSERT_NE(wrapper, nullptr);
    auto wrapperProperty = wrapper->GetLayoutProperty();
    ASSERT_NE(wrapperProperty, nullptr);
    PaddingProperty topPadding;
    topPadding.top = CalcLength(10.0_vp);
    wrapperProperty->UpdatePadding(topPadding);
    RefPtr<ProgressLayoutAlgorithm> layoutAlgorithm = AceType::MakeRefPtr<ProgressLayoutAlgorithm>();
    layoutAlgorithm->type_ = ProgressType::CAPSULE;
    LayoutConstraintF constraint;
    constraint.maxSize = SizeF(500.0f, 500.0f);
    constraint.minSize = SizeF(0.0f, 0.0f);
    constraint.percentReference = SizeF(500.0f, 500.0f);
    auto sizeTop = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    ASSERT_TRUE(sizeTop.has_value());
    EXPECT_GT(sizeTop.value().Height(), 0.0f);

    PaddingProperty bottomPadding;
    bottomPadding.bottom = CalcLength(10.0_vp);
    wrapperProperty->UpdatePadding(bottomPadding);
    auto sizeBottom = layoutAlgorithm->MeasureContent(constraint, wrapper.GetRawPtr());
    ASSERT_TRUE(sizeBottom.has_value());
    EXPECT_GT(sizeBottom.value().Height(), 0.0f);
}


/**
 * @tc.name: ProgressPatternRerenderableBattery
 * @tc.desc: Test pattern color updates with rerenderable node and system color change
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressPatternRerenderableBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ASSERT_NE(paintProperty_, nullptr);
    auto currentPipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(currentPipeline, nullptr);
    currentPipeline->SetIsSystemColorChange(true);
    frameNode_->SetRerenderable(true);

    pattern_->UpdateColor(FRONT_COLOR, false);
    EXPECT_TRUE(paintProperty_->HasColor());
    pattern_->UpdateGradientColor(NG::Gradient(), false);
    EXPECT_TRUE(paintProperty_->HasGradientColor());
    pattern_->OnColorModeChange(static_cast<uint32_t>(ColorMode::DARK));

    currentPipeline->SetIsSystemColorChange(false);
    frameNode_->SetRerenderable(false);
    pattern_->UpdateColor(BG_COLOR, true);
    EXPECT_TRUE(paintProperty_->HasColor());
    pattern_->UpdateGradientColor(NG::Gradient(), true);
    pattern_->OnColorModeChange(static_cast<uint32_t>(ColorMode::LIGHT));
    frameNode_->SetRerenderable(true);
}

} // namespace OHOS::Ace::NG
