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

#include "gtest/gtest.h"

#include "core/components_ng/token_theme/token_theme_storage.h"
#include "core/components/theme/theme_constants.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "ui/view/theme/token_theme.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace {
class TokenThemeTest : public testing::Test {
public:
    static void SetUpTestSuite() {}
    static void TearDownTestSuite() {}
    void SetUp() override
    {
        auto storage = NG::TokenThemeStorage::GetInstance();
        storage->CacheClear();
        storage->RemoveThemeScope(THEME_SCOPE_ID_1, false);
        storage->RemoveThemeScope(THEME_SCOPE_ID_2, false);
        storage->RemoveThemeScope(MISSING_THEME_SCOPE_ID, false);
    }

    void TearDown() override
    {
        auto storage = NG::TokenThemeStorage::GetInstance();
        storage->CacheClear();
        storage->RemoveThemeScope(THEME_SCOPE_ID_1, false);
        storage->RemoveThemeScope(THEME_SCOPE_ID_2, false);
        storage->RemoveThemeScope(MISSING_THEME_SCOPE_ID, false);
    }

protected:
    static constexpr int32_t THEME_ID_1 = 1001;
    static constexpr int32_t THEME_ID_2 = 1002;
    static constexpr int32_t MISSING_THEME_ID = 1999;
    static constexpr int32_t THEME_SCOPE_ID_1 = 2001;
    static constexpr int32_t THEME_SCOPE_ID_2 = 2002;
    static constexpr int32_t MISSING_THEME_SCOPE_ID = 2999;
};

/**
 * @tc.name: ResourceParserTestTest001
 * @tc.desc: Test GetDimension when option is empty
 * @tc.type: Func
 */
HWTEST_F(TokenThemeTest, TokenThemeTest001, TestSize.Level1)
{
    auto tokenTheme = AceType::MakeRefPtr<TokenTheme>(1);
    EXPECT_EQ(tokenTheme->GetId(), 1);
    tokenTheme->SetColorMode(ColorMode::LIGHT);
    EXPECT_EQ(tokenTheme->GetColorMode(), ColorMode::LIGHT);
}

/**
 * @tc.name: TokenThemeStorageGetThemeMiss001
 * @tc.desc: Verify querying a missing theme scope does not create side effects.
 * @tc.type: Func
 */
HWTEST_F(TokenThemeTest, TokenThemeStorageGetThemeMiss001, TestSize.Level1)
{
    auto storage = NG::TokenThemeStorage::GetInstance();

    const auto& missedTheme = storage->GetTheme(MISSING_THEME_SCOPE_ID);
    EXPECT_FALSE(missedTheme);

    auto tokenTheme = AceType::MakeRefPtr<TokenTheme>(THEME_ID_1);
    storage->CacheSet(tokenTheme);
    storage->StoreThemeScope(THEME_SCOPE_ID_1, THEME_ID_1);

    const auto& hitTheme = storage->GetTheme(THEME_SCOPE_ID_1);
    EXPECT_EQ(hitTheme, tokenTheme);
}

/**
 * @tc.name: TokenThemeStorageRemoveThemeScopeMiss001
 * @tc.desc: Verify removing a missing theme scope does not remove cached themes.
 * @tc.type: Func
 */
HWTEST_F(TokenThemeTest, TokenThemeStorageRemoveThemeScopeMiss001, TestSize.Level1)
{
    auto storage = NG::TokenThemeStorage::GetInstance();

    auto tokenTheme = AceType::MakeRefPtr<TokenTheme>(THEME_ID_1);
    storage->CacheSet(tokenTheme);
    storage->RemoveThemeScope(MISSING_THEME_SCOPE_ID, true);

    const auto& cachedTheme = storage->CacheGet(THEME_ID_1);
    EXPECT_EQ(cachedTheme, tokenTheme);
}

/**
 * @tc.name: TokenThemeStorageCacheGetMiss001
 * @tc.desc: Verify querying a missing theme id returns empty without affecting later cache access.
 * @tc.type: Func
 */
HWTEST_F(TokenThemeTest, TokenThemeStorageCacheGetMiss001, TestSize.Level1)
{
    auto storage = NG::TokenThemeStorage::GetInstance();

    const auto& missedTheme = storage->CacheGet(MISSING_THEME_ID);
    EXPECT_FALSE(missedTheme);

    auto tokenTheme = AceType::MakeRefPtr<TokenTheme>(THEME_ID_1);
    storage->CacheSet(tokenTheme);

    const auto& cachedTheme = storage->CacheGet(THEME_ID_1);
    EXPECT_EQ(cachedTheme, tokenTheme);
}

/**
 * @tc.name: TokenThemeStorageRemoveThemeScopeHit001
 * @tc.desc: Verify removing an existing theme scope still removes the mapped token cache entry.
 * @tc.type: Func
 */
