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

#include "gtest/gtest.h"

#define protected public
#define private public
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/unittest/core/pattern/test_ng.h"

#include "core/components/common/layout/constants.h"
#include "core/components_ng/pattern/container_picker/container_picker_event_hub.h"
#include "core/components_ng/pattern/container_picker/container_picker_layout_property.h"
#include "core/components_ng/pattern/container_picker/container_picker_model.h"
#include "core/components_ng/pattern/container_picker/container_picker_model_static.h"
#include "core/components_ng/pattern/container_picker/container_picker_pattern.h"
#include "core/components_ng/pattern/container_picker/container_picker_theme.h"
#include "core/components_ng/pattern/text/text_pattern.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const int32_t TEST_SELECTED_INDEX = 5;
const int32_t TEST_DISPLAYED_COUNT = 5;
}

class ContainerPickerModelStaticTest : public TestNG {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override {}
    void TearDown() override {}
    RefPtr<FrameNode> CreateContainerPickerNode();
};

void ContainerPickerModelStaticTest::SetUpTestSuite()
{
    TestNG::SetUpTestSuite();
    MockPipelineContext::SetUp();
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto theme = AceType::MakeRefPtr<ContainerPickerTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(theme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(theme));
}

void ContainerPickerModelStaticTest::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    TestNG::TearDownTestSuite();
}

