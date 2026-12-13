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

#include "gtest/gtest.h"

#include <map>
#include <memory>
#include <string>
#include <vector>

#define private public
#define protected public
#include "core/components_ng/pattern/video/bridge/external_avplayer_binding.h"
#undef protected
#undef private
#include "core/components_ng/pattern/video/bridge/external_avplayer_media_player.h"

#include "bridge/declarative_frontend/engine/jsi/jsi_declarative_engine.h"
#include "bridge/js_frontend/engine/jsi/ark_js_runtime.h"
#include "core/components_ng/pattern/video/video_pattern.h"
#include "core/components_ng/pattern/video/video_event_hub.h"
#include "core/components_ng/pattern/video/video_node.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "frameworks/bridge/common/utils/engine_helper.h"
#include "native_engine/impl/ark/ark_native_engine.h"
#include "native_engine/native_engine.h"

using namespace OHOS::Ace::Framework;
using namespace testing::ext;

namespace OHOS::Ace::NG {
void PipelineContext::SetCallBackNode(const WeakPtr<FrameNode>& node)
{
    auto frameNode = node.Upgrade();
    CHECK_NULL_VOID(frameNode);
    auto context = frameNode->GetContext();
    CHECK_NULL_VOID(context);
    context->UpdateCurrentActiveNode(node);
}

namespace {
constexpr int32_t TEST_INSTANCE_ID = 1;

class TestRenderSurface : public RenderSurface {
    DECLARE_ACE_TYPE(TestRenderSurface, RenderSurface);
public:
    bool IsSurfaceValid() const override
    {
        return true;
    }
    std::string GetUniqueId() const override
    {
        return "42";
    }
};

class TestJsEngine : public Framework::JsEngine {
    DECLARE_ACE_TYPE(TestJsEngine, Framework::JsEngine);
public:
    explicit TestJsEngine(NativeEngine* engine)
    {
        nativeEngine_ = engine;
    }
    bool Initialize(const RefPtr<Framework::FrontendDelegate>& delegate) override
    {
        return true;
    }
    void LoadJs(const std::string& url, const RefPtr<Framework::JsAcePage>& page, bool isMainPage) override {}
    void UpdateRunningPage(const RefPtr<Framework::JsAcePage>& page) override {}
    void UpdateStagingPage(const RefPtr<Framework::JsAcePage>& page) override {}
    void ResetStagingPage() override {}
    void SetJsMessageDispatcher(const RefPtr<JsMessageDispatcher>& dispatcher) override {}
    void FireAsyncEvent(const std::string& eventId, const std::string& param) override {}
    void FireSyncEvent(const std::string& eventId, const std::string& param) override {}
    void FireExternalEvent(const std::string& componentId, uint32_t nodeId, bool isDestroy) override {}
    void TimerCallback(const std::string& callbackId, const std::string& delay, bool isInterval) override {}
    void DestroyPageInstance(int32_t pageId) override {}
    void DestroyApplication(const std::string& packageName) override {}
    void RequestAnimationCallback(const std::string& callbackId, uint64_t timeStamp) override {}
    bool OnMonitorForCrownEvents(const std::string& callbackId, const std::string& args) override
    {
        return false;
    }
    void JsCallback(const std::string& callbackId, const std::string& args) override {}
    void RunGarbageCollection() override {}
    RefPtr<GroupJsBridge> GetGroupJsBridge() override
    {
        return nullptr;
    }
};

// The mock keeps what a real AVPlayer keeps: one reference per event name, replaced on re-registration.
struct CommandRecorder {
    std::string name;
    std::vector<std::string>* commands = nullptr;
};

struct SurfaceProbe {
    napi_value player = nullptr;
    std::vector<std::string> surfaces;
};

struct StateOrder {
    int32_t systemStarts = 0;
    int32_t businessStarts = 0;
};

class ExternalAVPlayerBindingTest : public testing::Test {
public:
    void SetUp() override
    {
        panda::RuntimeOption option;
        option.SetGcType(panda::RuntimeOption::GC_TYPE::GEN_GC);
        option.SetGcPoolSize(0x1000000);
        option.SetLogLevel(panda::RuntimeOption::LOG_LEVEL::ERROR);
        option.SetDebuggerLibraryPath("");
        vm_ = panda::JSNApi::CreateJSVM(option);
        ASSERT_NE(vm_, nullptr);
        engine_ = new ArkNativeEngine(vm_, nullptr);
        auto jsEngine = AceType::MakeRefPtr<TestJsEngine>(engine_);
        jsEngine_ = jsEngine;
        Container::UpdateCurrent(TEST_INSTANCE_ID);
        EngineHelper::AddEngine(TEST_INSTANCE_ID, jsEngine);
        napi_open_handle_scope(env(), &scope_);
        host_ = FrameNode::CreateFrameNode(V2::VIDEO_ETS_TAG, 1, AceType::MakeRefPtr<VideoPattern>(nullptr));
    }

