/*
 * Copyright (c) 2022-2023 Huawei Device Co., Ltd.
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
#include "core/components_ng/pattern/data_panel/data_panel_pattern.h"

#include "base/json/json_util.h"
#include "base/log/dump_log.h"
#include "core/components_ng/property/position_property.h"
#include "core/pipeline_ng/pipeline_context.h"

namespace OHOS::Ace::NG {

void DataPanelPattern::OnAttachToFrameNode() {}

bool DataPanelPattern::OnDirtyLayoutWrapperSwap(
    const RefPtr<LayoutWrapper>& dirty, bool skipMeasure, bool /*skipLayout*/)
{
    if (skipMeasure || dirty->SkipMeasureContent()) {
        return false;
    }
    return true;
}

RefPtr<NodePaintMethod> DataPanelPattern::CreateNodePaintMethod()
{
    if (!dataPanelModifier_) {
        dataPanelModifier_ = AceType::MakeRefPtr<DataPanelModifier>(WeakClaim(this));
    }
    auto paintMethod = MakeRefPtr<DataPanelPaintMethod>(dataPanelModifier_);
    auto host = GetHost();
    CHECK_NULL_RETURN(host, paintMethod);
    auto paintProperty = host->GetPaintProperty<DataPanelPaintProperty>();
    CHECK_NULL_RETURN(paintProperty, paintMethod);
    auto layoutProperty = host->GetLayoutProperty();
    CHECK_NULL_RETURN(layoutProperty, paintMethod);
    auto layoutDirection = layoutProperty->GetNonAutoLayoutDirection();
    dataPanelModifier_->SetIsRtl(layoutDirection == TextDirection::RTL);
    auto geometryNode = host->GetGeometryNode();
    auto frameSize = geometryNode->GetFrameSize();
    DataPanelShadow shadowOption;
    if (paintProperty->HasShadowOption()) {
        shadowOption = paintProperty->GetShadowOptionValue();
    }
    float x = std::min<float>(shadowOption.offsetX - shadowOption.radius, boundsRect_.GetX());
    float y = std::min<float>(shadowOption.offsetY - shadowOption.radius, boundsRect_.GetY());
    float width = std::max<float>(
        { boundsRect_.Width(), boundsRect_.GetX() + boundsRect_.Width() - x,
        shadowOption.offsetX - x + frameSize.Width() + shadowOption.radius * 2.0f,
        std::abs(shadowOption.offsetX) + frameSize.Width() + shadowOption.radius * 2.0f }
    );
    float height = std::max<float>(
        { boundsRect_.Height(), boundsRect_.GetY() + boundsRect_.Height() - y,
        shadowOption.offsetY - y + frameSize.Height() + shadowOption.radius * 2.0f,
        std::abs(shadowOption.offsetY) + frameSize.Height() + shadowOption.radius * 2.0f }
    );
    boundsRect_.SetRect(x, y, width, height);
    dataPanelModifier_->SetBoundsRect(boundsRect_);
    dataPanelModifier_->SetUseContentModifier(UseContentModifier());
    return paintMethod;
}

void DataPanelPattern::OnModifyDone()
{
    Pattern::OnModifyDone();
    FireBuilder();
    auto host = GetHost();
    CHECK_NULL_VOID(host);

    auto layoutProperty = host->GetLayoutProperty();
    CHECK_NULL_VOID(layoutProperty);
    if (layoutProperty->GetPositionProperty()) {
        layoutProperty->UpdateAlignment(
            layoutProperty->GetPositionProperty()->GetAlignment().value_or(Alignment::CENTER));
    } else {
        layoutProperty->UpdateAlignment(Alignment::CENTER);
    }
}

void DataPanelPattern::FireBuilder()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    if (!makeFunc_.has_value()) {
        host->RemoveChildAndReturnIndex(contentModifierNode_);
        contentModifierNode_ = nullptr;
        host->AddChild(nullptr, 0);
        host->MarkNeedFrameFlushDirty(PROPERTY_UPDATE_MEASURE);
        return;
    }
    auto node = BuildContentModifierNode();
    CHECK_EQUAL_VOID(contentModifierNode_, node);
    host->RemoveChildAtIndex(0);
    contentModifierNode_ = node;
    CHECK_NULL_VOID(contentModifierNode_);
    host->AddChild(contentModifierNode_, 0);
    host->MarkNeedFrameFlushDirty(PROPERTY_UPDATE_MEASURE);
}

