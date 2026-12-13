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

#include "core/components_ng/pattern/video/bridge/external_avplayer_binding.h"

#include <array>
#include <map>
#include <memory>
#include <utility>
#include <vector>

#include "bridge/declarative_frontend/engine/jsi/nativeModule/arkts_utils.h"
#include "core/common/container.h"
#include "core/components_ng/pattern/video/video_event_hub.h"
#include "core/components_ng/pattern/video/video_pattern.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "frameworks/bridge/declarative_frontend/engine/jsi/jsi_declarative_engine.h"
#include "native_engine/impl/ark/ark_native_engine.h"
#include "native_engine/native_engine.h"

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t MILLISECONDS_TO_SECONDS = 1000;
constexpr size_t EVENT_ARG_COUNT = 2;

struct CallbackData {
    std::weak_ptr<ExternalAVPlayerBinding::CallbackState> state;
    std::string event;
    napi_env env = nullptr;
};

struct Subscription {
    std::string event;
    napi_ref callback = nullptr;
};

std::string ToString(napi_env env, napi_value value)
{
    napi_valuetype type = napi_undefined;
    if (value == nullptr || napi_typeof(env, value, &type) != napi_ok || type != napi_string) {
        return "";
    }
    size_t length = 0;
    if (napi_get_value_string_utf8(env, value, nullptr, 0, &length) != napi_ok) {
        return "";
    }
    std::string result(length + 1, '\0');
    if (napi_get_value_string_utf8(env, value, result.data(), result.size(), &length) != napi_ok) {
        return "";
    }
    result.resize(length);
    return result;
}

int32_t ToInt32(napi_env env, napi_value value)
{
    int32_t result = 0;
    return napi_get_value_int32(env, value, &result) == napi_ok ? result : 0;
}

napi_value GetNamedProperty(napi_env env, napi_value object, const char* name)
{
    if (env == nullptr || object == nullptr) {
        return nullptr;
    }
    napi_value value = nullptr;
    return napi_get_named_property(env, object, name, &value) == napi_ok ? value : nullptr;
}
} // namespace

struct ExternalAVPlayerBinding::CallbackState {
    WeakPtr<ExternalAVPlayerBinding> owner;
    Impl* impl = nullptr;
};

class ExternalAVPlayerBinding::Impl {
public:
    Impl(const WeakPtr<FrameNode>& host, napi_env env, napi_value player, napi_value events)
        : host_(host), env_(env)
    {
        if (env_ == nullptr || player == nullptr) {
            return;
        }
        napi_handle_scope scope = nullptr;
        if (napi_open_handle_scope(env_, &scope) != napi_ok) {
            return;
        }
        napi_create_reference(env_, player, 1, &playerRef_);
        if (events != nullptr) {
            napi_create_reference(env_, events, 1, &eventsRef_);
        }
        napi_close_handle_scope(env_, scope);
    }

    ~Impl()
    {
        Unbind();
        napi_handle_scope scope = nullptr;
        if (env_ == nullptr || napi_open_handle_scope(env_, &scope) != napi_ok) {
            return;
        }
        for (const auto& subscription : subscriptions_) {
            napi_delete_reference(env_, subscription.callback);
        }
        subscriptions_.clear();
        napi_delete_reference(env_, eventsRef_);
        napi_delete_reference(env_, playerRef_);
        napi_close_handle_scope(env_, scope);
    }

    bool Bind()
    {
        if (env_ == nullptr) {
            return false;
        }
        napi_handle_scope scope = nullptr;
        if (napi_open_handle_scope(env_, &scope) != napi_ok) {
            return false;
        }
        bool success = true;
        if (GetStringProperty("state") != "idle") {
            TAG_LOGE(AceLogTag::ACE_VIDEO, "External AVPlayer must be idle before Video takes over its events");
            napi_close_handle_scope(env_, scope);
            return false;
        }
        bound_ = true;
        static const std::array<const char*, 8> events = {
            "stateChange", "error", "timeUpdate", "durationUpdate",
            "seekDone", "bufferingUpdate", "startRenderFrame", "videoSizeChange"
        };
        for (const auto* event : events) {
            if (!Subscribe(event)) {
                success = false;
                break;
            }
        }
        if (!success) {
            Unbind();
        }
        napi_close_handle_scope(env_, scope);
        return success;
    }

