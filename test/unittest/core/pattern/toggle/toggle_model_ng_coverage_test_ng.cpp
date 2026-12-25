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
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/toggle/toggle_model_ng.h"
#include "core/components_ng/pattern/toggle/switch_pattern.h"
#include "core/components_ng/pattern/checkbox/checkbox_pattern.h"
#include "core/components_ng/pattern/button/button_pattern.h"
#include "core/components/toggle/toggle_theme.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/common/mock_container.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr bool IS_ON = true;
constexpr int32_t COV_API_TARGET_VERSION = 12;
} // namespace

class ToggleModelNgCovTest : public testing::Test {
public:
    static void SetUpTestCase()
    {
        MockPipelineContext::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            if (type == ToggleTheme::TypeId()) {
                return AceType::MakeRefPtr<ToggleTheme>();
            }
            return nullptr;
        });
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly([](ThemeType type, int32_t) -> RefPtr<Theme> {
            if (type == ToggleTheme::TypeId()) {
                return AceType::MakeRefPtr<ToggleTheme>();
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
        MockPipelineContext::TearDown();
        MockContainer::TearDown();
    }
};

/**
 * @tc.name: ToggleModelNgCreateFrameNode001
 * @tc.desc: Cover CreateFrameNode switch(toggleType) L94 — CHECKBOX/SWITCH/BUTTON.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleModelNgCovTest, ToggleModelNgCreateFrameNode001, TestSize.Level1)
{
    auto checkboxNode = ToggleModelNG::CreateFrameNode(1, ToggleType::CHECKBOX, IS_ON);
    ASSERT_NE(checkboxNode, nullptr);
    auto switchNode = ToggleModelNG::CreateFrameNode(2, ToggleType::SWITCH, IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto buttonNode = ToggleModelNG::CreateFrameNode(3, ToggleType::BUTTON, IS_ON);
    ASSERT_NE(buttonNode, nullptr);
}

/**
 * @tc.name: ToggleModelNgOnChangeEvent001
 * @tc.desc: Cover OnChangeEvent L434 (IsToggleCheckboxPattern) + L441 (IsToggleButtonPattern).
 * @tc.type: FUNC
 */
HWTEST_F(ToggleModelNgCovTest, ToggleModelNgOnChangeEvent001, TestSize.Level1)
{
    // checkbox path
    ToggleModelNG toggle;
    toggle.Create(ToggleType::CHECKBOX, IS_ON);
    auto checkboxNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(checkboxNode, nullptr);
    auto onChangeEvent = [](bool) {};
    ToggleModelNG::OnChangeEvent(AceType::RawPtr(checkboxNode), ChangeEvent(onChangeEvent));

    // switch path — OnChangeEvent falls through for switch (neither checkbox nor button)
    ToggleModelNG toggle2;
    toggle2.Create(ToggleType::SWITCH, IS_ON);
    auto switchNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(switchNode, nullptr);
    ToggleModelNG::OnChangeEvent(AceType::RawPtr(switchNode), ChangeEvent(onChangeEvent));
}

/**
 * @tc.name: ToggleModelNgSetPointRadius001
 * @tc.desc: Cover SetPointRadius L487 + ResetPointRadius L497 (paintProperty guard).
 * @tc.type: FUNC
 */
HWTEST_F(ToggleModelNgCovTest, ToggleModelNgSetPointRadius001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    ToggleModelNG::SetPointRadius(AceType::RawPtr(frameNode), Dimension(10.0_vp));
    ToggleModelNG::ResetPointRadius(AceType::RawPtr(frameNode));
}

/**
 * @tc.name: ToggleModelNgSetSwitchPointColor002
 * @tc.desc: Cover SetSwitchPointColor L159 + SetSwitchPointColorSetByUser L173 (paintProperty guard).
 * @tc.type: FUNC
 */
HWTEST_F(ToggleModelNgCovTest, ToggleModelNgSetSwitchPointColor002, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);

    ToggleModelNG::SetSwitchPointColor(AceType::RawPtr(frameNode), Color::RED);
    ToggleModelNG::SetSwitchPointColorSetByUser(AceType::RawPtr(frameNode), true);
    ToggleModelNG::SetSwitchPointColorSetByUser(AceType::RawPtr(frameNode), false);
}

/**
 * @tc.name: ToggleModelNgSetPadding001
 * @tc.desc: Cover SetPadding.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleModelNgCovTest, ToggleModelNgSetPadding001, TestSize.Level1)
{
    int32_t backup = MockContainer::Current()->GetApiTargetVersion();
    MockContainer::Current()->SetApiTargetVersion(COV_API_TARGET_VERSION);
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    NG::PaddingPropertyF padding;
    NG::PaddingProperty newPadding(
        { NG::CalcLength(1.0_vp), NG::CalcLength(2.0_vp), NG::CalcLength(3.0_vp), NG::CalcLength(4.0_vp) });
    toggle.SetPadding(padding, newPadding);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    MockContainer::Current()->SetApiTargetVersion(backup);
}

/**
 * @tc.name: ToggleModelNgSetSelectedColor002
 * @tc.desc: Cover SetSelectedColor paintProperty guard + UnselectedColor.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleModelNgCovTest, ToggleModelNgSetSelectedColor002, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    ToggleModelNG::SetSelectedColor(AceType::RawPtr(frameNode), Color::RED);
    ToggleModelNG::SetUnselectedColor(AceType::RawPtr(frameNode), Color::BLUE);
}

/**
 * @tc.name: ToggleModelNgReplaceAllChild002
 * @tc.desc: Cover ReplaceAllChild L343 (!child) + L365 (currentHolderNode).
 * @tc.type: FUNC
 */
HWTEST_F(ToggleModelNgCovTest, ToggleModelNgReplaceAllChild002, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    // ReplaceAllChild takes only oldFrameNode
    ToggleModelNG::ReplaceAllChild(frameNode);
}

/**
 * @tc.name: ToggleModelNgAddNewChild001
 * @tc.desc: Cover AddNewChild L382 (!child guard).
 * @tc.type: FUNC
 */
HWTEST_F(ToggleModelNgCovTest, ToggleModelNgAddNewChild001, TestSize.Level1)
{
    ToggleModelNG toggle;
    toggle.Create(ToggleType::SWITCH, IS_ON);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    // AddNewChild(parentFrame, nodeId, index, toggleType)
    ToggleModelNG::AddNewChild(frameNode, 100, 0, ToggleType::SWITCH);
}

} // namespace OHOS::Ace::NG
