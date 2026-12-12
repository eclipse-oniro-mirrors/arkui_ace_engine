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

#include "pick_color_overlay.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <securec.h>
#include <string>
#include <thread>

#include "display_manager.h"
#include "ui_service_hilog.h"

#include "draw/brush.h"
#include "draw/color.h"
#include "draw/pen.h"
#include "effect/mask_filter.h"
#include "transaction/rs_interfaces.h"
#include "utils/point.h"
#include "utils/rect.h"
#include "utils/round_rect.h"
#ifdef RS_ENABLE_UNI_RENDER
#include "pipeline/rs_recording_canvas.h"
#else
#include "draw/core_canvas.h"
#include "image/bitmap.h"
#include "image/image_info.h"
#include "image/pixmap.h"
#include "surface_type.h"
#include "sync_fence.h"
#include "utils/sampling_options.h"
#endif

namespace OHOS {
namespace Drawing = Rosen::Drawing;
namespace Ace {
namespace {
// Pick ring geometry, in vp. All drawing happens in px = vp * density.
constexpr float PICK_RING_OUTER_DIAMETER_VP = 132.0f;
constexpr float PICK_RING_INNER_DIAMETER_VP = 86.0f;
constexpr float PICK_DOT_DIAMETER_VP = 16.0f;
// Dashed crosshair (gunsight style) parameters.
constexpr float PICK_CROSS_LENGTH_VP = 24.0f;
constexpr float PICK_CROSS_DASH_GAP_VP = 4.5f;
constexpr float PICK_CROSS_LINE_WIDTH_VP = 1.5f;
// Distance between the ring center and the touch dot center, in vp.
constexpr float PICK_RING_CENTER_OFFSET_VP = 94.0f;
// The ring flips below the dot when the dot is closer to the top than the
// center offset: above the threshold at least the lower half of the ring
// stays on screen.
constexpr float PICK_RING_FIT_ABOVE_VP = PICK_RING_CENTER_OFFSET_VP;
// Hysteresis margin before the ring flips back above the dot.
constexpr float PICK_RING_FLIP_HYSTERESIS_VP = 16.0f;
constexpr float PICK_MAGNIFY_TIMES = 15.0f;
// Inner circle border width, drawn inward.
constexpr float PICK_INNER_BORDER_VP = 3.0f;
// Ring shadow style OUTER_DEFAULT_MD, drawn without offset: blur 60vp,
// color #33000000 (20% black). Dot shadow style OUTER_DEFAULT_XS (light
// mode): radius 20vp, no offset, color #26000000.
constexpr float PICK_RING_SHADOW_BLUR_VP = 60.0f;
constexpr uint32_t PICK_RING_SHADOW_COLOR = 0x33000000;
constexpr float PICK_DOT_SHADOW_BLUR_VP = 20.0f;
constexpr uint32_t PICK_DOT_SHADOW_COLOR = 0x26000000;
// The recording canvas blur takes a sigma: a third of the blur radius is
// the usual sigma approximation of the visual blur extent.
constexpr float PICK_RING_SHADOW_SIGMA_DIVISOR = 3.0f;
constexpr uint32_t PICK_COLOR_WHITE = 0xFFFFFFFF;
constexpr uint32_t PICK_COLOR_BLACK = 0xFF000000;
// Light background inner border color: RGB #CCCCCC, in 0xAARRGGBB.
constexpr uint32_t PICK_INNER_BORDER_LIGHT_BG = 0xFFCCCCCC;
// Only 4 byte per pixel screenshot formats are supported for the cpu read.
constexpr uint32_t PICK_PIXEL_BYTES = 4;
#ifndef RS_ENABLE_UNI_RENDER
// Stride alignment requested for the window buffers.
constexpr int32_t PICK_STRIDE_ALIGNMENT = 8;
// Timeout of the buffer request and of the acquire fence wait, in ms.
constexpr int32_t PICK_ACQUIRE_TIMEOUT_MS = 3000;
#endif
// Luma weights of the accent color decision, scaled to PICK_LUMA_SCALE.
constexpr int32_t PICK_LUMA_WEIGHT_RED = 30;
constexpr int32_t PICK_LUMA_WEIGHT_GREEN = 59;
constexpr int32_t PICK_LUMA_WEIGHT_BLUE = 11;
constexpr int32_t PICK_LUMA_SCALE = 100;
// Luma below this limit counts as dark: the accent color becomes white.
constexpr int32_t PICK_LUMA_DARK_LIMIT = 128;
// Generic overlay failure code reported through the finish callback.
constexpr int32_t PICK_ERR_GENERIC = 1;
// Value tag geometry, in vp. The tag shows "R:xxx G:xxx B:xxx" opposite to
// the touch dot. Content height 16vp, background extends 4vp over and under
// the content and 8vp left and right of it, corner radius 4vp. The tag keeps
// a 20vp gap to the ring edge and centers horizontally on the dot, avoiding
// only the left and right window edges.
constexpr float PICK_TAG_CONTENT_HEIGHT_VP = 16.0f;
constexpr float PICK_TAG_PAD_V_VP = 4.0f;
constexpr float PICK_TAG_PAD_H_VP = 8.0f;
constexpr float PICK_TAG_CORNER_RADIUS_VP = 4.0f;
constexpr float PICK_TAG_RING_GAP_VP = 20.0f;
// Tag background: 60% opaque black, font: 90% opaque white, both 0xAARRGGBB.
constexpr uint32_t PICK_TAG_BG_COLOR = 0x99000000;
constexpr uint32_t PICK_TAG_FONT_COLOR = 0xE6FFFFFF;
constexpr const char* PICK_WINDOW_NAME = "PickColorOverlayWindow";
// 5x7 bitmap font glyphs, one byte per row, bit 4 = leftmost column.
constexpr int32_t PICK_FONT_GLYPH_ROWS = 7;
constexpr int32_t PICK_FONT_GLYPH_COLS = 5;
// Column gap between two glyphs, in font pixels.
constexpr int32_t PICK_FONT_GAP_COLS = 1;
// Extra advance of a glyph pair in font pixels.
constexpr int32_t PICK_FONT_ADVANCE_COLS = PICK_FONT_GLYPH_COLS + PICK_FONT_GAP_COLS;

// Glyph bitmaps of the value tag, indexed by FindTagGlyph.
enum TagGlyph {
    TAG_GLYPH_SPACE = 0,
    TAG_GLYPH_COLON,
    TAG_GLYPH_R,
    TAG_GLYPH_G,
    TAG_GLYPH_B,
    TAG_GLYPH_DIGIT_BASE,
    TAG_GLYPH_DIGIT_COUNT = 10,
    TAG_GLYPH_COUNT = TAG_GLYPH_DIGIT_BASE + TAG_GLYPH_DIGIT_COUNT
};

const uint8_t* FindTagGlyph(char c)
{
    static const uint8_t glyphSpace[PICK_FONT_GLYPH_ROWS] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
    static const uint8_t glyphColon[PICK_FONT_GLYPH_ROWS] = { 0x00, 0x04, 0x04, 0x00, 0x04, 0x04, 0x00 };
    static const uint8_t glyphR[PICK_FONT_GLYPH_ROWS] = { 0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11 };
    static const uint8_t glyphG[PICK_FONT_GLYPH_ROWS] = { 0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0F };
    static const uint8_t glyphB[PICK_FONT_GLYPH_ROWS] = { 0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E };
    static const uint8_t glyphDigits[TAG_GLYPH_COUNT - TAG_GLYPH_DIGIT_BASE][PICK_FONT_GLYPH_ROWS] = {
        { 0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E }, // 0
        { 0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E }, // 1
        { 0x0E, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1F }, // 2
        { 0x1F, 0x02, 0x04, 0x02, 0x01, 0x11, 0x0E }, // 3
        { 0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02 }, // 4
        { 0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E }, // 5
        { 0x06, 0x08, 0x10, 0x1E, 0x11, 0x11, 0x0E }, // 6
        { 0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08 }, // 7
        { 0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E }, // 8
        { 0x0E, 0x11, 0x11, 0x0F, 0x01, 0x02, 0x0C }, // 9
    };
    switch (c) {
        case ' ':
            return glyphSpace;
        case ':':
            return glyphColon;
        case 'R':
            return glyphR;
        case 'G':
            return glyphG;
        case 'B':
            return glyphB;
        default:
            break;
    }
    if (c >= '0' && c <= '9') {
        return glyphDigits[c - '0'];
    }
    return nullptr;
}
} // namespace

PickColorOverlay::PickColorOverlay(const std::shared_ptr<Media::PixelMap>& screenshot,
    const std::shared_ptr<Media::PixelMap>& hdrScreenshot, int32_t x, int32_t y,
    bool showValue, const std::shared_ptr<AppExecFwk::EventHandler>& handler, const FinishCallback& callback)
    : screenshot_(screenshot), hdrScreenshot_(hdrScreenshot), finishCallback_(callback), handler_(handler),
      initX_(x), initY_(y), showValue_(showValue)
{
    LOGI("pickforresult overlay created, x: %{public}d, y: %{public}d, showValue: %{public}d", x, y,
        static_cast<int32_t>(showValue));
}

PickColorOverlay::~PickColorOverlay()
{
    Destroy();
    LOGI("pickforresult overlay destroyed");
}

bool PickColorOverlay::Init()
{
    if (screenshot_ == nullptr || handler_ == nullptr || !finishCallback_) {
        LOGE("pickforresult overlay init invalid params");
        return false;
    }
    Media::ImageInfo info;
    screenshot_->GetImageInfo(info);
    width_ = info.size.width;
    height_ = info.size.height;
    const bool isRgba = info.pixelFormat == Media::PixelFormat::RGBA_8888;
    const bool isBgra = info.pixelFormat == Media::PixelFormat::BGRA_8888;
    if (!isRgba && !isBgra) {
        LOGE("pickforresult overlay unsupported pixel format: %{public}d",
            static_cast<int32_t>(info.pixelFormat));
        return false;
    }
    // The screenshot is read through PixelMap::ReadPixels whose rect based
    // overload always converts to a BGRA_8888 destination buffer: the copied
    // bytes arrive in BGRA order even for a pixelmap tagged RGBA_8888, so
    // the sampling interprets them as BGRA when the tag says RGBA and vice
    // versa, otherwise the red and blue channels end up swapped in the tag
    // text and the sampled color.
    isBgraFormat_ = isRgba;
    LOGI("pickforresult overlay pixel format: %{public}d, byte order bgra: %{public}d",
        static_cast<int32_t>(info.pixelFormat), static_cast<int32_t>(isBgraFormat_));

    // The color space of the screenshot is read once here and reported
    // with the picked color: SDR screenshots report SRGB, HDR screenshots
    // report the HLG/PQ families. InnerGetGrColorSpace defaults to SRGB
    // when the pixel map carries no color space.
    colorSpace_ = static_cast<int32_t>(screenshot_->InnerGetGrColorSpace().GetColorSpaceName());
    LOGI("pickforresult overlay screenshot color space: %{public}d", colorSpace_);
    // The HDR map is a linear scRGB half float map of the same frame: it
    // only exists when the screen showed HDR content at capture time, the
    // brightness of the picked point is computed from it on confirmation.
    if (hdrScreenshot_ != nullptr) {
        if (hdrScreenshot_->GetPixelFormat() != Media::PixelFormat::RGBA_F16) {
            LOGW("pickforresult overlay hdr screenshot unsupported format: %{public}d, brightness stays 0",
                static_cast<int32_t>(hdrScreenshot_->GetPixelFormat()));
            hdrScreenshot_ = nullptr;
        } else {
            LOGI("pickforresult overlay hdr screenshot ready, w: %{public}d, h: %{public}d",
                hdrScreenshot_->GetWidth(), hdrScreenshot_->GetHeight());
        }
    }

    initX_ = std::clamp(initX_, 0, width_ - 1);
    initY_ = std::clamp(initY_, 0, height_ - 1);

    uint64_t bufferSize = static_cast<uint64_t>(width_) * height_ * PICK_PIXEL_BYTES;
    pixels_.resize(bufferSize);
    uint32_t stride = static_cast<uint32_t>(width_) * PICK_PIXEL_BYTES;
    Media::Rect region = { 0, 0, width_, height_ };
    uint32_t readRet = screenshot_->ReadPixels(bufferSize, 0, stride, region, pixels_.data());
    if (readRet != 0) {
        LOGE("pickforresult overlay read pixels failed: %{public}u", readRet);
        return false;
    }
#ifndef RS_ENABLE_UNI_RENDER
    // The ReadPixels output is in BGRA memory order, the drawing bitmap of
    // the window buffer is RGBA: swizzle the copy once at init so the
    // background image blits need no per pixel conversion, the sampling
    // below then always reads the RGBA memory order.
    if (isBgraFormat_) {
        auto words = reinterpret_cast<uint32_t*>(pixels_.data());
        const size_t wordCount = pixels_.size() / PICK_PIXEL_BYTES;
        for (size_t i = 0; i < wordCount; ++i) {
            const uint32_t v = words[i];
            words[i] = (v & 0xFF00FF00u) | ((v & 0x00FF0000u) >> 16) | ((v & 0x000000FFu) << 16);
        }
        isBgraFormat_ = false;
    }
#endif
    auto display = Rosen::DisplayManager::GetInstance().GetDefaultDisplay();
    if (display == nullptr) {
        LOGE("pickforresult overlay get default display failed");
        return false;
    }
    density_ = display->GetVirtualPixelRatio();
    LOGI("pickforresult overlay init, w: %{public}d, h: %{public}d, density: %{public}f",
        width_, height_, density_);

    bool expected = false;
    if (!running_.compare_exchange_strong(expected, true)) {
        return false;
    }
    renderThread_ = std::thread([this]() { ThreadMain(); });
    return true;
}

void PickColorOverlay::ThreadMain()
{
    if (!InitWindow()) {
        LOGE("pickforresult overlay init window failed");
        running_.store(false);
        FinishCallback callback = finishCallback_;
        if (!finished_.exchange(true) && callback) {
            auto self = shared_from_this();
            handler_->PostTask([self, callback]() { callback(self, PICK_ERR_GENERIC, 0, 0, 0.0f, 0); });
        }
        return;
    }
    // Draw the initial frame: the ring sits at the requested position.
    dirty_.store(true);
    RenderLoop();
    CleanupWindow();
    running_.store(false);
    LOGI("pickforresult overlay render thread exited, frames: %{public}llu, avg draw: %{public}llums",
        static_cast<unsigned long long>(drawFrames_),
        static_cast<unsigned long long>(drawFrames_ == 0 ? 0 : drawTimeTotalMs_ / drawFrames_));
}

bool PickColorOverlay::InitWindow()
{
    if (!CreateOverlayWindow()) {
        return false;
    }
    RestoreOverlayWindowProps();
#ifdef RS_ENABLE_UNI_RENDER
    if (!InitRenderTree()) {
        return false;
    }
#else
    if (!InitRenderSurface()) {
        return false;
    }
#endif
    return true;
}

bool PickColorOverlay::CreateOverlayWindow()
{
    // A fullscreen system window: the frozen screenshot covers it and the
    // screen visually stops while picking.
    sptr<Rosen::WindowOption> option = new Rosen::WindowOption();
    option->SetWindowType(Rosen::WindowType::WINDOW_TYPE_SCREEN_CONTROL);
    option->SetWindowMode(Rosen::WindowMode::WINDOW_MODE_FULLSCREEN);
    Rosen::Rect rect = { 0, 0, static_cast<uint32_t>(width_), static_cast<uint32_t>(height_) };
    option->SetWindowRect(rect);
    option->SetFocusable(true);
    option->SetTouchable(true);
    option->SetKeepScreenOn(true);
    option->SetMainHandlerAvailable(false);

    // Repeated picks in one process need distinct window names: libwm
    // rejects a second window with the same name.
    static std::atomic<uint32_t> windowSeq { 0 };
    std::string windowName = std::string(PICK_WINDOW_NAME) + std::to_string(windowSeq.fetch_add(1));
    Rosen::WMError wmErr = Rosen::WMError::WM_OK;
    window_ = Rosen::Window::Create(windowName, option, nullptr, wmErr, nullptr);
    if (window_ == nullptr || wmErr != Rosen::WMError::WM_OK) {
        LOGE("pickforresult overlay create window failed, err: %{public}d", static_cast<int32_t>(wmErr));
        return false;
    }
    Rosen::WMError showErr = window_->Show();
    if (showErr != Rosen::WMError::WM_OK) {
        LOGE("pickforresult overlay show window failed, err: %{public}d", static_cast<int32_t>(showErr));
        return false;
    }
    auto surfaceNode = window_->GetSurfaceNode();
    if (surfaceNode == nullptr) {
        LOGE("pickforresult overlay get surface node failed");
        return false;
    }
    return true;
}

#ifdef RS_ENABLE_UNI_RENDER
bool PickColorOverlay::InitRenderTree()
{
    auto& rsInterfaces = Rosen::RSInterfaces::GetInstance();
    rsUiDirector_ = Rosen::RSUIDirector::Create(
        rsInterfaces.GetConnectToRenderToken(rsInterfaces.GetDefaultScreenId()));
    if (rsUiDirector_ == nullptr) {
        LOGE("pickforresult overlay create rs ui director failed");
        return false;
    }
    auto surfaceNode = window_->GetSurfaceNode();
    if (surfaceNode == nullptr) {
        LOGE("pickforresult overlay get surface node for director failed");
        return false;
    }
    rsUiDirector_->SendMessages();
    rsUiDirector_->SetRSSurfaceNode(surfaceNode);
    auto rsUIContext = rsUiDirector_->GetRSUIContext();
    rootNode_ = std::static_pointer_cast<Rosen::RSRootNode>(
        Rosen::RSRootNode::Create(false, false, rsUIContext));
    if (rootNode_ == nullptr) {
        LOGE("pickforresult overlay create root node failed");
        return false;
    }
    rootNode_->SetBounds(0, 0, static_cast<float>(width_), static_cast<float>(height_));
    rootNode_->SetFrame(0, 0, static_cast<float>(width_), static_cast<float>(height_));
    canvasNode_ = Rosen::RSCanvasNode::Create(false, false, rsUIContext);
    if (canvasNode_ == nullptr) {
        LOGE("pickforresult overlay create canvas node failed");
        return false;
    }
    canvasNode_->SetBounds(0, 0, static_cast<float>(width_), static_cast<float>(height_));
    canvasNode_->SetFrame(0, 0, static_cast<float>(width_), static_cast<float>(height_));
    rootNode_->AddChild(canvasNode_, -1);
    rsUiDirector_->SetRSRootNode(rootNode_);
    rsUiDirector_->SendMessages();
    LOGI("pickforresult overlay render tree ready, canvas node id: %{public}" PRIu64, canvasNode_->GetId());
    return true;
}
#else
bool PickColorOverlay::InitRenderSurface()
{
    auto surfaceNode = window_->GetSurfaceNode();
    if (surfaceNode == nullptr) {
        LOGE("pickforresult overlay get surface node failed");
        return false;
    }
    producer_ = surfaceNode->GetSurface();
    if (producer_ == nullptr) {
        LOGE("pickforresult overlay get producer surface failed");
        return false;
    }
    // The frozen screenshot becomes a drawing raster image sharing the
    // pixel copy: the background and the magnifier draws reference it
    // without copying. The bytes were swizzled to RGBA memory order above.
    const Drawing::ImageInfo imageInfo(width_, height_, Drawing::COLORTYPE_RGBA_8888,
        Drawing::ALPHATYPE_OPAQUE);
    const Drawing::Pixmap pixmap(imageInfo, pixels_.data(),
        static_cast<size_t>(width_) * PICK_PIXEL_BYTES);
    bgImage_ = Drawing::Image::MakeFromRaster(pixmap, nullptr, nullptr);
    if (bgImage_ == nullptr) {
        LOGE("pickforresult overlay make background image failed");
        return false;
    }
    // One vsync paced frame per display refresh, drawn on the handler
    // thread: bursts of input events within one refresh coalesce into the
    // frame drawn at the next callback.
    vsyncReceiver_ = Rosen::RSInterfaces::GetInstance().CreateVSyncReceiver("PickColorOverlay", handler_);
    if (vsyncReceiver_ == nullptr) {
        LOGE("pickforresult overlay create vsync receiver failed");
        return false;
    }
    VsyncError initRet = vsyncReceiver_->Init();
    if (initRet) {
        LOGE("pickforresult overlay vsync receiver init failed: %{public}d", static_cast<int32_t>(initRet));
        return false;
    }
    Rosen::VSyncReceiver::FrameCallback fcb = {
        .userData_ = nullptr,
        .callback_ = [this](int64_t timestamp, void*) { OnVsync(timestamp); },
    };
    VsyncError rateRet = vsyncReceiver_->SetVSyncRate(fcb, 1);
    if (rateRet) {
        LOGE("pickforresult overlay vsync set rate failed: %{public}d", static_cast<int32_t>(rateRet));
        return false;
    }
    LOGI("pickforresult overlay render surface ready, queue size: %{public}u", producer_->GetQueueSize());
    return true;
}

void PickColorOverlay::OnVsync(int64_t timestamp)
{
    if (!running_.load() || finished_.load()) {
        return;
    }
    if (dirty_.exchange(false)) {
        if (!DrawFrame()) {
            LOGE("pickforresult overlay draw frame failed");
        }
    }
    if (confirmRequested_.exchange(false)) {
        int32_t errCode = confirmErrCode_.load();
        int32_t x = hasTouch_.load() ? touchX_.load() : initX_;
        int32_t y = hasTouch_.load() ? touchY_.load() : initY_;
        uint32_t color = SampleColor(x, y);
        int32_t colorSpace = colorSpace_;
        float brightness = ComputeBrightness(x, y);
        int64_t timestamp = confirmTimestamp_.load();
        LOGI("pickforresult overlay confirm, errCode: %{public}d, color: %{public}u, colorSpace: %{public}d, "
             "brightness: %{public}f",
            errCode, color, colorSpace, brightness);
        finished_.store(true);
        FinishCallback callback = finishCallback_;
        if (callback) {
            auto self = shared_from_this();
            handler_->PostTask([self, callback, errCode, color, colorSpace, brightness, timestamp]() {
                callback(self, errCode, static_cast<int32_t>(color), colorSpace, brightness, timestamp);
            });
        }
        std::lock_guard<std::mutex> lock(renderMutex_);
        renderCv_.notify_all();
    }
}
#endif

void PickColorOverlay::RestoreOverlayWindowProps()
{
    // The SCREEN_CONTROL window is forced to alpha 0, untouchable and unfocusable by
    // libwm on creation: alpha, touchable and focusable must all be restored after
    // the window is shown.
    Rosen::WMError alphaErr = window_->SetAlpha(1.0f);
    LOGI("pickforresult overlay set alpha, err: %{public}d", static_cast<int32_t>(alphaErr));
    Rosen::WMError touchErr = window_->SetTouchable(true);
    LOGI("pickforresult overlay set touchable, err: %{public}d", static_cast<int32_t>(touchErr));
    Rosen::WMError focusErr = window_->SetFocusable(true);
    LOGI("pickforresult overlay set focusable, err: %{public}d", static_cast<int32_t>(focusErr));
    inputConsumer_ = std::make_shared<InputEventAdapter>(shared_from_this());
    window_->SetInputEventConsumer(inputConsumer_);
    LOGI("pickforresult overlay set window input consumer");
}

#ifdef RS_ENABLE_UNI_RENDER
void PickColorOverlay::CleanupWindow()
{
    canvasNode_ = nullptr;
    rootNode_ = nullptr;
    if (rsUiDirector_ != nullptr) {
        rsUiDirector_->SendMessages();
        rsUiDirector_ = nullptr;
    }
    if (window_ != nullptr) {
        auto window = window_;
        window_ = nullptr;
        Rosen::WMError hideErr = window->Hide();
        Rosen::WMError destroyErr = window->Destroy();
        LOGI("pickforresult overlay window hide: %{public}d, destroy: %{public}d",
            static_cast<int32_t>(hideErr), static_cast<int32_t>(destroyErr));
    }
}
#else
void PickColorOverlay::CleanupWindow()
{
    if (producer_ != nullptr) {
        // Present one fully transparent frame before hiding, then drop the
        // producer: the last presented buffer keeps showing otherwise.
        OHOS::BufferRequestConfig requestConfig = {};
        requestConfig.width = width_;
        requestConfig.height = height_;
        requestConfig.strideAlignment = PICK_STRIDE_ALIGNMENT;
        requestConfig.format = GRAPHIC_PIXEL_FMT_RGBA_8888;
        requestConfig.usage = BUFFER_USAGE_CPU_READ | BUFFER_USAGE_CPU_WRITE | BUFFER_USAGE_MEM_DMA;
        requestConfig.timeout = PICK_ACQUIRE_TIMEOUT_MS;
        sptr<SurfaceBuffer> buffer = nullptr;
        int32_t fence = -1;
        if (producer_->RequestBuffer(buffer, fence, requestConfig) == 0 && buffer != nullptr) {
            auto addr = static_cast<uint8_t*>(buffer->GetVirAddr());
            if (addr != nullptr) {
                (void)memset_s(addr, static_cast<size_t>(buffer->GetStride()) * height_, 0,
                    static_cast<size_t>(buffer->GetStride()) * height_);
            }
            OHOS::BufferFlushConfig flushConfig = {};
            flushConfig.damage = { 0, 0, width_, height_ };
            flushConfig.timestamp = 0;
            producer_->FlushBuffer(buffer, -1, flushConfig);
        }
        producer_ = nullptr;
    }
    vsyncReceiver_ = nullptr;
    bgImage_ = nullptr;
    if (window_ != nullptr) {
        auto window = window_;
        window_ = nullptr;
        Rosen::WMError hideErr = window->Hide();
        Rosen::WMError destroyErr = window->Destroy();
        LOGI("pickforresult overlay window hide: %{public}d, destroy: %{public}d",
            static_cast<int32_t>(hideErr), static_cast<int32_t>(destroyErr));
    }
}
#endif

bool PickColorOverlay::InputEventAdapter::OnInputEvent(
    const std::shared_ptr<MMI::PointerEvent>& pointerEvent) const
{
    auto overlay = overlay_.lock();
    if (overlay == nullptr) {
        return false;
    }
    overlay->OnInputEvent(pointerEvent);
    return true;
}

void PickColorOverlay::OnInputEvent(std::shared_ptr<MMI::PointerEvent> pointerEvent)
{
    if (pointerEvent == nullptr) {
        return;
    }
    auto action = pointerEvent->GetPointerAction();
    if (action != MMI::PointerEvent::POINTER_ACTION_DOWN && action != MMI::PointerEvent::POINTER_ACTION_MOVE &&
        action != MMI::PointerEvent::POINTER_ACTION_UP && action != MMI::PointerEvent::POINTER_ACTION_CANCEL) {
        return;
    }
    MMI::PointerEvent::PointerItem item;
    if (!pointerEvent->GetPointerItem(pointerEvent->GetPointerId(), item)) {
        return;
    }
    int32_t x = item.GetDisplayX();
    int32_t y = item.GetDisplayY();
    if (action == MMI::PointerEvent::POINTER_ACTION_DOWN || action == MMI::PointerEvent::POINTER_ACTION_MOVE) {
        touchX_.store(std::clamp(x, 0, width_ - 1));
        touchY_.store(std::clamp(y, 0, height_ - 1));
        hasTouch_.store(true);
        isStylus_.store(item.GetToolType() == MMI::PointerEvent::TOOL_TYPE_PEN);
        {
            std::lock_guard<std::mutex> lock(renderMutex_);
            dirty_.store(true);
        }
    } else {
        // Touch up or cancel: the render loop (unified render build) or the
        // vsync callback (default build) confirms the color of the last
        // touched point. The timestamp of the pick is taken here at the
        // touch up, the moment the color is picked, not later when the
        // result is delivered through the callback chain.
        confirmTimestamp_.store(std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count());
        confirmErrCode_.store(action == MMI::PointerEvent::POINTER_ACTION_UP ? 0 : PICK_ERR_GENERIC);
        {
            std::lock_guard<std::mutex> lock(renderMutex_);
            confirmRequested_.store(true);
        }
    }
    renderCv_.notify_all();
}

#ifdef RS_ENABLE_UNI_RENDER
void PickColorOverlay::RenderLoop()
{
    while (running_.load() && !finished_.load()) {
        if (dirty_.exchange(false)) {
            if (!DrawFrame()) {
                LOGE("pickforresult overlay draw frame failed");
            }
        }
        if (confirmRequested_.exchange(false)) {
            int32_t errCode = confirmErrCode_.load();
            int32_t x = hasTouch_.load() ? touchX_.load() : initX_;
            int32_t y = hasTouch_.load() ? touchY_.load() : initY_;
            uint32_t color = SampleColor(x, y);
            int32_t colorSpace = colorSpace_;
            float brightness = ComputeBrightness(x, y);
            int64_t timestamp = confirmTimestamp_.load();
            LOGI("pickforresult overlay confirm, errCode: %{public}d, color: %{public}u, colorSpace: %{public}d, "
                 "brightness: %{public}f",
                errCode, color, colorSpace, brightness);
            finished_.store(true);
            FinishCallback callback = finishCallback_;
            if (callback) {
                auto self = shared_from_this();
                handler_->PostTask([self, callback, errCode, color, colorSpace, brightness, timestamp]() {
                    callback(self, errCode, static_cast<int32_t>(color), colorSpace, brightness, timestamp);
                });
            }
            return;
        }
        // Sleep until new input, the confirm request or shutdown arrives: no
        // fixed rate wakeup while the user holds the finger still. All wait
        // predicate writers hold renderMutex_, so no wakeup can be lost.
        std::unique_lock<std::mutex> lock(renderMutex_);
        renderCv_.wait(lock, [this]() {
            return dirty_.load() || confirmRequested_.load() || finished_.load() || !running_.load();
        });
    }
}
#else
void PickColorOverlay::RenderLoop()
{
    // The frame drawing is driven by the vsync callbacks on the handler
    // thread, this loop only waits for the shutdown.
    std::unique_lock<std::mutex> lock(renderMutex_);
    renderCv_.wait(lock, [this]() {
        return finished_.load() || !running_.load();
    });
}
#endif

PickColorOverlay::DrawParams PickColorOverlay::ComputeDrawParams()
{
    DrawParams params;
    const bool touched = hasTouch_.load();
    const int32_t touchX = touched ? touchX_.load() : initX_;
    const int32_t touchY = touched ? touchY_.load() : initY_;
    params.sampleX = touchX;
    params.sampleY = touchY;
    params.outerR = static_cast<int32_t>(VpToPx(PICK_RING_OUTER_DIAMETER_VP) / 2.0f);
    params.innerR = static_cast<int32_t>(VpToPx(PICK_RING_INNER_DIAMETER_VP) / 2.0f);
    params.dotR = static_cast<int32_t>(VpToPx(PICK_DOT_DIAMETER_VP) / 2.0f);
    params.magnify = PICK_MAGNIFY_TIMES;
    params.ringX = touchX;
    params.ringY = touched ? ComputeRingY(touchY) : initY_;
    params.showDot = touched && !isStylus_.load();
    // Accent color for the inner border and the crosshair, decided by the
    // grayscale of the picked color: white when the picked color is dark,
    // gray when it is light.
    const uint32_t currentColor = SampleColor(params.sampleX, params.sampleY);
    params.currentColor = currentColor;
    // The drawing color quad and the sampled color word share the 0xAARRGGBB
    // layout: the sampled color is used as the ring band color as is.
    params.bandColor = currentColor;
    const uint8_t cr = static_cast<uint8_t>((currentColor >> 16) & 0xFF);
    const uint8_t cg = static_cast<uint8_t>((currentColor >> 8) & 0xFF);
    const uint8_t cb = static_cast<uint8_t>(currentColor & 0xFF);
    const uint8_t pickLuma = static_cast<uint8_t>((cr * PICK_LUMA_WEIGHT_RED + cg * PICK_LUMA_WEIGHT_GREEN +
        cb * PICK_LUMA_WEIGHT_BLUE) / PICK_LUMA_SCALE);
    params.accentColor = (pickLuma < PICK_LUMA_DARK_LIMIT) ? PICK_COLOR_WHITE : PICK_INNER_BORDER_LIGHT_BG;
    params.tagText = "R:" + std::to_string(cr) + " G:" + std::to_string(cg) + " B:" + std::to_string(cb);
    return params;
}

int32_t PickColorOverlay::ComputeRingY(int32_t touchY)
{
    if (isStylus_.load()) {
        // Stylus: ring centered on the stylus position, no offset.
        return touchY;
    }
    // Finger: ring above or below with 94vp offset, flip with hysteresis.
    bool belowChanged = false;
    if (!ringBelow_.load() && touchY < VpToPx(PICK_RING_FIT_ABOVE_VP)) {
        ringBelow_.store(true);
        belowChanged = true;
    } else if (ringBelow_.load() &&
               touchY >= VpToPx(PICK_RING_FIT_ABOVE_VP + PICK_RING_FLIP_HYSTERESIS_VP)) {
        ringBelow_.store(false);
        belowChanged = true;
    }
    const int32_t offset = static_cast<int32_t>(VpToPx(PICK_RING_CENTER_OFFSET_VP));
    const int32_t ringY = ringBelow_.load() ? (touchY + offset) : (touchY - offset);
    if (belowChanged) {
        LOGI("pickforresult ring flip: ty=%{public}d below=%{public}d ringY=%{public}d",
            touchY, static_cast<int32_t>(ringBelow_.load()), ringY);
    }
    return ringY;
}

#ifdef RS_ENABLE_UNI_RENDER
bool PickColorOverlay::DrawFrame()
{
    if (canvasNode_ == nullptr || rsUiDirector_ == nullptr) {
        return false;
    }
    auto* rc = canvasNode_->BeginRecording(width_, height_);
    if (rc == nullptr) {
        LOGE("pickforresult overlay begin recording failed");
        return false;
    }
    const auto drawStart = std::chrono::steady_clock::now();
    const DrawParams params = ComputeDrawParams();
    const Drawing::SamplingOptions sampling(Drawing::FilterMode::LINEAR);
    // The frozen screenshot covers the whole window: the screen visually
    // stops (animations included) and what the eye sees, what the magnifier
    // shows and what the touch up samples all come from the same frame.
    rc->DrawPixelMapRect(screenshot_,
        Drawing::Rect(0.0f, 0.0f, static_cast<float>(width_), static_cast<float>(height_)),
        Drawing::Rect(0.0f, 0.0f, static_cast<float>(width_), static_cast<float>(height_)), sampling);
    // The ring shadow is drawn under the disc: the blurred circle is covered
    // in the middle, only the halo outside the ring stays visible.
    DrawCircleShadow(*rc, params.ringX, params.ringY, params.outerR,
        PICK_RING_SHADOW_BLUR_VP, PICK_RING_SHADOW_COLOR);
    {
        Drawing::Brush brush;
        brush.SetColor(Drawing::Color(params.bandColor));
        rc->AttachBrush(brush);
        rc->DrawCircle(Drawing::Point(params.ringX, params.ringY), params.outerR);
        rc->DetachBrush();
    }
    DrawMagnifier(*rc, params, sampling);
    DrawInnerBorder(*rc, params);
    DrawCrosshair(*rc, params);
    if (params.showDot) {
        DrawCircleShadow(*rc, params.sampleX, params.sampleY, params.dotR,
            PICK_DOT_SHADOW_BLUR_VP, PICK_DOT_SHADOW_COLOR);
        Drawing::Brush brush;
        brush.SetColor(Drawing::Color(PICK_COLOR_WHITE));
        rc->AttachBrush(brush);
        rc->DrawCircle(Drawing::Point(params.sampleX, params.sampleY), params.dotR);
        rc->DetachBrush();
    }
    if (showValue_) {
        DrawValueTag(*rc, params);
    }
    canvasNode_->FinishRecording();
    rsUiDirector_->SendMessages();
    const auto drawMs = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - drawStart).count();
    drawFrames_++;
    drawTimeTotalMs_ += static_cast<uint64_t>(drawMs);
    return true;
}
#else
bool PickColorOverlay::DrawFrame()
{
    if (producer_ == nullptr || bgImage_ == nullptr) {
        return false;
    }
    OHOS::BufferRequestConfig requestConfig = {};
    requestConfig.width = width_;
    requestConfig.height = height_;
    requestConfig.strideAlignment = PICK_STRIDE_ALIGNMENT;
    requestConfig.format = GRAPHIC_PIXEL_FMT_RGBA_8888;
    requestConfig.usage = BUFFER_USAGE_CPU_READ | BUFFER_USAGE_CPU_WRITE | BUFFER_USAGE_MEM_DMA;
    requestConfig.timeout = PICK_ACQUIRE_TIMEOUT_MS;
    sptr<SurfaceBuffer> buffer = nullptr;
    int32_t acquireFence = -1;
    int32_t requestRet = producer_->RequestBuffer(buffer, acquireFence, requestConfig);
    if (requestRet != 0 || buffer == nullptr) {
        LOGE("pickforresult overlay request buffer failed, ret: %{public}d", requestRet);
        return false;
    }
    // Wait until the compositor has released the buffer, drawing into a
    // buffer that is still being scanned out tears the frame.
    if (acquireFence >= 0) {
        sptr<SyncFence> fence = new SyncFence(acquireFence);
        int32_t waitRes = fence->Wait(PICK_ACQUIRE_TIMEOUT_MS);
        if (waitRes < 0) {
            LOGE("pickforresult overlay acquire fence wait failed, ret: %{public}d", waitRes);
            producer_->CancelBuffer(buffer);
            return false;
        }
    }
    auto addr = static_cast<uint8_t*>(buffer->GetVirAddr());
    int32_t stride = buffer->GetStride();
    if (addr == nullptr || stride <= 0) {
        LOGE("pickforresult overlay buffer invalid");
        producer_->CancelBuffer(buffer);
        return false;
    }
    const auto drawStart = std::chrono::steady_clock::now();
    // Map the window buffer as a drawing bitmap: the cpu rendering of the
    // drawing engine writes straight into the buffer. The buffer format is
    // RGBA_8888 in memory order.
    Drawing::Bitmap bitmap;
    const Drawing::ImageInfo info(width_, height_, Drawing::COLORTYPE_RGBA_8888,
        Drawing::ALPHATYPE_OPAQUE);
    bitmap.Build(info, stride);
    bitmap.SetPixels(addr);
    Drawing::Canvas canvas;
    canvas.Bind(bitmap);
    const DrawParams params = ComputeDrawParams();
    const Drawing::SamplingOptions sampling(Drawing::FilterMode::LINEAR);
    const Drawing::Rect fullRect(0.0f, 0.0f, static_cast<float>(width_), static_cast<float>(height_));
    // The frozen screenshot covers the whole window: the screen visually
    // stops (animations included) and what the eye sees, what the magnifier
    // shows and what the touch up samples all come from the same frame. The
    // bitmap maps the whole buffer, the background redraws it fully.
    canvas.DrawImageRect(*bgImage_, fullRect, fullRect, sampling);
    // The ring shadow is drawn under the disc: the blurred circle is covered
    // in the middle, only the halo outside the ring stays visible.
    DrawCircleShadow(canvas, params.ringX, params.ringY, params.outerR,
        PICK_RING_SHADOW_BLUR_VP, PICK_RING_SHADOW_COLOR);
    {
        Drawing::Brush brush;
        brush.SetColor(Drawing::Color(params.bandColor));
        canvas.AttachBrush(brush);
        canvas.DrawCircle(Drawing::Point(params.ringX, params.ringY), params.outerR);
        canvas.DetachBrush();
    }
    DrawMagnifier(canvas, params);
    DrawInnerBorder(canvas, params);
    DrawCrosshair(canvas, params);
    if (params.showDot) {
        DrawCircleShadow(canvas, params.sampleX, params.sampleY, params.dotR,
            PICK_DOT_SHADOW_BLUR_VP, PICK_DOT_SHADOW_COLOR);
        Drawing::Brush brush;
        brush.SetColor(Drawing::Color(PICK_COLOR_WHITE));
        canvas.AttachBrush(brush);
        canvas.DrawCircle(Drawing::Point(params.sampleX, params.sampleY), params.dotR);
        canvas.DetachBrush();
    }
    if (showValue_) {
        DrawValueTag(canvas, params);
    }
    // The acquire fence has been waited on and its fd was closed by the
    // SyncFence destructor. The buffer content written by cpu is ready
    // immediately, so no fence is handed over on flush.
    OHOS::BufferFlushConfig flushConfig = {};
    flushConfig.damage = { 0, 0, width_, height_ };
    flushConfig.timestamp = 0;
    int32_t flushRet = producer_->FlushBuffer(buffer, -1, flushConfig);
    if (flushRet != 0) {
        LOGE("pickforresult overlay flush buffer failed, ret: %{public}d", flushRet);
        return false;
    }
    const auto drawMs = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - drawStart).count();
    drawFrames_++;
    drawTimeTotalMs_ += static_cast<uint64_t>(drawMs);
    return true;
}
#endif

