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
#include "core/interfaces/native/node/divider_modifier.h"
#include "base/geometry/dimension.h"
#include "core/components_ng/pattern/divider/divider_model_ng.h"
namespace OHOS::Ace::NG {
namespace {
void SetDividerStrokeWidthImpl(ArkUINodeHandle node, ArkUI_Float32 value, ArkUI_Int32 unit)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    DividerModelNG::StrokeWidth(frameNode, CalcDimension(value, static_cast<DimensionUnit>(unit)));
}

void SetDividerColorImpl(ArkUINodeHandle node, ArkUI_Uint32 color, void* colorRawPtr)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    Color result = colorRawPtr != nullptr ? *static_cast<const Color*>(colorRawPtr) : Color(color);
    DividerModelNG::SetDividerColor(frameNode, result, true);
}

void SetDividerVerticalImpl(ArkUINodeHandle node, ArkUI_Bool value)
{
    auto* frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    DividerModelNG::SetVertical(frameNode, value);
}
} // namespace

ArkUINodeHandle CreateDivider(ArkUI_Int32 nodeId)
{
    auto frameNode = DividerModelNG::CreateFrameNode(nodeId);
    frameNode->IncRefCount();
    return reinterpret_cast<ArkUINodeHandle>(AceType::RawPtr(frameNode));
}
namespace NodeModifier {
const ArkUIDividerModifier* GetDividerModifier()
{
    static const ArkUIDividerModifier modifier = {
        .setDividerStrokeWidth = SetDividerStrokeWidthImpl,
        .setDividerColor = SetDividerColorImpl,
        .setDividerVertical = SetDividerVerticalImpl,
        .createFrameNode = CreateDivider,
    };
    return &modifier;
}
} // namespace NodeModifier
} // namespace OHOS::Ace::NG
