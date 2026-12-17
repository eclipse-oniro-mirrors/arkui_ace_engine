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

#include <cstdint>
#include <string>

#include "gtest/gtest.h"
#define private public
#define protected public

#include "base/memory/ace_type.h"
#include "core/components/checkable/checkable_theme.h"
#include "core/components/theme/icon_theme.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/radio/radio_model_ng.h"
#include "core/components_ng/pattern/radio/radio_pattern.h"
#include "core/components_ng/pattern/radio/radio_modifier.h"
#include "core/components_ng/pattern/radio/radio_model_ng.h"
#include "core/components_ng/pattern/radio/radio_paint_property.h"
#include "core/components_ng/pattern/radio/radio_layout_algorithm.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/image/image_source_info.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "core/components_ng/manager/focus/focus_manager.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const Dimension COV_HPAD(10.0_vp);
const Dimension COV_VPAD(10.0_vp);
const Dimension COV_W(28.0_vp);
const Dimension COV_H(28.0_vp);
constexpr int32_t COV_INDICATOR = 0;
const std::string COV_VALUE = "radio_val";
const std::string COV_GROUP = "radio_group";
constexpr int32_t COV_API_TARGET_VERSION = 12;
} // namespace

class RadioPatternCovTest : public testing::Test {
public:
    static void SetUpTestCase()
    {
        MockPipelineContext::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            if (type == IconTheme::TypeId()) {
                return AceType::MakeRefPtr<IconTheme>();
            }
            auto radioTheme = AceType::MakeRefPtr<RadioTheme>();
            radioTheme->hotZoneHorizontalPadding_ = COV_HPAD;
            radioTheme->hotZoneVerticalPadding_ = COV_VPAD;
            radioTheme->defaultWidth_ = COV_W;
            radioTheme->defaultHeight_ = COV_H;
            return radioTheme;
        });
        EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly([](ThemeType type, int32_t) -> RefPtr<Theme> {
            if (type == IconTheme::TypeId()) {
                return AceType::MakeRefPtr<IconTheme>();
            }
            auto radioTheme = AceType::MakeRefPtr<RadioTheme>();
            radioTheme->hotZoneHorizontalPadding_ = COV_HPAD;
            radioTheme->hotZoneVerticalPadding_ = COV_VPAD;
            radioTheme->defaultWidth_ = COV_W;
            radioTheme->defaultHeight_ = COV_H;
            return radioTheme;
        });
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
        MockContainer::SetUp();
    }
    static void TearDownTestCase()
    {
        MockPipelineContext::GetCurrent()->themeManager_ = nullptr;
        MockPipelineContext::TearDown();
        MockContainer::TearDown();
    }
};