#ifdef RS_ENABLE_UNI_RENDER
void PickColorOverlay::DrawCircleShadow(Rosen::ExtendRecordingCanvas& rc, float cx, float cy, float radius,
    float blurVp, uint32_t color) const
{
    Drawing::Brush brush;
    brush.SetColor(Drawing::Color(color));
    Drawing::Filter filter;
    filter.SetMaskFilter(Drawing::MaskFilter::CreateBlurMaskFilter(Drawing::BlurType::NORMAL,
        VpToPx(blurVp) / PICK_RING_SHADOW_SIGMA_DIVISOR));
    brush.SetFilter(filter);
    rc.AttachBrush(brush);
    rc.DrawCircle(Drawing::Point(cx, cy), radius);
    rc.DetachBrush();
}

void PickColorOverlay::DrawMagnifier(Rosen::ExtendRecordingCanvas& rc, const DrawParams& params,
    const Drawing::SamplingOptions& sampling) const
{
    // Inner circle: the frozen screenshot around the sampled point, magnified
    // and clipped to the ring.
    Drawing::Path clip;
    clip.AddCircle(params.ringX, params.ringY, params.innerR, Drawing::PathDirection::CW_DIRECTION);
    rc.Save();
    rc.ClipPath(clip, Drawing::ClipOp::INTERSECT, true);
    const float srcHalf = params.innerR / params.magnify;
    const float srcSize = 2.0f * srcHalf;
    if (srcSize <= static_cast<float>(width_) && srcSize <= static_cast<float>(height_) && srcSize > 0.0f) {
        const float srcL = std::clamp(static_cast<float>(params.sampleX) - srcHalf, 0.0f,
            static_cast<float>(width_) - srcSize);
        const float srcT = std::clamp(static_cast<float>(params.sampleY) - srcHalf, 0.0f,
            static_cast<float>(height_) - srcSize);
        const float dstL = params.ringX - params.innerR +
            (srcL - (static_cast<float>(params.sampleX) - srcHalf)) * params.magnify;
        const float dstT = params.ringY - params.innerR +
            (srcT - (static_cast<float>(params.sampleY) - srcHalf)) * params.magnify;
        rc.DrawPixelMapRect(screenshot_, Drawing::Rect(srcL, srcT, srcL + srcSize, srcT + srcSize),
            Drawing::Rect(dstL, dstT, dstL + params.innerR * 2.0f, dstT + params.innerR * 2.0f), sampling);
    } else {
        // The magnified area does not fit the screen: black.
        Drawing::Brush brush;
        brush.SetColor(Drawing::Color(PICK_COLOR_BLACK));
        rc.AttachBrush(brush);
        rc.DrawCircle(Drawing::Point(params.ringX, params.ringY), params.innerR);
        rc.DetachBrush();
    }
    rc.Restore();
}

