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

#ifndef FOUNDATION_ACE_INTERFACES_NATIVE_NODE_NODE_LIFE_CYCLE_H
#define FOUNDATION_ACE_INTERFACES_NATIVE_NODE_NODE_LIFE_CYCLE_H

#include "interfaces/native/native_type.h"

#include "ui/base/lifecycle_observable.h"

// Lifetime token of a native node handle. Code that keeps a handle across an asynchronous boundary observes
// the token instead of dereferencing the handle later: the token is released right before the handle memory
// is freed, so an observer that is still attached always stands for a live handle.
struct ArkUINodeLifeCycle : public OHOS::Ace::LifeCycleObservable {
    ArkUI_NodeHandle node = nullptr;
};

namespace OHOS::Ace::NodeModel {
// Returns the token of the handle and creates it on first use. The token is owned by the node model.
ArkUINodeLifeCycle* GetNodeLifeCycle(ArkUI_NodeHandle node);
} // namespace OHOS::Ace::NodeModel

#endif // FOUNDATION_ACE_INTERFACES_NATIVE_NODE_NODE_LIFE_CYCLE_H
