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

#ifndef FOUNDATION_ACE_FRAMEWORKS_BASE_UTILS_REENTRANT_CALLBACK_H
#define FOUNDATION_ACE_FRAMEWORKS_BASE_UTILS_REENTRANT_CALLBACK_H

#include <cstddef>
#include <functional>
#include <memory>
#include <utility>

namespace OHOS::Ace {

template<class Signature>
class ReentrantCallback;

template<class Result, class... Args>
class ReentrantCallback<Result(Args...)> {
public:
    using Function = std::function<Result(Args...)>;

    ReentrantCallback() = default;
    ReentrantCallback(const ReentrantCallback&) = delete;
    ReentrantCallback& operator=(const ReentrantCallback&) = delete;

    ReentrantCallback& operator=(Function callback)
    {
        current_ = callback ? std::make_shared<const Function>(std::move(callback)) : nullptr;
        return *this;
    }

    explicit operator bool() const noexcept
    {
        return static_cast<bool>(current_);
    }

    friend bool operator==(const ReentrantCallback& callback, std::nullptr_t) noexcept
    {
        return !callback;
    }

    friend bool operator==(std::nullptr_t, const ReentrantCallback& callback) noexcept
    {
        return !callback;
    }

    friend bool operator!=(const ReentrantCallback& callback, std::nullptr_t) noexcept
    {
        return static_cast<bool>(callback);
    }

    friend bool operator!=(std::nullptr_t, const ReentrantCallback& callback) noexcept
    {
        return static_cast<bool>(callback);
    }

    Result operator()(Args... args) const
    {
        auto current = current_;
        if (!current) {
            return Function {}(std::forward<Args>(args)...);
        }
        return (*current)(std::forward<Args>(args)...);
    }

private:
    std::shared_ptr<const Function> current_;
};

template<class Result, class... Args>
class ReentrantCallback<std::function<Result(Args...)>> : public ReentrantCallback<Result(Args...)> {
public:
    using ReentrantCallback<Result(Args...)>::operator=;
};

} // namespace OHOS::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_BASE_UTILS_REENTRANT_CALLBACK_H
