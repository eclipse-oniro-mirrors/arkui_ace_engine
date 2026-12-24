/*
 * Copyright (c) 2022-2024 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_SVG_PARSE_SVG_FE_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_SVG_PARSE_SVG_FE_H

#include "include/core/SkImageFilter.h"

#include "core/components_ng/svg/base/svg_filter_context.h"
#include "frameworks/core/components_ng/svg/parse/svg_attributes_parser.h"
#include "frameworks/core/components_ng/svg/parse/svg_node.h"

namespace OHOS::Ace::NG {

// Ledger for filter results passed down a filter chain, replacing the bare
// id -> imageFilter map. On the ace side the composed filters share subtrees
// through shared_ptr, but serialization on the RS side expands the DAG back
// into a tree, so a diamond-shaped chain (one fe referencing the same result
// through both inputs) doubles its serialized size at every level: a
// hand-written 26-node file expands to 2^24 filters and hundreds of MB of
// transient draw commands per frame (poc_svg_am). sizes/expandedSize track
// the memoized flattened size of every composition; RegisterResult rejects
// anything past MAX_EXPAND_SIZE, dropping that result (null input) instead
// of letting the exponential DAG reach serialization. Legal chains compose
// linearly and never come close to the cap.
struct SvgFeResultHash {
    std::unordered_map<std::string, std::shared_ptr<RSImageFilter>> filters;
    std::unordered_map<std::string, uint64_t> sizes; // result id -> flattened (serialized tree) size
    uint64_t ambientSize = 1; // flattened size of the running unnamed composition

    static constexpr uint64_t MAX_EXPAND_SIZE = 1024;

    // Flattened size of the composition `in` resolves to, mirroring
    // MakeImageFilter resolution semantics: SOURCE_GRAPHIC resolves to null
    // (nothing serialized), a hit result uses its memoized size, SOURCE_ALPHA
    // mints a fresh single-node color filter, anything else chains on the
    // ambient composition.
    uint64_t SizeOf(const SvgFeIn& in) const
    {
        if (in.in == SvgFeInType::SOURCE_GRAPHIC) {
            return 0;
        }
        if (in.in == SvgFeInType::SOURCE_ALPHA) {
            return 1;
        }
        if (in.in == SvgFeInType::PRIMITIVE && !in.id.empty()) {
            auto it = sizes.find(in.id);
            if (it != sizes.end()) {
                return it->second;
            }
        }
        return ambientSize;
    }
};

class SvgFe : public SvgNode {
    DECLARE_ACE_TYPE(SvgFe, SvgNode);

public:
    SvgFe();
    ~SvgFe() override = default;
    static RefPtr<SvgNode> Create();

    void OnInitStyle() override;

    void RegisterResult(const std::string& id, uint64_t expandedSize, std::shared_ptr<RSImageFilter>& imageFilter,
        SvgFeResultHash& resultHash) const;

    static void ConverImageFilterColor(std::shared_ptr<RSImageFilter>& imageFilter,
        const SvgColorInterpolationType& src, const SvgColorInterpolationType& dst);

    static std::shared_ptr<RSImageFilter> MakeImageFilter(const SvgFeIn& in,
        std::shared_ptr<RSImageFilter>& imageFilter, SvgFeResultHash& resultHash);

    void GetImageFilter(std::shared_ptr<RSImageFilter>& imageFilter, SvgColorInterpolationType& currentColor,
        SvgFeResultHash& resultHash,
        const Rect& effectFilterArea = {});
    void GetImageFilter(std::shared_ptr<RSImageFilter>& imageFilter, SvgFeResultHash& resultHash);
    Rect ResolvePrimitiveSubRegion();
    bool ParseAndSetSpecializedAttr(const std::string& name, const std::string& value) override;
    void SetFilterContext(const SvgFilterContext &filterContext) {filterContext_ = filterContext; }
    SvgFilterContext GetFilterContext() const {return filterContext_;}
protected:
    virtual void OnAsImageFilter(std::shared_ptr<RSImageFilter>& imageFilter, const SvgColorInterpolationType& srcColor,
        SvgColorInterpolationType& currentColor,
        SvgFeResultHash& resultHash, bool cropRect = false) const
    {}

    Rect effectFilterArea_;
    SvgFeCommonAttribute feAttr_;
    SvgFilterContext filterContext_;
};

} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_SVG_PARSE_SVG_FE_H
