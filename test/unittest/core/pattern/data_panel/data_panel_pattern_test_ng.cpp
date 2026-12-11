/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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
#include "gtest/internal/gtest-internal.h"
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"
#include "test/unittest/core/pattern/test_ng.h"

#include "base/geometry/ng/offset_t.h"
#include "base/json/json_util.h"
#include "core/components/common/properties/color.h"
#include "core/components_ng/base/modifier.h"
#include "core/components_ng/base/view_abstract.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/data_panel/data_panel_model_ng.h"
#include "core/components_ng/pattern/data_panel/data_panel_model_static.h"
#include "core/components_ng/pattern/data_panel/data_panel_modifier.h"
#include "core/components_ng/pattern/data_panel/data_panel_paint_property.h"
#include "core/components_ng/pattern/data_panel/data_panel_pattern.h"
#include "core/pipeline/base/constants.h"
#include "core/components/data_panel/data_panel_theme.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {
const std::vector<double> VALUES = { 1.0, 2.0, 3.0, 4.0 };
constexpr double MAX = 200.0;
constexpr double VALUE = 200.0;
const std::vector<double> SINGLE_VALUES = { 1.0 };
const std::vector<double> FULL_VALUES = { 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0 };
const std::vector<double> LONG_VALUES = { 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0 };
constexpr size_t TYPE_LINE = 1;
constexpr float MAX_WIDTH = 400.0f;
constexpr float MAX_HEIGHT = 400.0f;
constexpr double DEFAULT_SHADOW_VALUE = 5.0;
constexpr size_t TYPE_CYCLE = 0;
const SizeF MAX_SIZE(MAX_WIDTH, MAX_HEIGHT);
constexpr float MAX_PERCENT_WIDTH = 200.0f;
constexpr float MAX_PERCENT_HEIGHT = 200.0f;
const SizeF MAX_PERCENT_SIZE(MAX_PERCENT_WIDTH, MAX_PERCENT_HEIGHT);
constexpr float MAX_INFINITE = 1000000.0f;
const SizeF MAX_INFINITE_SIZE(MAX_INFINITE, MAX_INFINITE);
const OffsetF OFFSET = { 1.0f, 1.0f };
} // namespace

class DataPanelTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void GradientColorSet(std::vector<Gradient>& valueColors, const int& length);
};

class DataPanelTheme : public Theme {
    DECLARE_ACE_TYPE(DataPanelTheme, Theme);

public:
    DataPanelTheme()
    {
        color.clear();
        for (size_t i = 0; i < MAX_COUNT; i++) {
            color.emplace_back(std::make_pair(Color::BLUE, Color::BLUE));
        }
    }
    ~DataPanelTheme() override = default;

    Dimension GetThickness() const
    {
        return 20.0_vp;
    }

    std::vector<std::pair<Color, Color>> GetColorsArray() const
    {
        return color;
    }

private:
    std::vector<std::pair<Color, Color>> color;
};

/**
 * @tc.name: DataPanelPatternTest001
 * @tc.desc: Test UpdateTrackBackground
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelPatternTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create data panel and get frameNode
     */
    DataPanelModelNG dataPanel;
    dataPanel.Create(VALUES, MAX, TYPE_LINE);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step2. get pattern and test UpdateTrackBackground
     */
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);

    Color testColor = Color::RED;
    pattern->UpdateTrackBackground(testColor, true); // isFirstLoad = true

    /**
     * @tc.expected: step3. property updated and node marked dirty when rerenderable
     */
    auto paintProperty = frameNode->GetPaintProperty<DataPanelPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    EXPECT_EQ(paintProperty->GetTrackBackground(), testColor);

    // Test with isFirstLoad = false
    Color testColor2 = Color::BLUE;
    pattern->UpdateTrackBackground(testColor2, false);
    EXPECT_EQ(paintProperty->GetTrackBackground(), testColor); // should not update
}

/**
 * @tc.name: DataPanelPatternTest002
 * @tc.desc: Test UpdateStrokeWidth
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelPatternTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create data panel and get frameNode
     */
    DataPanelModelNG dataPanel;
    dataPanel.Create(VALUES, MAX, TYPE_LINE);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step2. get pattern and test UpdateStrokeWidth
     */
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);

    CalcDimension strokeWidth(VALUE);
    pattern->UpdateStrokeWidth(strokeWidth, true); // isFirstLoad = true

    /**
     * @tc.expected: step3. property updated and node marked dirty when rerenderable
     */
    auto paintProperty = frameNode->GetPaintProperty<DataPanelPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    EXPECT_EQ(paintProperty->GetStrokeWidth(), strokeWidth);

    // Test with isFirstLoad = false
    CalcDimension strokeWidth2(VALUE);
    pattern->UpdateStrokeWidth(strokeWidth2, false);
    EXPECT_EQ(paintProperty->GetStrokeWidth(), strokeWidth); // should not update
}

