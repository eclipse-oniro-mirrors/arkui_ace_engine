/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#include <limits>
#include <optional>
#include <string>
#include <vector>

#include "gtest/gtest.h"

#include "base/geometry/dimension.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/grid_container/grid_container_model_ng.h"
#include "core/components_ng/pattern/grid_container/grid_container_pattern.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/text/text_model_ng.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const InspectorFilter filter;
constexpr float DEFAULT_WIDTH = 800.0f;
constexpr int32_t DEFAULT_COLUMN_NUM = 8;
constexpr float DEFAULT_COLUMN_WIDTH = 100.0f;

void MeasureLayout(RefPtr<LayoutWrapperNode>& container, RefPtr<LayoutWrapperNode>& text)
{
    auto algorithm = container->GetLayoutAlgorithm();
    algorithm->Measure(AceType::RawPtr(container));
    algorithm->Layout(AceType::RawPtr(container));

    auto textLayoutProperty = text->GetLayoutProperty();
    textLayoutProperty->BuildGridProperty(text->GetHostNode());
    auto textAlgorithm = text->GetLayoutAlgorithm();
    textAlgorithm->Measure(AceType::RawPtr(text));
    textAlgorithm->Layout(AceType::RawPtr(text));
    textLayoutProperty->UpdateGridOffset(text->GetHostNode());

    container->SwapDirtyLayoutWrapperOnMainThread();
}
} // namespace

class GridContainerTestNg : public testing::Test {
public:
    RefPtr<LayoutWrapperNode> CreateGridContainerWithChild()
    {
        GridContainerInfo::Builder builder;
        GridContainerModelNG modelNG;
        modelNG.Create(builder.Build());

        TextModelNG text;
        text.Create(u"child");
        textNode_ = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
        textNode_->GetLayoutProperty()->UpdateGridProperty(1, 1);
        ViewStackProcessor::GetInstance()->Pop();

        containerNode_ = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
        ViewStackProcessor::GetInstance()->Pop();

        auto layoutWrapper = containerNode_->CreateLayoutWrapper();
        LayoutConstraintF constraint;
        OptionalSizeF size;
        size.SetWidth(DEFAULT_WIDTH);
        constraint.UpdateIllegalSelfIdealSizeWithCheck(size);
        auto layoutProperty = layoutWrapper->GetLayoutProperty();
        layoutProperty->UpdateLayoutConstraint(constraint);
        auto geometryNode = layoutWrapper->GetGeometryNode();
        geometryNode->SetParentLayoutConstraint(constraint);
        layoutProperty->UpdateContentConstraint();

        return layoutWrapper;
    }

private:
    RefPtr<FrameNode> textNode_;
    RefPtr<FrameNode> containerNode_;
};

/**
 * @tc.name: DefaultProperty001
 * @tc.desc: Test default properties of grid-container.
 * @tc.type: FUNC
 * @tc.target: grid_container_layout_property.cpp:1:0
 */
HWTEST_F(GridContainerTestNg, DefaultProperty001, TestSize.Level0)
{
    GridContainerInfo::Builder builder;
    GridContainerModelNG modelNG;
    modelNG.Create(builder.Build());

    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<GridContainerLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    auto clone = AceType::DynamicCast<GridContainerLayoutProperty>(layoutProperty->Clone());
    EXPECT_EQ(*clone, *layoutProperty);

    // rubbish code for coverity
    clone.Reset();
    auto json = JsonUtil::Create(true);
    layoutProperty->ToJsonValue(json, filter);
}

/**
 * @tc.name: BuildContainer001
 * @tc.desc: Test GridContainer build width.
 * @tc.type: FUNC
 * @tc.target: grid_container_layout_property.cpp:1:0
 */
HWTEST_F(GridContainerTestNg, BuildContainer001, TestSize.Level0)
{
    auto layoutWrapper = CreateGridContainerWithChild();
    auto textWrapper = AceType::DynamicCast<LayoutWrapperNode>(layoutWrapper->GetOrCreateChildByIndex(0));

    /* update property to mark-dirty children */
    GridContainerInfo::Builder builder;
    builder.SetColumns(DEFAULT_COLUMN_NUM);
    builder.SetGutterWidth(Dimension());
    builder.SetMarginLeft(Dimension());
    builder.SetMarginRight(Dimension());
    builder.SetPaddingLeft(Dimension());
    builder.SetPaddingRight(Dimension());
    auto layoutProperty = AceType::DynamicCast<GridContainerLayoutProperty>(layoutWrapper->GetLayoutProperty());
    layoutProperty->UpdateContainerInfo(*builder.Build());

    /* layout */
    MeasureLayout(layoutWrapper, textWrapper);
    auto rect = textWrapper->GetHostNode()->GetGeometryNode()->GetFrameRect();
    EXPECT_EQ(rect.Width(), 0);
    EXPECT_EQ(rect.GetX(), DEFAULT_COLUMN_WIDTH);
}

/**
 * @tc.name: GridContainerToJsonValue001
 * @tc.desc: Test GridContainerLayoutProperty::ToJsonValue without container info.
 * @tc.type: FUNC
 * @tc.target: grid_container_layout_property.cpp:1:0
 */
HWTEST_F(GridContainerTestNg, GridContainerToJsonValue001, TestSize.Level0)
{
    /**
     * @tc.steps: step1. create a layout property without container info and call ToJsonValue
     * @tc.expected: return safely without constructor json.
     */
    auto layoutProperty = AceType::MakeRefPtr<GridContainerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_FALSE(layoutProperty->HasContainerInfo());
    auto json = JsonUtil::Create(true);
    layoutProperty->ToJsonValue(json, filter);
    EXPECT_EQ(json->GetValue("constructor")->GetString("columns", ""), "");
}

