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

#include "core/components_ng/pattern/video/bridge/external_avplayer_media_player.h"

#include "core/components_ng/pattern/video/bridge/external_avplayer_binding.h"

namespace OHOS::Ace::NG {
ExternalAVPlayerMediaPlayer::ExternalAVPlayerMediaPlayer(const RefPtr<ExternalAVPlayerBinding>& player)
    : player_(player)
{}

int32_t ExternalAVPlayerMediaPlayer::GetDuration(int32_t& duration)
{
    duration = player_ ? player_->GetDuration() : 0;
    return player_ ? 0 : -1;
}

int32_t ExternalAVPlayerMediaPlayer::GetVideoWidth()
{
    return player_ ? player_->GetVideoWidth() : 0;
}

int32_t ExternalAVPlayerMediaPlayer::GetVideoHeight()
{
    return player_ ? player_->GetVideoHeight() : 0;
}

int32_t ExternalAVPlayerMediaPlayer::SetLooping(bool loop)
{
    if (player_) {
        player_->SetLooping(loop);
    }
    return player_ ? 0 : -1;
}

int32_t ExternalAVPlayerMediaPlayer::SetPlaybackRate(float speed, int32_t& errorCode, std::string& errorMsg)
{
    if (player_) {
        player_->SetPlaybackRate(speed);
    }
    errorCode = 0;
    errorMsg.clear();
    return player_ ? 0 : -1;
}

int32_t ExternalAVPlayerMediaPlayer::SetSurface()
{
    auto surface = renderSurface_.Upgrade();
    return surface && player_ && player_->BindSurface(surface->GetUniqueId()) ? 0 : -1;
}

bool ExternalAVPlayerMediaPlayer::IsPlaying()
{
    return player_ && player_->IsPlaying();
}

int32_t ExternalAVPlayerMediaPlayer::PrepareAsync()
{
    if (player_) {
        player_->Prepare();
    }
    return player_ ? 0 : -1;
}

int32_t ExternalAVPlayerMediaPlayer::Play()
{
    if (player_) {
        player_->Start();
    }
    return player_ ? 0 : -1;
}

int32_t ExternalAVPlayerMediaPlayer::Pause()
{
    if (player_) {
        player_->Pause();
    }
    return player_ ? 0 : -1;
}

int32_t ExternalAVPlayerMediaPlayer::Stop()
{
    if (player_) {
        player_->Stop();
    }
    return player_ ? 0 : -1;
}

int32_t ExternalAVPlayerMediaPlayer::Seek(int32_t mSeconds, SeekMode mode)
{
    if (player_) {
        player_->Seek(mSeconds);
    }
    return player_ ? 0 : -1;
}

int32_t ExternalAVPlayerMediaPlayer::FullScreenChange(bool isFullScreen)
{
    return 0;
}
} // namespace OHOS::Ace::NG
