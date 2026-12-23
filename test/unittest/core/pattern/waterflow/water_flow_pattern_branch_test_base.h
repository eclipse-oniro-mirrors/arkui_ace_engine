/*
 * Copyright (c) 2022-2026 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_TEST_PATTERN_WATER_FLOW_PATTERN_BRANCH_TEST_BASE_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_TEST_PATTERN_WATER_FLOW_PATTERN_BRANCH_TEST_BASE_H

#include <memory>
#include <utility>

#include "water_flow_test_ng.h"

#include "base/json/json_util.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/pipeline/base/element_register.h"

namespace OHOS::Ace::NG {

// Shared fixture of the WaterFlowPattern branch coverage suites (water_flow_pattern_branch_test*.cpp).
// A test file includes the access macros first and this header afterwards; it must have included
// test/mock/frameworks/core/pipeline/mock_pipeline_context.h inside the macro block, because
// NoPipelineGuard below detaches that mock pipeline.
class WaterFlowPatternBranchTestBase : public WaterFlowTestNg {
public:
    void TearDown() override
    {
        // Only detached members are put back, so that a node left in the mock pipeline's dirty list
        // stays complete for the layout flush of a later test.
        if (attachedNode_) {
            if (savedPattern_) {
                attachedNode_->pattern_ = std::exchange(savedPattern_, nullptr);
            }
            if (savedEventHub_) {
                attachedNode_->eventHub_ = std::exchange(savedEventHub_, nullptr);
            }
            if (savedLayoutProperty_) {
                attachedNode_->layoutProperty_ = std::exchange(savedLayoutProperty_, nullptr);
            }
            if (savedPaintProperty_) {
                attachedNode_->paintProperty_ = std::exchange(savedPaintProperty_, nullptr);
            }
            if (savedGeometryNode_) {
                attachedNode_->geometryNode_ = std::exchange(savedGeometryNode_, nullptr);
            }
        }
        WaterFlowTestNg::TearDown();
    }

protected:
    RefPtr<WaterFlowPattern> MakeBarePattern()
    {
        return AceType::MakeRefPtr<WaterFlowPattern>();
    }

    // Attached to a standalone node that was never laid out. Its layout property, paint property,
    // event hub and geometry node exist from attach on; Drop*() detaches one of them again.
    RefPtr<WaterFlowPattern> MakeAttachedPattern()
    {
        attachedNode_ = FrameNode::CreateFrameNode(V2::WATERFLOW_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<WaterFlowPattern>());
        return attachedNode_->GetPattern<WaterFlowPattern>();
    }

    // A column node that is valid edge content: a fixed height and no parent.
    static RefPtr<FrameNode> MakeColumnNode(float height)
    {
        auto node = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
            AceType::MakeRefPtr<LinearLayoutPattern>(true));
        node->GetLayoutProperty()->UpdateUserDefinedIdealSize(CalcSize(std::nullopt, CalcLength(height)));
        return node;
    }

    static std::unique_ptr<JsonValue> MakeJson()
    {
        return JsonUtil::Create(true);
    }

    void DropLayoutProperty()
    {
        savedLayoutProperty_ = std::exchange(attachedNode_->layoutProperty_, nullptr);
    }

    void DropPaintProperty()
    {
        savedPaintProperty_ = std::exchange(attachedNode_->paintProperty_, nullptr);
    }

    // The node re-creates a missing event hub from its pattern on every access, so the hub is only
    // missing while the node has no pattern either.
    void DropEventHub()
    {
        savedEventHub_ = std::exchange(attachedNode_->eventHub_, nullptr);
        savedPattern_ = std::exchange(attachedNode_->pattern_, nullptr);
    }

    void DropGeometryNode()
    {
        savedGeometryNode_ = std::exchange(attachedNode_->geometryNode_, nullptr);
    }

    void RestoreDroppedMembers()
    {
        if (savedGeometryNode_) {
            attachedNode_->geometryNode_ = std::exchange(savedGeometryNode_, nullptr);
        }
        if (savedPaintProperty_) {
            attachedNode_->paintProperty_ = std::exchange(savedPaintProperty_, nullptr);
        }
        if (savedLayoutProperty_) {
            attachedNode_->layoutProperty_ = std::exchange(savedLayoutProperty_, nullptr);
        }
        if (savedEventHub_) {
            attachedNode_->eventHub_ = std::exchange(savedEventHub_, nullptr);
        }
        if (savedPattern_) {
            attachedNode_->pattern_ = std::exchange(savedPattern_, nullptr);
        }
    }

    // Makes the flow resolve to no pipeline for the guard's lifetime, as it does once its pipeline is
    // gone: the node's own context pointer is cleared and the test pipeline that UINode::GetContext()
    // falls back to is detached. Test files include mock_pipeline_context.h inside their access macro
    // block before this header.
    class NoPipelineGuard {
    public:
        explicit NoPipelineGuard(const RefPtr<FrameNode>& node) : node_(node)
        {
            nodeContext_ = std::exchange(node_->context_, nullptr);
            pipeline_ = std::exchange(MockPipelineContext::pipeline_, nullptr);
        }

        ~NoPipelineGuard()
        {
            MockPipelineContext::pipeline_ = std::exchange(pipeline_, nullptr);
            node_->context_ = nodeContext_;
        }

        NoPipelineGuard(const NoPipelineGuard&) = delete;
        NoPipelineGuard& operator=(const NoPipelineGuard&) = delete;

    private:
        RefPtr<FrameNode> node_;
        RefPtr<MockPipelineContext> pipeline_;
        PipelineContext* nodeContext_ = nullptr;
    };

    RefPtr<FrameNode> attachedNode_;
    RefPtr<LayoutProperty> savedLayoutProperty_;
    RefPtr<PaintProperty> savedPaintProperty_;
    RefPtr<EventHub> savedEventHub_;
    RefPtr<Pattern> savedPattern_;
    RefPtr<GeometryNode> savedGeometryNode_;
};
} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_TEST_PATTERN_WATER_FLOW_PATTERN_BRANCH_TEST_BASE_H