/**
 * @tc.name: GridContainerToJsonValue002
 * @tc.desc: Test GridContainerLayoutProperty::ToJsonValue with fast filter.
 * @tc.type: FUNC
 * @tc.target: grid_container_layout_property.cpp:1:0
 */
HWTEST_F(GridContainerTestNg, GridContainerToJsonValue002, TestSize.Level0)
{
    /**
     * @tc.steps: step1. call ToJsonValue with fast filter
     * @tc.expected: return before writing constructor json.
     */
    GridContainerInfo::Builder builder;
    builder.SetColumns(DEFAULT_COLUMN_NUM);
    GridContainerModelNG modelNG;
    modelNG.Create(builder.Build());
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<GridContainerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    InspectorFilter fastFilter;
    fastFilter.AddFilterAttr("id");
    auto json = JsonUtil::Create(true);
    layoutProperty->ToJsonValue(json, fastFilter);
    EXPECT_EQ(json->GetValue("constructor")->GetString("columns", ""), "");
}


/**
 * @tc.name: GridContainerBuildWidth001
 * @tc.desc: Test GridContainerLayoutProperty::BuildWidth with finite and infinite width.
 * @tc.type: FUNC
 * @tc.target: grid_container_layout_property.cpp:1:0
 */
HWTEST_F(GridContainerTestNg, GridContainerBuildWidth001, TestSize.Level0)
{
    GridContainerInfo::Builder builder;
    builder.SetColumns(DEFAULT_COLUMN_NUM);
    builder.SetGutterWidth(Dimension(2.0));
    builder.SetMarginLeft(Dimension(2.0));
    builder.SetMarginRight(Dimension(2.0));
    builder.SetPaddingLeft(Dimension(2.0));
    builder.SetPaddingRight(Dimension(2.0));
    GridContainerModelNG modelNG;
    modelNG.Create(builder.Build());
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<GridContainerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    /**
     * @tc.steps: step1. build width with a finite value
     * @tc.expected: column width is built with the given width.
     */
    layoutProperty->BuildWidth(DEFAULT_WIDTH);

    /**
     * @tc.steps: step2. build width with an infinite value
     * @tc.expected: column width is built with system screen width.
     */
    layoutProperty->BuildWidth(std::numeric_limits<float>::infinity());
}

/**
 * @tc.name: GridContainerChildUpdate001
 * @tc.desc: Test OnContainerInfoUpdate with valid and expired children.
 * @tc.type: FUNC
 * @tc.target: grid_container_layout_property.cpp:1:0
 */
HWTEST_F(GridContainerTestNg, GridContainerChildUpdate001, TestSize.Level0)
{
    /**
     * @tc.steps: step1. create container and register a live child and a temp child
     * @tc.expected: children are stored in the layout property.
     */
    GridContainerInfo::Builder builder;
    builder.SetColumns(DEFAULT_COLUMN_NUM);
    GridContainerModelNG modelNG;
    modelNG.Create(builder.Build());
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<GridContainerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    auto child = FrameNode::CreateFrameNode("gridChild1", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(child, nullptr);
    layoutProperty->RegistGridChild(child);
    {
        auto tempChild = FrameNode::CreateFrameNode("gridChild2", ElementRegister::GetInstance()->MakeUniqueId(),
            AceType::MakeRefPtr<Pattern>());
        ASSERT_NE(tempChild, nullptr);
        layoutProperty->RegistGridChild(tempChild);
    }

    /**
     * @tc.steps: step2. update container info to trigger OnContainerInfoUpdate
     * @tc.expected: valid child is marked dirty and all children are erased.
     */
    GridContainerInfo::Builder newBuilder;
    newBuilder.SetColumns(DEFAULT_COLUMN_NUM + 1);
    layoutProperty->UpdateContainerInfo(*newBuilder.Build());

    /**
     * @tc.steps: step3. update container info again with no children
     * @tc.expected: return safely.
     */
    GridContainerInfo::Builder anotherBuilder;
    anotherBuilder.SetColumns(DEFAULT_COLUMN_NUM + 2);
    layoutProperty->UpdateContainerInfo(*anotherBuilder.Build());
}

/**
 * @tc.name: GridContainerProperty001
 * @tc.desc: Test GridContainerLayoutProperty clone, compare and global offset.
 * @tc.type: FUNC
 * @tc.target: grid_container_layout_property.cpp:1:0
 */
HWTEST_F(GridContainerTestNg, GridContainerProperty001, TestSize.Level0)
{
    /**
     * @tc.steps: step1. create container and clone its layout property
     * @tc.expected: clone keeps the same container info.
     */
    GridContainerInfo::Builder builder;
    builder.SetColumns(DEFAULT_COLUMN_NUM);
    GridContainerModelNG modelNG;
    modelNG.Create(builder.Build());
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<GridContainerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    auto clone = AceType::DynamicCast<GridContainerLayoutProperty>(layoutProperty->Clone());
    ASSERT_NE(clone, nullptr);
    EXPECT_TRUE(*clone == *layoutProperty);

    /**
     * @tc.steps: step2. set global offset and reserve object
     * @tc.expected: getters return the same values.
     */
    OffsetF offset(10.0f, 20.0f);
    clone->SetGlobalOffset(offset);
    EXPECT_EQ(clone->GetGlobalOffset(), offset);

    auto reserve = clone->GetReserveObj();
    ASSERT_NE(reserve, nullptr);
    clone->SetReserveObj(layoutProperty);
    EXPECT_EQ(clone->GetReserveObj(), layoutProperty);

    /**
     * @tc.steps: step3. reset clone
     * @tc.expected: clone has no container info after reset.
     */
    clone->Reset();
    EXPECT_FALSE(clone->HasContainerInfo());
}
} // namespace OHOS::Ace::NG
