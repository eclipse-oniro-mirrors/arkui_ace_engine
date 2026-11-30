/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_INTERFACE_UI_CONTENT_ERRORS_H
#define FOUNDATION_ACE_INTERFACE_UI_CONTENT_ERRORS_H

#include <cstdint>

#ifdef NO_ERROR
#undef NO_ERROR
#endif

namespace OHOS::Ace {
enum ErrorCode { NO_ERROR = 0, NOT_CONNECTED, FAILED, REPLY_ERROR, PARAM_INVALID, LAST_UNFINISH };

// Security auth request carried by one AI SendCommand.
// needSecurityAuth: caller-declared auth flag; when true and the target node declares
//   AgentControlMode::DENY, the command is authenticated before execution and a
//   successful auth refuses the injection. Default false keeps the legacy behavior.
// agentTokenId: access token id identifying the originating controller relayed by the
//   UISession caller; used to route the security-fence notification for refused
//   commands. UINT64_MAX means unset.
// callingUid: trusted uid of the originating controller's app process, captured from
//   the binder thread by the stub; used to route the security-fence notification for
//   refused commands. -1 means unset.
struct SecurityAuthInfo {
    bool needSecurityAuth = false;
    uint64_t agentTokenId = UINT64_MAX;
    int32_t callingUid = -1;
};
} // namespace OHOS::Ace
#endif // FOUNDATION_ACE_INTERFACE_UI_CONTENT_ERRORS_H