RefPtr<FrameNode> ContainerPickerModelStaticTest::CreateContainerPickerNode()
{
    ContainerPickerModel picker;
    picker.Create();
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    CHECK_NULL_RETURN(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    CHECK_NULL_RETURN(pattern, nullptr);
    pattern->InitDefaultParams();
    return frameNode;
}

/**
 * @tc.name: CreateFrameNodeStaticTest001
 * @tc.desc: Test ContainerPickerModelStatic::CreateFrameNode
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerModelStaticTest, CreateFrameNodeStaticTest001, TestSize.Level1)
{
    int32_t nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto frameNode = ContainerPickerModelStatic::CreateFrameNode(nodeId);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_EQ(frameNode->GetTag(), V2::CONTAINER_PICKER_ETS_TAG);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: SetIndicatorStyleStaticTest001
 * @tc.desc: Test SetIndicatorStyle with null frameNode
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerModelStaticTest, SetIndicatorStyleStaticTest001, TestSize.Level1)
{
    std::optional<PickerIndicatorStyle> style = PickerIndicatorStyle();
    ContainerPickerModelStatic::SetIndicatorStyle(nullptr, style);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: SetIndicatorStyleStaticTest002
 * @tc.desc: Test SetIndicatorStyle with nullopt (reset path)
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerModelStaticTest, SetIndicatorStyleStaticTest002, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);

    PickerIndicatorStyle initStyle;
    initStyle.type = static_cast<int32_t>(PickerIndicatorType::DIVIDER);
    initStyle.strokeWidth = Dimension(10.0);
    initStyle.dividerColor = Color::RED;
    ContainerPickerModelStatic::SetIndicatorStyle(AceType::RawPtr(frameNode), initStyle);

    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_TRUE(layoutProperty->HasIndicatorDividerWidth());

    std::optional<PickerIndicatorStyle> nulloptStyle = std::nullopt;
    ContainerPickerModelStatic::SetIndicatorStyle(AceType::RawPtr(frameNode), nulloptStyle);

    EXPECT_FALSE(layoutProperty->HasIndicatorDividerWidth());
    EXPECT_FALSE(layoutProperty->HasIndicatorDividerColor());
    EXPECT_FALSE(layoutProperty->HasIndicatorStartMargin());
    EXPECT_FALSE(layoutProperty->HasIndicatorEndMargin());
    EXPECT_FALSE(layoutProperty->HasIndicatorBackgroundColor());
    EXPECT_FALSE(layoutProperty->HasIndicatorBorderRadius());
}

/**
 * @tc.name: SetIndicatorStyleStaticTest003
 * @tc.desc: Test SetIndicatorStyle DIVIDER with strokeWidth and dividerColor set
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerModelStaticTest, SetIndicatorStyleStaticTest003, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);

    PickerIndicatorStyle style;
    style.type = static_cast<int32_t>(PickerIndicatorType::DIVIDER);
    style.strokeWidth = Dimension(10.0);
    style.dividerColor = Color::RED;

    ContainerPickerModelStatic::SetIndicatorStyle(AceType::RawPtr(frameNode), style);

    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_TRUE(layoutProperty->HasIndicatorDividerWidth());
    EXPECT_EQ(layoutProperty->GetIndicatorDividerWidthValue(), Dimension(10.0));
    EXPECT_TRUE(layoutProperty->HasIndicatorDividerColor());
    EXPECT_EQ(layoutProperty->GetIndicatorDividerColorValue(), Color::RED);
    EXPECT_FALSE(layoutProperty->HasIndicatorStartMargin());
    EXPECT_FALSE(layoutProperty->HasIndicatorEndMargin());
}

/**
 * @tc.name: SetIndicatorStyleStaticTest004
 * @tc.desc: Test SetIndicatorStyle DIVIDER with startMargin and endMargin set
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerModelStaticTest, SetIndicatorStyleStaticTest004, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);

    PickerIndicatorStyle style;
    style.type = static_cast<int32_t>(PickerIndicatorType::DIVIDER);
    style.startMargin = Dimension(5.0);
    style.endMargin = Dimension(8.0);

    ContainerPickerModelStatic::SetIndicatorStyle(AceType::RawPtr(frameNode), style);

    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_FALSE(layoutProperty->HasIndicatorDividerWidth());
    EXPECT_FALSE(layoutProperty->HasIndicatorDividerColor());
    EXPECT_TRUE(layoutProperty->HasIndicatorStartMargin());
    EXPECT_EQ(layoutProperty->GetIndicatorStartMarginValue(), Dimension(5.0));
    EXPECT_TRUE(layoutProperty->HasIndicatorEndMargin());
    EXPECT_EQ(layoutProperty->GetIndicatorEndMarginValue(), Dimension(8.0));
}

/**
 * @tc.name: SetIndicatorStyleStaticTest005
 * @tc.desc: Test SetIndicatorStyle BACKGROUND with backgroundColor set
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerModelStaticTest, SetIndicatorStyleStaticTest005, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);

    PickerIndicatorStyle style;
    style.type = static_cast<int32_t>(PickerIndicatorType::BACKGROUND);
    style.backgroundColor = Color::BLUE;

    ContainerPickerModelStatic::SetIndicatorStyle(AceType::RawPtr(frameNode), style);

    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_TRUE(layoutProperty->HasIndicatorBackgroundColor());
    EXPECT_EQ(layoutProperty->GetIndicatorBackgroundColorValue(), Color::BLUE);
    EXPECT_FALSE(layoutProperty->HasIndicatorBorderRadius());
}

/**
 * @tc.name: SetIndicatorStyleStaticTest006
 * @tc.desc: Test SetIndicatorStyle BACKGROUND with borderRadius set
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerModelStaticTest, SetIndicatorStyleStaticTest006, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);

    PickerIndicatorStyle style;
    style.type = static_cast<int32_t>(PickerIndicatorType::BACKGROUND);
    BorderRadiusProperty borderRadius;
    borderRadius.radiusTopLeft = Dimension(5.0);
    style.borderRadius = borderRadius;

    ContainerPickerModelStatic::SetIndicatorStyle(AceType::RawPtr(frameNode), style);

    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_FALSE(layoutProperty->HasIndicatorBackgroundColor());
    EXPECT_TRUE(layoutProperty->HasIndicatorBorderRadius());
}

/**
 * @tc.name: SetIndicatorStyleStaticTest007
 * @tc.desc: Test SetIndicatorStyle with invalid type
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerModelStaticTest, SetIndicatorStyleStaticTest007, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);

    PickerIndicatorStyle style;
    style.type = 999;

    ContainerPickerModelStatic::SetIndicatorStyle(AceType::RawPtr(frameNode), style);

    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_FALSE(layoutProperty->HasIndicatorDividerWidth());
    EXPECT_FALSE(layoutProperty->HasIndicatorBackgroundColor());
}

/**
 * @tc.name: SetSelectedIndexStaticTest001
 * @tc.desc: Test SetSelectedIndex with null frameNode
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerModelStaticTest, SetSelectedIndexStaticTest001, TestSize.Level1)
{
    ContainerPickerModelStatic::SetSelectedIndex(nullptr, TEST_SELECTED_INDEX);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: SetSelectedIndexStaticTest002
 * @tc.desc: Test SetSelectedIndex first set (HasSelectedIndex false)
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerModelStaticTest, SetSelectedIndexStaticTest002, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);

    ContainerPickerModelStatic::SetSelectedIndex(AceType::RawPtr(frameNode), TEST_SELECTED_INDEX);

    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_TRUE(layoutProperty->HasSelectedIndex());
    EXPECT_EQ(layoutProperty->GetSelectedIndexValue(), TEST_SELECTED_INDEX);
}

/**
 * @tc.name: SetSelectedIndexStaticTest003
 * @tc.desc: Test SetSelectedIndex second set (HasSelectedIndex true)
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerModelStaticTest, SetSelectedIndexStaticTest003, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);

    ContainerPickerModelStatic::SetSelectedIndex(AceType::RawPtr(frameNode), 0);
    ContainerPickerModelStatic::SetSelectedIndex(AceType::RawPtr(frameNode), TEST_SELECTED_INDEX);

    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetSelectedIndexValue(), TEST_SELECTED_INDEX);
}

/**
 * @tc.name: SetCanLoopStaticTest001
 * @tc.desc: Test SetCanLoop with null and normal
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerModelStaticTest, SetCanLoopStaticTest001, TestSize.Level1)
{
    ContainerPickerModelStatic::SetCanLoop(nullptr, true);
    EXPECT_TRUE(true);

    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);

    ContainerPickerModelStatic::SetCanLoop(AceType::RawPtr(frameNode), false);
    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_TRUE(layoutProperty->HasCanLoop());
    EXPECT_FALSE(layoutProperty->GetCanLoopValue());

    ContainerPickerModelStatic::SetCanLoop(AceType::RawPtr(frameNode), true);
    EXPECT_TRUE(layoutProperty->GetCanLoopValue());
}

/**
 * @tc.name: SetEnableHapticFeedbackStaticTest001
 * @tc.desc: Test SetEnableHapticFeedback with null and normal
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerModelStaticTest, SetEnableHapticFeedbackStaticTest001, TestSize.Level1)
{
    ContainerPickerModelStatic::SetEnableHapticFeedback(nullptr, true);
    EXPECT_TRUE(true);

    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);

    ContainerPickerModelStatic::SetEnableHapticFeedback(AceType::RawPtr(frameNode), false);
    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_TRUE(layoutProperty->HasEnableHapticFeedback());
    EXPECT_FALSE(layoutProperty->GetEnableHapticFeedbackValue());

    ContainerPickerModelStatic::SetEnableHapticFeedback(AceType::RawPtr(frameNode), true);
    EXPECT_TRUE(layoutProperty->GetEnableHapticFeedbackValue());
}

/**
 * @tc.name: SetEventsStaticTest001
 * @tc.desc: Test SetOnChange, SetOnScrollStop, SetChangeEvent with null and normal
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerModelStaticTest, SetEventsStaticTest001, TestSize.Level1)
{
    ContainerPickerChangeEvent callback = [](const double&) {};
    ContainerPickerModelStatic::SetOnChange(nullptr, std::move(callback));
    ContainerPickerModelStatic::SetOnScrollStop(nullptr, std::move(callback));
    ContainerPickerModelStatic::SetChangeEvent(nullptr, std::move(callback));
    EXPECT_TRUE(true);

    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto eventHub = frameNode->GetEventHub<ContainerPickerEventHub>();
    ASSERT_NE(eventHub, nullptr);

    double onChangeResult = -1.0;
    ContainerPickerModelStatic::SetOnChange(
        AceType::RawPtr(frameNode), [&onChangeResult](const double& index) { onChangeResult = index; });
    eventHub->FireChangeEvent(17.0);
    EXPECT_EQ(onChangeResult, 17.0);

    double onScrollStopResult = -1.0;
    ContainerPickerModelStatic::SetOnScrollStop(
        AceType::RawPtr(frameNode), [&onScrollStopResult](const double& index) { onScrollStopResult = index; });
    eventHub->FireScrollStopEvent(23.0);
    EXPECT_EQ(onScrollStopResult, 23.0);

    double changeEventResult = -1.0;
    ContainerPickerModelStatic::SetChangeEvent(
        AceType::RawPtr(frameNode), [&changeEventResult](const double& index) { changeEventResult = index; });
    eventHub->FireChangeEvent(42.0);
    EXPECT_EQ(changeEventResult, 42.0);
}

/**
 * @tc.name: SetSizePropsStaticTest001
 * @tc.desc: Test SetDisplayedItemCount and SetItemHeight
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerModelStaticTest, SetSizePropsStaticTest001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);

    ContainerPickerModelStatic::SetDisplayedItemCount(AceType::RawPtr(frameNode), TEST_DISPLAYED_COUNT);
    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_TRUE(layoutProperty->HasDisplayedItemCount());
    EXPECT_EQ(layoutProperty->GetDisplayedItemCountValue(), TEST_DISPLAYED_COUNT);

    Dimension testHeight(50.0);
    ContainerPickerModelStatic::SetItemHeight(AceType::RawPtr(frameNode), testHeight);
    EXPECT_TRUE(layoutProperty->HasItemHeight());
    EXPECT_EQ(layoutProperty->GetItemHeightValue(), testHeight);
}

/**
 * @tc.name: NullPatternStaticTest001
 * @tc.desc: Test static methods with non-ContainerPicker FrameNode (null pattern/eventHub)
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerModelStaticTest, NullPatternStaticTest001, TestSize.Level1)
{
    auto textNode = FrameNode::CreateFrameNode(
        "Text", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(textNode, nullptr);

    ContainerPickerModelStatic::SetSelectedIndex(AceType::RawPtr(textNode), 0);

    PickerIndicatorStyle style;
    style.type = static_cast<int32_t>(PickerIndicatorType::DIVIDER);
    std::optional<PickerIndicatorStyle> styleOpt = style;
    ContainerPickerModelStatic::SetIndicatorStyle(AceType::RawPtr(textNode), styleOpt);

    ContainerPickerChangeEvent callback1 = [](const double&) {};
    ContainerPickerModelStatic::SetOnChange(AceType::RawPtr(textNode), std::move(callback1));

    ContainerPickerChangeEvent callback2 = [](const double&) {};
    ContainerPickerModelStatic::SetOnScrollStop(AceType::RawPtr(textNode), std::move(callback2));

    ContainerPickerChangeEvent callback3 = [](const double&) {};
    ContainerPickerModelStatic::SetChangeEvent(AceType::RawPtr(textNode), std::move(callback3));

    EXPECT_TRUE(true);
}
} // namespace OHOS::Ace::NG