/**
 * @tc.name: DataPanelModelNgTest001
 * @tc.desc: Test OnColorModeChange
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelModelNgTest001, TestSize.Level1)
{
    DataPanelModelNG dataPanelModelNG;
    dataPanelModelNG.Create(VALUES, MAX, TYPE_CYCLE);
    int length = 3;
    std::vector<Gradient> valueColors;
    GradientColorSet(valueColors, length);
    DataPanelShadow shadowOption { true, DEFAULT_SHADOW_VALUE, DEFAULT_SHADOW_VALUE, DEFAULT_SHADOW_VALUE,
        valueColors };
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    dataPanelModelNG.SetShadowOption(frameNode, shadowOption);
    dataPanelModelNG.SetValueColors(frameNode, valueColors);

    DataPanelResourceType jsResourceType = DataPanelResourceType::TRACK_BACKGROUND_COLOR;
    dataPanelModelNG.CreateWithResourceObj(frameNode, jsResourceType, nullptr);
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);
    int32_t colorMode = static_cast<int32_t>(ColorMode::DARK);
    pattern->OnColorModeChange(colorMode);
    RefPtr<ResourceObject> resourceObject = AceType::MakeRefPtr<ResourceObject>("", "", -1);
    dataPanelModelNG.CreateWithResourceObj(frameNode, jsResourceType, resourceObject);
    pattern->OnColorModeChange(colorMode);

    DataPanelResourceType jsResourceType1 = DataPanelResourceType::STROKE_WIDTH;
    dataPanelModelNG.CreateWithResourceObj(frameNode, jsResourceType1, resourceObject);
    pattern->OnColorModeChange(colorMode);

    DataPanelResourceType jsResourceType2 = DataPanelResourceType::VALUE_COLORS;
    dataPanelModelNG.CreateWithResourceObj(frameNode, jsResourceType2, resourceObject);
    auto layoutProperty = frameNode->GetLayoutProperty();
    auto dataPanelPaintProperty = frameNode->GetPaintProperty<DataPanelPaintProperty>();
    ASSERT_NE(dataPanelPaintProperty, nullptr);
    EXPECT_EQ(dataPanelPaintProperty->GetValueColorsValue(), valueColors);

    ResourceObjectParams params { .value = "test", .type = ResourceObjectParamType::STRING };
    std::vector<ResourceObjectParams> resObjParamsList;
    resObjParamsList.push_back(params);
    RefPtr<ResourceObject> resObjId =
        AceType::MakeRefPtr<ResourceObject>(-1, 100001, resObjParamsList, "com.example.test", "entry", 100000);
    dataPanelModelNG.CreateWithResourceObj(frameNode, jsResourceType, resObjId);
    pattern->OnColorModeChange(colorMode);
    EXPECT_EQ(dataPanelPaintProperty->GetValueColorsValue(), valueColors);
}

/**
 * @tc.name: DataPanelPatternTest003
 * @tc.desc: Test OnColorConfigurationUpdate
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelPatternTest003, TestSize.Level1)
{
    DataPanelModelNG dataPanelModelNG;
    dataPanelModelNG.Create(VALUES, MAX, TYPE_CYCLE);
    Dimension strokeWidth = 100.0_vp;
    dataPanelModelNG.SetStrokeWidth(strokeWidth);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto dataPanelPaintProperty = frameNode->GetPaintProperty<DataPanelPaintProperty>();
    ASSERT_NE(dataPanelPaintProperty, nullptr);
    EXPECT_EQ(dataPanelPaintProperty->GetStrokeWidthValue(), strokeWidth);

    g_isConfigChangePerform = false;
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnColorConfigurationUpdate();
    ASSERT_EQ(dataPanelPaintProperty->GetStrokeWidthValue(), strokeWidth);

    g_isConfigChangePerform = true;
    dataPanelPaintProperty->UpdateTrackBackgroundSetByUser(true);
    dataPanelPaintProperty->UpdateStrokeWidthSetByUser(true);
    pattern->OnColorConfigurationUpdate();
    ASSERT_EQ(dataPanelPaintProperty->GetStrokeWidthValue(), strokeWidth);

    dataPanelPaintProperty->UpdateTrackBackgroundSetByUser(false);
    dataPanelPaintProperty->UpdateStrokeWidthSetByUser(false);
    pattern->OnColorConfigurationUpdate();
    ASSERT_EQ(dataPanelPaintProperty->GetStrokeWidthValue(), strokeWidth);
}

/**
 * @tc.name: DataPanelPatternTest060
 * @tc.desc: Test LayoutPolicy
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelPatternTest060, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create data panel and get frameNode
     */
    DataPanelModelNG dataPanel;
    dataPanel.Create(VALUES, MAX, TYPE_LINE);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step2. get pattern and test UpdateTrackBackground
     */
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    EXPECT_TRUE(pattern->IsEnableMatchParent());
    EXPECT_TRUE(pattern->IsEnableFix());
}