void PickColorOverlay::DrawInnerBorder(Rosen::ExtendRecordingCanvas& rc, const DrawParams& params) const
{
    // Inner circle border drawn inward, filled with the accent color decided
    // by the grayscale of the picked color.
    Drawing::Pen pen;
    pen.SetColor(Drawing::Color(params.accentColor));
    pen.SetWidth(VpToPx(PICK_INNER_BORDER_VP));
    rc.AttachPen(pen);
    rc.DrawCircle(Drawing::Point(params.ringX, params.ringY),
        params.innerR - VpToPx(PICK_INNER_BORDER_VP) / 2.0f);
    rc.DetachPen();
}

void PickColorOverlay::DrawCrosshair(Rosen::ExtendRecordingCanvas& rc, const DrawParams& params) const
{
    // Dashed crosshair (gunsight style): 1.5vp line width, 24vp length, 4.5vp
    // central interruption, filled with the accent color.
    Drawing::Pen pen;
    pen.SetColor(Drawing::Color(params.accentColor));
    pen.SetWidth(std::max(1.0f, VpToPx(PICK_CROSS_LINE_WIDTH_VP)));
    rc.AttachPen(pen);
    const float cx = static_cast<float>(params.ringX);
    const float cy = static_cast<float>(params.ringY);
    const float halfLen = VpToPx(PICK_CROSS_LENGTH_VP) / 2.0f;
    const float gapHalf = VpToPx(PICK_CROSS_DASH_GAP_VP) / 2.0f;
    rc.DrawLine(Drawing::Point(cx - halfLen, cy), Drawing::Point(cx - gapHalf, cy));
    rc.DrawLine(Drawing::Point(cx + gapHalf, cy), Drawing::Point(cx + halfLen, cy));
    rc.DrawLine(Drawing::Point(cx, cy - halfLen), Drawing::Point(cx, cy - gapHalf));
    rc.DrawLine(Drawing::Point(cx, cy + gapHalf), Drawing::Point(cx, cy + halfLen));
    rc.DetachPen();
}
#else
void PickColorOverlay::DrawCircleShadow(Drawing::CoreCanvas& canvas, float cx, float cy, float radius,
    float blurVp, uint32_t color) const
{
    Drawing::Brush brush;
    brush.SetColor(Drawing::Color(color));
    Drawing::Filter filter;
    filter.SetMaskFilter(Drawing::MaskFilter::CreateBlurMaskFilter(Drawing::BlurType::NORMAL,
        VpToPx(blurVp) / PICK_RING_SHADOW_SIGMA_DIVISOR));
    brush.SetFilter(filter);
    canvas.AttachBrush(brush);
    canvas.DrawCircle(Drawing::Point(cx, cy), radius);
    canvas.DetachBrush();
}

