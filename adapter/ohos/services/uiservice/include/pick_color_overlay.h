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

#ifndef FOUNDATION_ARKUI_ACE_ENGINE_ADAPTER_OHOS_SERVICES_UISERVICE_PICK_COLOR_OVERLAY_H
#define FOUNDATION_ARKUI_ACE_ENGINE_ADAPTER_OHOS_SERVICES_UISERVICE_PICK_COLOR_OVERLAY_H

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "event_handler.h"
#include "axis_event.h"
#include "key_event.h"
#include "pointer_event.h"

#include "pixel_map.h"
#ifdef RS_ENABLE_UNI_RENDER
#include "utils/sampling_options.h"
#include "ui/rs_canvas_node.h"
#include "ui/rs_root_node.h"
#include "ui/rs_ui_director.h"
#else
#include "draw/core_canvas.h"
#include "image/image.h"
#include "surface.h"
#include "surface_buffer.h"
#include "vsync_receiver.h"
#endif
#include "ui/rs_surface_node.h"
#include "wm/window.h"
#include "wm/window_option.h"
#include "wm/wm_common.h"

namespace OHOS {
namespace Drawing = Rosen::Drawing;

namespace Ace {
/**
 * @brief Fullscreen pick color overlay window shown by ui service.
 *        The window shows the frozen screenshot as its background so the
 *        screen visually stops while picking, a concentric ring shows
 *        the magnified frozen area and the current color and follows the
 *        touch point. The color under the touch point is reported on touch
 *        up.
 *
 *        Two render paths are compiled per build flag:
 *        - RS_ENABLE_UNI_RENDER (the yellow zone platforms): the frame
 *          content is recorded as drawing commands on an rs canvas node
 *          and composed by the render service, the window buffer is
 *          never touched on the cpu.
 *        - default (this open source divided render board): the frames
 *          are rendered with the drawing engine on the cpu straight into
 *          the window buffer requested from the producer surface, the
 *          proven display path of this window: the gpu submitted buffers
 *          of a system ability window never show up in the compositor
 *          here.
 */
class PickColorOverlay : public std::enable_shared_from_this<PickColorOverlay> {
public:
    using FinishCallback = std::function<void(const std::shared_ptr<PickColorOverlay>& overlay,
        int32_t errCode, int32_t color, int32_t colorSpace, float brightness, int64_t timestamp)>;
    class InputEventAdapter : public Rosen::IInputEventConsumer {
    public:
        explicit InputEventAdapter(const std::shared_ptr<PickColorOverlay>& overlay) : overlay_(overlay) {}
        ~InputEventAdapter() override = default;
        bool OnInputEvent(const std::shared_ptr<MMI::KeyEvent>& keyEvent) const override
        {
            return false;
        }

        bool OnInputEvent(const std::shared_ptr<MMI::PointerEvent>& pointerEvent) const override;

        bool OnInputEvent(const std::shared_ptr<MMI::AxisEvent>& axisEvent) const override
        {
            return false;
        }

    private:
        std::weak_ptr<PickColorOverlay> overlay_;
    };

    PickColorOverlay(const std::shared_ptr<Media::PixelMap>& screenshot,
        const std::shared_ptr<Media::PixelMap>& hdrScreenshot, int32_t x, int32_t y, bool showValue,
        const std::shared_ptr<AppExecFwk::EventHandler>& handler, const FinishCallback& callback);
    ~PickColorOverlay();

    bool Init();
    void Destroy();

private:
    void OnInputEvent(std::shared_ptr<MMI::PointerEvent> pointerEvent);

    void ThreadMain();
    bool InitWindow();
    bool CreateOverlayWindow();
    void RestoreOverlayWindowProps();
#ifdef RS_ENABLE_UNI_RENDER
    bool InitRenderTree();
#else
    bool InitRenderSurface();
    void OnVsync(int64_t timestamp);
#endif
    void RenderLoop();
    void CleanupWindow();
    bool DrawFrame();
    uint32_t SampleColor(int32_t x, int32_t y) const;
    // Color of the point from the HDR screenshot: the half float channels
    // are normalized by the max channel gain and quantized back to 8 bit.
    uint32_t SampleHdrColor(int32_t x, int32_t y) const;
    // Brightness of the picked point: the max channel gain over the white
    // level decoded with the 2.2 gamma, at least 1.0.
    float ComputeBrightness(int32_t x, int32_t y) const;
    float VpToPx(float vp) const;

    // Per frame drawing state shared by the draw helpers below.
    struct DrawParams {
        int32_t ringX = 0;
        int32_t ringY = 0;
        int32_t sampleX = 0;
        int32_t sampleY = 0;
        int32_t outerR = 0;
        int32_t innerR = 0;
        int32_t dotR = 0;
        float magnify = 1.0f;
        bool showDot = false;
        uint32_t currentColor = 0;
        uint32_t bandColor = 0;
        uint32_t accentColor = 0;
        // Text of the RGB value tag, computed once per frame.
        std::string tagText;
    };