/**
 * @tc.name: DataPanelSetValuesTest001
 * @tc.desc: Test DataPanel Modifier SetValues
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelSetValuesTest001, TestSize.Level0)
{
    /**
     * case 1:sum of value = max ,max > 0
     * values ={10.0f,10.0f} max = 20.0f
     */
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto dataPanelTheme = AceType::MakeRefPtr<OHOS::Ace::DataPanelTheme>();
    dataPanelTheme->percentageColors_ = { { Color::WHITE, Color::BLACK }, { Color::WHITE, Color::BLACK },
        { Color::WHITE, Color::BLACK } };
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(dataPanelTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(dataPanelTheme));
    // Create a FrameNode and obtain its pattern so the modifier has a valid host
    DataPanelModelNG dataPanel;
    std::vector<double> initValuesForNode = { 1.0 };
    dataPanel.Create(initValuesForNode, MAX, TYPE_LINE);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);
    WeakPtr<Pattern> weakPattern(pattern);
    DataPanelModifier dataPanelModifier(weakPattern);
    dataPanelModifier.SetMax(20.0f);
    std::vector<double> VALUES = { 10.0f, 10.0f };
    dataPanelModifier.SetValues(VALUES);
    EXPECT_EQ(dataPanelModifier.GetValuesCount(), 2.0f);
}

/**
 * @tc.name: DataPanelSetValuesTest002
 * @tc.desc: Test DataPanel Modifier SetValues
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelSetValuesTest002, TestSize.Level0)
{
    /**
     * case 1:sum of value = max ,max > 0
     * values ={10.0f,10.0f} max = 20.0f
     */
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto dataPanelTheme = AceType::MakeRefPtr<OHOS::Ace::DataPanelTheme>();
    dataPanelTheme->percentageColors_ = { { Color::WHITE, Color::BLACK }, { Color::WHITE, Color::BLACK },
        { Color::WHITE, Color::BLACK } };
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(dataPanelTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(dataPanelTheme));
    // Create a FrameNode and obtain its pattern so the modifier has a valid host
    {
        DataPanelModelNG dataPanel;
        std::vector<double> initValuesForNode = { 1.0 };
        dataPanel.Create(initValuesForNode, MAX, TYPE_LINE);
    }
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);
    WeakPtr<Pattern> weakPattern(pattern);
    DataPanelModifier dataPanelModifier(weakPattern);
    dataPanelModifier.SetMax(20.0f);
    EXPECT_EQ(dataPanelModifier.GetValuesCount(), 0.0f);
}

/**
 * @tc.name: DataPanelSetValuesTest003
 * @tc.desc: Test DataPanel Modifier SetValues
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelSetValuesTest003, TestSize.Level0)
{
    /**
     * case 1:sum of value = max ,max > 0
     * values ={10.0f,10.0f} max = 20.0f
     */
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto dataPanelTheme = AceType::MakeRefPtr<OHOS::Ace::DataPanelTheme>();
    dataPanelTheme->percentageColors_ = { { Color::WHITE, Color::BLACK }, { Color::WHITE, Color::BLACK },
        { Color::WHITE, Color::BLACK } };
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(dataPanelTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(dataPanelTheme));
    // Create a FrameNode and obtain its pattern so the modifier has a valid host
    DataPanelModelNG dataPanel;
    std::vector<double> initValuesForNode = { 1.0 };
    dataPanel.Create(initValuesForNode, MAX, TYPE_LINE);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);
    WeakPtr<Pattern> weakPattern(pattern);
    DataPanelModifier dataPanelModifier(weakPattern);
    dataPanelModifier.SetMax(20.0f);
    std::vector<double> VALUES = { 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f };
    dataPanelModifier.SetValues(VALUES);
    EXPECT_EQ(dataPanelModifier.GetValuesCount(), 9.0f);
}

/**
 * @tc.name: DataPanelLayoutStaticTest001
 * @tc.desc: Test DataPanel Static Create
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelStaticTest001, TestSize.Level0)
{
    /**
     * @tc.steps: step1. create datapnel and get frameNode.
     */
    auto* stack = ViewStackProcessor::GetInstance();
    auto nodeId = stack->ClaimNodeId();
    DataPanelModelStatic dataPanel;
    auto frameNode = dataPanel.CreateFrameNode(nodeId);
    EXPECT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step2. create frameNode to get layout properties and paint properties.
     * @tc.expected: step2. related function is called.
     */
    auto layoutProperty = frameNode->GetLayoutProperty();
    EXPECT_NE(layoutProperty, nullptr);
    auto dataPanelPaintProperty = frameNode->GetPaintProperty<DataPanelPaintProperty>();
    EXPECT_NE(dataPanelPaintProperty, nullptr);

    /**
     * @tc.steps: step3. get value from dataPanelPaintProperty.
     * @tc.expected: step3. the value is the same with setting.
     */
    dataPanel.SetMax(frameNode.GetRawPtr(), MAX);
    dataPanel.SetValues(frameNode.GetRawPtr(), VALUES);
    dataPanel.SetType(frameNode.GetRawPtr(), TYPE_CYCLE);
    EXPECT_TRUE(dataPanelPaintProperty->HasMax());
    EXPECT_TRUE(dataPanelPaintProperty->HasValues());
    EXPECT_TRUE(dataPanelPaintProperty->HasDataPanelType());
    EXPECT_EQ(dataPanelPaintProperty->GetMaxValue(), MAX);
    EXPECT_EQ(dataPanelPaintProperty->GetValuesValue(), VALUES);
    EXPECT_EQ(dataPanelPaintProperty->GetDataPanelTypeValue(), TYPE_CYCLE);
}

