/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_SVG_PARSE_SVG_CONTEXT_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_SVG_PARSE_SVG_CONTEXT_H

#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <unordered_map>

#include "base/geometry/dimension.h"
#include "base/geometry/rect.h"
#include "base/memory/ace_type.h"
#include "base/utils/noncopyable.h"
#include "core/animation/animator.h"
#include "core/components_ng/render/canvas_image.h"
#include "core/components_ng/svg/base/svg_length_scale_rule.h"

namespace OHOS::Ace::NG {
using AttrMap = std::unordered_map<std::string, std::string>;
using ClassStyleMap = std::unordered_map<std::string, AttrMap>;
using FuncNormalizeToPx = std::function<double(const Dimension&)>;
using FuncAnimateFlush = std::function<void()>;

enum SVG_FEATURE_SUPPORT {
    SVG_FEATURE_SUPPORT_UNDEFINE = 0,
    SVG_FEATURE_SUPPORT_TWO = 2,
};
class SvgDumpInfo {
public:
    SvgDumpInfo(Size contentSize, std::string drawTime) : contentSize_(contentSize), drawTime_(drawTime) {}
    SvgDumpInfo() = default;
    ~SvgDumpInfo() = default;
    void SetSvgDrawPathInfoDump(const std::string& pathInfo)
    {
        svgDrawPathInfo_ = pathInfo;
    }
    std::string ToString()
    {
        return std::string("contentSize: ")
            .append(contentSize_.ToString())
            .append(", drawTime: ")
            .append(drawTime_)
            .append(", svgDrawPathInfo: ")
            .append(svgDrawPathInfo_);
    }

private:
    Size contentSize_;
    std::string drawTime_;
    std::string svgDrawPathInfo_;
};

class SvgNode;

class SvgContext : public AceType {
    DECLARE_ACE_TYPE(SvgContext, AceType);

public:
    SvgContext() = default;
    ~SvgContext() override
    {
        idMapper_.clear();
    }

    void Push(const std::string& value, const RefPtr<SvgNode>& svgNode)
    {
        idMapper_.emplace(value, svgNode);
    }

    RefPtr<SvgNode> GetSvgNodeById(const std::string& id) const;

    void PushStyle(const std::string& styleName, const std::pair<std::string, std::string>& attrPair);

    const AttrMap& GetAttrMap(const std::string& key) const;

    void AddAnimator(int32_t key, const RefPtr<Animator>& animator);

    void RemoveAnimator(int32_t key);

    void ControlAnimators(bool play);

    void SetFuncNormalizeToPx(const FuncNormalizeToPx& funcNormalizeToPx);

    double NormalizeToPx(const Dimension& value);

    void SetFuncAnimateFlush(FuncAnimateFlush&& funcAnimateFlush, const WeakPtr<CanvasImage>& imagePtr);

    void AnimateFlush();

    void SetRootViewBox(const Rect& viewBox)
    {
        rootViewBox_ = viewBox;
    }

    const Rect& GetRootViewBox() const
    {
        return rootViewBox_;
    }

    void SetViewPort(const Size& viewPort)
    {
        viewPort_ = viewPort;
    }

    const Size& GetViewPort() const
    {
        return viewPort_;
    }
    void SetOnAnimationFinished(const std::function<void()>& onFinishCallback);
    void OnAnimationFinished();
    void CreateDumpInfo(SvgDumpInfo dumpInfo);
    void SetSvgDrawPathInfoDump(const std::string& pathInfo);
    void SetContentSize(Size& contentSize)
    {
        contentSize_ = contentSize;
    }
    const Size& GetContentSize()
    {
        return contentSize_;
    }
    bool GetHasRecordedPath() const
    {
        return hasRecordedPath_;
    }
    void SetGetHasRecordedPath(bool hasRecordedPath)
    {
        hasRecordedPath_ = hasRecordedPath;
    }
    std::string GetDumpInfo();
    std::string GetCurrentTimeString();
    void SetFillColor(const std::optional<Color>& fillColor)
    {
        fillColor_ = fillColor;
    }
    const std::optional<Color>& GetFillColor()
    {
        return fillColor_;
    }
    Rect GetBoundingRect(RefPtr<SvgNode>& boxNode, SvgLengthScaleRule& boxMeasureRule);
    void SetUsrConfigVersion(uint32_t version)
    {
        usrConfigVersion_ = version;
    }