    void Unbind()
    {
        if (!bound_) {
            return;
        }
        bound_ = false;
        napi_handle_scope scope = nullptr;
        if (env_ == nullptr || napi_open_handle_scope(env_, &scope) != napi_ok) {
            return;
        }
        for (const auto& subscription : subscriptions_) {
            napi_value player = GetReference(playerRef_);
            napi_value callback = GetReference(subscription.callback);
            napi_value off = GetNamedProperty(env_, player, "off");
            napi_valuetype type = napi_undefined;
            if (off == nullptr || napi_typeof(env_, off, &type) != napi_ok || type != napi_function) {
                continue;
            }
            napi_value event = nullptr;
            napi_create_string_utf8(env_, subscription.event.c_str(), NAPI_AUTO_LENGTH, &event);
            napi_value argv[] = { event, callback };
            napi_value result = nullptr;
            panda::TryCatch trycatch(GetEcmaVm());
            napi_call_function(env_, player, off, 2, argv, &result);
            if (trycatch.HasCaught()) {
                TAG_LOGE(AceLogTag::ACE_VIDEO, "External AVPlayer off threw an exception");
                napi_value exception = nullptr;
                napi_get_and_clear_last_exception(env_, &exception);
                trycatch.ClearException();
            }
        }
        napi_close_handle_scope(env_, scope);
    }

    bool BindSurface(const std::string& surfaceId)
    {
        if (!bound_ || surfaceId.empty() || env_ == nullptr) {
            return false;
        }
        napi_handle_scope scope = nullptr;
        if (napi_open_handle_scope(env_, &scope) != napi_ok) {
            return false;
        }
        bool success = CanSetSurface();
        if (success) {
            napi_value player = GetReference(playerRef_);
            napi_value id = nullptr;
            napi_create_string_utf8(env_, surfaceId.c_str(), NAPI_AUTO_LENGTH, &id);
            success = player && napi_set_named_property(env_, player, "surfaceId", id) == napi_ok;
        }
        napi_close_handle_scope(env_, scope);
        return success;
    }

    void Call(const char* method)
    {
        Call(method, nullptr, 0);
    }

    void Call(const char* method, napi_value* argv, size_t argc)
    {
        if (!bound_ || method == nullptr || env_ == nullptr) {
            return;
        }
        napi_handle_scope scope = nullptr;
        if (napi_open_handle_scope(env_, &scope) != napi_ok) {
            return;
        }
        napi_value player = GetReference(playerRef_);
        napi_value function = GetNamedProperty(env_, player, method);
        napi_valuetype type = napi_undefined;
        if (function == nullptr || napi_typeof(env_, function, &type) != napi_ok || type != napi_function) {
            TAG_LOGE(AceLogTag::ACE_VIDEO, "External AVPlayer method is unavailable");
            napi_close_handle_scope(env_, scope);
            return;
        }
        panda::TryCatch trycatch(GetEcmaVm());
        napi_value result = nullptr;
        napi_call_function(env_, player, function, argc, argv, &result);
        if (trycatch.HasCaught()) {
            TAG_LOGE(AceLogTag::ACE_VIDEO, "External AVPlayer method threw an exception");
            napi_value exception = nullptr;
            napi_get_and_clear_last_exception(env_, &exception);
            trycatch.ClearException();
        }
        napi_close_handle_scope(env_, scope);
    }

    void Seek(int32_t positionMs)
    {
        if (env_ == nullptr) {
            return;
        }
        napi_handle_scope scope = nullptr;
        if (napi_open_handle_scope(env_, &scope) != napi_ok) {
            return;
        }
        napi_value position = nullptr;
        napi_create_int32(env_, positionMs, &position);
        Call("seek", &position, 1);
        napi_close_handle_scope(env_, scope);
    }

    void SetDouble(const char* method, double value)
    {
        if (env_ == nullptr) {
            return;
        }
        napi_handle_scope scope = nullptr;
        if (napi_open_handle_scope(env_, &scope) != napi_ok) {
            return;
        }
        napi_value number = nullptr;
        napi_create_double(env_, value, &number);
        Call(method, &number, 1);
        napi_close_handle_scope(env_, scope);
    }

    void SetBoolean(const char* property, bool value)
    {
        if (!bound_ || env_ == nullptr) {
            return;
        }
        napi_handle_scope scope = nullptr;
        if (napi_open_handle_scope(env_, &scope) != napi_ok) {
            return;
        }
        napi_value player = GetReference(playerRef_);
        napi_value boolean = nullptr;
        napi_get_boolean(env_, value, &boolean);
        if (player) {
            napi_set_named_property(env_, player, property, boolean);
        }
        napi_close_handle_scope(env_, scope);
    }

