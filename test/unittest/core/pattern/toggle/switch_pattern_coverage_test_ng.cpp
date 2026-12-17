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

#include "gtest/gtest.h"
#define private public
#define protected public

#include "base/memory/ace_type.h"
#include "base/json/json_util.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/toggle/toggle_model_ng.h"
#include "core/components_ng/pattern/toggle/switch_pattern.h"
#include "core/components/toggle/toggle_theme.h"
#include "core/components/checkable/checkable_theme.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "core/components_ng/base/inspector_filter.h"
#include "core/components_ng/pattern/toggle/switch_paint_method.h"
#include "core/components_ng/pattern/toggle/switch_modifier.h"
#include "base/thread/cancelable_callback.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/toggle/switch_paint_property.h"
#include "core/components_ng/event/event_hub.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr bool IS_ON = true;
constexpr int32_t COV_API_TARGET_VERSION = 12;
} // namespace

class SwitchPatternCovTest : public testing::Test {
public:
    static void SetUpTestCase()
    {
        MockPipelineContext::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            if (type == ToggleTheme::TypeId()) {
                return AceType::MakeRefPtr<ToggleTheme>();
            } else if (type == SwitchTheme::TypeId()) {
                return AceType::MakeRefPtr<SwitchTheme>();
            }
            return nullptr;
        });
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly([](ThemeType type, int32_t) -> RefPtr<Theme> {
            if (type == ToggleTheme::TypeId()) {
                return AceType::MakeRefPtr<ToggleTheme>();
            } else if (type == SwitchTheme::TypeId()) {
                return AceType::MakeRefPtr<SwitchTheme>();
            }
            return nullptr;
        });
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
        MockContainer::SetUp();
        MockContainer::Current()->SetApiTargetVersion(COV_API_TARGET_VERSION);
    }
    static void TearDownTestCase()
    {
        MockContainer::Current()->SetApiTargetVersion(0);
        MockPipelineContext::GetCurrent()->themeManager_ = nullptr;
        MockContainer::TearDown();
        MockPipelineContext::TearDown();
    }
};

