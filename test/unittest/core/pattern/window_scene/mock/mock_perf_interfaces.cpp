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

#include "mock_perf_interfaces.h"

#include "base/perfmonitor/perf_interfaces.h"

namespace OHOS::Ace {
namespace {
int32_t g_notifySplashExitTimeCallCount = 0;
std::string g_lastSplashExitBundleName;
int64_t g_lastSplashExitTime = 0;
} // namespace

void ResetNotifySplashExitTimeForTest()
{
    g_notifySplashExitTimeCallCount = 0;
    g_lastSplashExitBundleName.clear();
    g_lastSplashExitTime = 0;
}

int32_t GetNotifySplashExitTimeCallCountForTest()
{
    return g_notifySplashExitTimeCallCount;
}

std::string GetLastSplashExitBundleNameForTest()
{
    return g_lastSplashExitBundleName;
}

int64_t GetLastSplashExitTimeForTest()
{
    return g_lastSplashExitTime;
}

void PerfInterfaces::SetScrollState(bool state)
{
    (void)state;
}

void PerfInterfaces::RecordInputEvent(PerfActionType type, PerfSourceType sourceType, int64_t time)
{
    (void)type;
    (void)sourceType;
    (void)time;
}

void PerfInterfaces::RecordInputEvent(PerfActionType type, PerfSourceType sourceType, int64_t time,
    int32_t xPos, int32_t yPos)
{
    (void)type;
    (void)sourceType;
    (void)time;
    (void)xPos;
    (void)yPos;
}

int64_t PerfInterfaces::GetInputTime(const std::string& sceneId, PerfActionType type, const std::string& note)
{
    (void)sceneId;
    (void)type;
    (void)note;
    return 0;
}

void PerfInterfaces::NotifyAppJankStatsBegin()
{
}

void PerfInterfaces::NotifyAppJankStatsEnd()
{
}

void PerfInterfaces::NotifySplashExitTime(const std::string& bundleName, int64_t splashExitTime)
{
    ++g_notifySplashExitTimeCallCount;
    g_lastSplashExitBundleName = bundleName;
    g_lastSplashExitTime = splashExitTime;
}

void PerfInterfaces::SetPageUrl(const std::string& pageUrl)
{
    (void)pageUrl;
}

std::string PerfInterfaces::GetPageUrl()
{
    return {};
}

void PerfInterfaces::SetPageName(const std::string& pageName)
{
    (void)pageName;
}

std::string PerfInterfaces::GetPageName()
{
    return {};
}

void PerfInterfaces::SetAppForeground(bool isShow)
{
    (void)isShow;
}

void PerfInterfaces::SetAppStartStatus()
{
}

bool PerfInterfaces::IsScrollJank(const std::string& sceneId)
{
    (void)sceneId;
    return false;
}

void PerfInterfaces::Start(const std::string& sceneId, PerfActionType type, const std::string& note)
{
    (void)sceneId;
    (void)type;
    (void)note;
}

void PerfInterfaces::End(const std::string& sceneId, bool isRsRender)
{
    (void)sceneId;
    (void)isRsRender;
}

void PerfInterfaces::StartCommercial(const std::string& sceneId, PerfActionType type, const std::string& note)
{
    (void)sceneId;
    (void)type;
    (void)note;
}

void PerfInterfaces::EndCommercial(const std::string& sceneId, bool isRsRender)
{
    (void)sceneId;
    (void)isRsRender;
}

void PerfInterfaces::SetFrameTime(int64_t vsyncTime, int64_t duration, double jank, const std::string& windowName)
{
    (void)vsyncTime;
    (void)duration;
    (void)jank;
    (void)windowName;
}

void PerfInterfaces::SetSubHealthInfo(const std::string& info, const std::string& reason, const int32_t duration)
{
    (void)info;
    (void)reason;
    (void)duration;
}

void PerfInterfaces::ReportJankFrameApp(double jank, int32_t jankThreshold)
{
    (void)jank;
    (void)jankThreshold;
}

void PerfInterfaces::ReportPageShowMsg(const std::string& pageUrl, const std::string& bundleName,
    const std::string& pageName)
{
    (void)pageUrl;
    (void)bundleName;
    (void)pageName;
}

void PerfInterfaces::SetApplicationInfo()
{
}

void PerfInterfaces::ReportSurface(const uint64_t& uniqueId, const std::string& surfaceName,
    const std::string& componentName, const std::string& bundleName, const int32_t pid)
{
    (void)uniqueId;
    (void)surfaceName;
    (void)componentName;
    (void)bundleName;
    (void)pid;
}

void PerfInterfaces::ReportComponentDetach(const uint64_t& uniqueId, const std::string& surfaceName,
    const std::string& componentName, const std::string& bundleName, const int32_t pid)
{
    (void)uniqueId;
    (void)surfaceName;
    (void)componentName;
    (void)bundleName;
    (void)pid;
}

} // namespace OHOS::Ace