/**
 * @tc.name: DataPanelPatternDumpInfoTest001
 * @tc.desc: Test DataPanelPattern::DumpInfo does not crash and covers circle type.
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelPatternDumpInfoTest001, TestSize.Level0)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto dataPanelTheme = AceType::MakeRefPtr<OHOS::Ace::DataPanelTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(dataPanelTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(dataPanelTheme));

    DataPanelModelNG dataPanel;
    dataPanel.Create(VALUES, MAX, TYPE_CYCLE);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<DataPanelPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);

    // DumpInfo should not crash with circle type, default effect/shadow on.
    pattern->DumpInfo();
    EXPECT_EQ(paintProperty->GetDataPanelType().value_or(0), TYPE_CYCLE);
}

/**
 * @tc.name: DataPanelPatternDumpInfoTest002
 * @tc.desc: Test DataPanelPattern::DumpInfo with line type, closeEffect and custom properties.
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelPatternDumpInfoTest002, TestSize.Level0)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto dataPanelTheme = AceType::MakeRefPtr<OHOS::Ace::DataPanelTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(dataPanelTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(dataPanelTheme));

    DataPanelModelNG dataPanel;
    dataPanel.Create(VALUES, MAX, TYPE_LINE);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<DataPanelPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);

    // closeEffect(true) is stored inverted as Effect=false.
    DataPanelModelNG::SetCloseEffect(frameNode.GetRawPtr(), true);
    DataPanelModelNG::SetStrokeWidth(frameNode.GetRawPtr(), 8.0_vp);
    pattern->UpdateTrackBackground(Color::GREEN, true);

    // DumpInfo should not crash with line type and user-set properties.
    pattern->DumpInfo();
    EXPECT_EQ(paintProperty->GetDataPanelType().value_or(0), TYPE_LINE);
    EXPECT_FALSE(paintProperty->GetEffect().value_or(true));
    EXPECT_EQ(paintProperty->GetTrackBackground().value(), Color::GREEN);
}

/**
 * @tc.name: DataPanelPatternDumpInfoJsonTest001
 * @tc.desc: Test DataPanelPattern::DumpInfo(json) outputs structured JSON fields.
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelPatternDumpInfoJsonTest001, TestSize.Level0)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto dataPanelTheme = AceType::MakeRefPtr<OHOS::Ace::DataPanelTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(dataPanelTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(dataPanelTheme));

    DataPanelModelNG dataPanel;
    dataPanel.Create(VALUES, MAX, TYPE_LINE);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);

    // closeEffect(true) is stored inverted as Effect=false.
    DataPanelModelNG::SetCloseEffect(frameNode.GetRawPtr(), true);

    auto json = JsonUtil::Create(true);
    pattern->DumpInfo(json);

    EXPECT_EQ(json->GetString("type"), "DataPanelType.Line");
    EXPECT_EQ(json->GetString("closeEffect"), "true");
    EXPECT_TRUE(json->Contains("values"));
    EXPECT_EQ(json->GetDouble("max"), MAX);
    EXPECT_TRUE(json->Contains("strokeWidth"));
    EXPECT_TRUE(json->Contains("trackBackgroundColor"));
    EXPECT_TRUE(json->Contains("valueColors"));
    EXPECT_TRUE(json->Contains("trackShadow"));
    EXPECT_TRUE(json->Contains("useContentModifier"));
}

/**
 * @tc.name: DataPanelPatternDumpInfoJsonTest002
 * @tc.desc: Test DataPanelPattern::DumpInfo(json) with circle type and default effect.
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelPatternDumpInfoJsonTest002, TestSize.Level0)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto dataPanelTheme = AceType::MakeRefPtr<OHOS::Ace::DataPanelTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(dataPanelTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(dataPanelTheme));

    DataPanelModelNG dataPanel;
    dataPanel.Create(VALUES, MAX, TYPE_CYCLE);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);

    auto json = JsonUtil::Create(true);
    pattern->DumpInfo(json);

    EXPECT_EQ(json->GetString("type"), "DataPanelType.Circle");
    // Default Effect=true → closeEffect=false.
    EXPECT_EQ(json->GetString("closeEffect"), "false");
    EXPECT_TRUE(json->Contains("values"));
}

/**
 * @tc.name: DataPanelPatternDumpInfoTest003
 * @tc.desc: Test DumpInfo with user-set valueColors and shadowOption (covers has_value() true branches).
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelPatternDumpInfoTest003, TestSize.Level0)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto dataPanelTheme = AceType::MakeRefPtr<OHOS::Ace::DataPanelTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(dataPanelTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(dataPanelTheme));

    DataPanelModelNG dataPanel;
    dataPanel.Create(VALUES, MAX, TYPE_CYCLE);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<DataPanelPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);

    // Set user-defined valueColors with gradient (covers GetValueColors().has_value() == true).
    std::vector<Gradient> valueColors;
    Gradient gradient;
    GradientColor start;
    start.SetLinearColor(LinearColor(Color::RED));
    start.SetDimension(Dimension(0.0));
    gradient.AddColor(start);
    GradientColor end;
    end.SetLinearColor(LinearColor(Color::BLUE));
    end.SetDimension(Dimension(1.0));
    gradient.AddColor(end);
    valueColors.push_back(gradient);
    DataPanelModelNG::SetValueColors(frameNode.GetRawPtr(), valueColors);

    // Set user-defined shadowOption with colors (covers GetShadowOption().has_value() == true).
    DataPanelShadow shadow;
    shadow.isShadowVisible = true;
    shadow.radius = 10.0;
    shadow.offsetX = 20.0;
    shadow.offsetY = 30.0;
    shadow.colors = valueColors;
    DataPanelModelNG::SetShadowOption(frameNode.GetRawPtr(), shadow);

    pattern->DumpInfo();
    EXPECT_TRUE(paintProperty->GetShadowOption().has_value());
    EXPECT_TRUE(paintProperty->GetValueColors().has_value());
}

/**
 * @tc.name: DataPanelPatternDumpInfoTest004
 * @tc.desc: Test DumpInfo with empty values (covers GetValues().has_value() == false).
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelPatternDumpInfoTest004, TestSize.Level0)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto dataPanelTheme = AceType::MakeRefPtr<OHOS::Ace::DataPanelTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(dataPanelTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(dataPanelTheme));

    DataPanelModelNG dataPanel;
    dataPanel.Create(VALUES, MAX, TYPE_CYCLE);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<DataPanelPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);

    // Reset values to test the empty-values branch.
    paintProperty->ResetValues();
    EXPECT_FALSE(paintProperty->GetValues().has_value());

    pattern->DumpInfo();
}

/**
 * @tc.name: DataPanelPatternDumpInfoJsonTest003
 * @tc.desc: Test DumpInfo(json) with user-set valueColors and shadowOption.
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelPatternDumpInfoJsonTest003, TestSize.Level0)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto dataPanelTheme = AceType::MakeRefPtr<OHOS::Ace::DataPanelTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(dataPanelTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(dataPanelTheme));

    DataPanelModelNG dataPanel;
    dataPanel.Create(VALUES, MAX, TYPE_LINE);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);

    // Set user-defined valueColors and shadowOption.
    std::vector<Gradient> valueColors;
    Gradient gradient;
    GradientColor start;
    start.SetLinearColor(LinearColor(Color::RED));
    start.SetDimension(Dimension(0.0));
    gradient.AddColor(start);
    GradientColor end;
    end.SetLinearColor(LinearColor(Color::BLUE));
    end.SetDimension(Dimension(1.0));
    gradient.AddColor(end);
    valueColors.push_back(gradient);
    DataPanelModelNG::SetValueColors(frameNode.GetRawPtr(), valueColors);

    DataPanelShadow shadow;
    shadow.isShadowVisible = false;
    shadow.radius = 15.0;
    shadow.offsetX = 25.0;
    shadow.offsetY = 35.0;
    shadow.colors = valueColors;
    DataPanelModelNG::SetShadowOption(frameNode.GetRawPtr(), shadow);

    auto json = JsonUtil::Create(true);
    pattern->DumpInfo(json);

    EXPECT_TRUE(json->Contains("valueColors"));
    EXPECT_TRUE(json->Contains("trackShadow"));
    auto shadowJson = json->GetValue("trackShadow");
    ASSERT_TRUE(shadowJson != nullptr);
    EXPECT_EQ(shadowJson->GetString("visible"), "false");
    EXPECT_EQ(shadowJson->GetDouble("radius"), 15.0);
    EXPECT_EQ(shadowJson->GetDouble("offsetX"), 25.0);
    EXPECT_EQ(shadowJson->GetDouble("offsetY"), 35.0);
    EXPECT_TRUE(shadowJson->Contains("colors"));
}

/**
 * @tc.name: DataPanelPatternDumpInfoTest005
 * @tc.desc: Test DumpInfo with content modifier set (covers UseContentModifier() == true).
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelPatternDumpInfoTest005, TestSize.Level0)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto dataPanelTheme = AceType::MakeRefPtr<OHOS::Ace::DataPanelTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(dataPanelTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(dataPanelTheme));

    DataPanelModelNG dataPanel;
    dataPanel.Create(VALUES, MAX, TYPE_CYCLE);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);

    // Set a builder func that returns a real FrameNode, then trigger OnModifyDone
    // to set contentModifierNode_ (covers UseContentModifier() == true).
    auto builder = [](const DataPanelConfiguration& config) -> RefPtr<FrameNode> {
        return FrameNode::CreateFrameNode("content", 100, AceType::MakeRefPtr<Pattern>());
    };
    pattern->SetBuilderFunc(std::move(builder));
    pattern->OnModifyDone();
    ASSERT_TRUE(pattern->UseContentModifier());

    pattern->DumpInfo();
}

/**
 * @tc.name: DataPanelPatternDumpInfoJsonTest004
 * @tc.desc: Test DumpInfo(json) with content modifier set (covers UseContentModifier() == true).
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelPatternDumpInfoJsonTest004, TestSize.Level0)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto dataPanelTheme = AceType::MakeRefPtr<OHOS::Ace::DataPanelTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(dataPanelTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(dataPanelTheme));

    DataPanelModelNG dataPanel;
    dataPanel.Create(VALUES, MAX, TYPE_LINE);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);

    auto builder = [](const DataPanelConfiguration& config) -> RefPtr<FrameNode> {
        return FrameNode::CreateFrameNode("content", 101, AceType::MakeRefPtr<Pattern>());
    };
    pattern->SetBuilderFunc(std::move(builder));
    pattern->OnModifyDone();
    ASSERT_TRUE(pattern->UseContentModifier());

    auto json = JsonUtil::Create(true);
    pattern->DumpInfo(json);
    EXPECT_EQ(json->GetString("useContentModifier"), "true");
}

/**
 * @tc.name: DataPanelPatternDumpInfoTest006
 * @tc.desc: Test DumpInfo with empty Gradient (no GradientColor entries) in valueColors and
 *           shadowColors — covers gradientColors.empty() == true in FormatGradientColors.
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelPatternDumpInfoTest006, TestSize.Level0)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto dataPanelTheme = AceType::MakeRefPtr<OHOS::Ace::DataPanelTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(dataPanelTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(dataPanelTheme));

    DataPanelModelNG dataPanel;
    dataPanel.Create(VALUES, MAX, TYPE_CYCLE);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);

    // Set valueColors with an empty Gradient (no GradientColor entries) — covers
    // gradientColors.empty() == true in FormatGradientColors / BuildGradientColorsJson.
    std::vector<Gradient> valueColors;
    valueColors.push_back(Gradient()); // empty gradient, no colors
    DataPanelModelNG::SetValueColors(frameNode.GetRawPtr(), valueColors);

    DataPanelShadow shadow;
    shadow.isShadowVisible = true;
    shadow.colors = valueColors; // shadow colors also empty-gradient
    DataPanelModelNG::SetShadowOption(frameNode.GetRawPtr(), shadow);

    // Text version: exercises FormatGradientColors with empty gradient.
    pattern->DumpInfo();

    // JSON version: exercises BuildGradientColorsJson with empty gradient.
    auto json = JsonUtil::Create(true);
    pattern->DumpInfo(json);
    EXPECT_TRUE(json->Contains("valueColors"));
    EXPECT_TRUE(json->Contains("trackShadow"));
}

/**
 * @tc.name: DataPanelPatternDumpInfoTest007
 * @tc.desc: Test DumpInfo with 2+ gradient colors (covers i > 0 in FormatGradientColors)
 *           and empty values in JSON version (covers GetValues().has_value() == false).
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelPatternDumpInfoTest007, TestSize.Level0)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto dataPanelTheme = AceType::MakeRefPtr<OHOS::Ace::DataPanelTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(dataPanelTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(dataPanelTheme));

    DataPanelModelNG dataPanel;
    dataPanel.Create(VALUES, MAX, TYPE_CYCLE);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<DataPanelPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);

    // Set valueColors with 2+ gradients — covers i > 0 == true in FormatGradientColors.
    std::vector<Gradient> valueColors;
    Gradient g1;
    GradientColor c1;
    c1.SetLinearColor(LinearColor(Color::RED));
    c1.SetDimension(Dimension(0.0));
    g1.AddColor(c1);
    Gradient g2;
    GradientColor c2;
    c2.SetLinearColor(LinearColor(Color::BLUE));
    c2.SetDimension(Dimension(0.0));
    g2.AddColor(c2);
    valueColors.push_back(g1);
    valueColors.push_back(g2);
    DataPanelModelNG::SetValueColors(frameNode.GetRawPtr(), valueColors);

    // Reset values — covers GetValues().has_value() == false in both text and JSON.
    paintProperty->ResetValues();
    EXPECT_FALSE(paintProperty->GetValues().has_value());

    // Text version: exercises FormatGradientColors with i > 0 == true (2 gradients).
    pattern->DumpInfo();

    // JSON version: exercises GetValues().has_value() == false branch.
    auto json = JsonUtil::Create(true);
    pattern->DumpInfo(json);
    EXPECT_TRUE(json->Contains("values"));
    EXPECT_TRUE(json->Contains("valueColors"));
}

/**
 * @tc.name: DataPanelPatternDumpInfoJsonTest005
 * @tc.desc: Test that shadow colors fallback to effective valueColors when shadowOption
 *           is not set (covers the shadow.colors.empty() → GetEffectiveValueColors path).
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelPatternDumpInfoJsonTest005, TestSize.Level0)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto dataPanelTheme = AceType::MakeRefPtr<OHOS::Ace::DataPanelTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(dataPanelTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(dataPanelTheme));

    DataPanelModelNG dataPanel;
    dataPanel.Create(VALUES, MAX, TYPE_LINE);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<DataPanelPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);

    // Set valueColors but NOT shadowOption — shadow.colors should fallback to valueColors.
    std::vector<Gradient> valueColors;
    Gradient gradient;
    GradientColor start;
    start.SetLinearColor(LinearColor(Color::RED));
    start.SetDimension(Dimension(0.0));
    gradient.AddColor(start);
    GradientColor end;
    end.SetLinearColor(LinearColor(Color::BLUE));
    end.SetDimension(Dimension(1.0));
    gradient.AddColor(end);
    valueColors.push_back(gradient);
    DataPanelModelNG::SetValueColors(frameNode.GetRawPtr(), valueColors);

    // shadowOption not set → GetTrackShadowDumpInfo resolves empty colors via GetEffectiveValueColors.
    EXPECT_FALSE(paintProperty->GetShadowOption().has_value());

    auto json = JsonUtil::Create(true);
    pattern->DumpInfo(json);

    // valueColors should contain the user-set gradient.
    EXPECT_TRUE(json->Contains("valueColors"));

    // shadow colors should not be empty — fallback to effective valueColors.
    auto shadowJson = json->GetValue("trackShadow");
    ASSERT_TRUE(shadowJson != nullptr);
    auto colorsJson = shadowJson->GetValue("colors");
    ASSERT_TRUE(colorsJson != nullptr);
    // Colors array should have content (the valueColors gradient), not be empty "[]".
    EXPECT_NE(colorsJson->ToString(), "[]");
}
} // namespace OHOS::Ace::NG
namespace OHOS::Ace::NG {

/**
 * @tc.name: DataPanelStaticAndModifierBattery001
 * @tc.desc: static setters with empty optional and paint method with shadow option
 * @tc.target: data_panel_model_static.cpp:28:1
 * @tc.target: data_panel_model_static.cpp:61:1
 * @tc.target: data_panel_model_static.cpp:71:1
 * @tc.target: data_panel_model_static.cpp:80:1
 * @tc.target: data_panel_model_static.cpp:89:1
 * @tc.target: data_panel_model_static.cpp:98:1
 * @tc.target: data_panel_model_static.cpp:100:0
 * @tc.target: data_panel_pattern.cpp:37:0
 * @tc.target: data_panel_pattern.cpp:52:0
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelStaticAndModifierBattery001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create data panel and get pattern.
     */
    DataPanelModelNG dataPanel;
    dataPanel.Create(VALUES, MAX, TYPE_LINE);
    auto element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);
    auto* rawNode = AceType::RawPtr(frameNode);
    auto paintProperty = frameNode->GetPaintProperty<DataPanelPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);

    /**
     * @tc.steps: step2. Static setters with empty optional values.
     */
    DataPanelModelStatic::SetTrackBackground(rawNode, std::nullopt);
    DataPanelModelStatic::SetStrokeWidth(rawNode, std::nullopt);
    DataPanelModelStatic::SetValueColors(rawNode, std::nullopt);
    DataPanelModelStatic::SetValues(rawNode, std::nullopt);
    DataPanelModelStatic::SetMax(rawNode, std::nullopt);
    DataPanelModelStatic::SetType(rawNode, std::nullopt);

    /**
     * @tc.steps: step3. Non circle type with target api version.
     */
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    DataPanelModelStatic::SetType(rawNode, static_cast<int32_t>(DataPanelType::LINE));

    /**
     * @tc.steps: step4. Paint method with null modifier and shadow option.
     */
    pattern->dataPanelModifier_ = nullptr;
    paintProperty->UpdateShadowOption(DataPanelShadow());
    pattern->CreateNodePaintMethod();
}