    void TearDown() override
    {
        binding_.Reset();
        host_.Reset();
        for (const auto& listener : listeners_) {
            napi_delete_reference(env(), listener.second);
        }
        listeners_.clear();
        recorders_.clear();
        commands_.clear();
        napi_close_handle_scope(env(), scope_);
        EngineHelper::RemoveEngine(TEST_INSTANCE_ID);
        jsEngine_.Reset();
        Container::UpdateCurrent(0);
        delete engine_;
        engine_ = nullptr;
        panda::JSNApi::DestroyJSVM(vm_);
        vm_ = nullptr;
    }

    napi_env env() const
    {
        return reinterpret_cast<napi_env>(engine_);
    }

    static std::string GetString(napi_env env, napi_value value)
    {
        size_t length = 0;
        napi_get_value_string_utf8(env, value, nullptr, 0, &length);
        std::string result(length + 1, '\0');
        napi_get_value_string_utf8(env, value, result.data(), result.size(), &length);
        result.resize(length);
        return result;
    }

    static napi_value GetProperty(napi_env env, napi_value object, const char* name)
    {
        napi_value value = nullptr;
        napi_get_named_property(env, object, name, &value);
        return value;
    }

    static void SetState(napi_env env, napi_value player, const std::string& state)
    {
        napi_value value = nullptr;
        napi_create_string_utf8(env, state.c_str(), NAPI_AUTO_LENGTH, &value);
        napi_set_named_property(env, player, "state", value);
    }

    static napi_value On(napi_env env, napi_callback_info info)
    {
        size_t argc = 2;
        napi_value argv[2] = {};
        void* data = nullptr;
        napi_get_cb_info(env, info, &argc, argv, nullptr, &data);
        auto* calls = static_cast<std::map<std::string, napi_ref>*>(data);
        auto name = GetString(env, argv[0]);
        auto iter = calls->find(name);
        if (iter != calls->end()) {
            napi_delete_reference(env, iter->second);
            calls->erase(iter);
        }
        napi_ref reference = nullptr;
        napi_create_reference(env, argv[1], 1, &reference);
        (*calls)[name] = reference;
        return nullptr;
    }

    static napi_value Off(napi_env env, napi_callback_info info)
    {
        size_t argc = 2;
        napi_value argv[2] = {};
        void* data = nullptr;
        napi_get_cb_info(env, info, &argc, argv, nullptr, &data);
        auto* calls = static_cast<std::map<std::string, napi_ref>*>(data);
        auto iter = calls->find(GetString(env, argv[0]));
        if (iter != calls->end()) {
            napi_delete_reference(env, iter->second);
            calls->erase(iter);
        }
        return nullptr;
    }

    static napi_value RecordCommand(napi_env env, napi_callback_info info)
    {
        void* data = nullptr;
        napi_get_cb_info(env, info, nullptr, nullptr, nullptr, &data);
        auto* recorder = static_cast<CommandRecorder*>(data);
        if (recorder != nullptr && recorder->commands != nullptr) {
            recorder->commands->push_back(recorder->name);
        }
        return nullptr;
    }

    static napi_value OnStateChange(napi_env env, napi_callback_info info)
    {
        void* data = nullptr;
        napi_get_cb_info(env, info, nullptr, nullptr, nullptr, &data);
        auto* probe = static_cast<SurfaceProbe*>(data);
        if (probe != nullptr && probe->player != nullptr) {
            probe->surfaces.push_back(GetString(env, GetProperty(env, probe->player, "surfaceId")));
        }
        return nullptr;
    }

