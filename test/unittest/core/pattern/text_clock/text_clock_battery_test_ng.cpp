/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 */

#include <optional>
#include <string>

#include "gtest/gtest.h"
#include "test/unittest/core/pattern/test_ng.h"
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "core/components_ng/pattern/text_clock/text_clock_model_ng.h"
#include "core/components_ng/pattern/text_clock/text_clock_pattern.h"
#include "core/components_ng/pattern/text_clock/text_clock_layout_property.h"

namespace OHOS::Ace::NG {
using namespace testing;
using namespace testing::ext;

class TextClockBatteryTestNG : public TestNG {
public:
    void Create()
    {
        TextClockModelNG model;
        model.Create();
        RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
        frameNode_ = AceType::DynamicCast<FrameNode>(element);
        pattern_ = frameNode_->GetPattern<TextClockPattern>();
        layoutProperty_ = frameNode_->GetLayoutProperty<TextClockLayoutProperty>();
    }
    RefPtr<FrameNode> frameNode_;
    RefPtr<TextClockPattern> pattern_;
    RefPtr<TextClockLayoutProperty> layoutProperty_;
};

/**
 * @tc.name: TextClockModelPatternBattery001
 * @tc.desc: format reset, font default init, date parse variants and color config update
 * @tc.target: text_clock_model_ng.cpp:55:0
 * @tc.target: text_clock_model_ng.cpp:216:0
 * @tc.target: text_clock_model_ng.cpp:311:0
 * @tc.target: text_clock_model_ng.cpp:314:0
 * @tc.target: text_clock_model_ng.cpp:317:0
 * @tc.target: text_clock_model_ng.cpp:320:0
 * @tc.target: text_clock_model_ng.cpp:323:0
 * @tc.target: text_clock_model_ng.cpp:333:0
 * @tc.target: text_clock_model_ng.cpp:336:0
 * @tc.target: text_clock_model_ng.cpp:339:0
 * @tc.target: text_clock_model_ng.cpp:342:0
 * @tc.target: text_clock_pattern.cpp:667:1
 * @tc.target: text_clock_pattern.cpp:668:3
 * @tc.target: text_clock_pattern.cpp:718:1
 * @tc.target: text_clock_pattern.cpp:718:3
 * @tc.target: text_clock_pattern.cpp:720:2
 * @tc.target: text_clock_pattern.cpp:988:2
 * @tc.target: text_clock_pattern.cpp:1000:3
 * @tc.type: FUNC
 */
HWTEST_F(TextClockBatteryTestNG, TextClockModelPatternBattery001, TestSize.Level1)
{
    Create();
    ASSERT_NE(frameNode_, nullptr);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    TextClockModelNG model;
    auto* rawNode = AceType::RawPtr(frameNode_);

    // ===== 靶点 text_clock_model_ng.cpp:55/216 (format empty reset) =====
    model.SetFormat("");
    model.SetFormat(rawNode, std::string(""));

    // ===== 靶点 text_clock_model_ng.cpp:311-323 (InitFontDefault, props unset) =====
    TextStyle textStyle;
    model.InitFontDefault(rawNode, textStyle, Color::RED);
    // ===== 靶点 text_clock_model_ng.cpp:333-342 (InitJsFontDefault, props set) =====
    model.InitJsFontDefault(rawNode, textStyle);

    // ===== 靶点 text_clock_pattern.cpp:667/668/718/720 (parse date time variants) =====
    layoutProperty_->UpdatePrefixHour(ZeroPrefixType::SHOW);
    pattern_->is24H_ = false;
    auto parsed = pattern_->ParseDateTimeValue("1/2/2023, 10:20:30.5");
    EXPECT_EQ(parsed.size(), 14u);
    pattern_->ParseDateTimeValue("2023/12/31 09:05:03.25");
    pattern_->ParseDateTimeValue("no date at all");
    pattern_->ParseDateTimeValue("1/2/2023, no time");
    pattern_->ParseDateTimeValue("1/2/2023, 10 20 30");
    layoutProperty_->UpdatePrefixHour(ZeroPrefixType::HIDE);
    pattern_->is24H_ = true;
    pattern_->ParseDateTimeValue("1/2/2023, 10:20:30.5");

    // ===== 靶点 text_clock_pattern.cpp:988/1000 (color configuration update) =====
    pattern_->contentModifierNode_ = nullptr;
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    auto textTheme = AceType::MakeRefPtr<TextTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(textTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(textTheme));
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    layoutProperty_->UpdateTextColorSetByUser(false);
    g_isConfigChangePerform = true;
    pattern_->OnColorConfigurationUpdate();
    pattern_->contentModifierNode_ = frameNode_;
    pattern_->OnColorConfigurationUpdate();
    g_isConfigChangePerform = false;
}

} // namespace OHOS::Ace::NG