/**
 * @tc.name: DataPanelBuilderUpdateBattery003
 * @tc.desc: build content modifier node, update properties with not first load and modifier states
 * @tc.target: data_panel_pattern.cpp:120:0
 * @tc.target: data_panel_pattern.cpp:120:3
 * @tc.target: data_panel_pattern.cpp:144:2
 * @tc.target: data_panel_pattern.cpp:160:2
 * @tc.target: data_panel_modifier.cpp:114:0
 * @tc.target: data_panel_modifier.cpp:129:0
 * @tc.target: data_panel_modifier.cpp:139:0
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelBuilderUpdateBattery003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create data panel and get pattern.
     */
    DataPanelModelNG dataPanel;
    dataPanel.Create(VALUES, MAX, TYPE_LINE);
    auto element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);
    auto* rawNode = AceType::RawPtr(frameNode);

    /**
     * @tc.steps: step2. Build content modifier node with values and builder func.
     */
    DataPanelModelStatic::SetValues(rawNode, std::vector<double> { 1.0, 2.0 });
    pattern->SetBuilderFunc([](const DataPanelConfiguration& config) -> RefPtr<FrameNode> { return nullptr; });
    auto builtNode = pattern->BuildContentModifierNode();
    EXPECT_EQ(builtNode, nullptr);

    /**
     * @tc.steps: step3. Update track background and stroke width with not first load.
     */
    pattern->UpdateTrackBackground(Color::RED, false);
    pattern->UpdateStrokeWidth(CalcDimension(10.0), false);

    /**
     * @tc.steps: step4. Modifier draw and date update states.
     */
    auto modifier = AceType::MakeRefPtr<DataPanelModifier>(pattern);
    Testing::MockCanvas rsCanvas;
    DrawingContext context { rsCanvas, 100.0f, 100.0f };
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    modifier->SetUseContentModifier(true);
    modifier->onDraw(context);
    modifier->SetUseContentModifier(false);
    modifier->UpdateDate();
}
} // namespace OHOS::Ace::NG

