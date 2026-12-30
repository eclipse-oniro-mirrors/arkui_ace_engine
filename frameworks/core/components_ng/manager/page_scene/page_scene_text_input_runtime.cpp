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

#include "core/components_ng/manager/page_scene/page_scene_text_input_runtime.h"

#include <algorithm>
#include <chrono>

#include "base/json/json_util.h"
#include "base/utils/utf_helper.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/event/focus_hub.h"
#include "core/components_ng/manager/page_scene/page_scene_rule_utils.h"
#include "core/components_ng/pattern/rich_editor/rich_editor_layout_property.h"
#include "core/components_ng/pattern/text_field/text_field_layout_property.h"
#include "core/components_ng/pattern/text_field/text_field_type_utils.h"
#include "core/interfaces/native/node/node_text_input_modifier.h"
#include "core/interfaces/native/node/rich_editor_modifier.h"

#ifndef CROSS_PLATFORM
#include "interfaces/inner_api/ui_session/ui_session_manager.h"
#endif

namespace OHOS::Ace::NG {
namespace {
const char SEARCH_FIELD_TAG[] = "SearchField";

std::string ExtractTextFieldText(const RefPtr<FrameNode>& node)
{
    CHECK_NULL_RETURN(node, "");
    auto customModifier = NodeModifier::GetTextInputCustomModifier();
    CHECK_NULL_RETURN(customModifier, "");
    CHECK_NULL_RETURN(customModifier->getTextByPattern, "");
    std::string text;
    if (customModifier->getTextByPattern(node, text)) {
        return text;
    }
    return "";
}

std::string ExtractRichEditorText(const RefPtr<FrameNode>& node)
{
    CHECK_NULL_RETURN(node, "");
    auto customModifier = NodeModifier::GetRichEditorCustomModifier();
    CHECK_NULL_RETURN(customModifier, "");
    CHECK_NULL_RETURN(customModifier->getContentBySpans, "");
    std::u16string text;
    if (!customModifier->getContentBySpans(node, text)) {
        return "";
    }
    return UtfUtils::Str16DebugToStr8(text);
}

RefPtr<FrameNode> FindSearchFieldNode(const RefPtr<FrameNode>& node)
{
    CHECK_NULL_RETURN(node, nullptr);
    for (const auto& child : node->GetChildrenForInspector(true)) {
        auto childFrameNode = AceType::DynamicCast<FrameNode>(child);
        if (childFrameNode && childFrameNode->GetTag() == SEARCH_FIELD_TAG) {
            return childFrameNode;
        }
    }
    return nullptr;
}

void FillTextFieldInfo(const RefPtr<FrameNode>& node, PageSceneNodeInfo& info)
{
    CHECK_NULL_VOID(node);
    info.text = ExtractTextFieldText(node);
    auto layoutProperty = node->GetLayoutProperty<TextFieldLayoutProperty>();
    CHECK_NULL_VOID(layoutProperty);
    if (layoutProperty->HasPlaceholder()) {
        info.placeholder = UtfUtils::Str16DebugToStr8(layoutProperty->GetPlaceholderValue());
    }
    const bool isTextArea = node->GetTag() == V2::TEXTAREA_ETS_TAG;
    auto contentType = layoutProperty->GetTextContentTypeValue(TextContentType::UNSPECIFIED);
    auto inputType = layoutProperty->GetTextInputTypeValue(TextInputType::UNSPECIFIED);
    info.contentType = TextFieldTypeUtils::ToContentTypeName(contentType);
    info.inputType = TextFieldTypeUtils::ToInputTypeName(inputType, isTextArea, !isTextArea);
}

void FillRichEditorInfo(const RefPtr<FrameNode>& node, PageSceneNodeInfo& info)
{
    CHECK_NULL_VOID(node);
    info.text = ExtractRichEditorText(node);
    auto layoutProperty = node->GetLayoutProperty<RichEditorLayoutProperty>();
    if (layoutProperty && layoutProperty->HasPlaceholder()) {
        info.placeholder = UtfUtils::Str16DebugToStr8(layoutProperty->GetPlaceholderValue());
    }
}

void FillInputInfo(const RefPtr<FrameNode>& node, PageSceneNodeInfo& info)
{
    CHECK_NULL_VOID(node);
    auto tag = node->GetTag();
    if (tag == V2::TEXTINPUT_ETS_TAG || tag == V2::TEXTAREA_ETS_TAG || tag == SEARCH_FIELD_TAG) {
        FillTextFieldInfo(node, info);
        return;
    }
    if (tag == V2::SEARCH_ETS_TAG) {
        FillTextFieldInfo(FindSearchFieldNode(node), info);
        return;
    }
    if (tag == V2::RICH_EDITOR_ETS_TAG) {
        FillRichEditorInfo(node, info);
    }
}

void FillEnableAutoFillInfo(const RefPtr<FrameNode>& node, PageSceneNodeInfo& info)
{
    CHECK_NULL_VOID(node);
    auto tag = node->GetTag();
    if (tag != V2::TEXTINPUT_ETS_TAG && tag != V2::TEXTAREA_ETS_TAG) {
        return;
    }
    auto layoutProperty = node->GetLayoutProperty<TextFieldLayoutProperty>();
    CHECK_NULL_VOID(layoutProperty);
    if (layoutProperty->HasEnableAutoFill()) {
        info.enableAutoFill = layoutProperty->GetEnableAutoFillValue(true);
    }
}
} // namespace

#ifndef CROSS_PLATFORM
bool PageSceneTextInputRuntime::Report(const RefPtr<TaskExecutor>& executor, int32_t processId,
    const PageSceneRuleSet& ruleSet, const PageSceneMatchResult& result, const std::string& pageName,
    bool isGetResult) const
{
    CHECK_NULL_RETURN(executor, false);
    auto sceneJson = BuildSceneJson(ruleSet, result.reportRule, pageName, result.matchedNodes,
        result.matched, result.eventName);
    return executor->PostTask(
        [processId, sceneJson = std::move(sceneJson), isGetResult]() {
            UiSessionManager::GetInstance()->ReportPageSceneEvent(processId, sceneJson, isGetResult);
        },
        TaskExecutor::TaskType::BACKGROUND, "ArkUIPageSceneReport");
}
#endif

void PageSceneTextInputRuntime::AddInputHost(const RefPtr<FrameNode>& node)
{
    if (!node || !IsPageSceneInputControlTag(node->GetTag())) {
        return;
    }
    inputNodes_.insert(node);
}

void PageSceneTextInputRuntime::RemoveInputHost(const WeakPtr<FrameNode>& node)
{
    inputNodes_.erase(node);
}

RectF PageSceneTextInputRuntime::GetViewportRect() const
{
    auto root = rootNode_.Upgrade();
    return root ? root->GetTransformRectRelativeToWindow(true) : RectF {};
}

void PageSceneTextInputRuntime::BootstrapFromTree()
{
    CollectInputHosts(rootNode_.Upgrade());
    initialized_ = true;
    pending_ = false;
}

void PageSceneTextInputRuntime::CollectInputHosts(const RefPtr<UINode>& node)
{
    CHECK_NULL_VOID(node);
    auto frameNode = AceType::DynamicCast<FrameNode>(node);
    if (frameNode && IsPageSceneInputControlTag(frameNode->GetTag())) {
        AddInputHost(frameNode);
    }
    for (const auto& child : node->GetChildren()) {
        CollectInputHosts(child);
    }
}

std::vector<RefPtr<FrameNode>> PageSceneTextInputRuntime::GetCandidateSnapshot()
{
    std::vector<RefPtr<FrameNode>> candidates;
    for (auto iter = inputNodes_.begin(); iter != inputNodes_.end();) {
        auto node = iter->Upgrade();
        bool valid = node && node->IsOnMainTree() && IsPageSceneInputControlTag(node->GetTag());
        if (!valid) {
            iter = inputNodes_.erase(iter);
            continue;
        }
        candidates.emplace_back(node);
        ++iter;
    }
    return candidates;
}

bool PageSceneTextInputRuntime::ConsumePending()
{
    if (!pending_) {
        return false;
    }
    pending_ = false;
    return true;
}

const PageSceneRuleSet* PageSceneTextInputRuntime::GetCompiledRuleSet(const std::string& ruleJson)
{
    auto iter = compiledRuleSets_.find(ruleJson);
    if (iter != compiledRuleSets_.end()) {
        return &iter->second;
    }
    auto ruleSet = PageSceneRuleManager::ParseRuleSet(ruleJson);
    if (!ruleSet.has_value()) {
        return nullptr;
    }
    auto result = compiledRuleSets_.emplace(ruleJson, std::move(ruleSet.value()));
    return result.second ? &result.first->second : nullptr;
}

bool PageSceneTextInputRuntime::TryBeginDetection(int32_t processId, const std::string& ruleJson)
{
    return inflightDetections_.emplace(processId, ruleJson).second;
}

void PageSceneTextInputRuntime::EndDetection(int32_t processId, const std::string& ruleJson)
{
    inflightDetections_.erase({ processId, ruleJson });
}

bool PageSceneTextInputRuntime::BeginGet(int32_t processId)
{
    return pendingGetProcesses_.insert(processId).second;
}

void PageSceneTextInputRuntime::CompleteGet(int32_t processId)
{
    pendingGetProcesses_.erase(processId);
}

bool PageSceneTextInputRuntime::IsOpacityVisible(const RefPtr<FrameNode>& node) const
{
    double finalOpacity = 1.0;
    auto current = node;
    while (current) {
        auto renderContext = current->GetRenderContext();
        if (renderContext) {
            finalOpacity *= renderContext->GetOpacityValue(1.0);
            if (NearZero(finalOpacity)) {
                return false;
            }
        }
        current = current->GetAncestorNodeOfFrame(true);
    }
    return !NearZero(finalOpacity);
}

bool PageSceneTextInputRuntime::CheckOnlyVisible(
    const RefPtr<FrameNode>& node, const RectF& rect) const
{
    return node->IsVisibleAndActive() && IsOpacityVisible(node) &&
        rect.Width() > 0.0f && rect.Height() > 0.0f;
}

std::optional<PageSceneNodeInfo> PageSceneTextInputRuntime::EvaluateCandidate(
    const PageSceneRuleSet& ruleSet, const PageSceneRule& rule, const RefPtr<FrameNode>& node,
    const RectF& viewportRect) const
{
    CHECK_NULL_RETURN(node, std::nullopt);
    if (!IsPageSceneInputControlTag(node->GetTag())) {
        return std::nullopt;
    }
    auto nodeType = NormalizeNodeType(node->GetTag());
    if (rule.nodeTypes.find(nodeType) == rule.nodeTypes.end()) {
        return std::nullopt;
    }

    const bool needRect = rule.onlyVisible || rule.rectCulling || rule.includeRect;
    RectF rect;
    if (needRect) {
        rect = rule.onlyVisible ? node->GetTransformRectRelativeToWindowOnlyVisible(true)
                                : node->GetTransformRectRelativeToWindow(true);
    }
    if (rule.onlyVisible && !CheckOnlyVisible(node, rect)) {
        return std::nullopt;
    }
    if (rule.rectCulling && !viewportRect.IsInnerIntersectWith(rect)) {
        return std::nullopt;
    }

    auto focusHub = node->GetFocusHub();
    bool focusable = focusHub != nullptr && focusHub->IsFocusable();
    if (!ruleSet.includeUnfocusableTextInput && !focusable) {
        return std::nullopt;
    }

    PageSceneNodeInfo info;
    info.nodeId = node->GetId();
    info.nodeType = nodeType;
    if (rule.includeText) {
        FillInputInfo(node, info);
    }
    FillEnableAutoFillInfo(node, info);
    info.focusable = focusable;
    info.rect.x = rect.GetX();
    info.rect.y = rect.GetY();
    info.rect.width = rect.Width();
    info.rect.height = rect.Height();
    return info;
}

std::string PageSceneTextInputRuntime::BuildSceneJson(const PageSceneRuleSet& ruleSet,
    const PageSceneRule& rule, const std::string& pageName, const std::vector<PageSceneNodeInfo>& nodes,
    bool matched, const std::string& eventName) const
{
    auto root = JsonUtil::Create(true);
    root->Put("ruleSetId", ruleSet.ruleSetId.c_str());
    root->Put("ruleId", rule.ruleId.c_str());
    root->Put("sceneType", rule.sceneType.c_str());
    root->Put("eventName", eventName.c_str());
    root->Put("currentPageName", pageName.c_str());
    auto source = JsonUtil::Create(true);
    source->Put("type", SOURCE_ARKUI);
    source->Put("hostNodeId", -1);
    root->Put("source", source);
    root->Put("matched", matched);
    root->Put("matchedCount", static_cast<int32_t>(nodes.size()));
    auto nodesJson = JsonUtil::CreateArray(true);
    for (const auto& node : nodes) {
        auto nodeJson = JsonUtil::Create(true);
        if (rule.includeNodeIds) {
            nodeJson->Put("nodeId", node.nodeId);
        }
        if (rule.includeNodeTypes) {
            nodeJson->Put("nodeType", node.nodeType.c_str());
        }
        if (rule.includeFocusable) {
            nodeJson->Put("focusable", node.focusable);
        }
        if (rule.includeRect) {
            nodeJson->Put("rect", BuildRectJson(node.rect));
        }
        if (rule.includeText) {
            nodeJson->Put("text", node.text.c_str());
            nodeJson->Put("placeholder", node.placeholder.c_str());
            nodeJson->Put("contentType", node.contentType.c_str());
            nodeJson->Put("inputType", node.inputType.c_str());
        }
        if (node.enableAutoFill.has_value()) {
            nodeJson->Put("enableAutoFill", node.enableAutoFill.value());
        }
        nodesJson->Put(nodeJson);
    }
    root->Put("nodes", nodesJson);
    return root->ToString();
}

PageSceneMatchResult PageSceneTextInputRuntime::BuildRuleResult(const PageSceneRuleSet& ruleSet,
    const PageSceneRule& rule, std::vector<PageSceneNodeInfo>& nodes, bool forceReportUnmatched)
{
    std::sort(nodes.begin(), nodes.end(), [](const auto& left, const auto& right) {
        return left.nodeId < right.nodeId;
    });
    bool matched = static_cast<int32_t>(nodes.size()) >= rule.threshold;
    PageSceneMatchResult result;
    result.ruleSetId = ruleSet.ruleSetId;
    result.ruleId = rule.ruleId;
    result.sceneType = rule.sceneType;
    result.eventName = BuildPageSceneEventName(rule.sceneType, matched, forceReportUnmatched);
    result.matched = matched;
    result.matchedCount = static_cast<int32_t>(nodes.size());
    result.minReportIntervalMs = rule.minReportIntervalMs;
    result.deduplicate = rule.deduplicate;
    result.nodeIds.reserve(nodes.size());
    for (const auto& node : nodes) {
        result.nodeIds.emplace_back(node.nodeId);
    }
    result.reportRule = rule;
    result.matchedNodes = std::move(nodes);
    return result;
}

std::optional<PageSceneMatchResult> PageSceneTextInputRuntime::MatchFromCandidates(int32_t processId,
    const PageSceneRuleSet& ruleSet, const std::vector<RefPtr<FrameNode>>& candidates,
    const RectF& viewportRect, bool forceReportUnmatched)
{
    (void)processId;
    if (!ruleSet.arkuiEnabled) {
        return std::nullopt;
    }
    std::optional<PageSceneMatchResult> unmatchedResult;
    for (const auto& rule : ruleSet.rules) {
        if (!rule.enabled || rule.sceneType != TEXT_EDITOR_SCENE) {
            continue;
        }
        std::vector<PageSceneNodeInfo> nodes;
        for (const auto& candidate : candidates) {
            auto nodeInfo = EvaluateCandidate(ruleSet, rule, candidate, viewportRect);
            if (nodeInfo.has_value()) {
                nodes.emplace_back(nodeInfo.value());
            }
        }
        auto result = BuildRuleResult(ruleSet, rule, nodes, forceReportUnmatched);
        if (result.matched || forceReportUnmatched) {
            return result;
        }
        if (!unmatchedResult.has_value()) {
            unmatchedResult = std::move(result);
        }
    }
    if (unmatchedResult.has_value()) {
        return unmatchedResult;
    }
    return std::nullopt;
}

bool PageSceneTextInputRuntime::ShouldReport(
    int32_t processId, const PageSceneMatchResult& result, bool forceReport)
{
    auto key = std::to_string(processId) + ":" + result.ruleSetId + ":" + result.ruleId + ":" + SOURCE_ARKUI;
    auto iter = reportStates_.find(key);
    if (!result.matched) {
        if (iter == reportStates_.end()) {
            return false;
        }
        reportStates_.erase(iter);
        return true;
    }
    auto now = std::chrono::steady_clock::now();
    // forceReport (register-on-report) skips the dedup/interval gates but still refreshes the
    // state so the next stable-point report of an unchanged scene stays suppressed.
    if (!forceReport && iter != reportStates_.end()) {
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            now - iter->second.lastReportTime).count();
        if (result.deduplicate && iter->second.lastReportedNodeIds == result.nodeIds) {
            return false;
        }
        if (elapsed < result.minReportIntervalMs) {
            return false;
        }
    }
    reportStates_[key] = { result.nodeIds, result.splitType, now };
    return true;
}

} // namespace OHOS::Ace::NG
