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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_VIDEO_BRIDGE_EXTERNAL_AVPLAYER_MEDIA_PLAYER_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_VIDEO_BRIDGE_EXTERNAL_AVPLAYER_MEDIA_PLAYER_H

#include "core/components_ng/pattern/video/bridge/external_avplayer_binding.h"
#include "core/components_ng/render/media_player.h"

namespace OHOS::Ace::NG {
class ExternalAVPlayerBinding;

class ExternalAVPlayerMediaPlayer : public MediaPlayer {
    DECLARE_ACE_TYPE(ExternalAVPlayerMediaPlayer, MediaPlayer);
public:
    explicit ExternalAVPlayerMediaPlayer(const RefPtr<ExternalAVPlayerBinding>& player);
    ~ExternalAVPlayerMediaPlayer() override = default;

    bool IsMediaPlayerValid() override
    {
        return player_ != nullptr;
    }
    void SetVolume(float leftVolume, float rightVolume) override
    {
        if (player_) {
            player_->SetMuted(NearZero(leftVolume) && NearZero(rightVolume));
        }
    }
    void SetRenderSurface(const RefPtr<RenderSurface>& renderSurface) override
    {
        renderSurface_ = renderSurface;
    }
    void RegisterMediaPlayerEvent(PositionUpdatedEvent&& positionUpdatedEvent,
        StateChangedEvent&& stateChangedEvent, CommonEvent&& errorEvent, CommonEvent&& resolutionChangeEvent,
        CommonEvent&& startRenderFrameEvent, VideoErrorEvent&& videoErrorEvent = {},
        SeekDoneEvent&& seekDoneEvent = {}) override {}
    int32_t GetDuration(int32_t& duration) override;
    int32_t GetVideoWidth() override;
    int32_t GetVideoHeight() override;
    int32_t SetLooping(bool loop) override;
    int32_t SetPlaybackRate(float speed, int32_t& errorCode, std::string& errorMsg) override;
    int32_t SetSurface() override;
    int32_t SetRenderFirstFrame(bool display) override
    {
        return 0;
    }
    int32_t PrepareAsync() override;
    bool IsPlaying() override;
    int32_t Play() override;
    int32_t Pause() override;
    int32_t Stop() override;
    int32_t Seek(int32_t mSeconds, SeekMode mode) override;
    int32_t FullScreenChange(bool isFullScreen) override;

private:
    RefPtr<ExternalAVPlayerBinding> player_;
    WeakPtr<RenderSurface> renderSurface_;
};

} // namespace OHOS::Ace::NG

#endif