/**
 * @tc.name: SwitchPatternUpdateColorWhenIsOn001
 * @tc.desc: Cover UpdateColorWhenIsOn L487-496 (isOn/HasSelectedColor/HasUnselectedColor/isFocus_).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternUpdateColorWhenIsOn001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto switchPattern = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(switchPattern, nullptr);
    // isOn=true -> L487 true; isOn=false -> L487 false
    switchPattern->UpdateColorWhenIsOn(true);
    switchPattern->UpdateColorWhenIsOn(false);
    // Set isFocus_ to cover L496
    switchPattern->isFocus_ = true;
    switchPattern->UpdateColorWhenIsOn(true);
}

/**
 * @tc.name: SwitchPatternOnAfterModifyDone001
 * @tc.desc: Cover OnAfterModifyDone L396 (inspectorId.empty()).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternOnAfterModifyDone001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    frameNode->GetPattern<SwitchPattern>()->OnAfterModifyDone();
}

/**
 * @tc.name: SwitchPatternOnTouchDown001
 * @tc.desc: Cover OnTouchDown L518 (isFrameNodeVisible_ && dragFrameNode_).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternOnTouchDown001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    frameNode->GetPattern<SwitchPattern>()->OnTouchDown();
}

/**
 * @tc.name: SwitchPatternOnTouchUp001
 * @tc.desc: Cover OnTouchUp L540 (longPressTask_).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternOnTouchUp001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    frameNode->GetPattern<SwitchPattern>()->OnTouchUp();
}

/**
 * @tc.name: SwitchPatternDumpInfo001
 * @tc.desc: Cover DumpInfo Has* branches.
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternDumpInfo001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    frameNode->GetPattern<SwitchPattern>()->DumpInfo();
}

/**
 * @tc.name: ToggleModelNgSetSwitchPointColor001
 * @tc.desc: Cover SetSwitchPointColor L159/160 (paintProperty + has_value) both directions.
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, ToggleModelNgSetSwitchPointColor001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    toggle.SetSwitchPointColor(Color::RED);       // has_value=true -> L160 true
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintProp = frameNode->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProp, nullptr);
    EXPECT_TRUE(paintProp->HasSwitchPointColor());
    EXPECT_EQ(paintProp->GetSwitchPointColor().value(), Color::RED);
    toggle.SetSwitchPointColor(std::nullopt);      // has_value=false -> L160 false (reset)
    EXPECT_FALSE(paintProp->HasSwitchPointColor());
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: ToggleModelNgSetSwitchPointColorSetByUser001
 * @tc.desc: Cover SetSwitchPointColorSetByUser L173 (paintProperty).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, ToggleModelNgSetSwitchPointColorSetByUser001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    toggle.SetSwitchPointColorSetByUser(true);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintProp = frameNode->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProp, nullptr);
    EXPECT_TRUE(paintProp->GetSwitchPointColorSetByUserValue(false));
    toggle.SetSwitchPointColorSetByUser(false);
    EXPECT_FALSE(paintProp->GetSwitchPointColorSetByUserValue(false));
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: ToggleModelNgSetSelectedColor001
 * @tc.desc: Cover SetSelectedColor branches (has_value both directions).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, ToggleModelNgSetSelectedColor001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    toggle.SetSelectedColor(Color::RED);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintProp = frameNode->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProp, nullptr);
    EXPECT_TRUE(paintProp->HasSelectedColor());
    EXPECT_EQ(paintProp->GetSelectedColor().value(), Color::RED);
    EXPECT_TRUE(paintProp->GetSelectedColorSetByUserValue(false));
    toggle.SetSelectedColor(std::nullopt);
    EXPECT_FALSE(paintProp->HasSelectedColor());
    EXPECT_FALSE(paintProp->GetSelectedColorSetByUserValue(false));
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: SwitchPatternUpdateSwitchPaintProperty001
 * @tc.desc: Cover UpdateSwitchPaintProperty L265 (isOn_.has_value()) + geometry branches via SetContentSize.
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternUpdateSwitchPaintProperty001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto switchPattern = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(switchPattern, nullptr);
    frameNode->GetGeometryNode()->SetContentSize(SizeF(100.0f, 40.0f));
    switchPattern->isOn_ = true;
    switchPattern->UpdateSwitchPaintProperty();
}

/**
 * @tc.name: SwitchPatternGetSwitchWidth001
 * @tc.desc: Cover GetSwitchWidth (geometry content size access) via SetContentSize.
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternGetSwitchWidth001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto switchPattern = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(switchPattern, nullptr);
    frameNode->GetGeometryNode()->SetContentSize(SizeF(100.0f, 40.0f));
    auto w = switchPattern->GetSwitchWidth();
    EXPECT_GT(w, 0.0f);
}

/**
 * @tc.name: ToggleModelNgReplaceAllChild001
 * @tc.desc: Cover ReplaceAllChild L343-365 branches.
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, ToggleModelNgReplaceAllChild001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    // ReplaceAllChild takes an oldFrameNode — call with the current one.
    ToggleModelNG::ReplaceAllChild(frameNode);
}

/**
 * @tc.name: SwitchPatternDumpInfoJson001
 * @tc.desc: Cover DumpInfo(json) — the JsonValue overload (gap like slider).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternDumpInfoJson001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto json = std::make_unique<JsonValue>();
    frameNode->GetPattern<SwitchPattern>()->DumpInfo(json);
}
/**
 * @tc.name: SwitchPatternUpdateColorWhenIsOn002
 * @tc.desc: Cover UpdateColorWhenIsOn L487-496 with proper setup
 *           (OnModifyDone + SetSelectedColor/SetUnselectedColor + isFocus_).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternUpdateColorWhenIsOn002, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto switchPattern = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(switchPattern, nullptr);
    frameNode->GetGeometryNode()->SetContentSize(SizeF(100.0f, 40.0f));
    switchPattern->OnModifyDone();
    auto paintProp = frameNode->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProp, nullptr);
    paintProp->UpdateSelectedColor(Color::RED);
    paintProp->UpdateUnselectedColor(Color::BLUE);
    switchPattern->isFocus_ = true;
    switchPattern->UpdateColorWhenIsOn(true);
    switchPattern->UpdateColorWhenIsOn(false);
}

/**
 * @tc.name: SwitchPatternUpdateColorWhenIsOn003
 * @tc.desc: Cover UpdateColorWhenIsOn L487-496 with all color/focus combinations.
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternUpdateColorWhenIsOn003, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    frameNode->GetGeometryNode()->SetContentSize(SizeF(100.0f, 40.0f));
    p->OnModifyDone();
    if (!p->switchTheme_) { p->switchTheme_ = AceType::MakeRefPtr<SwitchTheme>(); }
    if (!p->paintMethod_) { p->paintMethod_ = AceType::MakeRefPtr<SwitchPaintMethod>(); }
    if (!p->paintMethod_->switchModifier_) {
        p->paintMethod_->switchModifier_ = AceType::MakeRefPtr<SwitchModifier>(
            SizeF(100, 40), OffsetF(0, 0), 20.0f, true, Color::RED, Color::GREEN, 0.0f);
    }
    auto paintProp = frameNode->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProp, nullptr);
    // isOn=true + HasSelectedColor=true
    paintProp->UpdateSelectedColor(Color::RED);
    p->UpdateColorWhenIsOn(true);
    // isOn=true + HasSelectedColor=false
    paintProp->ResetSelectedColor();
    p->UpdateColorWhenIsOn(true);
    // isOn=false + HasUnselectedColor=true + isFocus_=true
    paintProp->UpdateUnselectedColor(Color::BLUE);
    p->isFocus_ = true;
    p->UpdateColorWhenIsOn(false);
    // isOn=false + HasUnselectedColor=false + isFocus_=false
    paintProp->ResetUnselectedColor();
    p->isFocus_ = false;
    p->UpdateColorWhenIsOn(false);
}

/**
 * @tc.name: SwitchPatternDumpInfo002
 * @tc.desc: Cover DumpInfo(json) L1747-1767 with all paint properties set.
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternDumpInfo002, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    p->OnModifyDone();
    auto paintProp = frameNode->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProp, nullptr);
    paintProp->UpdateIsOn(true);
    paintProp->UpdateSelectedColor(Color::RED);
    paintProp->UpdateUnselectedColor(Color::BLUE);
    paintProp->UpdateSwitchPointColor(Color::GREEN);
    paintProp->UpdatePointRadius(Dimension(10.0_vp));
    paintProp->UpdateTrackBorderRadius(Dimension(20.0_vp));
    auto json = std::make_unique<JsonValue>();
    p->DumpInfo(json);
}

/**
 * @tc.name: SwitchPatternMaterialNodes001
 * @tc.desc: Cover AttachMaterialNodesToHost + UpdateMaterialNodePosition + HideMaterialNodes.
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternMaterialNodes001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    frameNode->GetGeometryNode()->SetContentSize(SizeF(100.0f, 40.0f));
    p->OnModifyDone();
    if (!p->switchTheme_) { p->switchTheme_ = AceType::MakeRefPtr<SwitchTheme>(); }
    if (!p->paintMethod_) { p->paintMethod_ = AceType::MakeRefPtr<SwitchPaintMethod>(); }
    if (!p->paintMethod_->switchModifier_) {
        p->paintMethod_->switchModifier_ = AceType::MakeRefPtr<SwitchModifier>(
            SizeF(100, 40), OffsetF(0, 0), 20.0f, true, Color::RED, Color::GREEN, 0.0f);
    }
    p->dragFrameNode_ = FrameNode::CreateFrameNode("dragFrame", -1, AceType::MakeRefPtr<Pattern>());
    p->dragPointNode_ = FrameNode::CreateFrameNode("dragPoint", -2, AceType::MakeRefPtr<Pattern>());
    p->blurCoverNode_ = FrameNode::CreateFrameNode("blurCover", -3, AceType::MakeRefPtr<Pattern>());
    p->isFrameNodeVisible_ = true;
    p->width_ = 100.0f;
    p->height_ = 40.0f;
    auto frameRC = frameNode->GetRenderContext();
    p->AttachMaterialNodesToHost(frameNode, frameRC);
    p->UpdateMaterialNodePosition(50.0f, 20.0f, 10.0f);
    p->HideMaterialNodes();
}

/**
 * @tc.name: SwitchPatternAnimateToDragState001
 * @tc.desc: Cover AnimateToDragState L1439 (isFrameNodeVisible_ && dragFrameNode_).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternAnimateToDragState001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    p->OnModifyDone();
    p->dragFrameNode_ = FrameNode::CreateFrameNode("dragFrame", -1, AceType::MakeRefPtr<Pattern>());
    p->isFrameNodeVisible_ = true;
    p->AnimateToDragState();
}

/**
 * @tc.name: SwitchPatternResetMaterialNodeAppearance001
 * @tc.desc: Cover ResetMaterialNodeAppearance L1454 (isFrameNodeVisible_ && dragFrameNode_).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternResetMaterialNodeAppearance001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    p->OnModifyDone();
    p->dragFrameNode_ = FrameNode::CreateFrameNode("dragFrame", -1, AceType::MakeRefPtr<Pattern>());
    p->isFrameNodeVisible_ = true;
    auto pointRC = p->dragFrameNode_->GetRenderContext();
    auto blurRC = pointRC;
    p->ResetMaterialNodeAppearance(pointRC, blurRC);
}

/**
 * @tc.name: SwitchPatternRegisterMaterialCallback001
 * @tc.desc: Cover RegisterMaterialNodePositionCallback L1226-1227 (pendingHide_).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternRegisterMaterialCallback001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    p->pendingHide_ = true;
    p->RegisterMaterialNodePositionCallback();
    p->pendingHide_ = false;
    p->pendingHidePointLight_ = true;
    p->RegisterMaterialNodePositionCallback();
}

/**
 * @tc.name: SwitchPatternTriggerPointLightBrightening001
 * @tc.desc: Cover TriggerPointLightBrightening L1387-1388.
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternTriggerPointLightBrightening001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    p->isFrameNodeVisible_ = false;
    p->TriggerPointLightBrightening();
}

/**
 * @tc.name: SwitchPatternParseCommand001
 * @tc.desc: Cover ParseCommand L1859-1874 (invalid JSON / missing cmd / missing params).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternParseCommand001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    bool isOn = false;
    p->ParseCommand("not_json", isOn);
    p->ParseCommand(R"({"key":"value"})", isOn);
    p->ParseCommand(R"({"cmd":"onToggleChange"})", isOn);
}

/**
 * @tc.name: SwitchPatternOnRestoreInfo001
 * @tc.desc: Cover OnRestoreInfo L1637 (invalid JSON).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternOnRestoreInfo001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    p->OnRestoreInfo("invalid_json");
}

/**
 * @tc.name: SwitchPatternFireBuilder002
 * @tc.desc: Cover FireBuilder L1822 (contentModifierNode_ == node).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternFireBuilder002, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    p->OnModifyDone();
    auto node = p->BuildContentModifierNode();
    p->contentModifierNode_ = node;
    p->FireBuilder();
}

/**
 * @tc.name: SwitchPatternSetSwitchIsOn001
 * @tc.desc: Cover SetSwitchIsOn L1797 (!enabled).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternSetSwitchIsOn001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto eventHub = frameNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabled(false);
    frameNode->GetPattern<SwitchPattern>()->SetSwitchIsOn(false);
}

/**
 * @tc.name: SwitchPatternToJsonValue002
 * @tc.desc: Cover ToJsonValue L1698 (filter.IsFastFilter).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternToJsonValue002, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    auto json = std::make_unique<JsonValue>();
    InspectorFilter filter;
    p->ToJsonValue(json, filter);
}

/**
 * @tc.name: SwitchPatternGetInnerFocusPaintRect002
 * @tc.desc: Cover GetInnerFocusPaintRect L775-789 (pointRadius*2 > height + width < height).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternGetInnerFocusPaintRect002, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    frameNode->GetGeometryNode()->SetContentSize(SizeF(50.0f, 80.0f));
    p->OnModifyDone();
    if (!p->switchTheme_) { p->switchTheme_ = AceType::MakeRefPtr<SwitchTheme>(); }
    if (!p->paintMethod_) { p->paintMethod_ = AceType::MakeRefPtr<SwitchPaintMethod>(); }
    if (!p->paintMethod_->switchModifier_) {
        p->paintMethod_->switchModifier_ = AceType::MakeRefPtr<SwitchModifier>(
            SizeF(100, 40), OffsetF(0, 0), 20.0f, true, Color::RED, Color::GREEN, 0.0f);
    }
    p->width_ = 50.0f;
    p->height_ = 80.0f;
    RoundRect paintRect;
    p->GetInnerFocusPaintRect(paintRect);
}

/**
 * @tc.name: SwitchPatternHandleDragStart001
 * @tc.desc: Cover HandleDragStart L820 (longPressTask_).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternHandleDragStart001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    p->longPressTask_ = CancelableCallback<void()>([]() {});
    p->HandleDragStart();
}

/**
 * @tc.name: SwitchPatternHandleDragEnd001
 * @tc.desc: Cover HandleDragEnd L850 (direction_ == RTL).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternHandleDragEnd001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    p->direction_ = TextDirection::RTL;
    p->dragOffsetX_ = 60.0f;
    p->HandleDragEnd();
}

/**
 * @tc.name: SwitchPatternApplyDragFrameNodeSystemMaterial001
 * @tc.desc: Cover ApplyDragFrameNodeSystemMaterial L1562-1564.
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternApplyDragFrameNodeSystemMaterial001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    p->dragFrameNode_ = FrameNode::CreateFrameNode("dragFrame", -1, AceType::MakeRefPtr<Pattern>());
    p->ApplyDragFrameNodeSystemMaterial();
}

/**
 * @tc.name: SwitchPatternResetHostMaterialEffectsInner001
 * @tc.desc: Cover ResetHostMaterialEffectsInner L939.
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternResetHostMaterialEffectsInner001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    p->ResetHostMaterialEffectsInner();
}

/**
 * @tc.name: SwitchPatternUpdateColorWhenIsOn004
 * @tc.desc: Cover UpdateColorWhenIsOn L488/L492 with color MATCHING theme active/inactive color.
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternUpdateColorWhenIsOn004, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    frameNode->GetGeometryNode()->SetContentSize(SizeF(100.0f, 40.0f));
    p->OnModifyDone();
    if (!p->switchTheme_) { p->switchTheme_ = AceType::MakeRefPtr<SwitchTheme>(); }
    if (!p->paintMethod_) { p->paintMethod_ = AceType::MakeRefPtr<SwitchPaintMethod>(); }
    if (!p->paintMethod_->switchModifier_) {
        p->paintMethod_->switchModifier_ = AceType::MakeRefPtr<SwitchModifier>(
            SizeF(100, 40), OffsetF(0, 0), 20.0f, true, Color::RED, Color::GREEN, 0.0f);
    }
    auto paintProp = frameNode->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProp, nullptr);
    // Match selected color to theme active color → L488 condition TRUE
    Color onBgColor = p->switchTheme_->GetActiveColor();
    paintProp->UpdateSelectedColor(onBgColor);
    p->UpdateColorWhenIsOn(true);
    // Match unselected color to theme inactive color → L492 condition TRUE
    Color offBgColor = p->switchTheme_->GetInactiveColor();
    paintProp->UpdateUnselectedColor(offBgColor);
    p->isFocus_ = true;
    p->UpdateColorWhenIsOn(false);
    // isFocus_ = false → L496 false
    p->isFocus_ = false;
    paintProp->UpdateUnselectedColor(offBgColor);
    p->UpdateColorWhenIsOn(false);
}

/**
 * @tc.name: SwitchPatternMaterialNodes002
 * @tc.desc: Cover AttachMaterialNodesToHost false branches (null nodes + nodes with parent).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternMaterialNodes002, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    frameNode->GetGeometryNode()->SetContentSize(SizeF(100.0f, 40.0f));
    p->OnModifyDone();
    if (!p->switchTheme_) { p->switchTheme_ = AceType::MakeRefPtr<SwitchTheme>(); }
    if (!p->paintMethod_) { p->paintMethod_ = AceType::MakeRefPtr<SwitchPaintMethod>(); }
    if (!p->paintMethod_->switchModifier_) {
        p->paintMethod_->switchModifier_ = AceType::MakeRefPtr<SwitchModifier>(
            SizeF(100, 40), OffsetF(0, 0), 20.0f, true, Color::RED, Color::GREEN, 0.0f);
    }
    p->width_ = 100.0f;
    p->height_ = 40.0f;
    auto frameRC = frameNode->GetRenderContext();
    // All nodes null → cover false branches
    p->AttachMaterialNodesToHost(frameNode, frameRC);
    // Nodes with parent → cover !GetParent() false
    p->blurCoverNode_ = FrameNode::CreateFrameNode("blur", -1, AceType::MakeRefPtr<Pattern>());
    p->dragPointNode_ = FrameNode::CreateFrameNode("point", -2, AceType::MakeRefPtr<Pattern>());
    p->dragFrameNode_ = FrameNode::CreateFrameNode("frame", -3, AceType::MakeRefPtr<Pattern>());
    frameNode->AddChild(p->blurCoverNode_);
    frameNode->AddChild(p->dragPointNode_);
    frameNode->AddChild(p->dragFrameNode_);
    p->AttachMaterialNodesToHost(frameNode, frameRC);
}

/**
 * @tc.name: SwitchPatternMaterialNodes003
 * @tc.desc: Cover UpdateMaterialNodePosition null + HideMaterialNodes null + ResetMaterialNodeAppearance null.
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternMaterialNodes003, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    p->OnModifyDone();
    p->width_ = 100.0f;
    p->height_ = 40.0f;
    // All nodes null → cover false branches of UpdateMaterialNodePosition
    p->UpdateMaterialNodePosition(50.0f, 20.0f, 10.0f);
    // HideMaterialNodes with null nodes → cover false branches
    p->HideMaterialNodes();
    // ResetMaterialNodeAppearance with null RC
    p->isFrameNodeVisible_ = false;
    p->dragFrameNode_ = nullptr;
    auto rc = frameNode->GetRenderContext();
    p->ResetMaterialNodeAppearance(rc, rc);
}

/**
 * @tc.name: SwitchPatternHandleLowGradeLongPress001
 * @tc.desc: Cover HandleLowGradeLongPress L667/L675 (switchModifier in Animate lambda).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternHandleLowGradeLongPress001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    frameNode->GetGeometryNode()->SetContentSize(SizeF(100.0f, 40.0f));
    p->OnModifyDone();
    if (!p->switchTheme_) { p->switchTheme_ = AceType::MakeRefPtr<SwitchTheme>(); }
    if (!p->paintMethod_) { p->paintMethod_ = AceType::MakeRefPtr<SwitchPaintMethod>(); }
    if (!p->paintMethod_->switchModifier_) {
        p->paintMethod_->switchModifier_ = AceType::MakeRefPtr<SwitchModifier>(
            SizeF(100, 40), OffsetF(0, 0), 20.0f, true, Color::RED, Color::GREEN, 0.0f);
    }
    p->HandleLowGradeLongPress();
}

/**
 * @tc.name: SwitchPatternAnimateDragFrameAppearance001
 * @tc.desc: Cover AnimateDragFrameAppearance L1288/L1298/L1299 (frameRC/pointRC/blurRC in lambda).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternAnimateDragFrameAppearance001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    frameNode->GetGeometryNode()->SetContentSize(SizeF(100.0f, 40.0f));
    p->OnModifyDone();
    if (!p->switchTheme_) { p->switchTheme_ = AceType::MakeRefPtr<SwitchTheme>(); }
    if (!p->paintMethod_) { p->paintMethod_ = AceType::MakeRefPtr<SwitchPaintMethod>(); }
    if (!p->paintMethod_->switchModifier_) {
        p->paintMethod_->switchModifier_ = AceType::MakeRefPtr<SwitchModifier>(
            SizeF(100, 40), OffsetF(0, 0), 20.0f, true, Color::RED, Color::GREEN, 0.0f);
    }
    p->dragFrameNode_ = FrameNode::CreateFrameNode("dragFrame", -1, AceType::MakeRefPtr<Pattern>());
    p->dragPointNode_ = FrameNode::CreateFrameNode("dragPoint", -2, AceType::MakeRefPtr<Pattern>());
    p->blurCoverNode_ = FrameNode::CreateFrameNode("blurCover", -3, AceType::MakeRefPtr<Pattern>());
    auto frameRC = p->dragFrameNode_->GetRenderContext();
    auto pointRC = p->dragPointNode_->GetRenderContext();
    auto blurRC = p->blurCoverNode_->GetRenderContext();
    auto switchModifier = p->paintMethod_ ? p->paintMethod_->GetSwitchModifier() : nullptr;
    p->AnimateDragFrameAppearance(frameNode, frameRC, pointRC, blurRC, switchModifier);
}

/**
 * @tc.name: SwitchPatternAnimateHighGradeHide001
 * @tc.desc: Cover AnimateHighGradeHide (pointRC/blurRC/switchModifier) without crash.
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternAnimateHighGradeHide001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    p->OnModifyDone();
    p->dragFrameNode_ = FrameNode::CreateFrameNode("dragFrame", -1, AceType::MakeRefPtr<Pattern>());
    p->dragPointNode_ = FrameNode::CreateFrameNode("dragPoint", -2, AceType::MakeRefPtr<Pattern>());
    p->blurCoverNode_ = FrameNode::CreateFrameNode("blurCover", -3, AceType::MakeRefPtr<Pattern>());
    auto frameRC = p->dragFrameNode_->GetRenderContext();
    auto pointRC = p->dragPointNode_->GetRenderContext();
    auto blurRC = p->blurCoverNode_->GetRenderContext();
    auto switchModifier = p->paintMethod_ ? p->paintMethod_->GetSwitchModifier() : nullptr;
    p->AnimateHighGradeHide(pointRC, blurRC, switchModifier);
}

/**
 * @tc.name: SwitchPatternAttachPointLightNodes001
 * @tc.desc: Cover AttachPointLightNodesToHost L1347-1359 (blurCoverNode_ + dragPointNode_).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternAttachPointLightNodes001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    p->OnModifyDone();
    p->blurCoverNode_ = FrameNode::CreateFrameNode("blurCover", -1, AceType::MakeRefPtr<Pattern>());
    p->dragPointNode_ = FrameNode::CreateFrameNode("dragPoint", -2, AceType::MakeRefPtr<Pattern>());
    auto pointRC = p->dragPointNode_->GetRenderContext();
    p->AttachPointLightNodesToHost(frameNode, pointRC);
}

/**
 * @tc.name: SwitchPatternResetPointLightOpacity001
 * @tc.desc: Cover ResetPointLightOpacityForAnim L1367 (freshShow true/false).
 * @tc.type: FUNC
 */
HWTEST_F(SwitchPatternCovTest, SwitchPatternResetPointLightOpacity001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<SwitchPattern>();
    ASSERT_NE(p, nullptr);
    p->OnModifyDone();
    p->dragPointNode_ = FrameNode::CreateFrameNode("dragPoint", -1, AceType::MakeRefPtr<Pattern>());
    auto pointRC = p->dragPointNode_->GetRenderContext();
    auto blurRC = pointRC;
    p->ResetPointLightOpacityForAnim(frameNode, pointRC, blurRC, true);
    p->ResetPointLightOpacityForAnim(frameNode, pointRC, blurRC, false);
}

} // namespace OHOS::Ace::NG
