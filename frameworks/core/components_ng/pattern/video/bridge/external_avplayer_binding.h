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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_VIDEO_BRIDGE_EXTERNAL_AVPLAYER_BINDING_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_VIDEO_BRIDGE_EXTERNAL_AVPLAYER_BINDING_H

#include <memory>
#include <string>
#include <vector>

#include "core/components_ng/pattern/video/external_avplayer.h"
#include "ecmascript/napi/include/jsnapi.h"
#include "napi/native_api.h"

namespace OHOS::Ace::NG {
class VideoPattern;

class ExternalAVPlayerBinding : public ExternalAVPlayer {
    DECLARE_ACE_TYPE(ExternalAVPlayerBinding, ExternalAVPlayer);
public:
    ExternalAVPlayerBinding(const WeakPtr<FrameNode>& host, napi_env env, napi_value player, napi_value events);
    ~ExternalAVPlayerBinding() override;

    bool Bind();
    bool BindSurface(const std::string& surfaceId) override;
    void Unbind() override;
    void Start();
    void Pause();
    void Stop();
    void Prepare();
    void Seek(int32_t positionMs);
    void SetPlaybackRate(double rate);
    void SetMuted(bool muted);
    void SetLooping(bool loop);
    bool IsPlaying() const;
    void UpdateDuration(int32_t durationMs) override;
    int32_t GetDuration() const;
    int32_t GetVideoWidth() const;
    int32_t GetVideoHeight() const;

    struct CallbackState;

private:
    class Impl;
    std::shared_ptr<CallbackState> callbackState_;
    std::unique_ptr<Impl> impl_;
    int32_t durationMs_ = 0;
    double currentVolume_ = 1.0;
};

} // namespace OHOS::Ace::NG

#endif
