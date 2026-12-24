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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_SVG_PARSE_SVG_USE_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_SVG_PARSE_SVG_USE_H

#include "core/components_ng/svg/parse/svg_attributes_parser.h"
#include "core/components_ng/svg/parse/svg_graphic.h"

namespace OHOS::Ace::NG {

class SvgUse : public SvgGraphic {
    DECLARE_ACE_TYPE(SvgUse, SvgGraphic);

public:
    SvgUse();
    ~SvgUse() override = default;

    static RefPtr<SvgNode> Create();

    void OnInitStyle() override;
    RSRecordingPath AsPath(const Size& viewPort) const override;
    void OnDraw(RSCanvas& canvas, const Size& layout, const std::optional<Color>& color) override;
    RSRecordingPath AsPath(const SvgLengthScaleRule& lengthRule) override;
    void OnDraw(RSCanvas& canvas, const SvgLengthScaleRule& lengthRule) override;
    bool ParseAndSetSpecializedAttr(const std::string& name, const std::string& value) override;
    void ApplyOpacity(RSCanvas& canvas);

private:
    struct SizePathCacheKey {
        Size viewPort;
        uint32_t renderCacheVersion;
        bool evenodd;
        bool operator==(const SizePathCacheKey& other) const
        {
            return viewPort == other.viewPort && renderCacheVersion == other.renderCacheVersion &&
                evenodd == other.evenodd;
        }
    };
    struct RulePathCacheKey {
        SvgLengthScaleRule lengthRule;
        uint32_t renderCacheVersion;
        bool operator==(const RulePathCacheKey& other) const
        {
            return lengthRule.IsSameForCache(other.lengthRule) && renderCacheVersion == other.renderCacheVersion;
        }
    };
    // saves the inherit-mutable fields of the svg node, and restores them when the scope exits.
    class AttributeScope {
    public:
        explicit AttributeScope(const RefPtr<SvgNode>& node);
        ~AttributeScope();

    private:
        SvgBaseAttribute::InheritSnapshot attributes_;
        WeakPtr<SvgNode> node_;
    };
    SvgAttributes useAttr_;
    mutable std::optional<SizePathCacheKey> sizePathCacheKey_;
    mutable std::optional<RSRecordingPath> sizePathCache_;
    std::optional<RulePathCacheKey> rulePathCacheKey_;
    std::optional<RSRecordingPath> rulePathCache_;

    // Shared truncation gate for every <use> re-expansion entry (OnDraw x2,
    // AsPath x2): charges uint64(1) + subtree draw cost per real re-expansion.
    // Cache layers, disambiguated: use-node-level cache hits that replay
    // without re-expansion return before this and stay free; lower-level caches
    // inside the referenced subtree (e.g. a graphic's path_) never reduce the
    // charge (see TrySpendUseExpandCost).
    // Visible behavior on rejection differs by entry, matching the legacy
    // empty-path degradation: OnDraw truncation skips drawing; AsPath
    // truncation returns an empty path, which downstream OnClipPath treats as
    // "no clip" (fail-open: the content renders unclipped, not dropped).
    bool TrySpendExpandBudget(
        const RefPtr<SvgContext>& svgContext, const RefPtr<SvgNode>& refSvgNode, const char* entry) const;

    // Warn once per use node when the expand budget truncates its subtree, so a
    // fan-out cannot turn the guard itself into a per-frame log flood.
    mutable bool expandBudgetWarned_ = false; // also written from const AsPath(Size)
};

} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_SVG_PARSE_SVG_USE_H