namespace OHOS::Ace::NG {

/**
 * @tc.name: DataPanelEffectAndPaintBattery002
 * @tc.desc: effect animation host chains, build content modifier node and update properties
 * @tc.target: data_panel_modifier.cpp:129:0
 * @tc.target: data_panel_modifier.cpp:139:0
 * @tc.target: data_panel_pattern.cpp:120:3
 * @tc.target: data_panel_pattern.cpp:144:2
 * @tc.target: data_panel_pattern.cpp:160:2
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelEffectAndPaintBattery002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create data panel with real pattern.
     */
    DataPanelModelNG dataPanel;
    dataPanel.Create(VALUES, MAX, TYPE_LINE);
    auto element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);

    int32_t backupApiVersion = Container::Current()->GetApiTargetVersion();
    Container::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));

    /**
     * @tc.steps: step2. Effect animation date update with real host chain.
     */
    auto modifier = AceType::MakeRefPtr<DataPanelModifier>(pattern);
    modifier->SetEffect(true);
    modifier->UpdateDate();

    /**
     * @tc.steps: step3. Build content modifier node with values unset.
     */
    DataPanelModelStatic::SetValues(AceType::RawPtr(frameNode), std::nullopt);
    pattern->SetBuilderFunc([](const DataPanelConfiguration& config) -> RefPtr<FrameNode> { return nullptr; });
    EXPECT_EQ(pattern->BuildContentModifierNode(), nullptr);

    /**
     * @tc.steps: step4. Update track background and stroke width with first load.
     */
    pattern->UpdateTrackBackground(Color::RED, true);
    pattern->UpdateStrokeWidth(CalcDimension(10.0), true);
    Container::Current()->SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: DataPanelPaintArcBattery004
 * @tc.desc: paint progress arc combinations
 * @tc.target: data_panel_modifier.cpp:270:1
 * @tc.target: data_panel_modifier.cpp:323:2
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelPaintArcBattery004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create data panel and modifier for paint.
     */
    DataPanelModelNG dataPanel;
    dataPanel.Create(VALUES, MAX, TYPE_LINE);
    auto element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);
    auto modifier = AceType::MakeRefPtr<DataPanelModifier>(pattern);

    /**
     * @tc.steps: step2. Paint progress arc combinations.
     */
    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, AttachPen(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachPen()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, Restore()).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, Save()).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, Rotate(_, _, _)).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, DrawPath(_)).Times(AnyNumber());
    Gradient gradient;
    GradientColor gradientColorStart;
    gradientColorStart.SetColor(Color::RED);
    gradientColorStart.SetDimension(Dimension(0.0));
    gradient.AddColor(gradientColorStart);
    GradientColor gradientColorEnd;
    gradientColorEnd.SetColor(Color::BLUE);
    gradientColorEnd.SetDimension(Dimension(1.0));
    gradient.AddColor(gradientColorEnd);

    ArcData arcData;
    arcData.progressColors = gradient;
    RSPath path;
    RSPath endPath;
    modifier->PaintProgress(rsCanvas, arcData, path, endPath, true);
    modifier->PaintProgress(rsCanvas, arcData, path, endPath, false);
}