RefPtr<FrameNode> DataPanelPattern::BuildContentModifierNode()
{
    CHECK_NULL_RETURN(makeFunc_, nullptr);
    auto host = GetHost();
    CHECK_NULL_RETURN(host, nullptr);
    auto paintProperty = host->GetPaintProperty<DataPanelPaintProperty>();
    CHECK_NULL_RETURN(paintProperty, nullptr);
    auto geometryNode = host->GetGeometryNode();

    std::vector<double> tmpArry;
    if (paintProperty->GetValues() && paintProperty->GetValues().value().size() > 0) {
        for (size_t i = 0; i < paintProperty->GetValues().value().size(); i++) {
            tmpArry.push_back(paintProperty->GetValues().value()[i]);
        }
    } else {
        tmpArry.push_back(0.0f);
    }

    auto eventHub = host->GetEventHub<EventHub>();
    CHECK_NULL_RETURN(eventHub, nullptr);
    auto enabled = eventHub->IsEnabled();
    double max = paintProperty->GetMax().value_or(DEFAULT_MAX_VALUE);
    DataPanelConfiguration config(tmpArry, max, enabled);
    return (makeFunc_.value())(config);
}

void DataPanelPattern::UpdateTrackBackground(const Color& color, bool isFirstLoad)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto paintProperty = host->GetPaintProperty<DataPanelPaintProperty>();
    CHECK_NULL_VOID(paintProperty);
    auto pipelineContext = host->GetContext();
    CHECK_NULL_VOID(pipelineContext);
    if (isFirstLoad || pipelineContext->IsSystemColorChange()) {
        paintProperty->UpdateTrackBackground(color);
    }
    if (host->GetRerenderable()) {
        host->MarkDirtyNode(PROPERTY_UPDATE_RENDER);
    }
}

void DataPanelPattern::UpdateStrokeWidth(const CalcDimension& strokeWidth, bool isFirstLoad)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto pipelineContext = host->GetContext();
    CHECK_NULL_VOID(pipelineContext);
    auto paintProperty = host->GetPaintProperty<DataPanelPaintProperty>();
    CHECK_NULL_VOID(paintProperty);
    if (isFirstLoad || pipelineContext->IsSystemColorChange()) {
        paintProperty->UpdateStrokeWidth(strokeWidth);
    }
    if (host->GetRerenderable()) {
        host->MarkDirtyNode(PROPERTY_UPDATE_RENDER);
    }
}

void DataPanelPattern::OnColorModeChange(uint32_t colorMode)
{
    Pattern::OnColorModeChange(colorMode);
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto pipelineContext = host->GetContext();
    CHECK_NULL_VOID(pipelineContext);
    if (host->GetRerenderable()) {
        host->MarkModifyDone();
        host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF);
    }
}

bool DataPanelPattern::OnThemeScopeUpdate(int32_t themeScopeId)
{
    bool result = false;
    auto host = GetHost();
    CHECK_NULL_RETURN(host, result);
    
    if (!host->GreatOrEqualAPITargetVersion(PlatformVersion::VERSION_TWENTY_SIX)) {
        return false;
    }

    auto paintProperty = host->GetPaintProperty<DataPanelPaintProperty>();
    CHECK_NULL_RETURN(paintProperty, result);
    auto dataPanelTheme = host->GetTheme<DataPanelTheme>(true);
    CHECK_NULL_RETURN(dataPanelTheme, result);

    if (!paintProperty->GetTrackBackgroundSetByUser().value_or(false)) {
        UpdateTrackBackground(dataPanelTheme->GetBackgroundColor(), true);
        result = true;
    }
    if (!paintProperty->GetValueColorsSetByUser().value_or(false)) {
        auto themeColors = dataPanelTheme->GetColorsArray();
        std::vector<OHOS::Ace::NG::Gradient> colors;
        for (const auto& item : themeColors) {
            OHOS::Ace::NG::Gradient gradient;
            OHOS::Ace::NG::GradientColor gradientColorStart;
            gradientColorStart.SetLinearColor(LinearColor(item.first));
            gradientColorStart.SetDimension(Dimension(0.0));
            gradient.AddColor(gradientColorStart);
            OHOS::Ace::NG::GradientColor gradientColorEnd;
            gradientColorEnd.SetLinearColor(LinearColor(item.second));
            gradientColorEnd.SetDimension(Dimension(1.0));
            gradient.AddColor(gradientColorEnd);
            colors.emplace_back(gradient);
        }
        paintProperty->UpdateValueColors(colors);
        result = true;
    }
    return result;
}

