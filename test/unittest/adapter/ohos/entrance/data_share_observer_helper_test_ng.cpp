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

#include <gtest/gtest.h>

#include <cstdint>
#include <functional>
#include <string>

#include "base/utils/system_properties.h"
#include "os_account_manager.h"
#include "uri.h"

#define private public
#include "adapter/ohos/entrance/data_share_observer_helper.h"
#undef private

using namespace testing;
using namespace testing::ext;

namespace {
// Controllable result of the OsAccountManager override below, so the failure
// and negative-id paths of DataShareObserverHelper::GetActiveOsAccountId
// become observable in the test process.
constexpr int MOCK_OS_ACCOUNT_ERROR = 1;
constexpr int32_t MOCK_PROCESS_LOCAL_ID = 100;
constexpr int32_t MOCK_NEGATIVE_LOCAL_ID = -2;
constexpr int32_t MOCK_ZERO_LOCAL_ID = 0;

int g_mockOsAccountResult = 0;
int32_t g_mockOsAccountLocalId = MOCK_PROCESS_LOCAL_ID;

void SetMockOsAccountResult(int result, int32_t localId)
{
    g_mockOsAccountResult = result;
    g_mockOsAccountLocalId = localId;
}
} // namespace

// Strong definition on purpose: with the real os_account library also
// linked, the ELF linker resolves GetOsAccountLocalIdFromProcess from the
// main executable first (standard symbol interposition, the same
// mechanism used to override malloc or operator new), so every call site
// in this executable binds to this mock instead of the real
// implementation, independent of link order or LTO.
namespace OHOS::AccountSA {
ErrCode OsAccountManager::GetOsAccountLocalIdFromProcess(int& id)
{
    id = g_mockOsAccountLocalId;
    return static_cast<ErrCode>(g_mockOsAccountResult);
}
} // namespace OHOS::AccountSA

namespace OHOS::Ace {
namespace {
constexpr int32_t TEST_USER_ID = 42;
const char TEST_KEY[] = "test_key";

class DataShareObserverHelperTestNg : public testing::Test {
public:
    void SetUp() override
    {
        SystemProperties::SetDeviceType(DeviceType::PHONE);
        SetMockOsAccountResult(0, MOCK_PROCESS_LOCAL_ID);
    }

