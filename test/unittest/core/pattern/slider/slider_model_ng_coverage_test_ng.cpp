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
#include "core/components_ng/pattern/slider/slider_model_ng.h"
#include "core/components_ng/pattern/slider/slider_pattern.h"
#include "core/components/slider/slider_theme.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/common/mock_container.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr float COV_VALUE = 50.0f;
constexpr float COV_STEP = 1.0f;
constexpr float COV_MIN = 0.0f;
constexpr float COV_MAX = 100.0f;
constexpr int32_t COV_API_TARGET_VERSION = 12;
} // namespace

class SliderModelNgCovTest : public testing::Test {
public:
    static void SetUpTestCase()
    {
        MockPipelineContext::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            if (type == SliderTheme::TypeId()) {
                return AceType::MakeRefPtr<SliderTheme>();
            }
            return nullptr;
        });
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly([](ThemeType type, int32_t) -> RefPtr<Theme> {
            if (type == SliderTheme::TypeId()) {
                return AceType::MakeRefPtr<SliderTheme>();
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
 * @tc.name: SliderModelNgSetShowSteps002
 * @tc.desc: Cover SetShowSteps L154 (instance, value && options.has_value()) + L532 (static).
 * @tc.type: FUNC
 */
HWTEST_F(SliderModelNgCovTest, SliderModelNgSetShowSteps002, TestSize.Level1)
{
    // Instance method with options
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    SliderModel::SliderShowStepOptions options;
    slider.SetShowSteps(true, options);  // L154 value=true && options.has_value()=true
    slider.SetShowSteps(true, std::nullopt);  // L154 value=true && options.has_value()=false
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);

    // Static method with options
    SliderModelNG slider2;
    slider2.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    auto frameNode2 = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode2, nullptr);
    SliderModel::SliderShowStepOptions options2;
    SliderModelNG::SetShowSteps(AceType::RawPtr(frameNode2), true, options2);  // L532 true branch
    SliderModelNG::SetShowSteps(AceType::RawPtr(frameNode2), true, std::nullopt);  // L532 false branch
}

/**
 * @tc.name: SliderModelNgSetThickness002
 * @tc.desc: Cover SetThickness L429 (SliderMode OUTSET/INSET/NONE).
 * @tc.type: FUNC
 */
HWTEST_F(SliderModelNgCovTest, SliderModelNgSetThickness002, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    // Non-positive value triggers theme lookup — default mode is OUTSET
    SliderModelNG::SetThickness(AceType::RawPtr(frameNode), Dimension(0.0));
    // Change mode to INSET
    auto layoutProp = frameNode->GetLayoutProperty<SliderLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateSliderMode(SliderModel::SliderMode::INSET);
    SliderModelNG::SetThickness(AceType::RawPtr(frameNode), Dimension(0.0));
    // Change mode to NONE
    layoutProp->UpdateSliderMode(SliderModel::SliderMode::NONE);
    SliderModelNG::SetThickness(AceType::RawPtr(frameNode), Dimension(0.0));
    // Positive value — use given value directly
    SliderModelNG::SetThickness(AceType::RawPtr(frameNode), Dimension(10.0_vp));
}

/**
 * @tc.name: SliderModelNgSetBlockSize002
 * @tc.desc: Cover SetBlockSize L466 (theme != nullptr) + L472 (valid values) static version.
 * @tc.type: FUNC
 */
HWTEST_F(SliderModelNgCovTest, SliderModelNgSetBlockSize002, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    // Valid block size -> L466 theme != nullptr, L472 false (valid)
    SliderModelNG::SetBlockSize(AceType::RawPtr(frameNode), Dimension(10.0), Dimension(10.0));
    // Invalid block size -> L472 true (LessOrEqual)
    SliderModelNG::SetBlockSize(AceType::RawPtr(frameNode), Dimension(-1.0), Dimension(-1.0));
}

/**
 * @tc.name: SliderModelNgSetShowTips002
 * @tc.desc: Cover SetShowTips L409 (content.has_value()) static version.
 * @tc.type: FUNC
 */
HWTEST_F(SliderModelNgCovTest, SliderModelNgSetShowTips002, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    SliderModelNG::SetShowTips(AceType::RawPtr(frameNode), true, "tip content");  // L409 true
    SliderModelNG::SetShowTips(AceType::RawPtr(frameNode), true, std::nullopt);   // L409 false
}

/**
 * @tc.name: SliderModelNgSetMinResponsiveDistance002
 * @tc.desc: Cover SetMinResponsiveDistance L549 (valid + invalid value) static version.
 * @tc.type: FUNC
 */
HWTEST_F(SliderModelNgCovTest, SliderModelNgSetMinResponsiveDistance002, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    // Valid value (<= diff=100 && >= 0)
    SliderModelNG::SetMinResponsiveDistance(AceType::RawPtr(frameNode), 50.0f);  // L549 true
    // Invalid value (> diff)
    SliderModelNG::SetMinResponsiveDistance(AceType::RawPtr(frameNode), 200.0f); // L549 false
}

/**
 * @tc.name: SliderModelNgSetValidSlideRange002
 * @tc.desc: Cover SetValidSlideRange L718 (valid range) static version.
 * @tc.type: FUNC
 */
HWTEST_F(SliderModelNgCovTest, SliderModelNgSetValidSlideRange002, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    // Valid range
    SliderModelNG::SetValidSlideRange(AceType::RawPtr(frameNode), 10.0f, 90.0f);  // L718 true
    // Invalid range (from > to)
    SliderModelNG::SetValidSlideRange(AceType::RawPtr(frameNode), 90.0f, 10.0f);  // L718 false
}

} // namespace OHOS::Ace::NG