/**
 * @tc.name: RadioPatternDumpInfo001
 * @tc.desc: Cover DumpInfo Has* TRUE branches (L1050-1065) + UpdateRadioComponentColor switch (L1079).
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioPatternDumpInfo001, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    radioModelNG.SetChecked(true);
    radioModelNG.SetRadioIndicator(COV_INDICATOR);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto radioPattern = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(radioPattern, nullptr);

    // UpdateRadioComponentColor walks the switch (L1079) for each color type and sets the
    // corresponding paint property, so DumpInfo's Has* TRUE branches are then taken.
    radioPattern->UpdateRadioComponentColor(Color::RED, RadioColorType::CHECKED_BACKGROUND_COLOR);
    radioPattern->UpdateRadioComponentColor(Color::BLUE, RadioColorType::UNCHECKED_BORDER_COLOR);
    radioPattern->UpdateRadioComponentColor(Color::GREEN, RadioColorType::INDICATOR_COLOR);

    radioPattern->DumpInfo();

    auto paintProp = frameNode->GetPaintProperty<RadioPaintProperty>();
    ASSERT_NE(paintProp, nullptr);
    EXPECT_TRUE(paintProp->HasRadioCheckedBackgroundColor());
    EXPECT_TRUE(paintProp->HasRadioUncheckedBorderColor());
    EXPECT_TRUE(paintProp->HasRadioIndicatorColor());
    EXPECT_TRUE(paintProp->HasRadioCheck());
}

/**
 * @tc.name: RadioLayoutMeasureWidthOnly001
 * @tc.desc: Cover GetChildContentSize L823 (Width has_value, Height not) via MeasureContent width-only.
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioLayoutMeasureWidthOnly001, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    LayoutWrapperNode layoutWrapper(frameNode, nullptr, nullptr);
    RadioLayoutAlgorithm algo;
    LayoutConstraintF lc;
    lc.selfIdealSize.SetWidth(200.0f);   // width only, no height -> L823 true, L827 false
    auto size = algo.MeasureContent(lc, &layoutWrapper);
    ASSERT_TRUE(size.has_value());
    EXPECT_GT(size->Width(), 0);
    EXPECT_GT(size->Height(), 0);
}

/**
 * @tc.name: RadioLayoutMeasureHeightOnly001
 * @tc.desc: Cover GetChildContentSize L827 (Height has_value, Width not) via MeasureContent height-only.
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioLayoutMeasureHeightOnly001, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    LayoutWrapperNode layoutWrapper(frameNode, nullptr, nullptr);
    RadioLayoutAlgorithm algo;
    LayoutConstraintF lc;
    lc.selfIdealSize.SetHeight(210.0f);  // height only -> L827 true
    auto size = algo.MeasureContent(lc, &layoutWrapper);
    ASSERT_TRUE(size.has_value());
    EXPECT_GT(size->Width(), 0);
    EXPECT_GT(size->Height(), 0);
}

/**
 * @tc.name: RadioMarkIsSelected001
 * @tc.desc: Cover MarkIsSelected L367 both directions (preCheck_==isSelected early return + != proceed).
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioMarkIsSelected001, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto radioPattern = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(radioPattern, nullptr);
    // preCheck_ == isSelected -> L367 true (early return).
    radioPattern->preCheck_ = true;
    radioPattern->MarkIsSelected(true);
    EXPECT_TRUE(radioPattern->preCheck_);
    // preCheck_ != isSelected -> L367 false (proceed, sets preCheck_).
    radioPattern->preCheck_ = false;
    radioPattern->MarkIsSelected(true);
    EXPECT_TRUE(radioPattern->preCheck_);
}

/**
 * @tc.name: RadioOnClick001
 * @tc.desc: Cover OnClick L510 true (!preCheck_ && !check) by preCheck_=false + no RadioCheck property.
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioOnClick001, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto radioPattern = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(radioPattern, nullptr);
    radioPattern->preCheck_ = false;   // !preCheck_ true; check defaults false (no RadioCheck) -> L510 true
    radioPattern->OnClick();
    auto paintProp = frameNode->GetPaintProperty<RadioPaintProperty>();
    ASSERT_NE(paintProp, nullptr);
    EXPECT_TRUE(paintProp->GetRadioCheckValue(false));  // OnClick sets check=true when L510 true
}

/**
 * @tc.name: RadioOnClick002
 * @tc.desc: Cover OnClick L510 false branch (!preCheck_ && !check is false) via preCheck_=true.
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioOnClick002, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto radioPattern = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(radioPattern, nullptr);
    radioPattern->preCheck_ = true;   // !preCheck_ false -> L510 condition false -> b0/1
    radioPattern->OnClick();
}

/**
 * @tc.name: RadioUpdateState001
 * @tc.desc: Cover UpdateState L638 (preCheck_ != check) via preCheck_=true, check=false.
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioUpdateState001, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto radioPattern = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(radioPattern, nullptr);
    radioPattern->preCheck_ = true;   // check defaults false -> preCheck_ != check -> L638 true
    radioPattern->UpdateState();
}

/**
 * @tc.name: RadioOnAttachToMainTree001
 * @tc.desc: Cover OnAttachToMainTree L80 both directions (isPendingGroupValueUpdate_ true/false).
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioOnAttachToMainTree001, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto radioPattern = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(radioPattern, nullptr);
    radioPattern->isPendingGroupValueUpdate_ = false;  // L80 true -> early return
    radioPattern->OnAttachToMainTree();
    radioPattern->isPendingGroupValueUpdate_ = true;   // L80 false -> proceed
    radioPattern->OnAttachToMainTree();
}

/**
 * @tc.name: RadioAddIsFocusActiveUpdateEvent001
 * @tc.desc: Cover AddIsFocusActiveUpdateEvent L266 (!isFocusActiveUpdateEvent_) both directions.
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioAddIsFocusActiveUpdateEvent001, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto radioPattern = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(radioPattern, nullptr);
    radioPattern->isFocusActiveUpdateEvent_ = nullptr;  // L266 true -> set the lambda
    radioPattern->AddIsFocusActiveUpdateEvent();
    // second call: isFocusActiveUpdateEvent_ now set -> L266 false
    radioPattern->AddIsFocusActiveUpdateEvent();
}

/**
 * @tc.name: RadioImageNodeCreate001
 * @tc.desc: Cover ImageNodeCreate L301/304 (preTypeIsBuilder_ both directions).
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioImageNodeCreate001, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto radioPattern = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(radioPattern, nullptr);
    // preTypeIsBuilder_ false, no child -> L301 false, L304 (!childNode true) -> create image node.
    radioPattern->preTypeIsBuilder_ = false;
    radioPattern->ImageNodeCreate();
    // preTypeIsBuilder_ true -> L301 true (RemoveChild), L304 (preTypeIsBuilder_ true) -> recreate.
    radioPattern->preTypeIsBuilder_ = true;
    radioPattern->ImageNodeCreate();
}

/**
 * @tc.name: RadioPatternDumpInfo002
 * @tc.desc: Cover DumpInfo Has* FALSE branches (L1050-1065) via minimal Create (no Checked/BgColor/etc).
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioPatternDumpInfo002, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);  // no SetChecked/UpdateRadioComponentColor
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto radioPattern = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(radioPattern, nullptr);
    // DumpInfo walks Has* checks; unset properties (no Checked/BgColor/BorderColor/IndicatorColor) take FALSE.
    radioPattern->DumpInfo();
    auto paintProp = frameNode->GetPaintProperty<RadioPaintProperty>();
    ASSERT_NE(paintProp, nullptr);
    EXPECT_FALSE(paintProp->HasRadioCheckedBackgroundColor());
    EXPECT_FALSE(paintProp->HasRadioUncheckedBorderColor());
}

/**
 * @tc.name: RadioLoadBuilder001
 * @tc.desc: Cover LoadBuilder L789 (builder_) + L783 (preTypeIsBuilder_) both directions.
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioLoadBuilder001, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto radioPattern = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(radioPattern, nullptr);
    radioPattern->builder_ = []() {};   // builder_ set -> L789 true
    // preTypeIsBuilder_ true -> L783 return.
    radioPattern->preTypeIsBuilder_ = true;
    radioPattern->LoadBuilder();
    // preTypeIsBuilder_ false -> L785 (childNode check).
    radioPattern->preTypeIsBuilder_ = false;
    radioPattern->LoadBuilder();
}

/**
 * @tc.name: RadioOnDirtyLayoutWrapperSwap001
 * @tc.desc: Cover OnDirtyLayoutWrapperSwap L945 (!isUserSetResponseRegion_) both directions.
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioOnDirtyLayoutWrapperSwap001, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto radioPattern = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(radioPattern, nullptr);
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    geometryNode->SetContentOffset(OffsetF(10.0f, 10.0f));
    geometryNode->SetContentSize(SizeF(100.0f, 100.0f));
    auto wrapper = AceType::MakeRefPtr<LayoutWrapperNode>(frameNode, geometryNode,
        frameNode->GetLayoutProperty<LayoutProperty>());
    DirtySwapConfig config;
    // isUserSetResponseRegion_ false -> L945 true (AddHotZoneRect).
    radioPattern->isUserSetResponseRegion_ = false;
    radioPattern->OnDirtyLayoutWrapperSwap(wrapper, config);
    // isUserSetResponseRegion_ true -> L945 false (skip).
    radioPattern->isUserSetResponseRegion_ = true;
    radioPattern->OnDirtyLayoutWrapperSwap(wrapper, config);
}

/**
 * @tc.name: RadioUseContentModifier001
 * @tc.desc: Cover UseContentModifier() TRUE branches in 6 methods (L423/453/478/519/536) via makeFunc_ set.
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioUseContentModifier001, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto radioPattern = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(radioPattern, nullptr);
    // Set customNode_ so UseContentModifier() returns true -> each method returns at the guard.
    radioPattern->customNode_ = frameNode;   // non-null -> UseContentModifier() true
    radioPattern->InitMouseEvent();      // L453 true
    radioPattern->HandleMouseEvent(true);  // L478 true
    radioPattern->OnTouchDown();         // L519 true
    radioPattern->OnTouchUp();           // L536 true
    radioPattern->InitTouchEvent();      // L423 true (no args)
}

/**
 * @tc.name: RadioOnModifyDone001
 * @tc.desc: Cover OnModifyDone L145/148 (HasRadioCheck / GetRadioCheckValue) both directions.
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioOnModifyDone001, TestSize.Level1)
{
    // Without RadioCheck property -> L145 (!HasRadioCheck) true.
    RadioModelNG r1;
    r1.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    auto fn1 = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(fn1, nullptr);
    fn1->GetPattern<RadioPattern>()->OnModifyDone();
    // With RadioCheck=true -> L145 false, L148 (!GetRadioCheckValue) false.
    RadioModelNG r2;
    r2.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    r2.SetChecked(true);
    auto fn2 = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(fn2, nullptr);
    fn2->GetPattern<RadioPattern>()->OnModifyDone();
}

/**
 * @tc.name: RadioOnAfterModifyDone001
 * @tc.desc: Cover OnAfterModifyDone L393 (inspectorId.empty()).
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioOnAfterModifyDone001, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    frameNode->GetPattern<RadioPattern>()->OnAfterModifyDone();  // L393 (inspectorId empty by default)
}

/**
 * @tc.name: RadioUpdateInternalResource001
 * @tc.desc: Cover UpdateInternalResource L773 (iconPath.empty()) both directions.
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioUpdateInternalResource001, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto radioPattern = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(radioPattern, nullptr);
    // With an invalid resource id -> iconPath empty -> L773 true.
    ImageSourceInfo srcInfo;  // default constructor -> empty src, NO_ID resource
    radioPattern->UpdateInternalResource(srcInfo);
}

/**
 * @tc.name: RadioOnClickUseContentModifier001
 * @tc.desc: Cover OnClick L496 (UseContentModifier true) via customNode_ set.
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioOnClickUseContentModifier001, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto radioPattern = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(radioPattern, nullptr);
    radioPattern->customNode_ = frameNode;   // UseContentModifier() true -> L496 true (return)
    radioPattern->OnClick();
}

/**
 * @tc.name: RadioPatternVersionDependent001
 * @tc.desc: Cover radio branches behind GreatOrEqualAPITargetVersion(VERSION_TWELVE)
 *           via SetApiTargetVersion(COV_API_TARGET_VERSION).
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioPatternVersionDependent001, TestSize.Level1)
{
    int32_t backupApiVersion = MockContainer::Current()->GetApiTargetVersion();
    MockContainer::Current()->SetApiTargetVersion(COV_API_TARGET_VERSION);
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    radioModelNG.SetChecked(true);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto radioPattern = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(radioPattern, nullptr);
    radioPattern->OnModifyDone();
    if (!radioPattern->radioModifier_) {
        radioPattern->radioModifier_ = AceType::MakeRefPtr<RadioModifier>(frameNode);
    }
    radioPattern->HandleEnabled();
    MockContainer::Current()->SetApiTargetVersion(backupApiVersion);
}
/**
 * @tc.name: RadioPatternVersionDependent002
 * @tc.desc: Cover radio branches behind GreatOrEqualAPITargetVersion FALSE via SetApiTargetVersion(0).
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioPatternVersionDependent002, TestSize.Level1)
{
    int32_t backupApiVersion = MockContainer::Current()->GetApiTargetVersion();
    MockContainer::Current()->SetApiTargetVersion(0);
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    radioModelNG.SetChecked(true);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto radioPattern = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(radioPattern, nullptr);
    radioPattern->OnModifyDone();
    if (!radioPattern->radioModifier_) {
        radioPattern->radioModifier_ = AceType::MakeRefPtr<RadioModifier>(frameNode);
    }
    radioPattern->HandleEnabled();
    MockContainer::Current()->SetApiTargetVersion(backupApiVersion);
}
/**
 * @tc.name: RadioPatternHandleFocusEvent001
 * @tc.desc: Cover HandleFocusEvent L252 (GetIsFocusActive true) via focusManager_->isFocusActive_=true.
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioPatternHandleFocusEvent001, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    radioModelNG.SetChecked(true);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto radioPattern = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(radioPattern, nullptr);
    radioPattern->OnModifyDone();
    if (!radioPattern->radioModifier_) {
        radioPattern->radioModifier_ = AceType::MakeRefPtr<RadioModifier>(frameNode);
    }
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto focusMgr = pipeline->GetOrCreateFocusManager();
    ASSERT_NE(focusMgr, nullptr);
    focusMgr->isFocusActive_ = true;
    radioPattern->HandleFocusEvent();
    focusMgr->isFocusActive_ = false;
}
/**
 * @tc.name: RadioPatternHandleBlurEvent001
 * @tc.desc: Cover HandleBlurEvent (needs radioModifier_ non-null).
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioPatternHandleBlurEvent001, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    radioModelNG.SetChecked(true);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto radioPattern = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(radioPattern, nullptr);
    radioPattern->OnModifyDone();
    if (!radioPattern->radioModifier_) {
        radioPattern->radioModifier_ = AceType::MakeRefPtr<RadioModifier>(frameNode);
    }
    radioPattern->HandleBlurEvent();
}

/**
 * @tc.name: RadioPatternOnThemeScopeUpdate001
 * @tc.desc: Cover OnThemeScopeUpdate L1170-1202 + OnColorConfigurationUpdate L1217 behind version guard.
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioPatternOnThemeScopeUpdate001, TestSize.Level1)
{
    int32_t backup = MockContainer::Current()->GetApiTargetVersion();
    MockContainer::Current()->SetApiTargetVersion(COV_API_TARGET_VERSION);
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    radioModelNG.SetChecked(true);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(p, nullptr);
    p->OnModifyDone();
    if (!p->radioModifier_) { p->radioModifier_ = AceType::MakeRefPtr<RadioModifier>(frameNode); }
    p->OnThemeScopeUpdate(0);
    p->OnColorConfigurationUpdate();
    MockContainer::Current()->SetApiTargetVersion(backup);
}

/**
 * @tc.name: RadioPatternSetRadioChecked001
 * @tc.desc: Cover SetRadioChecked L1030 (!enabled) + L1050 HasRadioIndicator + L1079 switch.
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioPatternSetRadioChecked001, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    radioModelNG.SetChecked(true);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(p, nullptr);
    p->OnModifyDone();
    if (!p->radioModifier_) { p->radioModifier_ = AceType::MakeRefPtr<RadioModifier>(frameNode); }
    p->SetRadioChecked(false);
    p->SetRadioChecked(true);
}

/**
 * @tc.name: RadioPatternFireBuilder002
 * @tc.desc: Cover FireBuilder L1107 (customNode_==node) via SetBuilderFunc returning same node.
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioPatternFireBuilder002, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(p, nullptr);
    // Set builder that returns the existing customNode_ -> L1107 true (return early)
    p->customNode_ = frameNode;
    p->SetBuilderFunc([](RadioConfiguration&) -> RefPtr<FrameNode> { return nullptr; });
    p->FireBuilder();
}

/**
 * @tc.name: RadioPatternHandleEnabled002
 * @tc.desc: Cover HandleEnabled L1009-1013 with version=12 + radioModifier_ + !enabled_.
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioPatternHandleEnabled002, TestSize.Level1)
{
    int32_t backup = MockContainer::Current()->GetApiTargetVersion();
    MockContainer::Current()->SetApiTargetVersion(COV_API_TARGET_VERSION);
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(p, nullptr);
    p->OnModifyDone();
    if (!p->radioModifier_) { p->radioModifier_ = AceType::MakeRefPtr<RadioModifier>(frameNode); }
    p->HandleEnabled();
    MockContainer::Current()->SetApiTargetVersion(backup);
}

/**
 * @tc.name: RadioPatternUpdateRadioComponentColor002
 * @tc.desc: Cover UpdateRadioComponentColor L1079 switch default branch.
 * @tc.type: FUNC
 */
HWTEST_F(RadioPatternCovTest, RadioPatternUpdateRadioComponentColor002, TestSize.Level1)
{
    RadioModelNG radioModelNG;
    radioModelNG.Create(COV_VALUE, COV_GROUP, COV_INDICATOR);
    radioModelNG.SetChecked(true);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<RadioPattern>();
    ASSERT_NE(p, nullptr);
    p->OnModifyDone();
    if (!p->radioModifier_) { p->radioModifier_ = AceType::MakeRefPtr<RadioModifier>(frameNode); }
    // call with invalid color type to hit default
    p->UpdateRadioComponentColor(Color::RED, static_cast<RadioColorType>(999));
}
} // namespace OHOS::Ace::NG