void PickColorOverlay::DrawMagnifier(Drawing::CoreCanvas& canvas, const DrawParams& params) const
{
    // Inner circle: the frozen screenshot around the sampled point, magnified
    // and clipped to the ring.
    Drawing::Path clip;
    clip.AddCircle(params.ringX, params.ringY, params.innerR, Drawing::PathDirection::CW_DIRECTION);
    canvas.Save();
    canvas.ClipPath(clip, Drawing::ClipOp::INTERSECT, true);
    const Drawing::SamplingOptions sampling(Drawing::FilterMode::LINEAR);
    const float srcHalf = params.innerR / params.magnify;
    const float srcSize = 2.0f * srcHalf;
    if (srcSize <= static_cast<float>(width_) && srcSize <= static_cast<float>(height_) && srcSize > 0.0f) {
        const float srcL = std::clamp(static_cast<float>(params.sampleX) - srcHalf, 0.0f,
            static_cast<float>(width_) - srcSize);
        const float srcT = std::clamp(static_cast<float>(params.sampleY) - srcHalf, 0.0f,
            static_cast<float>(height_) - srcSize);
        const float dstL = params.ringX - params.innerR +
            (srcL - (static_cast<float>(params.sampleX) - srcHalf)) * params.magnify;
        const float dstT = params.ringY - params.innerR +
            (srcT - (static_cast<float>(params.sampleY) - srcHalf)) * params.magnify;
        canvas.DrawImageRect(*bgImage_, Drawing::Rect(srcL, srcT, srcL + srcSize, srcT + srcSize),
            Drawing::Rect(dstL, dstT, dstL + params.innerR * 2.0f, dstT + params.innerR * 2.0f), sampling);
    } else {
        // The magnified area does not fit the screen: black.
        Drawing::Brush brush;
        brush.SetColor(Drawing::Color(PICK_COLOR_BLACK));
        canvas.AttachBrush(brush);
        canvas.DrawCircle(Drawing::Point(params.ringX, params.ringY), params.innerR);
        canvas.DetachBrush();
    }
    canvas.Restore();
}