HWTEST_F(TokenThemeTest, TokenThemeStorageRemoveThemeScopeHit001, TestSize.Level1)
{
    auto storage = NG::TokenThemeStorage::GetInstance();

    auto removedTheme = AceType::MakeRefPtr<TokenTheme>(THEME_ID_1);
    auto reservedTheme = AceType::MakeRefPtr<TokenTheme>(THEME_ID_2);
    storage->CacheSet(removedTheme);
    storage->CacheSet(reservedTheme);
    storage->StoreThemeScope(THEME_SCOPE_ID_1, THEME_ID_1);

    storage->RemoveThemeScope(THEME_SCOPE_ID_1, true);

    EXPECT_FALSE(storage->GetTheme(THEME_SCOPE_ID_1));
    EXPECT_FALSE(storage->CacheGet(THEME_ID_1));
    EXPECT_EQ(storage->CacheGet(THEME_ID_2), reservedTheme);
}

// Fixture exercising instance-level and default-theme paths of TokenThemeStorage.
// These paths go through CreateSystemTokenTheme, which needs a Container holding a
// PipelineContext with a ThemeManager returning a real ThemeConstants. The mock chain
// below makes CreateSystemTokenTheme produce a non-null system token theme, so the
// observable behavior of the instance default theme map can be asserted reliably.
class TokenThemeStorageInstanceTest : public testing::Test {
public:
    void SetUp() override
    {
        NG::MockPipelineContext::SetUp();
        pipeline_ = NG::MockPipelineContext::GetCurrent();
        MockContainer::SetUp();
        MockContainer::Current()->pipelineContext_ = PipelineBase::GetCurrentContext();
        MockContainer::SetMockColorMode(ColorMode::LIGHT);

        themeManager_ = AceType::MakeRefPtr<MockThemeManager>();
        themeConstants_ = AceType::MakeRefPtr<ThemeConstants>(nullptr);
        ON_CALL(*themeManager_, GetThemeConstants()).WillByDefault(Return(themeConstants_));
        NG::MockPipelineContext::GetCurrent()->SetThemeManager(themeManager_);

        auto storage = NG::TokenThemeStorage::GetInstance();
        storage->CacheClear();
        storage->ClearAllInstanceBrandColors();
        storage->SetDefaultTheme(nullptr, ColorMode::LIGHT);
        storage->SetDefaultTheme(nullptr, ColorMode::DARK);
    }

    void TearDown() override
    {
        auto storage = NG::TokenThemeStorage::GetInstance();
        storage->CacheClear();
        storage->ClearAllInstanceBrandColors();
        storage->SetDefaultTheme(nullptr, ColorMode::LIGHT);
        storage->SetDefaultTheme(nullptr, ColorMode::DARK);

        themeConstants_ = nullptr;
        themeManager_ = nullptr;
        // Detach the pipeline from the container and tear down the pipeline, but do NOT call
        // MockContainer::TearDown(): MockContainer is a binary-wide persistent singleton that
        // other suites (e.g. UIContextImplTest) rely on staying constructed. Matching the
        // convention used by every other ace_kit fixture.
        MockContainer::Current()->pipelineContext_ = nullptr;
        NG::MockPipelineContext::GetCurrent()->SetThemeManager(nullptr);
        NG::MockPipelineContext::TearDown();
    }

protected:
    static constexpr int32_t INSTANCE_ID_ZERO = 0;
    static constexpr int32_t INSTANCE_ID_FIRST = 100;
    static constexpr int32_t CUSTOM_DEFAULT_THEME_ID = 5001;

    RefPtr<NG::MockPipelineContext> pipeline_;
    RefPtr<MockThemeManager> themeManager_;
    RefPtr<ThemeConstants> themeConstants_;

    // Build a TokenTheme with Colors/DarkColors initialized, so paths such as
    // UpdateDefaultThemeBySystemTheme can call Colors()->SetColor() without dereferencing null.
    static RefPtr<TokenTheme> MakeTestTheme(int32_t id)
    {
        auto theme = AceType::MakeRefPtr<TokenTheme>(id);
        theme->SetColors(AceType::MakeRefPtr<TokenColors>());
        theme->SetDarkColors(AceType::MakeRefPtr<TokenColors>());
        return theme;
    }
};

/**
 * @tc.name: TokenThemeStorageInstance_GetDefaultThemeWithInstance_ZeroIdBypassStaleEntry
 * @tc.desc: When instanceId is 0, GetDefaultThemeWithInstance returns the real default theme
 *           instead of a stale entry seeded in the instance default theme map.
 * @tc.type: FUNC
 */
HWTEST_F(TokenThemeStorageInstanceTest, GetDefaultThemeWithInstance_ZeroIdBypassStaleEntry, TestSize.Level1)
{
    auto storage = NG::TokenThemeStorage::GetInstance();
    auto customDefault = MakeTestTheme(CUSTOM_DEFAULT_THEME_ID);
    storage->SetDefaultTheme(customDefault, ColorMode::LIGHT);

    // Seed a stale instance default theme entry at instanceId == 0. StoreInstanceBrandColor
    // inserts CreateSystemTokenTheme() (a system theme) into instanceDefaultThemerMap_[0].
    storage->StoreInstanceBrandColor(INSTANCE_ID_ZERO, NG::BrandColorInfo {});

    // instanceId == 0 must bypass the stale map entry and return the real default theme.
    const auto& result = storage->GetDefaultThemeWithInstance(INSTANCE_ID_ZERO);
    EXPECT_EQ(result, customDefault);
}