    uint32_t GetUsrConfigVersion() const
    {
        return usrConfigVersion_;
    }

    bool PushHrefResolving(const std::string& href)
    {
        return hrefResolving_.insert(href).second;
    }

    void PopHrefResolving(const std::string& href)
    {
        hrefResolving_.erase(href);
    }

    bool IncrementHrefResolveCount()
    {
        return ++hrefResolveCount_ <= MAX_HREF_RESOLVE_COUNT;
    }

    void ResetHrefResolveCount()
    {
        hrefResolveCount_ = 0;
    }

    void ResetHrefResolving()
    {
        hrefResolving_.clear();
    }

    // Cost-weighted budget for <use> fan-out expansion per frame: ~1 per node,
    // plus path point count for graphics. The resolve count alone lets many
    // cheap references to one heavy subtree bypass the per-frame cap.
    // Conservative by design: any call reaching this charge pays full cost;
    // lower-level caches inside the subtree (e.g. a graphic's cached path_)
    // never reduce it. Use-node-level cache hits that replay without
    // re-expansion simply never charge here (see SvgUse::TrySpendExpandBudget).
    bool TrySpendUseExpandCost(uint64_t cost)
    {
        useExpandCost_ += cost;
        return useExpandCost_ <= MAX_USE_EXPAND_COST_PER_FRAME;
    }

    void ResetUseExpandCost()
    {
        useExpandCost_ = 0;
    }

    // Tick-side budget for animation-driven attribute broadcasts. Animation
    // callbacks serialize the animated value back to a string and call
    // UpdateAttrHelper, which recurses into every style-inheriting child, so
    // one tick costs N x K SetAttr calls (N animated attributes x K inherited
    // descendants; poc_svg_ao: 10000 x 50000 = 5e8). Draw-side budgets never
    // see this path. Reset at the frame boundary (SvgDom::DrawImage), never
    // in AnimateFlush: AnimateFlush runs once per animated attribute per
    // tick, so resetting there would hand every animation its own full budget.
    bool TrySpendAnimateSetAttrCount()
    {
        return ++animateSetAttrCount_ <= MAX_ANIMATE_SETATTR_COUNT;
    }

    // Returns true only the first time an overflow is observed in this frame,
    // so the caller logs once instead of once per truncated update.
    bool MarkAnimateSetAttrOverflow()
    {
        if (animateSetAttrWarned_) {
            return false;
        }
        animateSetAttrWarned_ = true;
        return true;
    }

    void ResetAnimateSetAttrCount()
    {
        animateSetAttrCount_ = 0;
        animateSetAttrWarned_ = false;
    }

    // Returns true only the first time an fe composition overflow is observed
    // in this frame. The filter-result ledger is rebuilt on every filter
    // pass, so the warn-once flag cannot live there: an animated malicious
    // filter would otherwise log on every redraw (~60 fps per fe node).
    bool MarkFeExpandOverflow()
    {
        if (feExpandOverflowWarned_) {
            return false;
        }
        feExpandOverflowWarned_ = true;
        return true;
    }

    void ResetFeExpandOverflow()
    {
        feExpandOverflowWarned_ = false;
    }

    bool IncrementDrawDepth()
    {
        return ++drawDepth_ <= MAX_DRAW_DEPTH;
    }

    void DecrementDrawDepth()
    {
        if (drawDepth_ > 0) {
            --drawDepth_;
        }
    }

    void ResetDrawDepth()
    {
        drawDepth_ = 0;
    }

    int32_t GetDrawDepth() const
    {
        return drawDepth_;
    }

    bool IsDrawDepthExceededUseLimit() const
    {
        return drawDepth_ > MAX_USE_DRAW_DEPTH;
    }

    bool IncrementAsPathDepth()
    {
        return ++asPathDepth_ <= MAX_ASPATH_DEPTH;
    }

    void DecrementAsPathDepth()
    {
        if (asPathDepth_ > 0) {
            --asPathDepth_;
        }
    }