    DrawParams ComputeDrawParams();
    int32_t ComputeRingY(int32_t touchY);

#ifdef RS_ENABLE_UNI_RENDER
    void DrawCircleShadow(Rosen::ExtendRecordingCanvas& rc, float cx, float cy, float radius, float blurVp,
        uint32_t color) const;
    void DrawMagnifier(Rosen::ExtendRecordingCanvas& rc, const DrawParams& params,
        const Drawing::SamplingOptions& sampling) const;
    void DrawInnerBorder(Rosen::ExtendRecordingCanvas& rc, const DrawParams& params) const;
    void DrawCrosshair(Rosen::ExtendRecordingCanvas& rc, const DrawParams& params) const;
#else
    void DrawCircleShadow(Drawing::CoreCanvas& canvas, float cx, float cy, float radius, float blurVp,
        uint32_t color) const;
    void DrawMagnifier(Drawing::CoreCanvas& canvas, const DrawParams& params) const;
    void DrawInnerBorder(Drawing::CoreCanvas& canvas, const DrawParams& params) const;
    void DrawCrosshair(Drawing::CoreCanvas& canvas, const DrawParams& params) const;
#endif

    // Axis aligned rect of the value tag, render thread only.
    struct ContentBBox {
        int32_t left = 0;
        int32_t top = 0;
        int32_t right = 0;
        int32_t bottom = 0;
    };

    // RGB value tag opposite to the touch dot, shown when showValue is set.
    ContentBBox ComputeTagRect(const DrawParams& params) const;
#ifdef RS_ENABLE_UNI_RENDER
    void DrawValueTag(Rosen::ExtendRecordingCanvas& rc, const DrawParams& params) const;
#else
    void DrawValueTag(Drawing::CoreCanvas& canvas, const DrawParams& params) const;
#endif

    std::shared_ptr<Media::PixelMap> screenshot_;
    // Optional HDR screenshot of the same frame as the screenshot: an
    // extended sRGB RGBA_F16 half float map delivered by the HDR capture
    // when the screen shows HDR content, null on SDR screens. The color of
    // the picked point and its brightness are computed from this map when
    // present, channel values above 1.0 carry the HDR gain over white.
    std::shared_ptr<Media::PixelMap> hdrScreenshot_;
    std::vector<uint8_t> pixels_;
    FinishCallback finishCallback_;
    std::shared_ptr<AppExecFwk::EventHandler> handler_;

    int32_t initX_ = 0;
    int32_t initY_ = 0;
    bool showValue_ = false;
    float density_ = 1.0f;
    int32_t width_ = 0;
    int32_t height_ = 0;
    bool isBgraFormat_ = true;
    // Color space of the frozen screenshot, read once at init from the
    // pixel map (ColorManager::ColorSpaceName): SDR screenshots report
    // SRGB, HDR screenshots report the HLG/PQ families.
    int32_t colorSpace_ = 0;

    sptr<Rosen::Window> window_;
    std::shared_ptr<InputEventAdapter> inputConsumer_;
#ifdef RS_ENABLE_UNI_RENDER
    std::shared_ptr<Rosen::RSUIDirector> rsUiDirector_;
    std::shared_ptr<Rosen::RSRootNode> rootNode_;
    std::shared_ptr<Rosen::RSCanvasNode> canvasNode_;
#else
    // The producer surface of the window: buffers are requested from it,
    // rendered on the cpu with the drawing engine and submitted back.
    sptr<Surface> producer_;
    // The frozen screenshot as a drawing image sharing the pixel copy,
    // used by the background and the magnifier draws.
    std::shared_ptr<Drawing::Image> bgImage_;
    // The vsync receiver pacing one frame per display refresh: bursts of
    // input events within one refresh coalesce into the frame drawn at
    // the next callback.
    std::shared_ptr<Rosen::VSyncReceiver> vsyncReceiver_;
#endif

    std::thread renderThread_;

    std::atomic<bool> running_ { false };
    std::atomic<bool> ringBelow_ { false };
    std::atomic<bool> finished_ { false };

    // Touch state, written on the input dispatch thread, read on the draw thread.
    mutable std::atomic<int32_t> touchX_ { 0 };
    mutable std::atomic<int32_t> touchY_ { 0 };
    mutable std::atomic<bool> hasTouch_ { false };
    mutable std::atomic<bool> isStylus_ { false };
    mutable std::atomic<bool> dirty_ { false };
    mutable std::atomic<bool> confirmRequested_ { false };
    mutable std::atomic<int32_t> confirmErrCode_ { 0 };
    // Timestamp of the touch up that confirmed the pick, in milliseconds
    // of the monotonic clock: the moment the color is picked, later than
    // the delivery of the result through the callback chain.
    mutable std::atomic<int64_t> confirmTimestamp_ { 0 };

    // Wakes the render thread on shutdown: the frame drawing is driven by
    // the vsync callbacks (default build) or by the input events
    // (RS_ENABLE_UNI_RENDER build) on the handler or render thread.
    mutable std::mutex renderMutex_;
    mutable std::condition_variable renderCv_;

    // Frame statistics, draw thread only.
    uint64_t drawFrames_ = 0;
    uint64_t drawTimeTotalMs_ = 0;
};
}  // namespace Ace
}  // namespace OHOS
#endif  // FOUNDATION_ARKUI_ACE_ENGINE_ADAPTER_OHOS_SERVICES_UISERVICE_PICK_COLOR_OVERLAY_H