/**
 * @tc.name: TokenThemeStorageInstance_GetDefaultThemeWithInstance_NotInMap_ReturnsDefault
 * @tc.desc: When a non-zero instanceId is absent from the instance map, GetDefaultThemeWithInstance
 *           falls back to the default theme.
 * @tc.type: FUNC
 */
HWTEST_F(TokenThemeStorageInstanceTest, GetDefaultThemeWithInstance_NotInMap_ReturnsDefault, TestSize.Level1)
{
    auto storage = NG::TokenThemeStorage::GetInstance();
    auto customDefault = MakeTestTheme(CUSTOM_DEFAULT_THEME_ID);
    storage->SetDefaultTheme(customDefault, ColorMode::LIGHT);

    const auto& result = storage->GetDefaultThemeWithInstance(INSTANCE_ID_FIRST);
    EXPECT_EQ(result, customDefault);
}

/**
 * @tc.name: TokenThemeStorageInstance_GetDefaultThemeWithInstance_InMap_ReturnsInstanceTheme
 * @tc.desc: When a non-zero instanceId is present in the instance map, GetDefaultThemeWithInstance
 *           returns the mapped instance theme rather than the default theme.
 * @tc.type: FUNC
 */
HWTEST_F(TokenThemeStorageInstanceTest, GetDefaultThemeWithInstance_InMap_ReturnsInstanceTheme, TestSize.Level1)
{
    auto storage = NG::TokenThemeStorage::GetInstance();
    auto customDefault = MakeTestTheme(CUSTOM_DEFAULT_THEME_ID);
    storage->SetDefaultTheme(customDefault, ColorMode::LIGHT);

    // Seed an instance default theme entry (a system token theme) for a non-zero instanceId.
    storage->StoreInstanceBrandColor(INSTANCE_ID_FIRST, NG::BrandColorInfo {});

    const auto& result = storage->GetDefaultThemeWithInstance(INSTANCE_ID_FIRST);
    EXPECT_TRUE(result);
    EXPECT_NE(result, customDefault);
}

/**
 * @tc.name: TokenThemeStorageInstance_UpdateInstanceDefaultTheme_NoSkipWhenAbsent
 * @tc.desc: UpdateInstanceDefaultTheme rebuilds the instance theme even when the instanceId was
 *           not previously present in the map (the skip-when-absent early return was removed).
 * @tc.type: FUNC
 */
HWTEST_F(TokenThemeStorageInstanceTest, UpdateInstanceDefaultTheme_NoSkipWhenAbsent, TestSize.Level1)
{
    auto storage = NG::TokenThemeStorage::GetInstance();
    auto customDefault = MakeTestTheme(CUSTOM_DEFAULT_THEME_ID);
    storage->SetDefaultTheme(customDefault, ColorMode::LIGHT);

    // Before update, the instance is absent from the map, so the default theme is returned.
    const auto& before = storage->GetDefaultThemeWithInstance(INSTANCE_ID_FIRST);
    EXPECT_EQ(before, customDefault);

    // Update must rebuild (not skip) even when the instance is absent.
    storage->UpdateInstanceDefaultTheme(INSTANCE_ID_FIRST);

    // After update, a freshly built system token theme is stored and returned instead of the default.
    const auto& after = storage->GetDefaultThemeWithInstance(INSTANCE_ID_FIRST);
    EXPECT_TRUE(after);
    EXPECT_NE(after, customDefault);
}

/**
 * @tc.name: TokenThemeStorageInstance_UpdateInstanceDefaultTheme_EraseWhenRebuildNull
 * @tc.desc: When CreateSystemTokenTheme returns null during UpdateInstanceDefaultTheme, the instance
 *           entry is erased so subsequent access falls back to the default theme.
 * @tc.type: FUNC
 */
HWTEST_F(TokenThemeStorageInstanceTest, UpdateInstanceDefaultTheme_EraseWhenRebuildNull, TestSize.Level1)
{
    auto storage = NG::TokenThemeStorage::GetInstance();
    auto customDefault = MakeTestTheme(CUSTOM_DEFAULT_THEME_ID);
    storage->SetDefaultTheme(customDefault, ColorMode::LIGHT);

    // Seed an instance theme entry while the theme manager is still available.
    storage->StoreInstanceBrandColor(INSTANCE_ID_FIRST, NG::BrandColorInfo {});
    ASSERT_TRUE(storage->GetDefaultThemeWithInstance(INSTANCE_ID_FIRST));

    // Detach the theme manager so CreateSystemTokenTheme returns null; update must erase the entry.
    pipeline_->SetThemeManager(nullptr);
    storage->UpdateInstanceDefaultTheme(INSTANCE_ID_FIRST);

    const auto& result = storage->GetDefaultThemeWithInstance(INSTANCE_ID_FIRST);
    EXPECT_EQ(result, customDefault);
}

} // namespace OHOS::Ace
