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

#include "core/components_ng/base/arkui_node_handle_holder.h"

namespace OHOS::Ace::NG {
ArkUINodeHandleHolder::ArkUINodeHandleHolder(ArkUINodeHandle&& handle)
    : frameNode_(Referenced::Claim(reinterpret_cast<FrameNode*>(handle)))
{
    if (frameNode_) {
        frameNode_->DecRefCount();
        handle = nullptr;
    }
}

const RefPtr<FrameNode>& ArkUINodeHandleHolder::GetRefPtr() const
{
    return frameNode_;
}

ArkUINodeHandle ArkUINodeHandleHolder::GetHandle() const
{
    auto rawNode = Referenced::RawPtr(frameNode_);
    if (rawNode) {
        rawNode->IncRefCount();
    }
    return reinterpret_cast<ArkUINodeHandle>(rawNode);
}
} // namespace OHOS::Ace::NG
