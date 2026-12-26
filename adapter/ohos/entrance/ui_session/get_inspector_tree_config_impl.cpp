/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "adapter/ohos/entrance/ui_session/get_inspector_tree_config_impl.h"

namespace OHOS::Ace {
GetInspectorTreeConfigImpl::GetInspectorTreeConfigImpl(bool interactionInfo, bool accessibilityInfo, bool cacheNodes,
    bool withWeb, bool withUIExtension, bool rectCulling, float minOpacity,
    bool withResponseRegion, bool withCustomContent, uint32_t inputCheckInterval)
{
    config_.interactionInfo = interactionInfo;
    config_.accessibilityInfo = accessibilityInfo;
    config_.cacheNodes = cacheNodes;
    config_.withWeb = withWeb;
    config_.withUIExtension = withUIExtension;
    config_.rectCulling = rectCulling;
    config_.minOpacity = minOpacity;
    config_.withResponseRegion = withResponseRegion;
    config_.withCustomContent = withCustomContent;
    config_.inputCheckInterval = inputCheckInterval;
}
GetInspectorTreeConfigImpl::GetInspectorTreeConfigImpl(const ParamConfig& config)
{
    config_.interactionInfo = config.interactionInfo;
    config_.accessibilityInfo = config.accessibilityInfo;
    config_.cacheNodes = config.cacheNodes;
    config_.withWeb = config.withWeb;
    config_.withUIExtension = config.withUIExtension;
    config_.rectCulling = config.rectCulling;
    config_.minOpacity = config.minOpacity;
    config_.withResponseRegion = config.withResponseRegion;
    config_.withCustomContent = config.withCustomContent;
    config_.inputCheckInterval = config.inputCheckInterval;
    config_.navigationScope = config.navigationScope;
}
bool GetInspectorTreeConfigImpl::Marshalling(Parcel& parcel) const
{
    if (!parcel.WriteBool(config_.interactionInfo)) {
        return false;
    }
    if (!parcel.WriteBool(config_.accessibilityInfo)) {
        return false;
    }
    if (!parcel.WriteBool(config_.cacheNodes)) {
        return false;
    }
    if (!parcel.WriteBool(config_.withWeb)) {
        return false;
    }
    if (!parcel.WriteBool(config_.withUIExtension)) {
        return false;
    }
    if (!parcel.WriteBool(config_.rectCulling)) {
        return false;
    }
    if (!parcel.WriteFloat(config_.minOpacity)) {
        return false;
    }
    if (!parcel.WriteBool(config_.withResponseRegion) || !parcel.WriteBool(config_.withCustomContent)) {
        return false;
    }
    if (!parcel.WriteUint32(config_.inputCheckInterval)) {
        return false;
    }
    return parcel.WriteUint32(config_.navigationScope);
}
GetInspectorTreeConfigImpl* GetInspectorTreeConfigImpl::Unmarshalling(Parcel& parcel)
{
    bool interactionInfo = false;
    bool accessibilityInfo = false;
    bool cacheNodes = false;
    bool withWeb = false;
    bool withUIExtension = false;
    bool rectCulling = false;
    float minOpacity = 0.0f;
    bool withResponseRegion = false;
    bool withCustomContent = false;
    if (!parcel.ReadBool(interactionInfo)) {
        return nullptr;
    }
    if (!parcel.ReadBool(accessibilityInfo)) {
        return nullptr;
    }
    if (!parcel.ReadBool(cacheNodes)) {
        return nullptr;
    }
    if (!parcel.ReadBool(withWeb)) {
        return nullptr;
    }
    if (!parcel.ReadBool(withUIExtension)) {
        return nullptr;
    }
    if (!parcel.ReadBool(rectCulling)) {
        return nullptr;
    }
    if (!parcel.ReadFloat(minOpacity)) {
        return nullptr;
    }
    if (!parcel.ReadBool(withResponseRegion) || !parcel.ReadBool(withCustomContent)) {
        return nullptr;
    }
    uint32_t inputCheckInterval = UINT32_MAX;
    uint32_t navigationScope = INSPECTOR_TREE_SCOPE_DEFAULT;
    if (parcel.GetReadableBytes() > 0) {
        if (parcel.GetReadableBytes() < sizeof(uint32_t) || !parcel.ReadUint32(inputCheckInterval)) {
            return nullptr;
        }
    }
    if (parcel.GetReadableBytes() > 0) {
        if (parcel.GetReadableBytes() < sizeof(uint32_t) || !parcel.ReadUint32(navigationScope)) {
            return nullptr;
        }
    }
    auto* configImpl = new GetInspectorTreeConfigImpl(interactionInfo, accessibilityInfo, cacheNodes, withWeb,
        withUIExtension, rectCulling, minOpacity, withResponseRegion, withCustomContent, inputCheckInterval);
    configImpl->config_.navigationScope = navigationScope;
    return configImpl;
}
ParamConfig GetInspectorTreeConfigImpl::GetConfig() const
{
    return config_;
}
} // namespace OHOS::Ace