    static napi_value OnPlaying(napi_env env, napi_callback_info info)
    {
        void* data = nullptr;
        napi_get_cb_info(env, info, nullptr, nullptr, nullptr, &data);
        static_cast<StateOrder*>(data)->businessStarts++;
        return nullptr;
    }

    static napi_value ThrowBusinessError(napi_env env, napi_callback_info info)
    {
        napi_throw_error(env, "test", "business callback failed");
        return nullptr;
    }

    napi_value CreatePlayer()
    {
        napi_value player = nullptr;
        napi_create_object(env(), &player);
        SetState(env(), player, "idle");
        for (const auto* method : { "on", "off" }) {
            napi_value function = nullptr;
            napi_create_function(env(), method, NAPI_AUTO_LENGTH,
                std::string(method) == "on" ? On : Off, &listeners_, &function);
            napi_set_named_property(env(), player, method, function);
        }
        recorders_.reserve(8);
        for (const auto* method : { "play", "pause", "stop", "seek", "setVolume", "setPlaybackRate", "prepare" }) {
            recorders_.push_back({ method, &commands_ });
            napi_value function = nullptr;
            napi_create_function(env(), method, NAPI_AUTO_LENGTH, RecordCommand, &recorders_.back(), &function);
            napi_set_named_property(env(), player, method, function);
        }
        return player;
    }

    napi_value CreateEvents(const char* name, napi_callback callback, void* data)
    {
        napi_value events = nullptr;
        napi_create_object(env(), &events);
        napi_value function = nullptr;
        napi_create_function(env(), name, NAPI_AUTO_LENGTH, callback, data, &function);
        napi_set_named_property(env(), events, name, function);
        return events;
    }

    void CreateBinding(napi_value player, napi_value events = nullptr)
    {
        ASSERT_EQ(Container::CurrentId(), TEST_INSTANCE_ID);
        ASSERT_EQ(GetString(env(), GetProperty(env(), player, "state")), "idle");
        binding_ = AceType::MakeRefPtr<ExternalAVPlayerBinding>(AceType::WeakClaim(AceType::RawPtr(host_)),
            env(), player, events);
        ASSERT_TRUE(binding_->Bind());
    }

    void AttachExternalMediaPlayer()
    {
        auto pattern = host_->GetPattern<VideoPattern>();
        ASSERT_NE(pattern, nullptr);
        pattern->UpdateMediaParam(AceType::MakeRefPtr<ExternalAVPlayerMediaPlayer>(binding_),
            AceType::MakeRefPtr<TestRenderSurface>(), RenderContext::Create());
    }

    napi_value Resolve(const std::string& event)
    {
        auto iter = listeners_.find(event);
        if (iter == listeners_.end()) {
            return nullptr;
        }
        napi_value value = nullptr;
        napi_get_reference_value(env(), iter->second, &value);
        return value;
    }

    napi_status FireStateChange(const std::string& state, napi_value player)
    {
        SetState(env(), player, state);
        auto listener = Resolve("stateChange");
        if (listener == nullptr) {
            return napi_generic_failure;
        }
        napi_value value = nullptr;
        napi_create_string_utf8(env(), state.c_str(), NAPI_AUTO_LENGTH, &value);
        napi_value reason = nullptr;
        napi_create_int32(env(), 0, &reason);
        napi_value argv[] = { value, reason };
        napi_value result = nullptr;
        return napi_call_function(env(), listener, listener, 2, argv, &result);
    }