    void ResetAsPathDepth()
    {
        asPathDepth_ = 0;
    }

    bool IncrementNodeCount()
    {
        return ++nodeCount_ <= MAX_NODE_COUNT;
    }

    void IncrementRenderCacheVersion()
    {
        ++renderCacheVersion_;
    }

    uint32_t GetRenderCacheVersion() const
    {
        return renderCacheVersion_;
    }

private:
    static constexpr int32_t MAX_HREF_RESOLVE_COUNT = 10000;
    static constexpr int32_t MAX_DRAW_DEPTH = 5000;
    static constexpr int32_t MAX_USE_DRAW_DEPTH = 350;
    static constexpr int32_t MAX_ASPATH_DEPTH = 350;
    static constexpr int32_t MAX_NODE_COUNT = 200000;
    // 2e6 cost units/frame. Derivation: legit fan-out icons measure 1e4-1e5
    // units (node count + path points; MAX_NODE_COUNT caps a full DOM at 2e5),
    // leaving >=20x headroom for map/chart class content, while crafted M x K
    // amplifiers (>=1e8, see poc_svg_aa/poc_svg_ac) still sit ~50x above the
    // cap and truncate before the frame can block. Overshoot degrades to
    // truncated rendering plus one LOGW, never to a freeze/crash. Validate
    // against live corpus if this ever fires.
    static constexpr uint64_t MAX_USE_EXPAND_COST_PER_FRAME = 2000000;
    // 1e5 SetAttr broadcasts per frame. Attack (poc_svg_ao) drives ~5e8 per
    // tick; legit animated icons drive ~1e4 (a few dozen animated attributes
    // over a few hundred nodes), leaving an order of magnitude of headroom.
    // Overshoot degrades to a frozen animation frame plus one LOGW, never a
    // multi-second main-thread stall.
    static constexpr int32_t MAX_ANIMATE_SETATTR_COUNT = 100000;
    std::unordered_map<std::string, WeakPtr<SvgNode>> idMapper_;
    // weak references to animators in svgDom
    std::unordered_map<int32_t, WeakPtr<Animator>> animators_;
    ClassStyleMap styleMap_;
    FuncNormalizeToPx funcNormalizeToPx_ = nullptr;
    // svg dom shared by multiple images
    std::map<WeakPtr<CanvasImage>, FuncAnimateFlush> animateCallbacks_;
    Rect rootViewBox_;
    Size viewPort_;
    std::list<std::function<void()>> onFinishCallbacks_;
    Size contentSize_;
    bool hasRecordedPath_ = false;
    SvgDumpInfo dumpInfo_;
    std::optional<Color> fillColor_;
    uint32_t usrConfigVersion_ = SVG_FEATURE_SUPPORT_UNDEFINE;
    std::set<std::string> hrefResolving_;
    int32_t hrefResolveCount_ = 0;
    int32_t drawDepth_ = 0;
    int32_t asPathDepth_ = 0;
    int32_t nodeCount_ = 0;
    uint64_t useExpandCost_ = 0;
    int32_t animateSetAttrCount_ = 0;
    bool animateSetAttrWarned_ = false;
    bool feExpandOverflowWarned_ = false;
    uint32_t renderCacheVersion_ = 0;
    ACE_DISALLOW_COPY_AND_MOVE(SvgContext);
};

class AsPathDepthGuard {
public:
    explicit AsPathDepthGuard(const RefPtr<SvgContext>& context) : context_(context) {}
    ~AsPathDepthGuard()
    {
        if (context_) {
            context_->DecrementAsPathDepth();
        }
    }
private:
    RefPtr<SvgContext> context_;
    ACE_DISALLOW_COPY_AND_MOVE(AsPathDepthGuard);
};

class DrawDepthGuard {
public:
    explicit DrawDepthGuard(const RefPtr<SvgContext>& context) : context_(context) {}
    ~DrawDepthGuard()
    {
        if (context_) {
            context_->DecrementDrawDepth();
        }
    }
private:
    RefPtr<SvgContext> context_;
    ACE_DISALLOW_COPY_AND_MOVE(DrawDepthGuard);
};
} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_SVG_PARSE_SVG_CONTEXT_H