void DataPanelPattern::OnColorConfigurationUpdate()
{
    if (!SystemProperties::ConfigChangePerform()) {
        return;
    }
    auto host = GetHost();
    CHECK_NULL_VOID(host);

    auto dataPanelTheme = host->GetTheme<DataPanelTheme>(true);
    CHECK_NULL_VOID(dataPanelTheme);
    auto paintProperty = GetPaintProperty<DataPanelPaintProperty>();
    CHECK_NULL_VOID(paintProperty);
    if (!paintProperty->GetTrackBackgroundSetByUser().value_or(false)) {
        UpdateTrackBackground(dataPanelTheme->GetBackgroundColor(), false);
    }
    if (!paintProperty->GetStrokeWidthSetByUser().value_or(false)) {
        UpdateStrokeWidth(dataPanelTheme->GetThickness(), false);
    }
    if (!paintProperty->GetValueColorsSetByUser().value_or(false)) {
        auto themeColors = dataPanelTheme->GetColorsArray();
        std::vector<OHOS::Ace::NG::Gradient> colors;
        for (const auto& item : themeColors) {
            OHOS::Ace::NG::Gradient gradient;
            OHOS::Ace::NG::GradientColor gradientColorStart;
            gradientColorStart.SetLinearColor(LinearColor(item.first));
            gradientColorStart.SetDimension(Dimension(0.0));
            gradient.AddColor(gradientColorStart);
            OHOS::Ace::NG::GradientColor gradientColorEnd;
            gradientColorEnd.SetLinearColor(LinearColor(item.second));
            gradientColorEnd.SetDimension(Dimension(1.0));
            gradient.AddColor(gradientColorEnd);
            colors.emplace_back(gradient);
        }
        paintProperty->UpdateValueColors(colors);
        host->MarkDirtyNode(PROPERTY_UPDATE_RENDER);
    }
}

FocusPattern DataPanelPattern::GetFocusPattern() const
{
    return { FocusType::NODE, false, FocusStyleType::OUTER_BORDER };
}

namespace {
std::vector<Gradient> GetEffectiveValueColors(
    const RefPtr<DataPanelPaintProperty>& paintProperty, const RefPtr<DataPanelTheme>& theme)
{
    if (paintProperty->GetValueColors().has_value()) {
        return paintProperty->GetValueColors().value();
    }
    std::vector<Gradient> colors;
    for (const auto& item : theme->GetColorsArray()) {
        Gradient gradient;
        GradientColor start;
        start.SetLinearColor(LinearColor(item.first));
        start.SetDimension(Dimension(0.0));
        gradient.AddColor(start);
        GradientColor end;
        end.SetLinearColor(LinearColor(item.second));
        end.SetDimension(Dimension(1.0));
        gradient.AddColor(end);
        colors.push_back(gradient);
    }
    return colors;
}

DataPanelShadow GetTrackShadowDumpInfo(
    const RefPtr<DataPanelPaintProperty>& paintProperty, const RefPtr<DataPanelTheme>& theme)
{
    DataPanelShadow shadow;
    if (paintProperty->GetShadowOption().has_value()) {
        shadow = paintProperty->GetShadowOption().value();
    } else {
        shadow.radius = theme->GetTrackShadowRadius().ConvertToVp();
        shadow.offsetX = theme->GetTrackShadowOffsetX().ConvertToVp();
        shadow.offsetY = theme->GetTrackShadowOffsetY().ConvertToVp();
    }
    if (shadow.colors.empty()) {
        shadow.colors = GetEffectiveValueColors(paintProperty, theme);
    }
    return shadow;
}

std::string FormatGradientColors(const std::vector<Gradient>& colors)
{
    std::string str = "[";
    for (size_t i = 0; i < colors.size(); ++i) {
        if (i > 0) {
            str += ",";
        }
        str += "[";
        const auto& gradientColors = colors[i].GetColors();
        for (size_t j = 0; j < gradientColors.size(); ++j) {
            if (j > 0) {
                str += ",";
            }
            str += gradientColors[j].GetLinearColor().ToColor().ColorToString();
            str += "@" + std::to_string(gradientColors[j].GetDimension().Value());
        }
        str += "]";
    }
    return str + "]";
}

std::unique_ptr<JsonValue> BuildGradientColorsJson(const std::vector<Gradient>& colors)
{
    auto array = JsonUtil::CreateArray(true);
    for (size_t i = 0; i < colors.size(); ++i) {
        auto gradientArray = JsonUtil::CreateArray(true);
        const auto& gradientColors = colors[i].GetColors();
        for (size_t j = 0; j < gradientColors.size(); ++j) {
            auto colorJson = JsonUtil::Create(true);
            colorJson->Put("color", gradientColors[j].GetLinearColor().ToColor().ColorToString().c_str());
            colorJson->Put("offset", gradientColors[j].GetDimension().Value());
            gradientArray->Put(std::to_string(j).c_str(), colorJson);
        }
        array->Put(std::to_string(i).c_str(), gradientArray);
    }
    return array;
}
} // namespace