/**
 * @tc.name: DataPanelPaintCircleArcBattery005
 * @tc.desc: paint circle progress with last angle and sweep angle combinations
 * @tc.target: data_panel_modifier.cpp:159:0
 * @tc.target: data_panel_modifier.cpp:673:3
 * @tc.target: data_panel_modifier.cpp:716:0
 * @tc.target: data_panel_modifier.cpp:761:1
 * @tc.target: data_panel_modifier.cpp:761:2
 * @tc.type: FUNC
 */
HWTEST_F(DataPanelTestNg, DataPanelPaintCircleArcBattery005, TestSize.Level1)
{
    DataPanelModelNG dataPanel;
    dataPanel.Create(VALUES, MAX, TYPE_LINE);
    auto element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DataPanelPattern>();
    ASSERT_NE(pattern, nullptr);
    auto modifier = AceType::MakeRefPtr<DataPanelModifier>(pattern);

    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, AttachPen(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachPen()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, Restore()).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, Save()).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, Rotate(_, _, _)).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, DrawPath(_)).Times(AnyNumber());
    Gradient gradient;
    GradientColor gradientColorStart;
    gradientColorStart.SetColor(Color::RED);
    gradientColorStart.SetDimension(Dimension(0.0));
    gradient.AddColor(gradientColorStart);
    GradientColor gradientColorEnd;
    gradientColorEnd.SetColor(Color::BLUE);
    gradientColorEnd.SetDimension(Dimension(1.0));
    gradient.AddColor(gradientColorEnd);

    ArcData fullArcData;
    fullArcData.progressColors = gradient;
    fullArcData.radius = 100.0f;
    fullArcData.thickness = 2.0f;
    fullArcData.maxValue = 100.0;
    fullArcData.progressValue = 50.0f;
    fullArcData.lastAngle = 30.0f;
    fullArcData.drawAngle = 240.0f;
    fullArcData.totalDrawAngle = 240.0f;
    modifier->PaintCircleProgress(rsCanvas, fullArcData);
    ArcData zeroLastArcData = fullArcData;
    zeroLastArcData.lastAngle = 0.0f;
    modifier->PaintCircleProgress(rsCanvas, zeroLastArcData);
    ArcData sweepArcData = fullArcData;
    sweepArcData.lastAngle = 0.0f;
    sweepArcData.drawAngle = 360.0f;
    modifier->PaintCircleProgress(rsCanvas, sweepArcData);
}
} // namespace OHOS::Ace::NG
