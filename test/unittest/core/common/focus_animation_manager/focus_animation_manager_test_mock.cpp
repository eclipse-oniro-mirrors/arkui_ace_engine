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

#include "core/components/box/render_box.h"
#include "core/components/common/properties/motion_path_evaluator.h"
#include "core/components/scroll/render_single_child_scroll.h"
#include "core/focus/focus_node.h"
#include "core/pipeline/base/composed_element.h"
#include "core/pipeline/pipeline_base.h"
#include "core/pipeline/pipeline_context.h"

namespace OHOS::Ace {
// FocusAnimationManager is tested with elements which are never prepared, updated or attached to a pipeline, so
// the methods below are never called by the test. They are defined here because the legacy pipeline and the
// related components are not part of the unittest libraries, while the element and render node they are
// referenced from are.
double DoubleEvaluator::Evaluate(const double& /*start*/, const double& /*end*/, float /*fraction*/)
{
    return 0.0;
}

TransformOperations TransformOperationsEvaluator::Evaluate(
    const TransformOperations& /*start*/, const TransformOperations& /*end*/, float /*fraction*/)
{
    return TransformOperations();
}

void ComposedElement::ApplyChildren() {}

void FocusNode::RemoveSelf() {}

void FocusGroup::AddChild(const RefPtr<FocusNode>& /*focusNode*/) {}

void FocusGroup::AddChild(const RefPtr<FocusNode>& /*focusNode*/, const RefPtr<FocusNode>& /*nextFocusNode*/) {}

void FocusGroup::RebuildChild(std::list<RefPtr<FocusNode>>&& /*rebuildFocusNodes*/) {}

void PipelineContext::AddDirtyElement(const RefPtr<Element>& /*dirtyElement*/) {}

void PipelineContext::AddNeedRebuildFocusElement(const RefPtr<Element>& /*focusElement*/) {}

void PipelineContext::PushFocusAnimation(const RefPtr<Element>& /*element*/) const {}

void PipelineContext::PushShadow(const RefPtr<Element>& /*element*/) const {}

void PipelineContext::PopFocusAnimation() const {}

void PipelineContext::PopRootFocusAnimation() const {}

void PipelineContext::PopShadow() const {}

RefPtr<Element> PipelineContext::GetDeactivateElement(int32_t /*componentId*/) const
{
    return nullptr;
}

void PipelineContext::AddDeactivateElement(int32_t /*id*/, const RefPtr<Element>& /*element*/) {}

void PipelineContext::StoreNode(int32_t /*restoreId*/, const WeakPtr<RenderElement>& /*node*/) {}

std::string PipelineContext::GetRestoreInfo(int32_t /*restoreId*/)
{
    return std::string();
}
void PipelineContext::AddDirtyRenderNode(const RefPtr<RenderNode>& /*renderNode*/, bool /*overlay*/) {}

void PipelineContext::AddNeedRenderFinishNode(const RefPtr<RenderNode>& /*renderNode*/) {}

void PipelineContext::AddDirtyLayoutNode(const RefPtr<RenderNode>& /*renderNode*/) {}

void PipelineContext::AddPredictLayoutNode(const RefPtr<RenderNode>& /*renderNode*/) {}

void PipelineContext::AddGeometryChangedNode(const RefPtr<RenderNode>& /*renderNode*/) {}

void PipelineContext::AddLayoutTransitionNode(const RefPtr<RenderNode>& /*node*/) {}

void PipelineContext::AddToHoverList(const RefPtr<RenderNode>& /*node*/) {}

void PipelineContext::UpdateWindowBlurRegion(int32_t /*id*/, RRect /*rRect*/, float /*progress*/,
    WindowBlurStyle /*style*/, const std::vector<RRect>& /*coords*/)
{}

void PipelineContext::ClearWindowBlurRegion(int32_t /*id*/) {}

RefPtr<RenderNode> PipelineContext::GetLastPageRender() const
{
    return nullptr;
}

Rect PipelineContext::GetRootRect() const
{
    return Rect();
}

Rect PipelineContext::GetPageRect() const
{
    return Rect();
}

bool PipelineContext::IsVisibleChangeNodeExists(NodeId /*index*/) const
{
    return false;
}

void PipelineBase::ForceLayoutForImplicitAnimation() {}

void RenderSingleChildScroll::MoveChildToViewPort(
    const Size& /*size*/, const Offset& /*childOffset*/, const Offset& /*effectOffset*/)
{}

BackgroundImagePosition RenderBox::GetBackgroundPosition() const
{
    return BackgroundImagePosition();
}

BackgroundImageSize RenderBox::GetBackgroundSize() const
{
    return BackgroundImageSize();
}

Shadow RenderBox::GetShadow() const
{
    return Shadow();
}

double RenderBox::GetBorderWidth(const BorderEdgeHelper& /*helper*/) const
{
    return 0.0;
}

Color RenderBox::GetBorderColor(const BorderEdgeHelper& /*helper*/) const
{
    return Color();
}

BorderStyle RenderBox::GetBorderStyle(const BorderEdgeHelper& /*helper*/) const
{
    return BorderStyle::NONE;
}

double RenderBox::GetBorderRadius(const BorderRadiusHelper& /*helper*/) const
{
    return 0.0;
}

AnimatableDimension RenderBox::GetBlurRadius() const
{
    return AnimatableDimension();
}

AnimatableDimension RenderBox::GetBackdropRadius() const
{
    return AnimatableDimension();
}

double RenderBox::GetWindowBlurProgress() const
{
    return 0.0;
}
} // namespace OHOS::Ace