void DataPanelPattern::DumpInfo()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto paintProperty = host->GetPaintProperty<DataPanelPaintProperty>();
    CHECK_NULL_VOID(paintProperty);
    auto theme = host->GetTheme<DataPanelTheme>(true);
    CHECK_NULL_VOID(theme);
    auto type = paintProperty->GetDataPanelType().value_or(0);
    DumpLog::GetInstance().AddDesc(std::string("type: ")
        .append(type == 1 ? "DataPanelType.Line" : "DataPanelType.Circle"));
    std::string valuesStr = "[";
    if (paintProperty->GetValues().has_value()) {
        const auto& values = paintProperty->GetValues().value();
        for (size_t i = 0; i < values.size(); ++i) {
            valuesStr += (i > 0 ? "," : "") + std::to_string(values[i]);
        }
    }
    DumpLog::GetInstance().AddDesc(std::string("values: ").append(valuesStr).append("]"));
    DumpLog::GetInstance().AddDesc(
        std::string("max: ").append(std::to_string(paintProperty->GetMax().value_or(DEFAULT_MAX_VALUE))));
    DumpLog::GetInstance().AddDesc(std::string("closeEffect: ")
        .append(!paintProperty->GetEffect().value_or(true) ? "true" : "false"));
    DumpLog::GetInstance().AddDesc(std::string("strokeWidth: ")
        .append(paintProperty->GetStrokeWidth().value_or(theme->GetThickness()).ToString()));
    DumpLog::GetInstance().AddDesc(std::string("trackBackgroundColor: ")
        .append(paintProperty->GetTrackBackground().value_or(theme->GetBackgroundColor()).ColorToString()));
    DumpLog::GetInstance().AddDesc(std::string("valueColors: ")
        .append(FormatGradientColors(GetEffectiveValueColors(paintProperty, theme))));
    auto shadow = GetTrackShadowDumpInfo(paintProperty, theme);
    DumpLog::GetInstance().AddDesc(
        std::string("trackShadowVisible: ").append(shadow.isShadowVisible ? "true" : "false"));
    DumpLog::GetInstance().AddDesc(
        std::string("trackShadowRadius: ").append(std::to_string(shadow.radius)));
    DumpLog::GetInstance().AddDesc(
        std::string("trackShadowOffsetX: ").append(std::to_string(shadow.offsetX)));
    DumpLog::GetInstance().AddDesc(
        std::string("trackShadowOffsetY: ").append(std::to_string(shadow.offsetY)));
    DumpLog::GetInstance().AddDesc(
        std::string("trackShadowColors: ").append(FormatGradientColors(shadow.colors)));
    DumpLog::GetInstance().AddDesc(
        std::string("useContentModifier: ").append(UseContentModifier() ? "true" : "false"));
}

void DataPanelPattern::DumpInfo(std::unique_ptr<JsonValue>& json)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto paintProperty = host->GetPaintProperty<DataPanelPaintProperty>();
    CHECK_NULL_VOID(paintProperty);
    auto theme = host->GetTheme<DataPanelTheme>(true);
    CHECK_NULL_VOID(theme);
    auto type = paintProperty->GetDataPanelType().value_or(0);
    json->Put("type", type == 1 ? "DataPanelType.Line" : "DataPanelType.Circle");
    auto valuesArray = JsonUtil::CreateArray(true);
    if (paintProperty->GetValues().has_value()) {
        const auto& values = paintProperty->GetValues().value();
        for (size_t i = 0; i < values.size(); ++i) {
            valuesArray->Put(std::to_string(i).c_str(), values[i]);
        }
    }
    json->Put("values", valuesArray);
    json->Put("max", paintProperty->GetMax().value_or(DEFAULT_MAX_VALUE));
    json->Put("closeEffect", !paintProperty->GetEffect().value_or(true) ? "true" : "false");
    json->Put("strokeWidth", paintProperty->GetStrokeWidth().value_or(theme->GetThickness()).ToString().c_str());
    json->Put("trackBackgroundColor",
        paintProperty->GetTrackBackground().value_or(theme->GetBackgroundColor()).ColorToString().c_str());
    json->Put("valueColors",
        BuildGradientColorsJson(GetEffectiveValueColors(paintProperty, theme)));
    auto shadow = GetTrackShadowDumpInfo(paintProperty, theme);
    auto shadowJson = JsonUtil::Create(true);
    shadowJson->Put("visible", shadow.isShadowVisible ? "true" : "false");
    shadowJson->Put("radius", shadow.radius);
    shadowJson->Put("offsetX", shadow.offsetX);
    shadowJson->Put("offsetY", shadow.offsetY);
    shadowJson->Put("colors", BuildGradientColorsJson(shadow.colors));
    json->Put("trackShadow", shadowJson);
    json->Put("useContentModifier", UseContentModifier() ? "true" : "false");
}
} // namespace OHOS::Ace::NG
