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

namespace OHOS::Ace {
namespace {
constexpr int32_t TEST_USER_ID = 42;
const char TEST_KEY[] = "test_key";

class DataShareObserverHelperTestNg : public testing::Test {
public:
    void SetUp() override
    {
        SystemProperties::SetDeviceType(DeviceType::PHONE);
    }

    void TearDown() override
    {
        SystemProperties::SetDeviceType(DeviceType::PHONE);
    }
};

/**
 * @tc.name: GetActiveOsAccountIdUsesProcessAccount001
 * @tc.desc: The userId used to build the DataShare uri must come from
 *           OsAccountManager::GetOsAccountLocalIdFromProcess (process owner)
 *           instead of the activated (front) account list.
 * @tc.type: FUNC
 */
HWTEST_F(DataShareObserverHelperTestNg, GetActiveOsAccountIdUsesProcessAccount001, TestSize.Level1)
{
    int32_t processUserId = INVALID_USER_ID;
    ASSERT_EQ(AccountSA::OsAccountManager::GetOsAccountLocalIdFromProcess(processUserId), 0);
    ASSERT_GE(processUserId, 0);

    DataShareObserverHelper helper(nullptr, WeakPtr<Platform::AceContainer>(), true);
    EXPECT_EQ(helper.GetActiveOsAccountId(), processUserId);
    EXPECT_GE(helper.GetActiveOsAccountId(), 0);
}

/**
 * @tc.name: GetActiveOsAccountIdStable001
 * @tc.desc: Repeated calls return the same process account id.
 * @tc.type: FUNC
 */
HWTEST_F(DataShareObserverHelperTestNg, GetActiveOsAccountIdStable001, TestSize.Level1)
{
    DataShareObserverHelper helper(nullptr, WeakPtr<Platform::AceContainer>(), true);
    EXPECT_EQ(helper.GetActiveOsAccountId(), helper.GetActiveOsAccountId());
}

/**
 * @tc.name: MakeUriEmbedsUserId001
 * @tc.desc: The proxy uri embeds the given process account id and the setting key.
 * @tc.type: FUNC
 */
HWTEST_F(DataShareObserverHelperTestNg, MakeUriEmbedsUserId001, TestSize.Level1)
{
    DataShareObserverHelper helper(nullptr, WeakPtr<Platform::AceContainer>(), true);
    auto userId = helper.GetActiveOsAccountId();
    ASSERT_GE(userId, 0);
    Uri uri = helper.MakeUri(TEST_KEY, userId);
    std::string uriStr = uri.ToString();
    EXPECT_NE(uriStr.find("USER_SETTINGSDATA_" + std::to_string(userId)), std::string::npos);
    EXPECT_NE(uriStr.find("Proxy=true"), std::string::npos);
    EXPECT_NE(uriStr.find("&key=" + std::string(TEST_KEY)), std::string::npos);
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
 * @tc.name: RegisterObserverFailsWithoutContext001
 * @tc.desc: Without a stage runtime context the helper cannot be created and the
 *           observer registration reports ERR_HELPER_NULL.
 * @tc.type: FUNC
 */
HWTEST_F(DataShareObserverHelperTestNg, RegisterObserverFailsWithoutContext001, TestSize.Level1)
{
    DataShareObserverHelper stageHelper(nullptr, WeakPtr<Platform::AceContainer>(), true);
    EXPECT_EQ(stageHelper.RegisterObserver(TEST_KEY, [](std::string&, int32_t, bool) {}),
        DataShareObserverErrorCode::ERR_HELPER_NULL);

    DataShareObserverHelper faHelper(nullptr, WeakPtr<Platform::AceContainer>(), false);
    EXPECT_EQ(faHelper.RegisterObserver(TEST_KEY, [](std::string&, int32_t, bool) {}),
        DataShareObserverErrorCode::ERR_HELPER_NULL);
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
 * @tc.name: UnregisterObserverUnknownKey001
 * @tc.desc: Unregistering an unknown key is a success with no side effect.
 * @tc.type: FUNC
 */
HWTEST_F(DataShareObserverHelperTestNg, UnregisterObserverUnknownKey001, TestSize.Level1)
{
    DataShareObserverHelper helper(nullptr, WeakPtr<Platform::AceContainer>(), true);
    EXPECT_EQ(helper.UnregisterObserver("no_such_key"), DataShareObserverErrorCode::SUCCESS);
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
 * @tc.name: SmartEdgeStateInfoRoundtrip001
 * @tc.desc: Smart edge state info can be set and queried back.
 * @tc.type: FUNC
 */
HWTEST_F(DataShareObserverHelperTestNg, SmartEdgeStateInfoRoundtrip001, TestSize.Level1)
{
    DataShareObserverHelper helper(nullptr, WeakPtr<Platform::AceContainer>(), true);
    EXPECT_FALSE(helper.IsInSmartEdgeState());
    helper.SetSmartEdgeStateInfo(true);
    EXPECT_TRUE(helper.IsInSmartEdgeState());
    helper.SetSmartEdgeStateInfo(false);
    EXPECT_FALSE(helper.IsInSmartEdgeState());
}
} // namespace
} // namespace OHOS::Ace