namespace OHOS::Ace::NG {

/**
 * @tc.name: TextClockModelPatternBattery002
 * @tc.desc: font default init both property states, format variants, parse time variants and color config flags
 * @tc.target: text_clock_model_ng.cpp:216:1
 * @tc.target: text_clock_model_ng.cpp:311:1
 * @tc.target: text_clock_model_ng.cpp:314:1
 * @tc.target: text_clock_model_ng.cpp:317:1
 * @tc.target: text_clock_model_ng.cpp:320:1
 * @tc.target: text_clock_model_ng.cpp:323:1
 * @tc.target: text_clock_pattern.cpp:667:2
 * @tc.target: text_clock_pattern.cpp:668:4
 * @tc.target: text_clock_pattern.cpp:718:4
 * @tc.target: text_clock_pattern.cpp:720:2
 * @tc.target: text_clock_pattern.cpp:1000:1
 * @tc.type: FUNC
 */
HWTEST_F(TextClockBatteryTestNG, TextClockModelPatternBattery002, TestSize.Level1)
{
    Create();
    ASSERT_NE(frameNode_, nullptr);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    TextClockModelNG model;
    auto* rawNode = AceType::RawPtr(frameNode_);

    // ===== 靶点 text_clock_model_ng.cpp:216 (format set and reset) =====
    model.SetFormat(rawNode, std::string("HH:mm:ss"));
    model.SetFormat(rawNode, std::string(""));

    // ===== 靶点 text_clock_model_ng.cpp:311-323 (InitFontDefault, props set) =====
    TextStyle textStyle;
    model.InitFontDefault(rawNode, textStyle, Color::RED);
    model.InitFontDefault(rawNode, textStyle, Color::RED);
    // ===== 靶点 text_clock_model_ng.cpp:333-342 (InitJsFontDefault, props unset on fresh node) =====
    Create();
    model.InitJsFontDefault(AceType::RawPtr(frameNode_), textStyle);

    // ===== 靶点 text_clock_pattern.cpp:667/668/718/720 (parse variants) =====
    layoutProperty_->UpdatePrefixHour(ZeroPrefixType::SHOW);
    pattern_->is24H_ = true;
    pattern_->ParseDateTimeValue("1/2/2023, 10:20:30");
    pattern_->ParseDateTimeValue("2023/1/2, 10:20");
    pattern_->ParseDateTimeValue("1/2 10:20:30.5");
    pattern_->ParseDateTimeValue("2023/1/2,");
    layoutProperty_->UpdatePrefixHour(ZeroPrefixType::HIDE);
    pattern_->is24H_ = false;
    pattern_->ParseDateTimeValue("1/2/2023, 10:20:30.5");

    // ===== 靶点 text_clock_pattern.cpp:1000 (color config, SetByUser both values) =====
    pattern_->contentModifierNode_ = nullptr;
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    auto textTheme = AceType::MakeRefPtr<TextTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(textTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(textTheme));
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    g_isConfigChangePerform = true;
    layoutProperty_->UpdateTextColorSetByUser(true);
    pattern_->OnColorConfigurationUpdate();
    layoutProperty_->UpdateTextColorSetByUser(false);
    pattern_->OnColorConfigurationUpdate();
    g_isConfigChangePerform = false;
}
} // namespace OHOS::Ace::NG
