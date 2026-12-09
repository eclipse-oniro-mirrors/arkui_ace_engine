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

#include "core/pipeline_ng/arkweb_transform_manager.h"

#include "base/log/ace_trace.h"

namespace OHOS::Ace::NG {

int32_t ArkWebTransformManager::RegisterTransformHintChangedCallback(
    TransformHintChangedCallback&& callback)
{
    if (callback) {
        callback(transformHint_, nullptr);
        callbackMap_.emplace(++callbackId_, std::move(callback));
        return callbackId_;
    }
    return 0;
}

void ArkWebTransformManager::UnregisterTransformHintChangedCallback(int32_t callbackId)
{
    callbackMap_.erase(callbackId);
}

void ArkWebTransformManager::OnTransformHintChanged(
    uint32_t transform, const std::shared_ptr<Rosen::RSTransaction>& rsTransaction)
{
    for (auto&& [id, callback] : callbackMap_) {
        ACE_SCOPED_TRACE("OnTransformHintChanged id: %d callback(%d)", id, transform);
        if (callback) {
            callback(transform, rsTransaction);
        }
    }
    transformHint_ = transform;
}

void ArkWebTransformManager::SetIsLayoutFullScreen(bool value)
{
    isLayoutFullScreen_ = value;
}

bool ArkWebTransformManager::IsFullScreen() const
{
    return isLayoutFullScreen_;
}

} // namespace OHOS::Ace::NG