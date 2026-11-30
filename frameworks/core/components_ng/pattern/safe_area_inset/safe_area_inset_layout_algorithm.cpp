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

#include "core/components_ng/pattern/safe_area_inset/safe_area_inset_layout_algorithm.h"

#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/layout/layout_property.h"
#include "core/components_ng/layout/layout_wrapper.h"
#include "core/components_ng/pattern/safe_area_inset/safe_area_inset_pattern.h"

namespace OHOS::Ace::NG {

void SafeAreaInsetLayoutAlgorithm::Measure(LayoutWrapper* layoutWrapper)
{
    CHECK_NULL_VOID(layoutWrapper);
    const auto& layoutProperty = layoutWrapper->GetLayoutProperty();
    const auto& geometryNode = layoutWrapper->GetGeometryNode();
    CHECK_NULL_VOID(layoutProperty);
    CHECK_NULL_VOID(geometryNode);

    auto childConstraint = layoutProperty->GetContentLayoutConstraint().value_or(LayoutConstraintF());
    childConstraint.selfIdealSize.Reset();
    childConstraint.minSize.Reset();
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(host);
    auto pattern = host->GetPattern<SafeAreaInsetPattern>();
    CHECK_NULL_VOID(pattern);
    const auto matchParentInnerSize = pattern->GetMatchParentInnerSize();
    for (size_t index = 0; index < SafeAreaInsetPattern::GetEdgeCount(); ++index) {
        auto edge = static_cast<SafeAreaInsetEdge>(index);
        if (!pattern->GetEdgeContent(edge) || pattern->GetEdgeContent(edge)->FrameCount() == 0) {
            continue;
        }
        auto contentWrapper = layoutWrapper->GetOrCreateChildByIndex(pattern->GetContentFrameIndex(edge));
        CHECK_NULL_CONTINUE(contentWrapper);
        auto edgeConstraint = childConstraint;
        auto contentProperty = contentWrapper->GetLayoutProperty();
        auto policy = contentProperty ? contentProperty->GetLayoutPolicyProperty() : std::nullopt;
        // Keep the base observation constraint for edges that do not request a match.
        if (policy && policy->IsWidthMatch() && matchParentInnerSize.Width()) {
            edgeConstraint.parentIdealSize.SetWidth(matchParentInnerSize.Width());
        }
        if (policy && policy->IsHeightMatch() && matchParentInnerSize.Height()) {
            edgeConstraint.parentIdealSize.SetHeight(matchParentInnerSize.Height());
        }
        contentWrapper->Measure(edgeConstraint);
    }

    // The auxiliary container never contributes its own size to the host. Its
    // final ordinary-padding inner rect is assigned by the host during Layout.
    geometryNode->SetFrameSize(SizeF());
}

void SafeAreaInsetLayoutAlgorithm::Layout(LayoutWrapper* layoutWrapper)
{
    CHECK_NULL_VOID(layoutWrapper);
    for (int32_t index = 0; index < layoutWrapper->GetTotalChildCount(); ++index) {
        auto contentWrapper = layoutWrapper->GetChildByIndex(index);
        CHECK_NULL_CONTINUE(contentWrapper);
        contentWrapper->Layout();
    }
}

} // namespace OHOS::Ace::NG