void PickColorOverlay::DrawInnerBorder(Drawing::CoreCanvas& canvas, const DrawParams& params) const
{
    // Inner circle border drawn inward, filled with the accent color decided
    // by the grayscale of the picked color.
    Drawing::Pen pen;
    pen.SetColor(Drawing::Color(params.accentColor));
    pen.SetWidth(VpToPx(PICK_INNER_BORDER_VP));
    canvas.AttachPen(pen);
    canvas.DrawCircle(Drawing::Point(params.ringX, params.ringY),
        params.innerR - VpToPx(PICK_INNER_BORDER_VP) / 2.0f);
    canvas.DetachPen();
}

void PickColorOverlay::DrawCrosshair(Drawing::CoreCanvas& canvas, const DrawParams& params) const
{
    // Dashed crosshair (gunsight style): 1.5vp line width, 24vp length, 4.5vp
    // central interruption, filled with the accent color.
    Drawing::Pen pen;
    pen.SetColor(Drawing::Color(params.accentColor));
    pen.SetWidth(std::max(1.0f, VpToPx(PICK_CROSS_LINE_WIDTH_VP)));
    canvas.AttachPen(pen);
    const float cx = static_cast<float>(params.ringX);
    const float cy = static_cast<float>(params.ringY);
    const float halfLen = VpToPx(PICK_CROSS_LENGTH_VP) / 2.0f;
    const float gapHalf = VpToPx(PICK_CROSS_DASH_GAP_VP) / 2.0f;
    canvas.DrawLine(Drawing::Point(cx - halfLen, cy), Drawing::Point(cx - gapHalf, cy));
    canvas.DrawLine(Drawing::Point(cx + gapHalf, cy), Drawing::Point(cx + halfLen, cy));
    canvas.DrawLine(Drawing::Point(cx, cy - halfLen), Drawing::Point(cx, cy - gapHalf));
    canvas.DrawLine(Drawing::Point(cx, cy + gapHalf), Drawing::Point(cx, cy + halfLen));
    canvas.DetachPen();
}
#endif