    bool IsPlaying() const
    {
        return const_cast<Impl*>(this)->GetStringProperty("state") == "playing";
    }

    panda::EcmaVM* GetEcmaVm() const
    {
        auto nativeEngine = reinterpret_cast<ArkNativeEngine*>(env_);
        return nativeEngine ? const_cast<panda::EcmaVM*>(nativeEngine->GetEcmaVm()) : nullptr;
    }

    bool CanSetSurface()
    {
        auto state = GetStringProperty("state");
        static const std::array<const char*, 6> allowedStates = {
            "initialized", "prepared", "playing", "paused", "stopped", "completed"
        };
        return std::find(allowedStates.begin(), allowedStates.end(), state) != allowedStates.end();
    }

    int32_t GetDuration()
    {
        return static_cast<int32_t>(GetNumberProperty("duration"));
    }

    static napi_value OnEvent(napi_env env, napi_callback_info info)
    {
        napi_value result = nullptr;
        napi_get_undefined(env, &result);
        size_t argc = EVENT_ARG_COUNT;
        napi_value argv[EVENT_ARG_COUNT] = { nullptr };
        void* data = nullptr;
        if (napi_get_cb_info(env, info, &argc, argv, nullptr, &data) != napi_ok || data == nullptr) {
            return result;
        }
        auto* callbackData = static_cast<CallbackData*>(data);
        auto nativeEngine = reinterpret_cast<ArkNativeEngine*>(callbackData->env);
        CHECK_NULL_RETURN(nativeEngine, result);
        auto vm = const_cast<panda::EcmaVM*>(nativeEngine->GetEcmaVm());
        CHECK_NULL_RETURN(vm, result);
        auto state = callbackData->state.lock();
        if (!state || state->impl == nullptr || !state->impl->bound_) {
            return result;
        }
        auto binding = state->owner.Upgrade();
        if (!binding) {
            return result;
        }
        state->impl->Dispatch(vm, env, callbackData->event, argv, argc);
        return result;
    }

    static void DeleteCallbackData(napi_env env, void* data, void* hint)
    {
        delete static_cast<CallbackData*>(data);
    }

private:
    napi_value GetReference(napi_ref reference) const
    {
        napi_value value = nullptr;
        return reference != nullptr && napi_get_reference_value(env_, reference, &value) == napi_ok ? value : nullptr;
    }

    std::string GetStringProperty(const char* property)
    {
        if (env_ == nullptr) {
            return "";
        }
        napi_handle_scope scope = nullptr;
        if (napi_open_handle_scope(env_, &scope) != napi_ok) {
            return "";
        }
        napi_value player = GetReference(playerRef_);
        napi_value value = GetNamedProperty(env_, player, property);
        napi_valuetype type = napi_undefined;
        std::string result;
        if (value != nullptr && napi_typeof(env_, value, &type) == napi_ok && type == napi_string) {
            result = ToString(env_, value);
        }
        napi_close_handle_scope(env_, scope);
        return result;
    }

    double GetNumberProperty(const char* property)
    {
        if (env_ == nullptr) {
            return 0;
        }
        napi_handle_scope scope = nullptr;
        if (napi_open_handle_scope(env_, &scope) != napi_ok) {
            return 0;
        }
        napi_value player = GetReference(playerRef_);
        napi_value value = GetNamedProperty(env_, player, property);
        double number = 0;
        if (value != nullptr) {
            napi_get_value_double(env_, value, &number);
        }
        napi_close_handle_scope(env_, scope);
        return number;
    }

