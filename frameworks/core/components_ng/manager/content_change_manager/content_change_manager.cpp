/**
 * Copyright (c) 2025-2026 Huawei Device Co., Ltd.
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

#include "content_change_manager_impl.h"
#include "page_scene_split_state.h"

#include <algorithm>
#include <cinttypes>
#include <iterator>
#include <map>
#include <sstream>

#include "base/log/ace_trace.h"
#include "base/utils/time_util.h"
#include "base/utils/utils.h"
#include "core/common/inspector_tree_ui_state.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/manager/page_scene/page_scene_rule_utils.h"
#include "core/components_ng/manager/page_scene/page_scene_text_input_runtime.h"
#include "core/components_ng/pattern/page_translate/page_translate_node.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/swiper/swiper_paint_property.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/pipeline/pipeline_base.h"
#include "interfaces/inner_api/ui_session/ui_session_manager.h"

namespace OHOS::Ace::NG {
#ifndef IS_RELEASE_VERSION
enum DumpEvent {
    REGISTER = 0,
    UNREGISTER,
    REPORT,
    SCROLL,
    UNKNOWN
};

using ReportInfo = std::tuple<OHOS::Ace::ChangeType, int32_t, std::string>;
using ScrollInfo = std::tuple<bool, int32_t, std::string, int>;

constexpr int CHANGE_TYPE_INDEX = 0;
constexpr int NODE_ID_INDEX = 1;
constexpr int NODE_TAG_INDEX = 2;
constexpr int START_FLAG_INDEX = 0;
constexpr int COUNT_INDEX = 3;
constexpr int FACTOR = 1000;

struct DumpItem {
    int64_t timestamp = 0;
    DumpEvent event = DumpEvent::UNKNOWN;
    std::variant<
        std::optional<OHOS::Ace::ContentChangeConfig>,
        ReportInfo,
        ScrollInfo
    > extralInfo;

    DumpItem() {}

    DumpItem(int64_t timestamp, DumpEvent event, std::optional<OHOS::Ace::ContentChangeConfig> config)
        : timestamp(timestamp), event(event), extralInfo(config) {}

    DumpItem(int64_t timestamp, DumpEvent event, const ReportInfo& reportInfo)
        : timestamp(timestamp), event(event), extralInfo(reportInfo) {}

    DumpItem(int64_t timestamp, DumpEvent event, const ScrollInfo& scrollInfo)
        : timestamp(timestamp), event(event), extralInfo(scrollInfo) {}
};

static constexpr int DUMP_RECORD_SIZE = 50;
class ContentChangeDumpManager final {
public:
    ContentChangeDumpManager() : records_(DUMP_RECORD_SIZE) {}
    ~ContentChangeDumpManager() = default;

    void AddRegisterRecord(DumpEvent event, std::optional<OHOS::Ace::ContentChangeConfig> config)
    {
        timestamp_ = GetCurrentTimestamp();
        config_ = config;
        records_[currIndex_] = DumpItem(timestamp_, event, config);
        currIndex_ = (currIndex_ + 1) % DUMP_RECORD_SIZE;
    }

    void AddReportRecord(const ReportInfo& reportInfo)
    {
        uint64_t timestamp = GetCurrentTimestamp();
        records_[currIndex_] = DumpItem(timestamp, DumpEvent::REPORT, reportInfo);
        currIndex_ = (currIndex_ + 1) % DUMP_RECORD_SIZE;
    }

    void AddScrollRecord(const ScrollInfo& scrollInfo)
    {
        uint64_t timestamp = GetCurrentTimestamp();
        records_[currIndex_] = DumpItem(timestamp, DumpEvent::SCROLL, scrollInfo);
        currIndex_ = (currIndex_ + 1) % DUMP_RECORD_SIZE;
    }

    std::string Dump()
    {
        std::string ret;
        ret += DumpState();
        for (int i = 0; i < DUMP_RECORD_SIZE; ++i) {
            int index = (currIndex_ + DUMP_RECORD_SIZE - 1 - i) % DUMP_RECORD_SIZE;
            if (records_[index].event == DumpEvent::UNKNOWN) {
                break;
            }
            ret += DumpRecordItem(index);
        }

        return ret;
    }

private:
    std::string DumpState()
    {
        std::stringstream ss;
        if (!config_.has_value()) {
            ss << "UNREGISTERED," << FormatTimestamp(timestamp_) << "\n\n";
            return ss.str();
        }

        ss << "REGISTERED," << FormatTimestamp(timestamp_) << ",textContentratio:" << config_->textContentRatio <<
            ",minReportTime:" << config_->minReportTime << "\n\n";

        return ss.str();
    }

    std::string FormatTimestamp(int64_t timestamp)
    {
        return OHOS::Ace::ConvertTimestampToStr(timestamp);
    }

    int64_t GetCurrentTimestamp()
    {
        return OHOS::Ace::GetCurrentTimestamp();
    }

    std::string DumpRecordItem(int index)
    {
        std::stringstream ss;
        ss << FormatTimestamp(records_[index].timestamp) << ',';

        DumpEvent event = records_[index].event;
        switch (event) {
            case DumpEvent::REGISTER: {
                if (auto optConfig = std::get_if<std::optional<OHOS::Ace::ContentChangeConfig>>(
                    &records_[index].extralInfo)) {
                    OHOS::Ace::ContentChangeConfig config = optConfig->value_or(OHOS::Ace::ContentChangeConfig());
                    ss << "REGISTER,ratio:" << config.textContentRatio << " minReportTime:" << config.minReportTime;
                } else {
                    ss << "INVALID REGISTER RECORD";
                }
                break;
            }
            case DumpEvent::UNREGISTER:
                ss << "UNREGISTER";
                break;
            case DumpEvent::REPORT: {
                if (auto reportInfo = std::get_if<ReportInfo>(&records_[index].extralInfo)) {
                    DumpReportRecord(ss, *reportInfo);
                } else {
                    ss << "INVALID REPORT RECORD";
                }
                break;
            }
            case DumpEvent::SCROLL: {
                if (auto scrollInfo = std::get_if<ScrollInfo>(&records_[index].extralInfo)) {
                    DumpScrollRecord(ss, *scrollInfo);
                } else {
                    ss << "INVALID SCROLL RECORD";
                }
                break;
            }
            default:
                ss << "INVALID RECORD";
                break;
        }
        ss << '\n';

        return ss.str();
    }

    void DumpReportRecord(std::stringstream& ss, const ReportInfo& reportInfo)
    {
        ss << "REPORT,";
        OHOS::Ace::ChangeType type = std::get<CHANGE_TYPE_INDEX>(reportInfo);
        int32_t nodeId = std::get<NODE_ID_INDEX>(reportInfo);
        switch (type) {
            case OHOS::Ace::ChangeType::PAGE:
            case OHOS::Ace::ChangeType::SCROLL:
                ss << typeDict_[type] << ',' << nodeId << ',' << std::get<NODE_TAG_INDEX>(reportInfo);
                break;
            case OHOS::Ace::ChangeType::SWIPER:
            case OHOS::Ace::ChangeType::TABS:
                ss << typeDict_[type] << ',' << nodeId;
                break;
            case OHOS::Ace::ChangeType::TEXT:
                ss << typeDict_[type] << ",0." << nodeId; // the nodeId is representing the text ratio here.
                break;
            case OHOS::Ace::ChangeType::DIALOG:
                ss << "DIALOG," << (nodeId > 0 ? "show" : "hide") << ',' << std::abs(nodeId) << ',' <<
                    std::get<NODE_TAG_INDEX>(reportInfo);
                break;
            case OHOS::Ace::ChangeType::IMAGE_LOADED:
                // the nodeId is representing the image count here, and the nodeTag is representing the sourceTypes.
                ss << typeDict_[type] << ",count:" << nodeId << ',' << std::get<NODE_TAG_INDEX>(reportInfo);
                break;
            default:
                ss << "INVALID REPORT RECORD";
        }
    }

    void DumpScrollRecord(std::stringstream& ss, const ScrollInfo& scrollInfo)
    {
        bool isStart = std::get<START_FLAG_INDEX>(scrollInfo);
        int32_t nodeId = std::get<NODE_ID_INDEX>(scrollInfo);
        std::string nodeTag = std::get<NODE_TAG_INDEX>(scrollInfo);
        int count = std::get<COUNT_INDEX>(scrollInfo);
        ss << "SCROLL," << (isStart ? "START" : "END") << ',' << nodeId << ',' << nodeTag << ',' << count;
    }

    std::unordered_map<OHOS::Ace::ChangeType, const char *> typeDict_ = {
        { OHOS::Ace::ChangeType::PAGE, "PAGE" },
        { OHOS::Ace::ChangeType::SCROLL, "SCROLL" },
        { OHOS::Ace::ChangeType::SWIPER, "SWIPER" },
        { OHOS::Ace::ChangeType::TABS, "TABS" },
        { OHOS::Ace::ChangeType::TEXT, "TEXT" },
        { OHOS::Ace::ChangeType::DIALOG, "DIALOG" },
        { OHOS::Ace::ChangeType::IMAGE_LOADED, "IMAGE_LOADED" }
    };

    int64_t timestamp_ = 0;
    std::optional<OHOS::Ace::ContentChangeConfig> config_;
    int currIndex_ = 0;
    std::vector<DumpItem> records_;
};
#endif

ContentChangeManager::ContentChangeManager(
    const RefPtr<TaskExecutor>& taskExecutor, const WeakPtr<PipelineBase>& pipeline)
    : capiImpl_(std::make_unique<CapiImpl>()), inspectorTreeUiState_(std::make_unique<InspectorTreeUiState>()),
      taskExecutor_(taskExecutor), pipeline_(pipeline)
{
#ifndef IS_RELEASE_VERSION
    dumpMgr_ = std::make_shared<ContentChangeDumpManager>();
#endif
}

void ContentChangeManager::StartContentChangeReport(const ContentChangeConfig& config)
{
    SetContentChangeConfig(config);
    UpdateContentChangeParameters();
    ResetContentChangeState();
    RegisterContentChangeNodes(config);
#ifndef IS_RELEASE_VERSION
    dumpMgr_->AddRegisterRecord(DumpEvent::REGISTER, currentContentChangeConfig_);
#endif
}

void ContentChangeManager::SetContentChangeConfig(const ContentChangeConfig& config)
{
    currentContentChangeConfig_ = config;
    if (LessNotEqual(config.textContentRatio, 0.0) || GreatNotEqual(config.textContentRatio, 1.0)) {
        currentContentChangeConfig_->textContentRatio = DEFAULT_TEXT_CONTENT_RATIO;
    }
    if (config.minReportTime < 0) {
        currentContentChangeConfig_->minReportTime = DEFAULT_COMPONENT_MIN_REPORT_TIME;
    }
    currentContentChangeConfig_->ignoreEventType = config.ignoreEventType;
    if (config.minWidth < 0) {
        currentContentChangeConfig_->minWidth = DEFAULT_IMAGE_MIN_WIDTH;
    }
    if (config.minHeight < 0) {
        currentContentChangeConfig_->minHeight = DEFAULT_IMAGE_MIN_HEIGHT;
    }
    if (config.reportDelayTime < 0) {
        currentContentChangeConfig_->reportDelayTime = DEFAULT_COMPONENT_REPORT_DELAY_TIME;
    }
}

void ContentChangeManager::UpdateContentChangeParameters()
{
    ACE_SCOPED_TRACE("[ContentChangeManager] StartContentChangeReport: ratio:%f, minReportTime:%d, "
        "minWidth:%d, minHeight:%d, reportDelayTime:%d", currentContentChangeConfig_->textContentRatio,
        currentContentChangeConfig_->minReportTime, currentContentChangeConfig_->minWidth,
        currentContentChangeConfig_->minHeight, currentContentChangeConfig_->reportDelayTime);
    LOGI("[ContentChangeManager] StartContentChangeReport: ratio:%{public}f, minReportTime:%{public}d, "
        "minWidth:%{public}d, minHeight:%{public}d, reportDelayTime:%{public}d",
        currentContentChangeConfig_->textContentRatio, currentContentChangeConfig_->minReportTime,
        currentContentChangeConfig_->minWidth, currentContentChangeConfig_->minHeight,
        currentContentChangeConfig_->reportDelayTime);
    textContentRatio_ = currentContentChangeConfig_->textContentRatio;
    componentReportInterval_ = static_cast<uint64_t>(currentContentChangeConfig_->minReportTime) * NS_PER_MS;
    ignoreEventMask_ = GetIgnoreEventMask(currentContentChangeConfig_->ignoreEventType);
    LOGI("[ContentChangeManager] ignoreEventType:%{public}s, ignoreEventMask:%{public}u",
        currentContentChangeConfig_->ignoreEventType.c_str(), ignoreEventMask_);
    imageMinWidth_ = currentContentChangeConfig_->minWidth;
    imageMinHeight_ = currentContentChangeConfig_->minHeight;
    componentReportDelayTime_ = static_cast<uint64_t>(currentContentChangeConfig_->reportDelayTime) * NS_PER_MS;
}

void ContentChangeManager::ResetContentChangeState()
{
    inspectorTreeUiState_->Reset();
    activeContentChanges_.clear();
    pendingSwiperChanges_.clear();
    changedSwiperNodes_.clear();
    scrollingNodes_.clear();
    transitioningNodes_.clear();
    scrollingSwiperNodes_.clear();
}

void ContentChangeManager::RegisterContentChangeNodes(const ContentChangeConfig& config)
{
    for (auto& weak : onContentChangeNodes_) {
        auto node = weak.Upgrade();
        if (!node) {
            continue;
        }
        if (IsIgnoringEventType(ARKWEB_ALL) && node->GetTag() == V2::WEB_ETS_TAG) {
            LOGI("[ContentChangeManager] unregister web node:%{public}d due to ARKWEB ignored", node->GetId());
            node->OnContentChangeUnregister();
            continue;
        }
        node->OnContentChangeRegister(config);
    }
}

void ContentChangeManager::StopContentChangeReport()
{
    ACE_SCOPED_TRACE("[ContentChangeManager] StopContentChangeReport");
    LOGI("[ContentChangeManager] StopContentChangeReport");
    currentContentChangeConfig_.reset();
    inspectorTreeUiState_->Reset();
    activeContentChanges_.clear();
    pendingSwiperChanges_.clear();
    changedSwiperNodes_.clear();
    scrollingNodes_.clear();
    transitioningNodes_.clear();
    scrollingSwiperNodes_.clear();
    textAABB_.Reset();
    textCollecting_ = false;
    imageChangeList_.clear();
    RemoveImageReportTask();
    for (auto& weak : onContentChangeNodes_) {
        auto node = weak.Upgrade();
        if (!node) {
            continue;
        }
        if (IsIgnoringEventType(ARKWEB_ALL) && node->GetTag() == V2::WEB_ETS_TAG) {
            continue;
        }
        node->OnContentChangeUnregister();
    }
#ifndef IS_RELEASE_VERSION
    dumpMgr_->AddRegisterRecord(DumpEvent::UNREGISTER, currentContentChangeConfig_);
#endif
}

std::optional<ChangeType> ContentChangeManager::GetStartChangeType(ChangeType type) const
{
    switch (type) {
        case ChangeType::PAGE:
            return ChangeType::PAGE_START;
        case ChangeType::SCROLL:
            return ChangeType::SCROLL_START;
        case ChangeType::SWIPER:
            return ChangeType::SWIPER_START;
        case ChangeType::TABS:
            return ChangeType::TABS_START;
        default:
            return std::nullopt;
    }
}

void ContentChangeManager::OnContentChangeStartInner(const RefPtr<FrameNode>& keyNode, ChangeType type)
{
    if (!keyNode || !currentContentChangeConfig_.has_value() || !currentContentChangeConfig_->reportStartEvent) {
        return;
    }
    auto startType = GetStartChangeType(type);
    if (!startType.has_value()) {
        return;
    }
    auto nodeId = keyNode->GetId();
    auto& nodeChanges = activeContentChanges_[nodeId];
    if (nodeChanges.find(type) != nodeChanges.end()) {
        return;
    }

    ActiveContentChange activeChange;
    activeChange.endType = type;
    activeChange.tag = keyNode->GetTag();
    activeChange.nodeId = nodeId;
    activeChange.startTimestamp = GetCurrentTimestamp();
    nodeChanges.emplace(type, activeChange);

    auto startJson = JsonUtil::CreateSharedPtrJson(true);
    startJson->Put("$type", activeChange.tag.c_str());
    startJson->Put("$ID", activeChange.nodeId);
    startJson->Put("startTimestamp", activeChange.startTimestamp);
    UiSessionManager::GetInstance()->ReportContentChangeEvent(startType.value(), startJson->ToString());
}

void ContentChangeManager::CancelPendingSwiperEnd(const ActiveContentChange& activeChange)
{
    if (!activeChange.normalEndPending || activeChange.pendingReportNodeId < 0) {
        return;
    }
    auto reportNodeIter = pendingSwiperChanges_.find(activeChange.pendingReportNodeId);
    if (reportNodeIter == pendingSwiperChanges_.end()) {
        return;
    }
    auto typeIter = reportNodeIter->second.find(activeChange.endType);
    if (typeIter != reportNodeIter->second.end()) {
        typeIter->second.canceled = true;
    }
}

void ContentChangeManager::ReportContentChangeEnd(const ActiveContentChange& activeChange, const char* endReason)
{
    auto endJson = JsonUtil::CreateSharedPtrJson(true);
    endJson->Put("$type", activeChange.tag.c_str());
    endJson->Put("$ID", activeChange.nodeId);
    if (endReason) {
        endJson->Put("endReason", endReason);
    }
    UiSessionManager::GetInstance()->ReportContentChangeEvent(activeChange.endType, endJson->ToString());
}

void ContentChangeManager::OnContentChangeInterruptedInner(
    const RefPtr<FrameNode>& keyNode, ChangeType type, bool reportEnd)
{
    CHECK_NULL_VOID(keyNode);
    bool shouldReportEnd = true;
    if (type == ChangeType::PAGE) {
        inspectorTreeUiState_->Stop(InspectorTreeActivity::PAGE_TRANSITION, keyNode->GetId());
        transitioningNodes_.erase(keyNode->GetId());
    } else if (type == ChangeType::SCROLL) {
        inspectorTreeUiState_->Stop(InspectorTreeActivity::SCROLL, keyNode->GetId());
        scrollingNodes_.erase(keyNode->GetId());
        // A scroll END is emitted globally when the last scrolling node stops.  Do not emit a
        // second node-level END while another scroll is still active.
        shouldReportEnd = scrollingNodes_.empty();
    }
    auto nodeIter = activeContentChanges_.find(keyNode->GetId());
    if (nodeIter == activeContentChanges_.end()) {
        return;
    }
    auto typeIter = nodeIter->second.find(type);
    if (typeIter == nodeIter->second.end()) {
        return;
    }
    auto activeChange = typeIter->second;
    CancelPendingSwiperEnd(activeChange);
    nodeIter->second.erase(typeIter);
    if (nodeIter->second.empty()) {
        activeContentChanges_.erase(nodeIter);
    }
    if (shouldReportEnd && reportEnd) {
        ReportContentChangeEnd(activeChange);
    }
}

void ContentChangeManager::OnContentChangeNodeDestroyedInner(int32_t nodeId)
{
    inspectorTreeUiState_->RemoveNode(nodeId);
    scrollingNodes_.erase(nodeId);
    transitioningNodes_.erase(nodeId);
    scrollingSwiperNodes_.erase(nodeId);
    for (auto iter = changedSwiperNodes_.begin(); iter != changedSwiperNodes_.end();) {
        auto node = iter->first.Upgrade();
        bool remove = !node || node->GetId() == nodeId;
        if (!remove && iter->second) {
            auto pendingReportIter = pendingSwiperChanges_.find(node->GetId());
            auto pendingType = iter->second ? ChangeType::TABS : ChangeType::SWIPER;
            if (pendingReportIter != pendingSwiperChanges_.end()) {
                auto pendingTypeIter = pendingReportIter->second.find(pendingType);
                remove = pendingTypeIter != pendingReportIter->second.end() &&
                    pendingTypeIter->second.logicalNodeId == nodeId;
            }
        }
        if (!remove && iter->second) {
            auto parent = node->GetParent();
            while (parent) {
                auto frameNode = AceType::DynamicCast<FrameNode>(parent);
                if (frameNode && frameNode->GetTag() == V2::TABS_ETS_TAG) {
                    remove = frameNode->GetId() == nodeId;
                    break;
                }
                parent = parent->GetParent();
            }
        }
        if (remove) {
            iter = changedSwiperNodes_.erase(iter);
            continue;
        }
        ++iter;
    }
    for (auto pendingIter = pendingSwiperChanges_.begin(); pendingIter != pendingSwiperChanges_.end();) {
        auto reportNodeId = pendingIter->first;
        auto& pendingChanges = pendingIter->second;
        for (auto changeIter = pendingChanges.begin(); changeIter != pendingChanges.end();) {
            auto type = changeIter->first;
            auto pendingChange = changeIter->second;
            if (reportNodeId != nodeId && pendingChange.logicalNodeId != nodeId) {
                ++changeIter;
                continue;
            }
            changeIter = pendingChanges.erase(changeIter);
            if (pendingChange.logicalNodeId == nodeId) {
                continue;
            }
            auto logicalNodeIter = activeContentChanges_.find(pendingChange.logicalNodeId);
            if (logicalNodeIter == activeContentChanges_.end()) {
                continue;
            }
            auto typeIter = logicalNodeIter->second.find(type);
            if (typeIter == logicalNodeIter->second.end()) {
                continue;
            }
            auto activeChange = typeIter->second;
            logicalNodeIter->second.erase(typeIter);
            if (logicalNodeIter->second.empty()) {
                activeContentChanges_.erase(logicalNodeIter);
            }
            ReportContentChangeEnd(activeChange, "destroyed");
        }
        if (pendingChanges.empty()) {
            pendingIter = pendingSwiperChanges_.erase(pendingIter);
        } else {
            ++pendingIter;
        }
    }
    auto nodeIter = activeContentChanges_.find(nodeId);
    if (nodeIter == activeContentChanges_.end()) {
        return;
    }
    auto activeChanges = std::move(nodeIter->second);
    activeContentChanges_.erase(nodeIter);
    for (const auto& entry : activeChanges) {
        const auto& activeChange = entry.second;
        CancelPendingSwiperEnd(activeChange);
        ReportContentChangeEnd(activeChange, "destroyed");
    }
}

void ContentChangeManager::CompleteContentChange(int32_t nodeId, ChangeType type)
{
    auto nodeIter = activeContentChanges_.find(nodeId);
    if (nodeIter == activeContentChanges_.end()) {
        return;
    }
    nodeIter->second.erase(type);
    if (nodeIter->second.empty()) {
        activeContentChanges_.erase(nodeIter);
    }
}

void ContentChangeManager::MarkSwiperNormalEndPending(
    const RefPtr<FrameNode>& reportNode, const RefPtr<FrameNode>& logicalNode, ChangeType type)
{
    CHECK_NULL_VOID(reportNode);
    CHECK_NULL_VOID(logicalNode);
    pendingSwiperChanges_[reportNode->GetId()][type] = { logicalNode->GetId(), false, reportNode };
    auto nodeIter = activeContentChanges_.find(logicalNode->GetId());
    if (nodeIter == activeContentChanges_.end()) {
        return;
    }
    auto typeIter = nodeIter->second.find(type);
    if (typeIter == nodeIter->second.end()) {
        return;
    }
    typeIter->second.normalEndPending = true;
    typeIter->second.pendingReportNodeId = reportNode->GetId();
}

bool ContentChangeManager::ConsumeCanceledSwiperEnd(int32_t reportNodeId, ChangeType type)
{
    auto reportNodeIter = pendingSwiperChanges_.find(reportNodeId);
    if (reportNodeIter == pendingSwiperChanges_.end()) {
        return false;
    }
    auto typeIter = reportNodeIter->second.find(type);
    if (typeIter == reportNodeIter->second.end() || !typeIter->second.canceled) {
        return false;
    }
    reportNodeIter->second.erase(typeIter);
    if (reportNodeIter->second.empty()) {
        pendingSwiperChanges_.erase(reportNodeIter);
    }
    return true;
}

void ContentChangeManager::CompleteSwiperContentChange(int32_t reportNodeId, ChangeType type)
{
    auto reportNodeIter = pendingSwiperChanges_.find(reportNodeId);
    int32_t logicalNodeId = -1;
    if (reportNodeIter != pendingSwiperChanges_.end()) {
        auto typeIter = reportNodeIter->second.find(type);
        if (typeIter != reportNodeIter->second.end()) {
            logicalNodeId = typeIter->second.logicalNodeId;
            reportNodeIter->second.erase(typeIter);
        }
        if (reportNodeIter->second.empty()) {
            pendingSwiperChanges_.erase(reportNodeIter);
        }
    }
    if (logicalNodeId >= 0) {
        CompleteContentChange(logicalNodeId, type);
    }
}

#ifndef IS_RELEASE_VERSION
std::string ContentChangeManager::DumpInfo() const
{
    return dumpMgr_->Dump();
}
#endif

void ContentChangeManager::AddOnContentChangeNode(WeakPtr<FrameNode> node)
{
    onContentChangeNodes_.emplace(node);
    if (IsContentChangeDetectEnable()) {
        auto nodePtr = node.Upgrade();
        CHECK_NULL_VOID(nodePtr);
        if (IsIgnoringEventType(ARKWEB_ALL) && nodePtr->GetTag() == V2::WEB_ETS_TAG) {
            return;
        }
        nodePtr->OnContentChangeRegister(currentContentChangeConfig_.value());
    }
}

void ContentChangeManager::RemoveOnContentChangeNode(WeakPtr<FrameNode> node)
{
    onContentChangeNodes_.erase(node);
}

void ContentChangeManager::StartTextTranslateReport()
{
    textTranslateActive_ = true;
    translateTextNodes_.clear();
    translateTextVersions_.clear();
    ClearTranslateTextSnapshotCache();
}

void ContentChangeManager::StopTextTranslateReport()
{
    textTranslateActive_ = false;
    ResetTranslateTextNode();
    translateTextNodes_.clear();
    translateTextVersions_.clear();
    ClearTranslateTextSnapshotCache();
}

void ContentChangeManager::StartTextTranslateSnapshotReport()
{
    ClearTranslateTextSnapshotCache();
    NextTranslateTextSnapshotVersion();
}

bool ContentChangeManager::IsTextTranslateActive() const
{
    return textTranslateActive_;
}

int64_t ContentChangeManager::UpdateTranslateVersionIfNeeded(int32_t nodeId, const std::string& text)
{
    auto hash = std::hash<std::string> {}(text);
    auto iter = translateTextVersions_.find(nodeId);
    if (iter == translateTextVersions_.end()) {
        translateTextVersions_[nodeId] = { hash, 1 };
        return 1;
    }
    if (iter->second.first == hash) {
        return -1;
    }
    iter->second.first = hash;
    ++iter->second.second;
    return iter->second.second;
}

void ContentChangeManager::ReportTranslateTextNode(const WeakPtr<PageTranslateNode>& node, const std::string& text)
{
    if (!IsTextTranslateActive() || text.empty()) {
        return;
    }
    auto translateNode = node.Upgrade();
    CHECK_NULL_VOID(translateNode);
    auto nodeId = translateNode->GetPageTranslateNodeId();
    if (nodeId < 0) {
        LOGW("ReportTranslateTextNode invalid nodeId:%{public}d", nodeId);
        return;
    }
    translateTextNodes_.emplace(node);
    auto version = UpdateTranslateVersionIfNeeded(nodeId, text);
    if (version < 0) {
        return;
    }
    if (version > 1) {
        ResetTranslateNode(translateNode);
    }
    UiSessionManager::GetInstance()->SendPageTextToAI(nodeId, text, version);
}

void ContentChangeManager::ClearTranslateTextSnapshotCache()
{
    translateTextSnapshotNodes_.clear();
    translateTextSnapshotVersions_.clear();
}

int64_t ContentChangeManager::NextTranslateTextSnapshotVersion()
{
    if (translateTextSnapshotVersion_ == INT64_MAX) {
        translateTextSnapshotVersion_ = 0;
    }
    return ++translateTextSnapshotVersion_;
}

void ContentChangeManager::ReportTranslateTextSnapshotNode(const WeakPtr<PageTranslateNode>& node,
    const std::string& text)
{
    if (text.empty()) {
        return;
    }
    auto translateNode = node.Upgrade();
    CHECK_NULL_VOID(translateNode);
    auto nodeId = translateNode->GetPageTranslateNodeId();
    if (nodeId < 0) {
        LOGW("ReportTranslateTextSnapshotNode invalid nodeId:%{public}d", nodeId);
        return;
    }
    translateTextSnapshotNodes_.emplace(node);
    translateTextSnapshotVersions_[nodeId] = { std::hash<std::string> {}(text), translateTextSnapshotVersion_ };
    UiSessionManager::GetInstance()->SendPageTextToAI(nodeId, text, translateTextSnapshotVersion_);
}

void ContentChangeManager::ReportTranslateTextFrameNode(const WeakPtr<FrameNode>& node, bool isContinuous)
{
    auto frameNode = node.Upgrade();
    CHECK_NULL_VOID(frameNode);
    auto pattern = frameNode->GetPattern();
    CHECK_NULL_VOID(pattern);
    auto translateNode = AceType::DynamicCast<PageTranslateNode>(pattern);
    CHECK_NULL_VOID(translateNode);
    auto text = translateNode->GetPageTranslateTextForReport();
    if (text.empty()) {
        return;
    }
    auto visibleRect = frameNode->GetTransformRectRelativeToWindowOnlyVisible();
    if (LessOrEqual(visibleRect.Width(), 0.0f) || LessOrEqual(visibleRect.Height(), 0.0f)) {
        return;
    }
    if (isContinuous) {
        ReportTranslateTextNode(WeakPtr<PageTranslateNode>(translateNode), text);
        return;
    }
    ReportTranslateTextSnapshotNode(WeakPtr<PageTranslateNode>(translateNode), text);
}

bool ContentChangeManager::ApplyTranslateResultToNode(
    const RefPtr<PageTranslateNode>& node, const std::string& result, int64_t version)
{
    CHECK_NULL_RETURN(node, false);
    auto nodeId = node->GetPageTranslateNodeId();
    CHECK_NULL_RETURN(nodeId >= 0, false);
    auto applied = node->ApplyPageTranslateResult(result, version);
    LOGI("ApplyTranslateResult nodeId:%{public}d version:%{public}" PRId64 " textLen:%{public}zu applied:%{public}d",
        nodeId, version, result.size(), applied);
    return applied;
}

bool ContentChangeManager::ApplyTranslateResult(int32_t nodeId, const std::string& result, int64_t version)
{
    if (nodeId < 0 || result.empty() || version < 0) {
        LOGW("ApplyTranslateResult invalid input nodeId:%{public}d version:%{public}" PRId64 " textLen:%{public}zu",
            nodeId, version, result.length());
        return false;
    }
    if (HasTranslateResultVersion(translateTextSnapshotVersions_, nodeId, version)) {
        return ApplyTranslateResultWithCache(
            translateTextSnapshotNodes_, translateTextSnapshotVersions_, nodeId, result, version);
    }
    return ApplyTranslateResultWithCache(translateTextNodes_, translateTextVersions_, nodeId, result, version);
}

bool ContentChangeManager::HasTranslateResultVersion(
    const std::unordered_map<int32_t, std::pair<size_t, int64_t>>& versions, int32_t nodeId, int64_t version) const
{
    auto iter = versions.find(nodeId);
    return iter != versions.end() && iter->second.second == version;
}

bool ContentChangeManager::ApplyTranslateResultWithCache(const std::set<WeakPtr<PageTranslateNode>>& nodes,
    const std::unordered_map<int32_t, std::pair<size_t, int64_t>>& versions, int32_t nodeId,
    const std::string& result, int64_t version)
{
    auto versionIter = versions.find(nodeId);
    if (versionIter == versions.end() || versionIter->second.second != version) {
        LOGW("ApplyTranslateResult version mismatch nodeId:%{public}d version:%{public}" PRId64
             " cacheHit:%{public}d cachedVersion:%{public}" PRId64,
            nodeId, version, versionIter != versions.end(),
            versionIter == versions.end() ? 0 : versionIter->second.second);
        return false;
    }
    for (const auto& node : nodes) {
        auto translateNode = node.Upgrade();
        if (!translateNode) {
            continue;
        }
        if (translateNode->GetPageTranslateNodeId() == nodeId) {
            auto currentText = translateNode->GetPageTranslateTextForReport();
            auto currentHash = std::hash<std::string> {}(currentText);
            if (currentText.empty() || currentHash != versionIter->second.first) {
                LOGW("ApplyTranslateResult source text changed nodeId:%{public}d version:%{public}" PRId64,
                    nodeId, version);
                return false;
            }
            return ApplyTranslateResultToNode(translateNode, result, version);
        }
    }
    LOGW("ApplyTranslateResult node not found nodeId:%{public}d cachedNodes:%{public}zu",
        nodeId, nodes.size());
    return false;
}

void ContentChangeManager::ResetTranslateNode(const RefPtr<PageTranslateNode>& node)
{
    CHECK_NULL_VOID(node);
    node->ResetPageTranslate();
}

void ContentChangeManager::ResetTranslateNodes(std::set<WeakPtr<PageTranslateNode>>& nodes, int32_t nodeId)
{
    for (auto iter = nodes.begin(); iter != nodes.end();) {
        auto translateNode = iter->Upgrade();
        if (!translateNode) {
            iter = nodes.erase(iter);
            continue;
        }
        if (nodeId < 0) {
            ResetTranslateNode(translateNode);
            ++iter;
            continue;
        }
        if (translateNode->GetPageTranslateNodeId() == nodeId) {
            ResetTranslateNode(translateNode);
            nodes.erase(iter);
            break;
        }
        ++iter;
    }
}

void ContentChangeManager::ResetTranslateTextNode(int32_t nodeId)
{
    ResetTranslateNodes(translateTextNodes_, nodeId);
    ResetTranslateNodes(translateTextSnapshotNodes_, nodeId);
    if (nodeId < 0) {
        // Reset-all keeps the live-node tracking set but clears the snapshot cache.
        translateTextSnapshotNodes_.clear();
        translateTextVersions_.clear();
        translateTextSnapshotVersions_.clear();
        return;
    }
    translateTextVersions_.erase(nodeId);
    translateTextSnapshotVersions_.erase(nodeId);
}

void ContentChangeManager::OnPageTransitionEndInner(const RefPtr<FrameNode>& keyNode, int32_t transitionId)
{
    // The saved transition ID also permits cleanup when the report node has expired.
    OnTransitionRemoved(transitionId, InspectorTreeActivity::PAGE_TRANSITION);
    if (!keyNode) {
        CompleteContentChange(transitionId, ChangeType::PAGE);
        return;
    }
    bool contentChangeEnabled = IsContentChangeDetectEnable();
    bool pageSceneEnabled = NeedPageSceneDetect();
    if (!contentChangeEnabled && !pageSceneEnabled) {
        return;
    }
    ACE_SCOPED_TRACE("[ContentChangeManager] OnPageTransitionEnd");
    if (contentChangeEnabled) {
        auto simpleTree = JsonUtil::CreateSharedPtrJson(true);
        keyNode->DumpSimplifyTreeWithParamConfig(0, simpleTree, false, { false, false, false });
        UiSessionManager::GetInstance()->ReportContentChangeEvent(ChangeType::PAGE, simpleTree->ToString());
        CompleteContentChange(transitionId, ChangeType::PAGE);
        lastTransitionReportTime_ = static_cast<uint64_t>(GetSysTimestamp());
#ifndef IS_RELEASE_VERSION
        dumpMgr_->AddReportRecord(std::make_tuple(ChangeType::PAGE, keyNode->GetId(), keyNode->GetTag()));
#endif
    }
    NotifyPageSceneContentChanged(true);
}

void ContentChangeManager::OnScrollChangeEndInner(const RefPtr<FrameNode>& keyNode, uint32_t type)
{
    CHECK_NULL_VOID(keyNode);
    inspectorTreeUiState_->Stop(InspectorTreeActivity::SCROLL, keyNode->GetId());
    bool ignored = IsIgnoringEventType(type);
    bool contentChangeEnabled = IsContentChangeDetectEnable();
    bool pageSceneEnabled = NeedPageSceneDetect();
    if (!contentChangeEnabled && !pageSceneEnabled) {
        OnScrollRemovedInner(keyNode->GetId());
        return;
    }
    ACE_SCOPED_TRACE("[ContentChangeManager] OnScrollChangeEnd");
    scrollingNodes_.erase(keyNode->GetId());
    if (contentChangeEnabled) {
        CompleteContentChange(keyNode->GetId(), ChangeType::SCROLL);
    }
#ifndef IS_RELEASE_VERSION
    if (contentChangeEnabled) {
        dumpMgr_->AddScrollRecord(std::make_tuple(false, keyNode->GetId(), keyNode->GetTag(), scrollingNodes_.size()));
    }
#endif
    if (!scrollingNodes_.empty()) {
        return;
    }
    if (contentChangeEnabled && !ignored) {
        auto simpleTree = JsonUtil::CreateSharedPtrJson(true);
        simpleTree->Put("scrollReason", type == SCROLL_TO ? "scrollTo" :
            (type == SCROLL_TO_INDEX ? "scrollToIndex" : "scrollEnd"));
        UiSessionManager::GetInstance()->ReportContentChangeEvent(ChangeType::SCROLL, simpleTree->ToString());
#ifndef IS_RELEASE_VERSION
        dumpMgr_->AddReportRecord(std::make_tuple(ChangeType::SCROLL, keyNode->GetId(), keyNode->GetTag()));
#endif
    }
    NotifyPageSceneContentChanged(true);
}


void ContentChangeManager::OnSwiperChangeStartInner(const RefPtr<FrameNode>& keyNode, bool hasTabsAncestor)
{
    if (!keyNode || !IsStartEventReportEnabled()) {
        return;
    }
    auto paintProperty = keyNode->GetPaintProperty<SwiperPaintProperty>();
    if (paintProperty && paintProperty->GetAutoPlay().value_or(false)) {
        return;
    }
    OnContentChangeStartInner(
        GetSwiperContentChangeNode(keyNode, hasTabsAncestor), hasTabsAncestor ? ChangeType::TABS : ChangeType::SWIPER);
}

void ContentChangeManager::OnSwiperChangeEndInner(const RefPtr<FrameNode>& keyNode, bool hasTabsAncestor)
{
    CHECK_NULL_VOID(keyNode);
    OnTransitionRemoved(keyNode->GetId(), InspectorTreeActivity::SWIPER_TRANSITION);
    bool contentChangeEnabled = IsContentChangeDetectEnable();
    bool pageSceneEnabled = NeedPageSceneDetect();
    if (!contentChangeEnabled && !pageSceneEnabled) {
        return;
    }

    ACE_SCOPED_TRACE("[ContentChangeManager] OnSwiperChangeEnd");
    if (contentChangeEnabled) {
        changedSwiperNodes_.emplace(std::make_pair(WeakPtr(keyNode), hasTabsAncestor));
        auto type = hasTabsAncestor ? ChangeType::TABS : ChangeType::SWIPER;
        MarkSwiperNormalEndPending(keyNode, GetSwiperContentChangeNode(keyNode, hasTabsAncestor), type);
    }
    NotifyPageSceneContentChanged(false);
}

void ContentChangeManager::OnSwiperChangeCancelInner(const RefPtr<FrameNode>& keyNode, bool hasTabsAncestor)
{
    if (keyNode) {
        auto pending = pendingSwiperChanges_.find(keyNode->GetId());
        if (pending != pendingSwiperChanges_.end()) {
            auto type = hasTabsAncestor ? ChangeType::TABS : ChangeType::SWIPER;
            auto change = pending->second.find(type);
            if (change != pending->second.end()) {
                change->second.canceled = true;
            }
        }
    }
    if (!keyNode || !IsStartEventReportEnabled()) {
        return;
    }
    auto type = hasTabsAncestor ? ChangeType::TABS : ChangeType::SWIPER;
    auto logicalNode = GetSwiperContentChangeNode(keyNode, hasTabsAncestor);
    auto nodeIter = activeContentChanges_.find(logicalNode->GetId());
    if (nodeIter == activeContentChanges_.end()) {
        return;
    }
    auto typeIter = nodeIter->second.find(type);
    if (typeIter == nodeIter->second.end()) {
        return;
    }
    auto activeChange = typeIter->second;
    CancelPendingSwiperEnd(activeChange);
    nodeIter->second.erase(typeIter);
    if (nodeIter->second.empty()) {
        activeContentChanges_.erase(nodeIter);
    }
    auto cancelType = hasTabsAncestor ? ChangeType::TABS_START_CANCEL : ChangeType::SWIPER_START_CANCEL;
    auto json = JsonUtil::CreateSharedPtrJson(true);
    json->Put("$type", activeChange.tag.c_str());
    json->Put("$ID", activeChange.nodeId);
    UiSessionManager::GetInstance()->ReportContentChangeEvent(cancelType, json->ToString());
}

void ContentChangeManager::OnDialogChangeEndInner(const RefPtr<FrameNode>& keyNode, bool isShow)
{
    bool contentChangeEnabled = IsContentChangeDetectEnable();
    bool pageSceneEnabled = NeedPageSceneDetect();
    if ((!contentChangeEnabled && !pageSceneEnabled) || !keyNode) {
        return;
    }
    ACE_SCOPED_TRACE("[ContentChangeManager] OnDialogChangeEnd");
    if (contentChangeEnabled) {
        auto simpleTree = JsonUtil::CreateSharedPtrJson(true);
        if (isShow) {
            keyNode->DumpSimplifyTreeWithParamConfig(0, simpleTree, false, { false, false, false });
        } else {
            simpleTree->Put("$type", keyNode->GetTag().c_str());
        }
        simpleTree->Put("show", isShow);
        UiSessionManager::GetInstance()->ReportContentChangeEvent(ChangeType::DIALOG, simpleTree->ToString());
#ifndef IS_RELEASE_VERSION
        int32_t nodeId = keyNode->GetId() * (isShow ? 1 : -1);
        dumpMgr_->AddReportRecord(std::make_tuple(ChangeType::DIALOG, nodeId, keyNode->GetTag()));
#endif
    }
    NotifyPageSceneContentChanged(true);
}

void ContentChangeManager::OnTextChangeEnd(const RectF& rect, const RectF& rootRect)
{
    if (!IsContentChangeDetectEnable() || !textCollecting_ || rect.IsEmpty() ||
        !rootRect.IsIntersectWith(rect) || IsContentChanging()) {
        return;
    }
    ACE_SCOPED_TRACE("[ContentChangeManager] OntextChange {%s}", rect.ToString().c_str());
    if (textAABB_.IsEmpty()) {
        textAABB_ = rect;
    } else {
        textAABB_.CombineRectTInner(rect);
    }
}

void ContentChangeManager::OnVsyncStart()
{
    if (!IsContentChangeDetectEnable()) {
        return;
    }

    StartTextAABBCollecting();
}

void ContentChangeManager::OnVsyncEndInner(const RectF& rootRect)
{
    bool contentChangeEnabled = IsContentChangeDetectEnable();
    bool pageSceneEnabled = NeedPageSceneDetect();
    if (!contentChangeEnabled && !pageSceneEnabled) {
        return;
    }

    if (contentChangeEnabled) {
        ProcessSwiperNodes();
        StopTextAABBCollecting(rootRect);
    }
    if (pageSceneEnabled) {
        FlushPageSceneNodeChanged();
    }
}

void ContentChangeManager::ProcessSwiperNodes()
{
    std::set<std::pair<WeakPtr<FrameNode>, bool>> changedSwiperNodes;
    changedSwiperNodes_.swap(changedSwiperNodes);
    bool hasExpiredReportNode = false;
    for (auto [weak, hasTabsAncestor] : changedSwiperNodes) {
        auto node = weak.Upgrade();
        if (!node) {
            hasExpiredReportNode = true;
            continue;
        }

        ReportSwiperEvent(node, hasTabsAncestor);
    }
    if (hasExpiredReportNode) {
        // Detach alone must preserve normal END. Only reclaim records whose reporting node no longer exists.
        for (auto iter = pendingSwiperChanges_.begin(); iter != pendingSwiperChanges_.end();) {
            if (iter->second.empty() || iter->second.begin()->second.reportNode.Invalid()) {
                iter = pendingSwiperChanges_.erase(iter);
            } else {
                ++iter;
            }
        }
    }
}

void ContentChangeManager::ReportSwiperEvent(const RefPtr<FrameNode>& node, bool hasTabsAncestor)
{
    auto type = hasTabsAncestor ? ChangeType::TABS : ChangeType::SWIPER;
    if (ConsumeCanceledSwiperEnd(node->GetId(), type)) {
        return;
    }
    auto pattern = node->GetPattern();
    CHECK_NULL_VOID(pattern);

    auto keyChildren = pattern->GetKeyFrameNodeWhenContentChanged();

    std::unordered_set<int32_t> visibleNode;
    std::unordered_set<int32_t> subTreeNode;
    visibleNode.emplace(node->GetId());

    for (auto& keyChild : keyChildren) {
        subTreeNode.emplace(keyChild->GetId());
        visibleNode.emplace(keyChild->GetId());
        auto parent = keyChild->GetParent();
        while (parent && !visibleNode.count(parent->GetId())) {
            visibleNode.emplace(parent->GetId());
            parent = parent->GetParent();
        }
    }

    std::function<std::pair<bool, bool>(const RefPtr<UINode>&)> dumpChecker = [&visibleNode, &subTreeNode]
        (const RefPtr<UINode>& node) -> std::pair<bool, bool> {
            CHECK_NULL_RETURN(node, std::make_pair(false, false));
            bool needDump = visibleNode.count(node->GetId());
            CHECK_EQUAL_RETURN(needDump, false, std::make_pair(false, false));
            bool isSubTreeRoot = subTreeNode.count(node->GetId());
            return std::make_pair(needDump, isSubTreeRoot);
    };

    auto rootNode = JsonUtil::CreateSharedPtrJson(true);
    node->DumpSimplifyTreeWithParamConfig(0, rootNode, true, { false, false, false }, dumpChecker);

    if (hasTabsAncestor) {
        auto parent = node->GetParent();
        while (parent) {
            auto jsonNode = JsonUtil::CreateSharedPtrJson(true);
            parent->DumpSimplifyTreeNode(jsonNode, { false, false, false });
            auto array = JsonUtil::CreateArray(true);
            array->PutRef(std::move(rootNode));
            jsonNode->PutRef("$children", std::move(array));
            rootNode = jsonNode;
            if (parent->GetTag() == V2::TABS_ETS_TAG) {
                break;
            }
            parent = parent->GetParent();
        }
    }

    ACE_SCOPED_TRACE("[ContentChangeManager] On%sChanged Reporting", hasTabsAncestor ? "Tabs" : "Swiper");
    UiSessionManager::GetInstance()->ReportContentChangeEvent(type, rootNode->ToString());
    CompleteSwiperContentChange(node->GetId(), type);
    lastTransitionReportTime_ = static_cast<uint64_t>(GetSysTimestamp());
#ifndef IS_RELEASE_VERSION
    dumpMgr_->AddReportRecord(
        std::make_tuple(hasTabsAncestor ? ChangeType::TABS : ChangeType::SWIPER, node->GetId(), node->GetTag()));
#endif
}

bool ContentChangeManager::IsTextAABBCollecting() const
{
    return IsContentChangeDetectEnable() && textCollecting_;
}

void ContentChangeManager::StartTextAABBCollecting()
{
    if (!IsContentChangeDetectEnable() || textCollecting_ || IsContentChanging()) {
        return;
    }

    uint64_t curr = static_cast<uint64_t>(GetSysTimestamp());
    if (curr - lastComponentReportTime_ < componentReportInterval_) {
        return;
    }
    textCollecting_ = true;
}

void ContentChangeManager::StopTextAABBCollecting(const RectF& rootRect)
{
    if (!IsContentChangeDetectEnable() || textAABB_.IsEmpty() || IsContentChanging()) {
        return;
    }
    if (rootRect.IsIntersectWith(textAABB_) && !IsInTransitionDelayWindow()) {
        float rootSize = rootRect.Height() * rootRect.Width();
        RectF intersectRect = rootRect.IntersectRectT(textAABB_);
        float textAABBSize = intersectRect.Height() * intersectRect.Width();
        ACE_SCOPED_TRACE("[ContentChangeManager] StopTextAABBCollecting {%s} / {%s} = %f",
            intersectRect.ToString().c_str(), rootRect.ToString().c_str(), textAABBSize / rootSize);
        if (textAABBSize >= rootSize * textContentRatio_) {
            UiSessionManager::GetInstance()->ReportContentChangeEvent(ChangeType::TEXT, "");
            lastComponentReportTime_ = static_cast<uint64_t>(GetSysTimestamp());
#ifndef IS_RELEASE_VERSION
            float currRatio = static_cast<float>(textAABBSize) / rootSize;
            dumpMgr_->AddReportRecord(std::make_tuple(ChangeType::TEXT, static_cast<int32_t>(currRatio * FACTOR), ""));
#endif
        }
    }

    textAABB_.Reset();
    textCollecting_ = false;
}

bool ContentChangeManager::NeedPageSceneDetect() const
{
    // Keep installed tracking and pending queries active until their UI-side cleanup.
    if (!pageSceneQueries_.empty() || IsPageSceneSplitTracking()) {
        return true;
    }
    auto uiSessionManager = UiSessionManager::GetInstance();
    return uiSessionManager && uiSessionManager->GetPageSceneRulesRegistered();
}

bool ContentChangeManager::NeedContentChangeReportOrPageSceneDetect() const
{
    return IsContentChangeDetectEnable() || NeedPageSceneDetect();
}

namespace {
void FinishGetPageScene(int32_t processId)
{
    auto session = UiSessionManager::GetInstance();
    if (session) {
        session->CompleteGetPageScene(processId);
    }
}
} // namespace

void ContentChangeManager::RunPageSceneTextInputDetection(const RefPtr<PipelineBase>& pipeline,
    const RefPtr<PageSceneTextInputRuntime>& runtime, int32_t processId, const std::string& ruleJson,
    bool isGetResult, bool forceReport)
{
    if (!pipeline || pipeline->IsDestroyed() || !runtime || !runtime->IsInitialized()) {
        if (isGetResult) {
            FinishGetPageScene(processId);
        }
        return;
    }
    bool detectionStarted = isGetResult ? runtime->BeginGet(processId)
                                        : runtime->TryBeginDetection(processId, ruleJson);
    if (!detectionStarted) {
        LOGW("PageScenePipelineDetect re-entry rejected, processId=%{public}d, isGetResult=%{public}d",
            processId, isGetResult);
        return;
    }
    auto endDetection = [runtime, processId, ruleJson, isGetResult]() {
        if (isGetResult) {
            runtime->CompleteGet(processId);
        } else {
            runtime->EndDetection(processId, ruleJson);
        }
    };
    std::optional<PageSceneRuleSet> queryRuleSet;
    const PageSceneRuleSet* ruleSet = nullptr;
    if (isGetResult) {
        queryRuleSet = PageSceneRuleManager::ParseRuleSet(ruleJson);
        ruleSet = queryRuleSet ? &*queryRuleSet : nullptr;
    } else {
        ruleSet = runtime->GetCompiledRuleSet(ruleJson);
    }
    if (!ruleSet) {
        endDetection();
        if (isGetResult) {
            FinishGetPageScene(processId);
        }
        return;
    }
    auto candidates = runtime->GetCandidateSnapshot();
    RectF viewport;
    if (!candidates.empty() && std::any_of(ruleSet->rules.begin(), ruleSet->rules.end(), [](const auto& rule) {
            return rule.enabled && rule.sceneType == TEXT_EDITOR_SCENE && rule.rectCulling;
        })) {
        viewport = runtime->GetViewportRect();
    }
    auto result = runtime->MatchFromCandidates(processId, *ruleSet, candidates, viewport, isGetResult);
    if (!result.has_value()) {
        endDetection();
        if (isGetResult) {
            FinishGetPageScene(processId);
        }
        return;
    }
    if (!isGetResult && !runtime->ShouldReport(processId, result.value(), forceReport)) {
        endDetection();
        return;
    }
    bool reportPosted = runtime->Report(pipeline->GetTaskExecutor(), processId, *ruleSet, *result,
        pipeline->GetCurrentPageName(), isGetResult);
    endDetection();
    if (isGetResult && !reportPosted) {
        FinishGetPageScene(processId);
    }
}

void ContentChangeManager::FlushPageSceneTextInputDetection()
{
    auto pipeline = pipeline_.Upgrade();
    if (!pipeline || pipeline->IsDestroyed()) {
        return;
    }
    auto runtime = pipeline->GetPageSceneTextInputRuntime();
    if (!runtime || (runtime->IsInitialized() && !runtime->ConsumePending())) {
        return;
    }
    auto session = UiSessionManager::GetInstance();
    CHECK_NULL_VOID(session);
    auto ruleJsons = session->GetPageSceneTextRuleSetJsons();
    if (ruleJsons.empty()) {
        return;
    }
    if (!runtime->IsInitialized()) {
        runtime->BootstrapFromTree();
        ruleJsons = session->GetPageSceneOnRegisterTextRuleJsons();
    }
    auto executor = pipeline->GetTaskExecutor();
    CHECK_NULL_VOID(executor);
    for (const auto& [pid, json] : ruleJsons) {
        executor->PostTask(
            [owner = pipeline_, weakRuntime = WeakPtr<PageSceneTextInputRuntime>(runtime),
                processId = pid, ruleJson = json]() {
                RunPageSceneTextInputDetection(owner.Upgrade(), weakRuntime.Upgrade(), processId, ruleJson, false);
            },
            TaskExecutor::TaskType::UI, "ArkUIPageScenePipelineDetect");
    }
}

void ContentChangeManager::NotifyPageSceneContentChanged(bool flushNow)
{
    MarkPageSceneSplitDirty();
    auto uiSessionManager = UiSessionManager::GetInstance();
    if (!uiSessionManager || !uiSessionManager->GetPageSceneRulesRegistered()) {
        return;
    }
    auto pipeline = pipeline_.Upgrade();
    auto runtime = pipeline ? pipeline->GetPageSceneTextInputRuntime() : nullptr;
    if (runtime) {
        runtime->MarkPending();
    }
    uiSessionManager->NotifyPageSceneContentChanged();
    if (flushNow) {
        FlushPageSceneNodeChanged();
    }
}

void ContentChangeManager::FlushPageSceneNodeChanged()
{
    FlushPageSceneQueries();
    FlushPageSceneSplitDetection();
    if (IsContentChanging()) {
        return;
    }
    auto uiSessionManager = UiSessionManager::GetInstance();
    if (uiSessionManager && uiSessionManager->GetPageSceneRulesRegistered()) {
        FlushPageSceneTextInputDetection();
        uiSessionManager->FlushPageSceneNodeChanged();
    }
}

void ContentChangeManager::OnSwiperScrollStartInner(const RefPtr<FrameNode>& keyNode)
{
    CHECK_NULL_VOID(keyNode);
    inspectorTreeUiState_->Start(InspectorTreeActivity::SWIPER_SCROLL, keyNode->GetId());
    ACE_SCOPED_TRACE("[ContentChangeManager] OnSwiperScrollStart");
    scrollingSwiperNodes_.emplace(keyNode->GetId());
}

bool ContentChangeManager::IsSwiperScrolling() const
{
    return !scrollingSwiperNodes_.empty();
}

void ContentChangeManager::OnScrollChangeStartInner(const RefPtr<FrameNode>& keyNode)
{
    CHECK_NULL_VOID(keyNode);
    inspectorTreeUiState_->Start(InspectorTreeActivity::SCROLL, keyNode->GetId());
    bool contentChangeEnabled = IsContentChangeDetectEnable();
    bool pageSceneEnabled = NeedPageSceneDetect();
    if (!contentChangeEnabled && !pageSceneEnabled) {
        return;
    }
    scrollingNodes_.emplace(keyNode->GetId());
#ifndef IS_RELEASE_VERSION
    if (contentChangeEnabled) {
        dumpMgr_->AddScrollRecord(std::make_tuple(true, keyNode->GetId(), keyNode->GetTag(), scrollingNodes_.size()));
    }
#endif
}

void ContentChangeManager::OnScrollRemovedInner(int32_t nodeId)
{
    inspectorTreeUiState_->Stop(InspectorTreeActivity::SCROLL, nodeId);
    if (scrollingNodes_.count(nodeId)) {
        scrollingNodes_.erase(nodeId);
    }
}

bool ContentChangeManager::IsScrolling() const
{
    return !scrollingNodes_.empty();
}

bool ContentChangeManager::IsTransitioning() const
{
    return !transitioningNodes_.empty();
}

bool ContentChangeManager::IsContentChanging() const
{
    return IsScrolling() || IsTransitioning() || IsSwiperScrolling();
}

uint32_t ContentChangeManager::ConvertEventStringToEnum(const std::string& type) const
{
    std::map<std::string, uint32_t> eventMap = {
        { "scrollTo", SCROLL_TO },
        { "scrollToIndex", SCROLL_TO_INDEX },
    };
    auto it = eventMap.find(type);
    return it == eventMap.end() ? NONE : it->second;
}

uint32_t ContentChangeManager::GetIgnoreEventMask(const std::string& ignoreEventType) const
{
    uint32_t mask = 0;
    auto json = JsonUtil::ParseJsonString(ignoreEventType);
    if (!json || !json->IsValid() || !json->IsObject()) {
        return mask;
    }
    auto scrollValue = json->GetValue("SCROLL");
    if (scrollValue && scrollValue->IsArray()) {
        int32_t arraySize = scrollValue->GetArraySize();
        for (int32_t i = 0; i < arraySize; i++) {
            auto item = scrollValue->GetArrayItem(i);
            if (item && item->IsString()) {
                uint32_t eventType = ConvertEventStringToEnum(item->GetString());
                mask |= eventType;
            }
        }
    }
    auto arkwebValue = json->GetValue("ARKWEB");
    if (arkwebValue && arkwebValue->IsArray()) {
        int32_t arraySize = arkwebValue->GetArraySize();
        for (int32_t i = 0; i < arraySize; i++) {
            auto item = arkwebValue->GetArrayItem(i);
            if (item && item->IsString()) {
                std::string typeStr = item->GetString();
                mask |= (typeStr == "all" ? ARKWEB_ALL : NONE);
            }
        }
    }
    return mask;
}

bool ContentChangeManager::IsIgnoringEventType(uint32_t type) const
{
    return (ignoreEventMask_ & type) != 0;
}

void ContentChangeManager::OnImageChangeEnd(const WeakPtr<FrameNode>& keyNode, const std::string& sourceType,
    const RectF& rootRect)
{
    if (!IsContentChangeDetectEnable() || IsContentChanging()) {
        return;
    }

    auto task = [weakNode = keyNode, sourceType, rootRect, weakMgr = WeakClaim(this)]() {
        auto node = weakNode.Upgrade();
        CHECK_NULL_VOID(node);
        auto mgr = weakMgr.Upgrade();
        CHECK_NULL_VOID(mgr);
        int32_t nodeId = node->GetId();
        auto rect = node->GetTransformRectRelativeToWindowOnlyVisible();
        int32_t width = static_cast<int32_t>(rect.Width());
        int32_t height = static_cast<int32_t>(rect.Height());
        if (width < mgr->imageMinWidth_ || height < mgr->imageMinHeight_ || !rootRect.IsIntersectWith(rect)) {
            return;
        }
        ACE_SCOPED_TRACE("[ContentChangeManager] OnImageChangeEnd {%d} : %d x %d (%s)",
            nodeId, width, height, sourceType.c_str());
        mgr->imageChangeList_.emplace_back(nodeId, rect, sourceType);

        // delay to report when beyond interval
        mgr->RemoveImageReportTask();
        uint64_t curr = static_cast<uint64_t>(GetSysTimestamp());
        uint64_t elapsed = curr - mgr->lastComponentReportTime_;
        uint32_t delay = 0;
        if (elapsed < mgr->componentReportInterval_) {
            delay = (mgr->componentReportInterval_ - elapsed) / mgr->NS_PER_MS;
        }
        mgr->PostImageReportTask(delay);
    };

    CHECK_NULL_VOID(taskExecutor_);
    taskExecutor_->PostTask(task, TaskExecutor::TaskType::UI, imageChangeTaskName_);
}

void ContentChangeManager::RemoveImageReportTask()
{
    CHECK_NULL_VOID(taskExecutor_);
    taskExecutor_->RemoveTask(TaskExecutor::TaskType::UI, imageReportTaskName_);
}

void ContentChangeManager::PostImageReportTask(uint32_t delay)
{
    auto task = [weak = WeakClaim(this)]() {
        auto mgr = weak.Upgrade();
        CHECK_NULL_VOID(mgr);
        mgr->ReportImageEvent();
    };
    CHECK_NULL_VOID(taskExecutor_);
    taskExecutor_->PostDelayedTask(task, TaskExecutor::TaskType::UI, delay, imageReportTaskName_);
}

void ContentChangeManager::ReportImageEvent()
{
    std::vector<std::tuple<int32_t, RectF, std::string>> imageChangeList;
    imageChangeList_.swap(imageChangeList);

    if (imageChangeList.empty() || IsInTransitionDelayWindow()) {
        return;
    }

    auto json = JsonUtil::CreateSharedPtrJson(true);
    auto imagesArray = JsonUtil::CreateArray(true);

    std::string sourceTypes;
    for (const auto& [nodeId, rect, sourceType] : imageChangeList) {
        auto imageJson = JsonUtil::CreateSharedPtrJson(true);
        imageJson->Put("$ID", nodeId);
        imageJson->Put("$rect", rect.ToBounds().c_str());
        imageJson->Put("sourceType", sourceType.c_str());
        imagesArray->PutRef(std::move(imageJson));

        if (!sourceTypes.empty()) {
            sourceTypes += ",";
        }
        sourceTypes += sourceType;
    }

    json->PutRef("images", std::move(imagesArray));
    UiSessionManager::GetInstance()->ReportContentChangeEvent(ChangeType::IMAGE_LOADED, json->ToString());
    lastComponentReportTime_ = static_cast<uint64_t>(GetSysTimestamp());

#ifndef IS_RELEASE_VERSION
    int32_t imageCount = static_cast<int32_t>(imageChangeList.size());
    dumpMgr_->AddReportRecord(std::make_tuple(ChangeType::IMAGE_LOADED, imageCount, sourceTypes));
#endif
}

bool ContentChangeManager::IsInTransitionDelayWindow() const
{
    uint64_t curr = static_cast<uint64_t>(GetSysTimestamp());
    return curr < lastTransitionReportTime_ + componentReportDelayTime_;
}

void ContentChangeManager::DeferPageSceneQuery(
    int32_t processId, std::function<bool()>&& run, std::function<void()>&& cancel)
{
    auto query = std::make_shared<DeferredPageSceneQuery>();
    query->run = std::move(run);
    query->cancel = std::move(cancel);
    pageSceneQueries_[processId] = std::move(query);
}

size_t ContentChangeManager::GetPendingPageSceneQueryCount() const
{
    return pageSceneQueries_.size();
}

void ContentChangeManager::CancelPageSceneQuery(int32_t processId)
{
    auto pending = pageSceneQueries_.extract(processId);
    // Destruction invokes cancellation after the entry is detached, allowing reentrancy.
}

void ContentChangeManager::FlushPageSceneQueries()
{
    auto pending = std::move(pageSceneQueries_);
    pageSceneQueries_.clear();
    for (auto& [pid, query] : pending) {
        if (query->run()) {
            query->cancel = nullptr;
        } else {
            pageSceneQueries_.try_emplace(pid, std::move(query));
        }
    }
}

namespace {
std::atomic<uint32_t> g_pageSceneSplitTrackers { 0 };

bool IsAllowedSplitRoot(const RefPtr<UINode>& node, const std::unordered_map<int32_t, WeakPtr<FrameNode>>& roots)
{
    auto found = roots.find(node->GetId());
    return found != roots.end() && found->second.Upgrade() == node;
}

bool IsSplitScopeBlocked(const RefPtr<UINode>& node)
{
    auto frame = AceType::DynamicCast<FrameNode>(node);
    return frame && frame->IsWindowBoundary();
}

bool FindPageSceneSplitRoot(RefPtr<UINode> current, const std::unordered_map<int32_t, WeakPtr<FrameNode>>& roots)
{
    while (current) {
        if (IsAllowedSplitRoot(current, roots)) {
            return true;
        }
        if (IsSplitScopeBlocked(current)) {
            return false;
        }
        current = current->GetParent();
    }
    return false;
}

} // namespace

ContentChangeManager::SplitTrackingState::SplitTrackingState()
{
    g_pageSceneSplitTrackers.fetch_add(1, std::memory_order_relaxed);
}

ContentChangeManager::SplitTrackingState::~SplitTrackingState()
{
    g_pageSceneSplitTrackers.fetch_sub(1, std::memory_order_relaxed);
}

bool ContentChangeManager::HasPageSceneSplitTracking()
{
    return g_pageSceneSplitTrackers.load(std::memory_order_relaxed) != 0;
}

bool ContentChangeManager::IsPageSceneSplitTracking() const
{
    return splitTracking_ != nullptr;
}

uint64_t ContentChangeManager::GetPageSceneSplitSeedVisits() const
{
    return splitTracking_ ? splitTracking_->seedVisits : 0;
}

void ContentChangeManager::SplitTrackingState::PrunePageSceneSplitTags(const std::set<std::string>& tags)
{
    auto& state = *this;
    std::vector<int32_t> removed;
    for (const auto& [id, tag] : state.nodeTags) {
        if (tags.count(tag) == 0) {
            removed.emplace_back(id);
        }
    }
    ErasePageSceneSplitNodes(removed);
}

void ContentChangeManager::ConfigurePageSceneSplitTracking(const std::set<std::string>& tags, bool trackNavigation)
{
    if (IsPageSceneSplitInSubwindow()) {
        return;
    }
    auto nextTags = tags;
    if (trackNavigation) {
        nextTags.insert(V2::NAVIGATION_VIEW_ETS_TAG);
    }
    if (nextTags.empty()) {
        splitTracking_.reset();
        return;
    }
    if (!splitTracking_) {
        splitTracking_ = std::make_unique<SplitTrackingState>();
    }
    splitTracking_->UpdatePageSceneSplitTags(nextTags);
}

void ContentChangeManager::SplitTrackingState::UpdatePageSceneSplitTags(const std::set<std::string>& tags)
{
    auto& state = *this;
    if (state.tags == tags) {
        return;
    }
    std::set_difference(tags.begin(), tags.end(), state.tags.begin(), state.tags.end(),
        std::inserter(state.pendingTags, state.pendingTags.end()));
    std::set<std::string> retained;
    std::set_intersection(state.pendingTags.begin(), state.pendingTags.end(), tags.begin(), tags.end(),
        std::inserter(retained, retained.end()));
    state.pendingTags.swap(retained);
    PrunePageSceneSplitTags(tags);
    state.tags = tags;
    state.trackedTags.clear();
    state.trackedTags.insert(tags.begin(), tags.end());
    state.dirty = true;
}

void ContentChangeManager::SetPageSceneSplitDetector(std::function<void()>&& detector)
{
    if (!splitTracking_ || IsPageSceneSplitInSubwindow()) {
        return;
    }
    auto& state = *splitTracking_;
    state.detector = std::move(detector);
}

bool ContentChangeManager::SplitTrackingState::IsInsidePageSceneSplitRoots(const RefPtr<UINode>& node) const
{
    return FindPageSceneSplitRoot(node, this->roots);
}

void ContentChangeManager::SplitTrackingState::RemovePageSceneSplitAncestors(int32_t nodeId)
{
    auto& state = *this;
    auto record = state.nodeAncestors.find(nodeId);
    if (record == state.nodeAncestors.end()) {
        return;
    }
    for (auto id : record->second) {
        auto count = state.ancestorIds.find(id);
        if (count != state.ancestorIds.end() && --count->second == 0) {
            state.ancestorIds.erase(count);
        }
    }
    state.nodeAncestors.erase(record);
}

void ContentChangeManager::SplitTrackingState::AddPageSceneSplitNode(const RefPtr<FrameNode>& node)
{
    if (!node) {
        return;
    }
    if (!ContentChangeManager::IsPageSceneSplitWindowSupported(node->GetContext())) {
        return;
    }
    IndexPageSceneSplitNode(node);
}

void ContentChangeManager::SplitTrackingState::IndexPageSceneSplitNode(const RefPtr<FrameNode>& node)
{
    auto& state = *this;
    if (state.trackedTags.count(node->GetTag()) == 0) {
        return;
    }
    RemovePageSceneSplitAncestors(node->GetId());
    state.nodes[node->GetId()] = node;
    state.nodeTags[node->GetId()] = node->GetTag();
    state.tagBuckets[node->GetTag()][node->GetId()] = node;
    // Ancestors outside the discovery roots remain state and geometry dependencies.
    auto ancestor = node->GetParent();
    auto& ids = state.nodeAncestors[node->GetId()];
    while (ancestor) {
        ids.emplace_back(ancestor->GetId());
        ++state.ancestorIds[ancestor->GetId()];
        ancestor = ancestor->GetParent();
    }
}

namespace {
bool IsForeignSplitBranch(const RefPtr<UINode>& node)
{
    auto frame = AceType::DynamicCast<FrameNode>(node);
    if (!frame) {
        return false;
    }
    if (frame->IsWindowBoundary()) {
        return true;
    }
    auto context = frame->GetContext();
    if (!context) {
        return false;
    }
    return !ContentChangeManager::IsPageSceneSplitWindowSupported(context);
}

bool CanDiscoverSplitBranch(const RefPtr<UINode>& node, bool root)
{
    if (!node) {
        return false;
    }
    return root || !IsForeignSplitBranch(node);
}

std::set<int32_t> GetSupportedSplitRootIds(const std::vector<RefPtr<FrameNode>>& roots)
{
    std::set<int32_t> ids;
    for (const auto& root : roots) {
        if (root && ContentChangeManager::IsPageSceneSplitWindowSupported(root->GetContext())) {
            ids.insert(root->GetId());
        }
    }
    return ids;
}
} // namespace

void ContentChangeManager::SplitTrackingState::SeedPageSceneSplitSubtree(
    const RefPtr<UINode>& node, const std::set<std::string>& tags, bool root)
{
    if (!CanDiscoverSplitBranch(node, root)) {
        return;
    }
    ++this->seedVisits;
    if (tags.count(node->GetTag()) != 0) {
        AddPageSceneSplitNode(AceType::DynamicCast<FrameNode>(node));
    }
    // Retain weak entries for hidden branches, allowing visibility restoration
    // without a new tree scan. Discovery never requests geometry or a frame.
    for (const auto& child : node->GetChildren()) {
        SeedPageSceneSplitSubtree(child, tags);
    }
}

void ContentChangeManager::SplitTrackingState::PrunePageSceneSplitRoots()
{
    auto& state = *this;
    std::vector<int32_t> removed;
    for (const auto& [id, weak] : state.nodes) {
        if (!IsInsidePageSceneSplitRoots(weak.Upgrade())) {
            removed.emplace_back(id);
        }
    }
    ErasePageSceneSplitNodes(removed);
}

namespace {
bool HasSupportedSplitRoots(const std::vector<RefPtr<FrameNode>>& roots, const std::set<int32_t>& ids)
{
    return roots.empty() || !ids.empty();
}
} // namespace

void ContentChangeManager::SeedPageSceneSplitNodes(const std::vector<RefPtr<FrameNode>>& roots)
{
    if (!IsPageSceneSplitTracking() || IsPageSceneSplitInSubwindow()) {
        return;
    }
    auto ids = GetSupportedSplitRootIds(roots);
    if (!HasSupportedSplitRoots(roots, ids)) {
        return;
    }
    splitTracking_->RefreshPageSceneSplitRoots(roots, std::move(ids));
}

void ContentChangeManager::SplitTrackingState::RefreshPageSceneSplitRoots(
    const std::vector<RefPtr<FrameNode>>& roots, std::set<int32_t> ids)
{
    auto& state = *this;
    std::set<int32_t> added;
    std::unordered_map<int32_t, WeakPtr<FrameNode>> nextRoots;
    for (const auto& root : roots) {
        if (!root || ids.count(root->GetId()) == 0) {
            continue;
        }
        auto previous = state.roots.find(root->GetId());
        if (previous == state.roots.end() || previous->second.Upgrade() != root) {
            added.insert(root->GetId());
        }
        nextRoots.emplace(root->GetId(), root);
    }
    const bool rootsChanged = ids != state.rootIds || !added.empty();
    if (!rootsChanged && state.pendingTags.empty()) {
        return;
    }
    state.rootIds = std::move(ids);
    state.roots = std::move(nextRoots);
    if (rootsChanged) {
        PrunePageSceneSplitRoots();
        // During detection this batch already evaluates removals and exits.
        state.dirty = state.dirty || !state.detecting;
    }
    for (const auto& root : roots) {
        if (!root || state.rootIds.count(root->GetId()) == 0) {
            continue;
        }
        const auto& tags = added.count(root->GetId()) != 0 ? state.tags : state.pendingTags;
        if (!tags.empty()) {
            SeedPageSceneSplitSubtree(root, tags, true);
        }
    }
    state.pendingTags.clear();
}

bool ContentChangeManager::SplitTrackingState::IsPageSceneSplitNavigationDependency(const FrameNode* node) const
{
    if (this->trackedTags.count(V2::NAVIGATION_VIEW_ETS_TAG) == 0) {
        return false;
    }
    return node->GetTag() == V2::NAVBAR_ETS_TAG || node->GetTag() == V2::NAVDESTINATION_VIEW_ETS_TAG;
}

bool ContentChangeManager::IsPageSceneSplitNodeRelevant(const FrameNode* node) const
{
    if (!IsPageSceneSplitTracking()) {
        return false;
    }
    const auto& state = *splitTracking_;
    if (state.trackedTags.count(node->GetTag()) != 0) {
        return true;
    }
    return state.ancestorIds.count(node->GetId()) != 0 ||
           splitTracking_->IsPageSceneSplitNavigationDependency(node);
}

void ContentChangeManager::SplitTrackingState::AttachPageSceneSplitNode(const RefPtr<FrameNode>& node)
{
    auto& state = *this;
    if (state.trackedTags.count(node->GetTag()) == 0 || !IsInsidePageSceneSplitRoots(node)) {
        return;
    }
    IndexPageSceneSplitNode(node);
}

void ContentChangeManager::SplitTrackingState::MarkPageSceneSplitNodeDirty(const RefPtr<FrameNode>& node)
{
    auto& state = *this;
    if (state.dirty) {
        return;
    }
    if (HasRelevantPageSceneSplitNode(node->GetId())) {
        state.dirty = true;
        return;
    }
    MarkPageSceneSplitNavigationDirty(node);
}

bool ContentChangeManager::SplitTrackingState::IsTrackedSplitNavigation(const RefPtr<UINode>& node) const
{
    return node->GetTag() == V2::NAVIGATION_VIEW_ETS_TAG && this->nodes.count(node->GetId()) != 0;
}

void ContentChangeManager::SplitTrackingState::MarkPageSceneSplitNavigationDirty(const RefPtr<FrameNode>& node)
{
    if (!IsPageSceneSplitNavigationDependency(AceType::RawPtr(node))) {
        return;
    }
    auto& state = *this;
    auto ancestor = node->GetParent();
    while (ancestor) {
        if (IsTrackedSplitNavigation(ancestor)) {
            state.dirty = true;
            return;
        }
        ancestor = ancestor->GetParent();
    }
}

bool ContentChangeManager::NeedsPageSceneSplitNodeUpdate(bool attached) const
{
    return IsPageSceneSplitTracking() && (attached || !splitTracking_->dirty);
}

void ContentChangeManager::NotifyPageSceneSplitNodeChanged(const RefPtr<FrameNode>& node, bool attached)
{
    if (!node || !IsPageSceneSplitNodeRelevant(AceType::RawPtr(node))) {
        return;
    }
    if (NeedsPageSceneSplitNodeUpdate(attached)) {
        splitTracking_->HandlePageSceneSplitNodeChanged(node, attached);
    }
}

void ContentChangeManager::NotifyPageSceneSplitChanged(const RefPtr<FrameNode>& node, bool attached)
{
    // Context validation (thread safety, window eligibility, manager routing) is
    // done by FrameNode; only the manager bound to the node is invoked there.
    if (!node || !IsPageSceneSplitTracking()) {
        return;
    }
    NotifyPageSceneSplitNodeChanged(node, attached);
}

void ContentChangeManager::SplitTrackingState::HandlePageSceneSplitNodeChanged(
    const RefPtr<FrameNode>& node, bool attached)
{
    if (!ContentChangeManager::IsPageSceneSplitWindowSupported(node->GetContext())) {
        return;
    }
    if (attached) {
        AttachPageSceneSplitNode(node);
    }
    MarkPageSceneSplitNodeDirty(node);
}

void ContentChangeManager::SplitTrackingState::ErasePageSceneSplitNode(int32_t nodeId)
{
    auto& state = *this;
    auto tag = state.nodeTags.find(nodeId);
    if (tag != state.nodeTags.end()) {
        auto& bucket = state.tagBuckets[tag->second];
        bucket.erase(nodeId);
        if (bucket.empty()) {
            state.tagBuckets.erase(tag->second);
        }
        state.nodeTags.erase(tag);
    }
    state.nodes.erase(nodeId);
    RemovePageSceneSplitAncestors(nodeId);
}

bool ContentChangeManager::SplitTrackingState::HasRelevantPageSceneSplitNode(int32_t nodeId) const
{
    const auto& state = *this;
    return state.nodes.count(nodeId) != 0 || state.ancestorIds.count(nodeId) != 0;
}

void ContentChangeManager::SplitTrackingState::ErasePageSceneSplitNodes(const std::vector<int32_t>& nodeIds)
{
    for (auto id : nodeIds) {
        ErasePageSceneSplitNode(id);
    }
}

void ContentChangeManager::RemovePageSceneSplitNode(int32_t nodeId)
{
    if (!IsPageSceneSplitTracking() || IsPageSceneSplitInSubwindow()) {
        return;
    }
    auto& state = *splitTracking_;
    const auto relevant = splitTracking_->HasRelevantPageSceneSplitNode(nodeId);
    splitTracking_->ErasePageSceneSplitNode(nodeId);
    state.dirty = state.dirty || relevant;
}

void ContentChangeManager::SplitTrackingState::AppendPageSceneSplitBucket(
    const std::string& tag, std::vector<RefPtr<FrameNode>>& nodes)
{
    auto& state = *this;
    auto bucket = state.tagBuckets.find(tag);
    if (bucket == state.tagBuckets.end()) {
        return;
    }
    std::vector<int32_t> expired;
    for (const auto& [id, weak] : bucket->second) {
        auto node = weak.Upgrade();
        if (!IsInsidePageSceneSplitRoots(node)) {
            expired.emplace_back(id);
        } else {
            nodes.emplace_back(std::move(node));
        }
    }
    ErasePageSceneSplitNodes(expired);
}

std::vector<RefPtr<FrameNode>> ContentChangeManager::GetPageSceneSplitNodes(const std::set<std::string>& tags)
{
    std::vector<RefPtr<FrameNode>> nodes;
    if (!IsPageSceneSplitTracking() || IsPageSceneSplitInSubwindow()) {
        return nodes;
    }
    for (const auto& tag : tags) {
        splitTracking_->AppendPageSceneSplitBucket(tag, nodes);
    }
    // Only requested buckets are upgraded/sorted; stable node order is preserved.
    std::sort(
        nodes.begin(), nodes.end(), [](const auto& left, const auto& right) { return left->GetId() < right->GetId(); });
    return nodes;
}

std::vector<RefPtr<FrameNode>> ContentChangeManager::GetPageSceneSplitNodes()
{
    if (!IsPageSceneSplitTracking()) {
        return {};
    }
    return GetPageSceneSplitNodes(splitTracking_->tags);
}

void ContentChangeManager::MarkPageSceneSplitDirty()
{
    if (!splitTracking_ || IsPageSceneSplitInSubwindow()) {
        return;
    }
    splitTracking_->dirty = true;
}

void ContentChangeManager::FlushPageSceneSplitDetection()
{
    auto* state = splitTracking_.get();
    if (!state || !state->dirty || state->detecting || IsContentChanging() || !state->detector ||
        IsPageSceneSplitInSubwindow()) {
        return;
    }
    state->dirty = false;
    state->detecting = true;
    // A detector may clear the last registration. Copy the callable before
    // invocation and access the state only through the owning unique_ptr after
    // that callback, so a discarded state is never touched.
    auto detector = state->detector;
    detector();
    if (splitTracking_ && splitTracking_.get() == state) {
        splitTracking_->detecting = false;
    }
}

} // namespace OHOS::Ace::NG