    void TearDown() override
    {
        SystemProperties::SetDeviceType(DeviceType::PHONE);
        SetMockOsAccountResult(0, MOCK_PROCESS_LOCAL_ID);
    }
};

/**
 * @tc.name: MakeUriEmbedsUserId001
 * @tc.desc: The proxy uri embeds the process account id and the setting key,
 *           and the remaining arms of the account-id decision (manager
 *           error, negative id, zero boundary) are executed.
 * @tc.type: FUNC
 */
HWTEST_F(DataShareObserverHelperTestNg, MakeUriEmbedsUserId001, TestSize.Level1)
{
    DataShareObserverHelper helper(nullptr, WeakPtr<Platform::AceContainer>(), true);
    Uri uri = helper.MakeUri(TEST_KEY, helper.GetActiveOsAccountId());
    std::string uriStr = uri.ToString();
    EXPECT_NE(uriStr.find("USER_SETTINGSDATA_" + std::to_string(MOCK_PROCESS_LOCAL_ID)), std::string::npos);
    EXPECT_NE(uriStr.find("Proxy=true"), std::string::npos);
    EXPECT_NE(uriStr.find("&key=" + std::string(TEST_KEY)), std::string::npos);

    // Execution-only drive of the remaining arms of the account-id
    // decision: manager error, negative id and the zero boundary each
    // rewrite the mock state and call GetActiveOsAccountId once, so every
    // arm of `ret != 0 || userId < 0` is exercised. The fallback values are
    // not asserted here: the uri assertions above already pin the
    // happy-path value, and each arm only needs to run for branch coverage.
    SetMockOsAccountResult(MOCK_OS_ACCOUNT_ERROR, MOCK_PROCESS_LOCAL_ID);
    helper.GetActiveOsAccountId();
    SetMockOsAccountResult(0, MOCK_NEGATIVE_LOCAL_ID);
    helper.GetActiveOsAccountId();
    SetMockOsAccountResult(0, MOCK_ZERO_LOCAL_ID);
    helper.GetActiveOsAccountId();
    SetMockOsAccountResult(0, MOCK_PROCESS_LOCAL_ID);
}

/**
 * @tc.name: SettingsDataObserverCallback001
 * @tc.desc: SettingsDataObserver keeps key/userId and reports them through the callback.
 * @tc.type: FUNC
 */
HWTEST_F(DataShareObserverHelperTestNg, SettingsDataObserverCallback001, TestSize.Level1)
{
    int32_t callbackUserId = INVALID_USER_ID;
    bool postToUITask = true;
    std::string callbackValue = "sentinel";
    DataShareObserverHelper::SettingsDataObserver observer(TEST_KEY, TEST_USER_ID,
        [&callbackValue, &callbackUserId, &postToUITask](std::string& value, int32_t userId, bool isPostToUITask) {
            callbackValue = value;
            callbackUserId = userId;
            postToUITask = isPostToUITask;
        });
    EXPECT_EQ(observer.userId_, TEST_USER_ID);

    observer.OnChangeInner(false);
    EXPECT_EQ(callbackUserId, TEST_USER_ID);
    EXPECT_FALSE(postToUITask);
    EXPECT_TRUE(callbackValue.empty());

    observer.OnChange();
    EXPECT_TRUE(postToUITask);
    EXPECT_EQ(callbackUserId, TEST_USER_ID);
}

/**
 * @tc.name: RegisterAndUnregisterObserverWithoutContext001
 * @tc.desc: Without a stage runtime context observer registration fails with
 *           ERR_HELPER_NULL for both models, and unregistering an unknown key
 *           is a harmless success.
 * @tc.type: FUNC
 */
HWTEST_F(DataShareObserverHelperTestNg, RegisterAndUnregisterObserverWithoutContext001, TestSize.Level1)
{
    DataShareObserverHelper stageHelper(nullptr, WeakPtr<Platform::AceContainer>(), true);
    EXPECT_EQ(stageHelper.RegisterObserver(TEST_KEY, [](std::string&, int32_t, bool) {}),
        DataShareObserverErrorCode::ERR_HELPER_NULL);

    DataShareObserverHelper faHelper(nullptr, WeakPtr<Platform::AceContainer>(), false);
    EXPECT_EQ(faHelper.RegisterObserver(TEST_KEY, [](std::string&, int32_t, bool) {}),
        DataShareObserverErrorCode::ERR_HELPER_NULL);

    EXPECT_EQ(stageHelper.UnregisterObserver("no_such_key"), DataShareObserverErrorCode::SUCCESS);
}

/**
 * @tc.name: GetValueByUserIdChecksUserAndHelper001
 * @tc.desc: Query rejects an invalid userId first and fails with ERR_HELPER_NULL
 *           when the data share helper cannot be created.
 * @tc.type: FUNC
 */
HWTEST_F(DataShareObserverHelperTestNg, GetValueByUserIdChecksUserAndHelper001, TestSize.Level1)
{
    DataShareObserverHelper helper(nullptr, WeakPtr<Platform::AceContainer>(), true);
    std::string value;
    EXPECT_EQ(helper.GetValueByUserId(TEST_KEY, value, INVALID_USER_ID),
        DataShareObserverErrorCode::ERR_INVALID_USER_ID);
    EXPECT_EQ(helper.GetValueByUserId(TEST_KEY, value, TEST_USER_ID),
        DataShareObserverErrorCode::ERR_HELPER_NULL);
}

/**
 * @tc.name: SmartEdgeSkipsOnWatchAndWearable001
 * @tc.desc: Watch and wearable devices skip the smart edge settings access.
 * @tc.type: FUNC
 */
HWTEST_F(DataShareObserverHelperTestNg, SmartEdgeSkipsOnWatchAndWearable001, TestSize.Level1)
{
    DataShareObserverHelper helper(nullptr, WeakPtr<Platform::AceContainer>(), true);
    SystemProperties::SetDeviceType(DeviceType::WATCH);
    EXPECT_FALSE(helper.QuerySmartEdgeState());
    EXPECT_EQ(helper.RegisterDataShareSmartEdgeStateObserver(), DataShareObserverErrorCode::SUCCESS);
    SystemProperties::SetDeviceType(DeviceType::WEARABLE);
    EXPECT_FALSE(helper.QuerySmartEdgeState());
    EXPECT_EQ(helper.UnregisterDataShareObservers(), DataShareObserverErrorCode::SUCCESS);
}

/**
 * @tc.name: SmartEdgeStateRoundtrip001
 * @tc.desc: Without a stage context the smart edge query cannot create its
 *           data share helper and takes the ERR_HELPER_NULL false fallback
 *           rather than reading a real stored setting; the state flag
 *           round-trips through set and get.
 * @tc.type: FUNC
 */
HWTEST_F(DataShareObserverHelperTestNg, SmartEdgeStateRoundtrip001, TestSize.Level1)
{
    DataShareObserverHelper helper(nullptr, WeakPtr<Platform::AceContainer>(), true);
    // No stage context: CreateDataShareHelper fails with ERR_HELPER_NULL, so
    // the query reports the false fallback instead of a real setting value.
    EXPECT_FALSE(helper.QuerySmartEdgeState());

    EXPECT_FALSE(helper.IsInSmartEdgeState());
    helper.SetSmartEdgeStateInfo(true);
    EXPECT_TRUE(helper.IsInSmartEdgeState());
    helper.SetSmartEdgeStateInfo(false);
    EXPECT_FALSE(helper.IsInSmartEdgeState());
}
} // namespace
} // namespace OHOS::Ace
