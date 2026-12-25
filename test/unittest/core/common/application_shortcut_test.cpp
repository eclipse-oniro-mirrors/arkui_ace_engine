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

#include "gtest/gtest.h"

#include "core/common/application_shortcut.h"
#include "core/event/key_event.h"
#include "core/event/key_code.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace {
class ApplicationShortcutManagerTest : public testing::Test {};

/**
 * @tc.name: IsValidShortcutValue_RejectsEmpty
 * @tc.desc: Empty values are not valid shortcut keys.
 * @tc.type: FUNC
 */
HWTEST_F(ApplicationShortcutManagerTest, IsValidShortcutValue_RejectsEmpty, TestSize.Level1)
{
    EXPECT_FALSE(ApplicationShortcutManager::IsValidShortcutValue(""));
}

/**
 * @tc.name: IsValidShortcutValue_AcceptsSingleChar
 * @tc.desc: A single ASCII character is a valid shortcut key.
 * @tc.type: FUNC
 */
HWTEST_F(ApplicationShortcutManagerTest, IsValidShortcutValue_AcceptsSingleChar, TestSize.Level1)
{
    EXPECT_TRUE(ApplicationShortcutManager::IsValidShortcutValue("a"));
    EXPECT_TRUE(ApplicationShortcutManager::IsValidShortcutValue("A"));
    EXPECT_TRUE(ApplicationShortcutManager::IsValidShortcutValue("1"));
}

/**
 * @tc.name: IsValidShortcutValue_RejectsMultiChar
 * @tc.desc: Multi-character values are only valid when they are function key names.
 * @tc.type: FUNC
 */
HWTEST_F(ApplicationShortcutManagerTest, IsValidShortcutValue_RejectsMultiChar, TestSize.Level1)
{
    EXPECT_FALSE(ApplicationShortcutManager::IsValidShortcutValue("ab"));
    EXPECT_FALSE(ApplicationShortcutManager::IsValidShortcutValue("F99"));
}

/**
 * @tc.name: IsValidShortcutValue_AcceptsFunctionKeyNames
 * @tc.desc: Function key names such as F1 and ESC are valid shortcut keys.
 * @tc.type: FUNC
 */
HWTEST_F(ApplicationShortcutManagerTest, IsValidShortcutValue_AcceptsFunctionKeyNames, TestSize.Level1)
{
    EXPECT_TRUE(ApplicationShortcutManager::IsValidShortcutValue("F1"));
    EXPECT_TRUE(ApplicationShortcutManager::IsValidShortcutValue("ESC"));
    EXPECT_TRUE(ApplicationShortcutManager::IsValidShortcutValue("ENTER"));
}

/**
 * @tc.name: Register_RejectsInvalidValue
 * @tc.desc: Invalid values are rejected and return 0.
 * @tc.type: FUNC
 */
HWTEST_F(ApplicationShortcutManagerTest, Register_RejectsInvalidValue, TestSize.Level1)
{
    auto& manager = ApplicationShortcutManager::GetInstance();
    EXPECT_EQ(manager.RegisterApplicationShortcut("", 0, nullptr), 0);
    EXPECT_EQ(manager.RegisterApplicationShortcut("ab", static_cast<uint8_t>(ModifierKeyName::ModifierKeyCtrl),
                  nullptr), 0);
}

/**
 * @tc.name: Register_RejectsSingleCharWithoutModifier
 * @tc.desc: A single character requires at least one modifier key.
 * @tc.type: FUNC
 */
HWTEST_F(ApplicationShortcutManagerTest, Register_RejectsSingleCharWithoutModifier, TestSize.Level1)
{
    auto& manager = ApplicationShortcutManager::GetInstance();
    EXPECT_EQ(manager.RegisterApplicationShortcut("a", 0, nullptr), 0);
}

/**
 * @tc.name: Register_ReturnsPositiveId
 * @tc.desc: Valid registrations return distinct non-zero identifiers.
 * @tc.type: FUNC
 */
HWTEST_F(ApplicationShortcutManagerTest, Register_ReturnsPositiveId, TestSize.Level1)
{
    auto& manager = ApplicationShortcutManager::GetInstance();
    auto first = manager.RegisterApplicationShortcut(
        "X", static_cast<uint8_t>(ModifierKeyName::ModifierKeyCtrl), nullptr);
    auto second = manager.RegisterApplicationShortcut(
        "Y", static_cast<uint8_t>(ModifierKeyName::ModifierKeyShift), nullptr);
    EXPECT_NE(first, 0);
    EXPECT_NE(second, 0);
    EXPECT_NE(first, second);
    manager.UnregisterApplicationShortcut(first);
    manager.UnregisterApplicationShortcut(second);
}

/**
 * @tc.name: Trigger_DispatchesMatchingFunctionKey
 * @tc.desc: A function-key shortcut fires its callback when the matching key is pressed.
 * @tc.type: FUNC
 */