    bool Subscribe(const char* event)
    {
        if (env_ == nullptr) {
            return false;
        }
        napi_handle_scope scope = nullptr;
        if (napi_open_handle_scope(env_, &scope) != napi_ok) {
            return false;
        }
        auto data = std::make_unique<CallbackData>();
        data->state = state_;
        data->event = event;
        data->env = env_;
        napi_value callback = nullptr;
        napi_create_function(env_, event, NAPI_AUTO_LENGTH, OnEvent, data.get(), &callback);
        napi_ref callbackRef = nullptr;
        if (callback == nullptr || napi_create_reference(env_, callback, 1, &callbackRef) != napi_ok) {
            napi_close_handle_scope(env_, scope);
            return false;
        }
        napi_value player = GetReference(playerRef_);
        napi_value on = GetNamedProperty(env_, player, "on");
        napi_valuetype type = napi_undefined;
        if (player == nullptr || on == nullptr || napi_typeof(env_, on, &type) != napi_ok ||
            type != napi_function) {
            napi_delete_reference(env_, callbackRef);
            napi_close_handle_scope(env_, scope);
            return false;
        }
        napi_value eventName = nullptr;
        napi_create_string_utf8(env_, event, NAPI_AUTO_LENGTH, &eventName);
        napi_value argv[] = { eventName, callback };
        napi_value result = nullptr;
        if (napi_call_function(env_, player, on, 2, argv, &result) != napi_ok) {
            napi_delete_reference(env_, callbackRef);
            napi_close_handle_scope(env_, scope);
            return false;
        }
        // The finalizer owns the callback data only once the registration is known to have succeeded.
        napi_add_finalizer(env_, callback, data.get(), DeleteCallbackData, nullptr, nullptr);
        subscriptions_.push_back({ event, callbackRef });
        data.release();
        napi_close_handle_scope(env_, scope);
        return true;
    }

    void Dispatch(EcmaVM* vm, napi_env env, const std::string& event, napi_value* argv, size_t argc)
    {
        env_ = env;
        auto host = host_.Upgrade();
        auto pattern = host ? host->GetPattern<VideoPattern>() : nullptr;
        if (!pattern) {
            return;
        }
        if (event == "stateChange") {
            auto state = ToString(env_, argv[0]);
            pattern->OnExternalStateChange(state, argc > 1 ? ToInt32(env_, argv[1]) : 0);
        } else if (event == "error") {
            int32_t code = static_cast<int32_t>(GetErrorProperty(argv[0], "code"));
            std::string message = ToString(env_, GetNamedProperty(env_, argv[0], "message"));
            pattern->OnError(code, message);
        } else if (event == "timeUpdate") {
            pattern->OnCurrentTimeChange(ToInt32(env_, argv[0]) / MILLISECONDS_TO_SECONDS);
        } else if (event == "durationUpdate") {
            pattern->OnExternalDuration(ToInt32(env_, argv[0]));
        } else if (event == "seekDone") {
            auto position = ToInt32(env_, argv[0]);
            pattern->SetIsSeeking(false);
            pattern->OnCurrentTimeChange(position / MILLISECONDS_TO_SECONDS);
            auto eventHub = pattern->GetEventHub<VideoEventHub>();
            if (eventHub) {
                eventHub->FireSeekedEvent(static_cast<double>(position / MILLISECONDS_TO_SECONDS));
            }
        } else if (event == "startRenderFrame") {
            pattern->OnStartRenderFrameCb();
        } else if (event == "videoSizeChange") {
            width_ = ToInt32(env_, argv[0]);
            height_ = argc > 1 ? ToInt32(env_, argv[1]) : 0;
            pattern->OnExternalVideoSize(width_, height_);
        }
        DispatchBusiness(vm, event, argv, argc);
    }

    double GetErrorProperty(napi_value error, const char* property)
    {
        napi_value value = GetNamedProperty(env_, error, property);
        double result = 0;
        return value != nullptr && napi_get_value_double(env_, value, &result) == napi_ok ? result : 0;
    }

    void DispatchBusiness(EcmaVM* vm, const std::string& event, napi_value* argv, size_t argc)
    {
        if (eventsRef_ == nullptr) {
            return;
        }
        if (vm == nullptr) {
            return;
        }
        static const std::map<std::string, const char*> callbackNames = {
            { "stateChange", "onStateChange" }, { "error", "onError" },
            { "timeUpdate", "onTimeUpdate" }, { "durationUpdate", "onDurationUpdate" },
            { "seekDone", "onSeekDone" }, { "bufferingUpdate", "onBufferingUpdate" },
            { "startRenderFrame", "onStartRenderFrame" }, { "videoSizeChange", "onVideoSizeChange" },
        };
        auto iter = callbackNames.find(event);
        if (iter == callbackNames.end()) {
            return;
        }
        napi_value events = GetReference(eventsRef_);
        napi_value callback = GetNamedProperty(env_, events, iter->second);
        napi_valuetype type = napi_undefined;
        if (callback == nullptr || napi_typeof(env_, callback, &type) != napi_ok || type != napi_function) {
            return;
        }
        panda::LocalScope scope(vm);
        panda::TryCatch trycatch(vm);
        auto function = panda::Local<panda::FunctionRef>(NapiValueToLocalValue(callback));
        std::array<panda::Local<panda::JSValueRef>, EVENT_ARG_COUNT> args;
        for (size_t index = 0; index < argc; ++index) {
            args[index] = NapiValueToLocalValue(argv[index]);
        }
        auto host = host_.Upgrade();
        if (host) {
            PipelineContext::SetCallBackNode(host_);
        }
        function->Call(vm, panda::JSValueRef::Undefined(vm), args.data(), argc);
        if (trycatch.HasCaught()) {
            TAG_LOGE(AceLogTag::ACE_VIDEO, "External AVPlayer business callback threw an exception");
            napi_value exception = nullptr;
            napi_get_and_clear_last_exception(env_, &exception);
            trycatch.ClearException();
        }
    }