PickColorOverlay::ContentBBox PickColorOverlay::ComputeTagRect(const DrawParams& params) const
{
    // Tag text of the current color, the width follows the text.
    const std::string& text = params.tagText;
    const float contentH = VpToPx(PICK_TAG_CONTENT_HEIGHT_VP);
    const float scale = std::max(1.0f, contentH / PICK_FONT_GLYPH_ROWS);
    const float textW = static_cast<float>(text.length()) * scale * PICK_FONT_ADVANCE_COLS -
        scale * PICK_FONT_GAP_COLS;
    const float padH = VpToPx(PICK_TAG_PAD_H_VP);
    const float padV = VpToPx(PICK_TAG_PAD_V_VP);
    const float bgW = textW + 2 * padH;
    const float bgH = contentH + 2 * padV;
    // Horizontally centered on the dot, avoiding the left and right window
    // edges only.
    const float left = std::clamp(static_cast<float>(params.sampleX) - bgW / 2.0f, 0.0f,
        std::max(0.0f, static_cast<float>(width_) - bgW));
    // Vertically opposite to the dot, keeping the gap to the ring edge.
    const float gap = VpToPx(PICK_TAG_RING_GAP_VP);
    const float top = ringBelow_.load() ? (params.ringY + params.outerR + gap)
        : (params.ringY - params.outerR - gap - bgH);
    ContentBBox rect;
    rect.left = static_cast<int32_t>(left);
    rect.top = static_cast<int32_t>(top);
    rect.right = static_cast<int32_t>(left + bgW) - 1;
    rect.bottom = static_cast<int32_t>(top + bgH) - 1;
    return rect;
}

