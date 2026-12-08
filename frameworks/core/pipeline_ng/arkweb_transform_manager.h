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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_PIPELINE_NG_ARKWEB_TRANSFORM_MANAGER_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_PIPELINE_NG_ARKWEB_TRANSFORM_MANAGER_H

#include <cstdint>
#include <functional>
#include <memory>
#include <unordered_map>

#include "base/memory/ace_type.h"
#include "base/utils/macros.h"

namespace OHOS::Rosen {
class RSTransaction;
}

namespace OHOS::Ace::NG {

class ACE_EXPORT ArkWebTransformManager : public Referenced {
public:
    using TransformHintChangedCallback =
        std::function<void(uint32_t, const std::shared_ptr<Rosen::RSTransaction>&)>;

    ArkWebTransformManager() = default;
    ~ArkWebTransformManager() override = default;

    int32_t RegisterTransformHintChangedCallback(TransformHintChangedCallback&& callback);

    void UnregisterTransformHintChangedCallback(int32_t callbackId);

    void OnTransformHintChanged(uint32_t transform,
        const std::shared_ptr<Rosen::RSTransaction>& rsTransaction);

    void SetIsLayoutFullScreen(bool value);
    bool IsFullScreen() const;

private:
    int32_t callbackId_ = 0;
    uint32_t transformHint_ = 0;
    bool isLayoutFullScreen_ = false;
    std::unordered_map<int32_t, TransformHintChangedCallback> callbackMap_;
};

} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_PIPELINE_NG_ARKWEB_TRANSFORM_MANAGER_H