    panda::EcmaVM* vm_ = nullptr;
    ArkNativeEngine* engine_ = nullptr;
    RefPtr<TestJsEngine> jsEngine_;
    napi_handle_scope scope_ = nullptr;
    RefPtr<FrameNode> host_;
    RefPtr<ExternalAVPlayerBinding> binding_;
    std::map<std::string, napi_ref> listeners_;
    std::vector<CommandRecorder> recorders_;
    std::vector<std::string> commands_;
};

HWTEST_F(ExternalAVPlayerBindingTest, BindAndUnbindOwnsEightListeners, TestSize.Level0)
{
    auto player = CreatePlayer();
    CreateBinding(player);
    EXPECT_EQ(listeners_.size(), 8);
    binding_.Reset();
    EXPECT_TRUE(listeners_.empty());
    EXPECT_TRUE(commands_.empty());
}

HWTEST_F(ExternalAVPlayerBindingTest, RejectsPlayerThatIsNotIdle, TestSize.Level0)
{
    auto player = CreatePlayer();
    SetState(env(), player, "playing");
    auto binding = AceType::MakeRefPtr<ExternalAVPlayerBinding>(AceType::WeakClaim(AceType::RawPtr(host_)),
        env(), player, nullptr);
    EXPECT_FALSE(binding->Bind());
    EXPECT_TRUE(listeners_.empty());
}

HWTEST_F(ExternalAVPlayerBindingTest, BindsSurfaceOnlyWhenInitialized, TestSize.Level0)
{
    auto player = CreatePlayer();
    CreateBinding(player);
    EXPECT_FALSE(binding_->BindSurface("42"));
    SetState(env(), player, "initialized");
    EXPECT_TRUE(binding_->BindSurface("42"));
    EXPECT_EQ(GetString(env(), GetProperty(env(), player, "surfaceId")), "42");
}

HWTEST_F(ExternalAVPlayerBindingTest, UsesExternalPlayerForVideoControls, TestSize.Level0)
{
    auto player = CreatePlayer();
    CreateBinding(player);
    binding_->Start();
    binding_->Pause();
    binding_->Seek(1000);
    binding_->SetMuted(true);
    binding_->SetPlaybackRate(1.5);
    EXPECT_EQ(commands_, (std::vector<std::string> { "play", "pause", "seek", "setVolume", "setPlaybackRate" }));
}

HWTEST_F(ExternalAVPlayerBindingTest, StateChangeBindsSurfaceBeforeBusinessCallback, TestSize.Level0)
{
    auto player = CreatePlayer();
    SurfaceProbe probe;
    probe.player = player;
    CreateBinding(player, CreateEvents("onStateChange", OnStateChange, &probe));
    AttachExternalMediaPlayer();
    ASSERT_EQ(FireStateChange("initialized", player), napi_ok);
    ASSERT_EQ(probe.surfaces.size(), 1);
    EXPECT_EQ(probe.surfaces[0], "42");
}

HWTEST_F(ExternalAVPlayerBindingTest, StateChangeUpdatesVideoOnceBeforeBusinessCallback, TestSize.Level0)
{
    auto player = CreatePlayer();
    StateOrder order;
    CreateBinding(player, CreateEvents("onStateChange", OnPlaying, &order));
    AttachExternalMediaPlayer();
    auto eventHub = host_->GetEventHub<VideoEventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetOnStart([&order](const std::string&) { order.systemStarts++; });
    ASSERT_EQ(FireStateChange("playing", player), napi_ok);
    EXPECT_EQ(order.systemStarts, 1);
    EXPECT_EQ(order.businessStarts, 1);
}

HWTEST_F(ExternalAVPlayerBindingTest, UnbindStopsPlayerAccess, TestSize.Level0)
{
    auto player = CreatePlayer();
    CreateBinding(player);
    binding_.Reset();
    binding_ = AceType::MakeRefPtr<ExternalAVPlayerBinding>(AceType::WeakClaim(AceType::RawPtr(host_)),
        env(), player, nullptr);
    binding_->Unbind();
    binding_->Start();
    binding_->Pause();
    binding_->Stop();
    EXPECT_TRUE(commands_.empty());
}

HWTEST_F(ExternalAVPlayerBindingTest, BusinessExceptionDoesNotSkipSurfaceBinding, TestSize.Level0)
{
    auto player = CreatePlayer();
    CreateBinding(player, CreateEvents("onStateChange", ThrowBusinessError, nullptr));
    AttachExternalMediaPlayer();
    EXPECT_EQ(FireStateChange("initialized", player), napi_ok);
    EXPECT_EQ(GetString(env(), GetProperty(env(), player, "surfaceId")), "42");
    bool pending = false;
    napi_is_exception_pending(env(), &pending);
    EXPECT_FALSE(pending);
}
} // namespace
} // namespace OHOS::Ace::NG