HWTEST_F(ApplicationShortcutManagerTest, Trigger_DispatchesMatchingFunctionKey, TestSize.Level1)
{
    auto& manager = ApplicationShortcutManager::GetInstance();
    int32_t triggeredInstanceId = -1;
    uint32_t triggerCount = 0;
    auto id = manager.RegisterApplicationShortcut("F1", 0, [&](int32_t instanceId) {
        triggeredInstanceId = instanceId;
        ++triggerCount;
    });
    ASSERT_NE(id, 0);

    KeyEvent event;
    event.code = KeyCode::KEY_F1;
    event.pressedCodes = { KeyCode::KEY_F1 };
    EXPECT_TRUE(manager.TryTriggerApplicationShortcut(event, 42));
    EXPECT_EQ(triggerCount, 1u);
    EXPECT_EQ(triggeredInstanceId, 42);

    manager.UnregisterApplicationShortcut(id);
}

/**
 * @tc.name: Trigger_DispatchesMatchingCharWithModifier
 * @tc.desc: A character shortcut fires only with the matching modifier combination.
 * @tc.type: FUNC
 */
HWTEST_F(ApplicationShortcutManagerTest, Trigger_DispatchesMatchingCharWithModifier, TestSize.Level1)
{
    auto& manager = ApplicationShortcutManager::GetInstance();
    uint32_t triggerCount = 0;
    auto id = manager.RegisterApplicationShortcut("A", static_cast<uint8_t>(ModifierKeyName::ModifierKeyCtrl),
        [&](int32_t) { ++triggerCount; });
    ASSERT_NE(id, 0);

    KeyEvent event;
    event.code = KeyCode::KEY_A;
    event.pressedCodes = { KeyCode::KEY_CTRL_LEFT, KeyCode::KEY_A };
    EXPECT_TRUE(manager.TryTriggerApplicationShortcut(event, 0));
    EXPECT_EQ(triggerCount, 1u);

    manager.UnregisterApplicationShortcut(id);
}

/**
 * @tc.name: Trigger_SkipsMismatchedModifier
 * @tc.desc: A shortcut does not fire when the modifier combination does not match.
 * @tc.type: FUNC
 */
HWTEST_F(ApplicationShortcutManagerTest, Trigger_SkipsMismatchedModifier, TestSize.Level1)
{
    auto& manager = ApplicationShortcutManager::GetInstance();
    uint32_t triggerCount = 0;
    auto id = manager.RegisterApplicationShortcut("A", static_cast<uint8_t>(ModifierKeyName::ModifierKeyCtrl),
        [&](int32_t) { ++triggerCount; });
    ASSERT_NE(id, 0);

    KeyEvent event;
    event.code = KeyCode::KEY_A;
    event.pressedCodes = { KeyCode::KEY_SHIFT_LEFT, KeyCode::KEY_A };
    EXPECT_FALSE(manager.TryTriggerApplicationShortcut(event, 0));
    EXPECT_EQ(triggerCount, 0u);

    manager.UnregisterApplicationShortcut(id);
}

/**
 * @tc.name: Unregister_RemovesCallback
 * @tc.desc: After unregistering, the shortcut no longer fires.
 * @tc.type: FUNC
 */
HWTEST_F(ApplicationShortcutManagerTest, Unregister_RemovesCallback, TestSize.Level1)
{
    auto& manager = ApplicationShortcutManager::GetInstance();
    uint32_t triggerCount = 0;
    auto id = manager.RegisterApplicationShortcut(
        "Z", static_cast<uint8_t>(ModifierKeyName::ModifierKeyAlt), [&](int32_t) { ++triggerCount; });
    ASSERT_NE(id, 0);

    manager.UnregisterApplicationShortcut(id);

    KeyEvent event;
    event.code = KeyCode::KEY_Z;
    event.pressedCodes = { KeyCode::KEY_ALT_LEFT, KeyCode::KEY_Z };
    EXPECT_FALSE(manager.TryTriggerApplicationShortcut(event, 0));
    EXPECT_EQ(triggerCount, 0u);
}

/**
 * @tc.name: CleanupRemovesRegistration
 * @tc.desc: The lifecycle cleanup entry removes a batch of registrations at once so that
 *           none of their callbacks fire afterwards (the engine teardown path).
 * @tc.type: FUNC
 */
HWTEST_F(ApplicationShortcutManagerTest, CleanupRemovesRegistration, TestSize.Level1)
{
    auto& manager = ApplicationShortcutManager::GetInstance();
    uint32_t triggerCount = 0;
    auto first = manager.RegisterApplicationShortcut("C", static_cast<uint8_t>(ModifierKeyName::ModifierKeyCtrl),
        [&](int32_t) { ++triggerCount; });
    auto second = manager.RegisterApplicationShortcut("D", static_cast<uint8_t>(ModifierKeyName::ModifierKeyAlt),
        [&](int32_t) { ++triggerCount; });
    ASSERT_NE(first, 0);
    ASSERT_NE(second, 0);

    manager.RemoveApplicationShortcutsForCleanup({ first, second });

    KeyEvent ctrlC;
    ctrlC.code = KeyCode::KEY_C;
    ctrlC.pressedCodes = { KeyCode::KEY_CTRL_LEFT, KeyCode::KEY_C };
    EXPECT_FALSE(manager.TryTriggerApplicationShortcut(ctrlC, 0));

    KeyEvent altD;
    altD.code = KeyCode::KEY_D;
    altD.pressedCodes = { KeyCode::KEY_ALT_LEFT, KeyCode::KEY_D };
    EXPECT_FALSE(manager.TryTriggerApplicationShortcut(altD, 0));
    EXPECT_EQ(triggerCount, 0u);
}
} // namespace OHOS::Ace