#ifdef RS_ENABLE_UNI_RENDER
void PickColorOverlay::DrawValueTag(Rosen::ExtendRecordingCanvas& rc, const DrawParams& params) const
{
    const ContentBBox rect = ComputeTagRect(params);
    const float left = static_cast<float>(rect.left);
    const float top = static_cast<float>(rect.top);
    const float bgW = static_cast<float>(rect.right - rect.left + 1);
    const float bgH = static_cast<float>(rect.bottom - rect.top + 1);
    const float radius = VpToPx(PICK_TAG_CORNER_RADIUS_VP);
    {
        Drawing::Brush brush;
        brush.SetColor(Drawing::Color(PICK_TAG_BG_COLOR));
        rc.AttachBrush(brush);
        rc.DrawRoundRect(
            Drawing::RoundRect(Drawing::Rect(left, top, left + bgW, top + bgH), radius, radius));
        rc.DetachBrush();
    }
    // Glyphs of the text, centered in the content area of the tag.
    const std::string& text = params.tagText;
    const float contentH = VpToPx(PICK_TAG_CONTENT_HEIGHT_VP);
    const float scale = std::max(1.0f, contentH / PICK_FONT_GLYPH_ROWS);
    const float padH = VpToPx(PICK_TAG_PAD_H_VP);
    const float padV = VpToPx(PICK_TAG_PAD_V_VP);
    const float glyphH = scale * PICK_FONT_GLYPH_ROWS;
    const float glyphTop = top + padV + (contentH - glyphH) / 2.0f;
    float penX = left + padH;
    Drawing::Brush brush;
    brush.SetColor(Drawing::Color(PICK_TAG_FONT_COLOR));
    rc.AttachBrush(brush);
    for (char c : text) {
        const uint8_t* glyph = FindTagGlyph(c);
        if (glyph != nullptr) {
            for (int32_t rowIdx = 0; rowIdx < PICK_FONT_GLYPH_ROWS; ++rowIdx) {
                for (int32_t col = 0; col < PICK_FONT_GLYPH_COLS; ++col) {
                    if ((glyph[rowIdx] >> (PICK_FONT_GLYPH_COLS - col - 1)) & 1) {
                        rc.DrawRect(Drawing::Rect(penX + col * scale, glyphTop + rowIdx * scale,
                            penX + (col + 1) * scale, glyphTop + (rowIdx + 1) * scale));
                    }
                }
            }
        }
        penX += scale * PICK_FONT_ADVANCE_COLS;
    }
    rc.DetachBrush();
}
#else
void PickColorOverlay::DrawValueTag(Drawing::CoreCanvas& canvas, const DrawParams& params) const
{
    const ContentBBox rect = ComputeTagRect(params);
    const float left = static_cast<float>(rect.left);
    const float top = static_cast<float>(rect.top);
    const float bgW = static_cast<float>(rect.right - rect.left + 1);
    const float bgH = static_cast<float>(rect.bottom - rect.top + 1);
    const float radius = VpToPx(PICK_TAG_CORNER_RADIUS_VP);
    {
        Drawing::Brush brush;
        brush.SetColor(Drawing::Color(PICK_TAG_BG_COLOR));
        canvas.AttachBrush(brush);
        canvas.DrawRoundRect(
            Drawing::RoundRect(Drawing::Rect(left, top, left + bgW, top + bgH), radius, radius));
        canvas.DetachBrush();
    }
    // Glyphs of the text, centered in the content area of the tag.
    const std::string& text = params.tagText;
    const float contentH = VpToPx(PICK_TAG_CONTENT_HEIGHT_VP);
    const float scale = std::max(1.0f, contentH / PICK_FONT_GLYPH_ROWS);
    const float padH = VpToPx(PICK_TAG_PAD_H_VP);
    const float padV = VpToPx(PICK_TAG_PAD_V_VP);
    const float glyphH = scale * PICK_FONT_GLYPH_ROWS;
    const float glyphTop = top + padV + (contentH - glyphH) / 2.0f;
    float penX = left + padH;
    Drawing::Brush brush;
    brush.SetColor(Drawing::Color(PICK_TAG_FONT_COLOR));
    canvas.AttachBrush(brush);
    for (char c : text) {
        const uint8_t* glyph = FindTagGlyph(c);
        if (glyph != nullptr) {
            for (int32_t rowIdx = 0; rowIdx < PICK_FONT_GLYPH_ROWS; ++rowIdx) {
                for (int32_t col = 0; col < PICK_FONT_GLYPH_COLS; ++col) {
                    if ((glyph[rowIdx] >> (PICK_FONT_GLYPH_COLS - col - 1)) & 1) {
                        canvas.DrawRect(Drawing::Rect(penX + col * scale, glyphTop + rowIdx * scale,
                            penX + (col + 1) * scale, glyphTop + (rowIdx + 1) * scale));
                    }
                }
            }
        }
        penX += scale * PICK_FONT_ADVANCE_COLS;
    }
    canvas.DetachBrush();
}
#endif

