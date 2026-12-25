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

#include "core/pipeline/pipeline_base.h"

namespace OHOS::Ace {
// Minimal link-closure providers for the pipeline-base statics referenced by
// shared mock code (e.g. mock_container.cpp version checks). Tests never
// exercise these paths: a null result keeps callers on their fallback branch,
// so no pipeline state is needed.
RefPtr<PipelineBase> PipelineBase::GetCurrentContext()
{
    return nullptr;
}

RefPtr<PipelineBase> PipelineBase::GetCurrentContextSafelyWithCheck()
{
    return nullptr;
}
} // namespace OHOS::Ace