    WeakPtr<FrameNode> host_;
    std::weak_ptr<CallbackState> state_;
    napi_env env_ = nullptr;
    napi_ref playerRef_ = nullptr;
    napi_ref eventsRef_ = nullptr;
    std::vector<Subscription> subscriptions_;
    bool bound_ = false;
    int32_t width_ = 0;
    int32_t height_ = 0;
    friend class ExternalAVPlayerBinding;
};

ExternalAVPlayerBinding::ExternalAVPlayerBinding(
    const WeakPtr<FrameNode>& host, napi_env env, napi_value player, napi_value events)
{
    if (env == nullptr) {
        return;
    }
    callbackState_ = std::make_shared<CallbackState>();
    callbackState_->owner = WeakClaim(this);
    impl_ = std::make_unique<Impl>(host, env, player, events);
    callbackState_->impl = impl_.get();
    impl_->state_ = callbackState_;
}

ExternalAVPlayerBinding::~ExternalAVPlayerBinding()
{
    if (callbackState_) {
        callbackState_->impl = nullptr;
        callbackState_->owner.Reset();
    }
}

bool ExternalAVPlayerBinding::Bind()
{
    return impl_ && impl_->Bind();
}
bool ExternalAVPlayerBinding::BindSurface(const std::string& surfaceId)
{
    return impl_ && impl_->BindSurface(surfaceId);
}
void ExternalAVPlayerBinding::Unbind()
{
    if (impl_) {
        impl_->Unbind();
    }
}
void ExternalAVPlayerBinding::Start()
{
    if (impl_) {
        impl_->Call("play");
    }
}
void ExternalAVPlayerBinding::Pause()
{
    if (impl_) {
        impl_->Call("pause");
    }
}
void ExternalAVPlayerBinding::Stop()
{
    if (impl_) {
        impl_->Call("stop");
    }
}
void ExternalAVPlayerBinding::Prepare()
{
    if (impl_) {
        impl_->Call("prepare");
    }
}
void ExternalAVPlayerBinding::Seek(int32_t positionMs)
{
    if (impl_) {
        impl_->Seek(positionMs);
    }
}
void ExternalAVPlayerBinding::SetPlaybackRate(double rate)
{
    if (impl_) {
        impl_->SetDouble("setPlaybackRate", rate);
    }
}
void ExternalAVPlayerBinding::SetMuted(bool muted)
{
    if (impl_) {
        impl_->SetDouble("setVolume", muted ? 0.0 : currentVolume_);
    }
}
void ExternalAVPlayerBinding::SetLooping(bool loop)
{
    if (impl_) {
        impl_->SetBoolean("loop", loop);
    }
}
bool ExternalAVPlayerBinding::IsPlaying() const
{
    return impl_ && impl_->IsPlaying();
}
void ExternalAVPlayerBinding::UpdateDuration(int32_t durationMs)
{
    durationMs_ = durationMs;
}
int32_t ExternalAVPlayerBinding::GetDuration() const
{
    return durationMs_ > 0 ? durationMs_ : (impl_ ? impl_->GetDuration() : 0);
}
int32_t ExternalAVPlayerBinding::GetVideoWidth() const
{
    return impl_ ? impl_->width_ : 0;
}
int32_t ExternalAVPlayerBinding::GetVideoHeight() const
{
    return impl_ ? impl_->height_ : 0;
}
} // namespace OHOS::Ace::NG