float PickColorOverlay::VpToPx(float vp) const
{
    return vp * density_;
}

uint32_t PickColorOverlay::SampleColor(int32_t x, int32_t y) const
{
    if (hdrScreenshot_ != nullptr) {
        return SampleHdrColor(x, y);
    }
    constexpr uint32_t ALPHA_SHIFT = 24;
    constexpr uint32_t RED_SHIFT = 16;
    constexpr uint32_t GREEN_SHIFT = 8;
    if (x < 0 || y < 0 || x >= width_ || y >= height_) {
        return PICK_COLOR_BLACK;
    }
    const uint8_t* pixel = pixels_.data() + (static_cast<size_t>(y) * width_ + x) * PICK_PIXEL_BYTES;
    const uint32_t a = pixel[3];
    if (isBgraFormat_) {
        // Memory order B G R A -> 0xAARRGGBB
        return (a << ALPHA_SHIFT) | (static_cast<uint32_t>(pixel[2]) << RED_SHIFT) |
            (static_cast<uint32_t>(pixel[1]) << GREEN_SHIFT) | static_cast<uint32_t>(pixel[0]);
    }
    // Memory order R G B A -> 0xAARRGGBB
    return (a << ALPHA_SHIFT) | (static_cast<uint32_t>(pixel[0]) << RED_SHIFT) |
        (static_cast<uint32_t>(pixel[1]) << GREEN_SHIFT) | static_cast<uint32_t>(pixel[2]);
}

// IEEE 754 binary16 half float to binary32 float. The HDR screenshot is a
// linear scRGB map stored as half floats.
float HalfToFloat(uint16_t half)
{
    const uint32_t sign = static_cast<uint32_t>(half >> 15) & 0x1u;
    const uint32_t exponent = static_cast<uint32_t>(half >> 10) & 0x1Fu;
    const uint32_t fraction = static_cast<uint32_t>(half) & 0x3FFu;
    uint32_t bits = 0;
    if (exponent == 0) {
        if (fraction == 0) {
            // Signed zero.
            bits = sign << 31;
        } else {
            // Subnormal half: normalize it into a float. The smallest half
            // subnormal is around 6e-8, its luminance contribution is far
            // below any meaningful brightness value.
            uint32_t exp32 = 127 - 15 + 1;
            uint32_t frac32 = fraction;
            while ((frac32 & 0x400u) == 0) {
                frac32 <<= 1;
                exp32--;
            }
            frac32 &= 0x3FFu;
            bits = (sign << 31) | (exp32 << 23) | (frac32 << 13);
        }
    } else if (exponent == 0x1F) {
        // Infinity or NaN, keep the value shape.
        bits = (sign << 31) | 0x7F800000u | (fraction << 13);
    } else {
        bits = (sign << 31) | ((exponent - 15 + 127) << 23) | (fraction << 13);
    }
    float value = 0.0f;
    if (memcpy_s(&value, sizeof(value), &bits, sizeof(bits)) != EOK) {
        return 0.0f;
    }
    return value;
}

// Reads the half float channels of one pixel of the HDR screenshot. Returns
// false when the map is missing, out of bounds or the data is not readable.
bool ReadHdrPixel(const std::shared_ptr<Media::PixelMap>& hdrScreenshot, int32_t x, int32_t y,
    float (&channels)[4])
{
    constexpr int32_t HDR_PIXEL_BYTES = 8;
    if (hdrScreenshot == nullptr || x < 0 || y < 0 || x >= hdrScreenshot->GetWidth() ||
        y >= hdrScreenshot->GetHeight()) {
        return false;
    }
    const uint8_t* data = hdrScreenshot->GetPixels();
    const int32_t rowBytes = hdrScreenshot->GetRowBytes();
    if (data == nullptr || rowBytes < hdrScreenshot->GetWidth() * HDR_PIXEL_BYTES) {
        return false;
    }
    const uint16_t* pixel = reinterpret_cast<const uint16_t*>(data + static_cast<size_t>(y) * rowBytes) +
        static_cast<size_t>(x) * 4;
    channels[0] = HalfToFloat(pixel[0]);
    channels[1] = HalfToFloat(pixel[1]);
    channels[2] = HalfToFloat(pixel[2]);
    channels[3] = HalfToFloat(pixel[3]);
    return true;
}

// The gain of the brightest channel over the white level in the encoded
// domain, at least 1.0.
float HdrMaxGain(const float (&channels)[4])
{
    constexpr float WHITE_LEVEL = 1.0f;
    float maxRgb = std::max(std::max(channels[0], channels[1]), channels[2]);
    return std::max(maxRgb, WHITE_LEVEL);
}

uint32_t PickColorOverlay::SampleHdrColor(int32_t x, int32_t y) const
{
    float channels[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    if (!ReadHdrPixel(hdrScreenshot_, x, y, channels)) {
        return PICK_COLOR_BLACK;
    }
    // The picked color is the point normalized back to the white level and
    // quantized to 8 bit, the gain itself is reported as the brightness.
    // The alpha channel is not a color component: it is quantized as is,
    // without the normalization.
    const float multiplier = HdrMaxGain(channels);
    const auto to8Bit = [multiplier](float value) {
        const float normalized = value / multiplier;
        return static_cast<uint32_t>(std::lround(std::clamp(normalized, 0.0f, 1.0f) * 255.0f));
    };
    const auto to8BitAlpha = [](float value) {
        return static_cast<uint32_t>(std::lround(std::clamp(value, 0.0f, 1.0f) * 255.0f));
    };
    const uint32_t alpha = to8BitAlpha(channels[3]);
    const uint32_t red = to8Bit(channels[0]);
    const uint32_t green = to8Bit(channels[1]);
    const uint32_t blue = to8Bit(channels[2]);
    return (alpha << 24) | (red << 16) | (green << 8) | blue;
}

float PickColorOverlay::ComputeBrightness(int32_t x, int32_t y) const
{
    // The brightness of the picked point: the max channel gain over the
    // white level decoded with the 2.2 gamma, at least 1.0. No HDR map
    // means an SDR screen whose points all sit at the white level.
    float channels[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    if (ReadHdrPixel(hdrScreenshot_, x, y, channels)) {
        constexpr float BRIGHTNESS_GAMMA = 2.2f;
        return std::pow(HdrMaxGain(channels), BRIGHTNESS_GAMMA);
    }
    return 1.0f;
}

void PickColorOverlay::Destroy()
{
    {
        std::lock_guard<std::mutex> lock(renderMutex_);
        finished_.store(true);
        running_.store(false);
    }
    renderCv_.notify_all();
    if (renderThread_.joinable()) {
        renderThread_.join();
    }
}
}  // namespace Ace
}  // namespace OHOS
