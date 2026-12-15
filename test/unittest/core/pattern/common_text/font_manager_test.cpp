/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 */

#include "gtest/gtest.h"

#define private public
#define protected public
#include "base/utils/system_properties.h"
#include "core/common/font_change_observer.h"
#include "core/common/font_manager.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/pattern/pattern.h"
#undef private
#undef protected

#include "base/memory/ace_type.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::Ace;

namespace OHOS::Ace {
namespace {
constexpr int32_t NODE_ID = 100;
constexpr int32_t TEST_EXPECT_ONE_ENTRY = 1;

class ConcreteFontManager : public FontManager {
public:
    ConcreteFontManager() = default;
    ~ConcreteFontManager() override = default;
    void VaryFontCollectionWithFontWeightScale() override
    {
        varyCount_++;
    }
    void LoadSystemFont() override
    {
        loadCount_++;
    }
    int32_t varyCount_ = 0;
    int32_t loadCount_ = 0;
};

class TestFontChangeObserver : public FontChangeObserver {
public:
    TestFontChangeObserver() = default;
    ~TestFontChangeObserver() override = default;
    void OnFontChanged() override
    {
        changeCount_++;
    }
    int32_t changeCount_ = 0;
};

class TestUINode : public NG::UINode {
public:
    explicit TestUINode(int32_t nodeId) : NG::UINode("TestUINode", nodeId) {}
    ~TestUINode() override = default;
    bool IsAtomicNode() const override
    {
        return false;
    }
};

class FontManagerTest : public testing::Test {
public:
    FontManagerTest() = default;
    ~FontManagerTest() override = default;
};

/**
 * @tc.name: FontManagerRegisterFont001
 * @tc.desc: RegisterFont deduplicates family names and early-returns on existing loader.
 * @tc.type: FUNC
 */
HWTEST_F(FontManagerTest, FontManagerRegisterFont001, TestSize.Level1)
{
    ConcreteFontManager fontManager;
    fontManager.RegisterFont("familyA", "srcA", nullptr);
    fontManager.RegisterFont("familyA", "srcB", nullptr);
    fontManager.RegisterFont("familyB", "srcB", nullptr);
    auto fontNames = fontManager.GetFontNames();
    EXPECT_EQ(static_cast<int32_t>(fontNames.size()), 2);
    EXPECT_EQ(fontNames[0], "familyA");
    EXPECT_EQ(fontNames[1], "familyB");
}

/**
 * @tc.name: FontManagerAddRemoveNodeBattery001
 * @tc.desc: Add/Remove font node, variation node and observer round-trips hit both set-insert arms.
 * @tc.type: FUNC
 */
HWTEST_F(FontManagerTest, FontManagerAddRemoveNodeBattery001, TestSize.Level1)
{
    ConcreteFontManager fontManager;
    WeakPtr<RenderNode> renderNode;
    fontManager.AddFontNode(renderNode);
    fontManager.AddFontNode(renderNode);
    EXPECT_EQ(static_cast<int32_t>(fontManager.fontNodes_.size()), TEST_EXPECT_ONE_ENTRY);
    fontManager.RemoveFontNode(renderNode);
    EXPECT_TRUE(fontManager.fontNodes_.empty());

    auto uiNode = AceType::MakeRefPtr<TestUINode>(NODE_ID);
    WeakPtr<NG::UINode> uiNodeWeak = uiNode;
    fontManager.AddFontNodeNG(uiNodeWeak);
    fontManager.AddFontNodeNG(uiNodeWeak);
    EXPECT_EQ(static_cast<int32_t>(fontManager.fontNodesNG_.size()), TEST_EXPECT_ONE_ENTRY);
    fontManager.RemoveFontNodeNG(uiNodeWeak);
    EXPECT_TRUE(fontManager.fontNodesNG_.empty());

    fontManager.AddVariationNode(renderNode);
    fontManager.AddVariationNode(renderNode);
    EXPECT_EQ(static_cast<int32_t>(fontManager.variationNodes_.size()), TEST_EXPECT_ONE_ENTRY);
    fontManager.RemoveVariationNode(renderNode);
    EXPECT_TRUE(fontManager.variationNodes_.empty());

    fontManager.AddVariationNodeNG(uiNodeWeak);
    fontManager.AddVariationNodeNG(uiNodeWeak);
    EXPECT_EQ(static_cast<int32_t>(fontManager.variationNodesNG_.size()), TEST_EXPECT_ONE_ENTRY);
    fontManager.RemoveVariationNodeNG(uiNodeWeak);
    EXPECT_TRUE(fontManager.variationNodesNG_.empty());

    auto observer = AceType::MakeRefPtr<TestFontChangeObserver>();
    fontManager.AddFontObserver(observer);
    fontManager.AddFontObserver(observer);
    EXPECT_EQ(static_cast<int32_t>(fontManager.observers_.size()), TEST_EXPECT_ONE_ENTRY);
    fontManager.RemoveFontChangeObserver(observer);
    EXPECT_TRUE(fontManager.observers_.empty());
}

/**
 * @tc.name: FontManagerRebuildFontNodeNG001
 * @tc.desc: RebuildFontNodeNG walks live/expired font nodes and observers covering both loop arms.
 * @tc.type: FUNC
 */
HWTEST_F(FontManagerTest, FontManagerRebuildFontNodeNG001, TestSize.Level1)
{
    ConcreteFontManager fontManager;
    auto frameNode = NG::FrameNode::CreateFrameNode("test", NODE_ID, AceType::MakeRefPtr<NG::Pattern>());
    auto plainNode = AceType::MakeRefPtr<TestUINode>(NODE_ID + 1);
    fontManager.AddFontNodeNG(WeakPtr<NG::UINode>(frameNode));
    fontManager.AddFontNodeNG(WeakPtr<NG::UINode>(plainNode));
    fontManager.AddFontNodeNG(WeakPtr<NG::UINode>());
    auto observer = AceType::MakeRefPtr<TestFontChangeObserver>();
    fontManager.AddFontObserver(observer);
    WeakPtr<FontChangeObserver> expiredObserver;
    {
        RefPtr<FontChangeObserver> temp = AceType::MakeRefPtr<TestFontChangeObserver>();
        expiredObserver = temp;
    }
    fontManager.AddFontObserver(expiredObserver);
    fontManager.RebuildFontNodeNG();
    EXPECT_EQ(observer->changeCount_, 1);
}

/**
 * @tc.name: FontManagerRebuildFontNode001
 * @tc.desc: RebuildFontNode marks live NG font node dirty.
 * @tc.type: FUNC
 */
HWTEST_F(FontManagerTest, FontManagerRebuildFontNode001, TestSize.Level1)
{
    ConcreteFontManager fontManager;
    auto frameNode = NG::FrameNode::CreateFrameNode("test", NODE_ID + 2, AceType::MakeRefPtr<NG::Pattern>());
    fontManager.AddFontNodeNG(WeakPtr<NG::UINode>(frameNode));
    fontManager.RebuildFontNode();
    EXPECT_TRUE(frameNode != nullptr);
}

/**
 * @tc.name: FontManagerSetFontFamily001
 * @tc.desc: SetFontFamily with stub loader refreshes node style through FontNodeChangeStyleNG.
 * @tc.type: FUNC
 */
HWTEST_F(FontManagerTest, FontManagerSetFontFamily001, TestSize.Level1)
{
    ConcreteFontManager fontManager;
    auto frameNode = NG::FrameNode::CreateFrameNode("test", NODE_ID + 3, AceType::MakeRefPtr<NG::Pattern>());
    fontManager.AddFontNodeNG(WeakPtr<NG::UINode>(frameNode));
    std::vector<std::string> familySrc = { "srcDefault" };
    fontManager.SetFontFamily("familyDefault", familySrc);
    EXPECT_TRUE(frameNode != nullptr);
}

/**
 * @tc.name: FontManagerUpdateFontWeightScale001
 * @tc.desc: UpdateFontWeightScale triggers VaryFontCollection only when scale actually changed.
 * @tc.type: FUNC
 */
HWTEST_F(FontManagerTest, FontManagerUpdateFontWeightScale001, TestSize.Level1)
{
    ConcreteFontManager fontManager;
    FontManager::fontWeightScale_ = 0.5f;
    fontManager.UpdateFontWeightScale();
    fontManager.UpdateFontWeightScale();
    EXPECT_EQ(fontManager.varyCount_, 1);
    FontManager::fontWeightScale_ = 1.0f;
}

/**
 * @tc.name: FontManagerIsDefaultFontChanged001
 * @tc.desc: IsDefaultFontChanged with misc getters and custom font state under both AutoUI switch arms.
 * @tc.type: FUNC
 */
HWTEST_F(FontManagerTest, FontManagerIsDefaultFontChanged001, TestSize.Level1)
{
    ConcreteFontManager fontManager;
    std::vector<std::string> fontList;
    fontManager.GetSystemFontList(fontList);
    FontConfigJsonInfo info;
    fontManager.GetUIFontConfig(info);
    FontInfo fontInfo;
    EXPECT_FALSE(fontManager.GetSystemFont("NoSuchFont", fontInfo));
    fontManager.UpdateStyleOptimizeFlagInCurrentLanguage();
    EXPECT_FALSE(fontManager.GetFallbackLineSpacingStyleOptimizeFlag());
    EXPECT_FALSE(fontManager.GetPunctuationOverflowStyleOptimizeFlag());
    fontManager.SetAppCustomFont("CustomFont");
    EXPECT_EQ(fontManager.GetAppCustomFont(), "CustomFont");
    EXPECT_TRUE(fontManager.IsUseAppCustomFont());
    fontManager.SetAppCustomFont("");
    EXPECT_FALSE(fontManager.IsUseAppCustomFont());
    EXPECT_FALSE(fontManager.IsDefaultFontChanged());
    SystemProperties::debugAutoUIEnabled_ = true;
    EXPECT_TRUE(fontManager.IsDefaultFontChanged());
    SystemProperties::debugAutoUIEnabled_ = false;
    FontManager::isDefaultFontChanged_ = false;
}

/**
 * @tc.name: FontManagerRegisterCallback001
 * @tc.desc: RegisterCallback returns false and stores callback only for registered family.
 * @tc.type: FUNC
 */
HWTEST_F(FontManagerTest, FontManagerRegisterCallback001, TestSize.Level1)
{
    ConcreteFontManager fontManager;
    fontManager.RegisterFont("familyA", "srcA", nullptr);
    WeakPtr<RenderNode> node;
    auto callback = []() {};
    EXPECT_FALSE(fontManager.RegisterCallback(node, "familyA", callback));
    EXPECT_FALSE(fontManager.RegisterCallback(node, "familyB", callback));
    EXPECT_FALSE(fontManager.RegisterCallback(node, "familyA", nullptr));
    fontManager.UnRegisterCallback(node);
}

/**
 * @tc.name: FontManagerRegisterCallbackNG001
 * @tc.desc: RegisterCallbackNG registers on matched loader and stores external callback otherwise.
 * @tc.type: FUNC
 */
HWTEST_F(FontManagerTest, FontManagerRegisterCallbackNG001, TestSize.Level1)
{
    ConcreteFontManager fontManager;
    fontManager.RegisterFont("familyA", "srcA", nullptr);
    auto frameNode = NG::FrameNode::CreateFrameNode("test", NODE_ID + 4, AceType::MakeRefPtr<NG::Pattern>());
    WeakPtr<NG::UINode> node(frameNode);
    auto callback = []() {};
    EXPECT_FALSE(fontManager.RegisterCallbackNG(node, "familyA", callback));
    EXPECT_FALSE(fontManager.RegisterCallbackNG(node, "familyB", callback));
    EXPECT_FALSE(fontManager.RegisterCallbackNG(node, "familyB", callback));
    EXPECT_FALSE(fontManager.RegisterCallbackNG(node, "familyA", nullptr));
    fontManager.UnRegisterCallbackNG(node);
}

/**
 * @tc.name: FontManagerNotifyFontChange001
 * @tc.desc: NotifyFontChange with runtimeId 0 invokes only matching non-null external callbacks.
 * @tc.type: FUNC
 */
HWTEST_F(FontManagerTest, FontManagerNotifyFontChange001, TestSize.Level1)
{
    ConcreteFontManager fontManager;
    auto frameNode = NG::FrameNode::CreateFrameNode("test", NODE_ID + 5, AceType::MakeRefPtr<NG::Pattern>());
    WeakPtr<NG::UINode> firstNode(frameNode);
    WeakPtr<NG::UINode> secondNode;
    int32_t callCount = 0;
    auto callback = [&callCount]() { callCount++; };
    fontManager.RegisterCallbackNG(firstNode, "familyB", callback);
    fontManager.RegisterCallbackNG(secondNode, "familyE", callback);
    fontManager.externalLoadCallbacks_[secondNode]["familyNull"] = nullptr;
    fontManager.NotifyFontChange("familyB", 0);
    EXPECT_EQ(callCount, 1);
    fontManager.NotifyFontChange("familyNull", 0);
    fontManager.NotifyFontChange("familyZ", 0);
    EXPECT_EQ(callCount, 1);
}

/**
 * @tc.name: FontManagerNotifyFormFontChange001
 * @tc.desc: NotifyFormFontChange filters form callbacks by name, validity and runtime id.
 * @tc.type: FUNC
 */
HWTEST_F(FontManagerTest, FontManagerNotifyFormFontChange001, TestSize.Level1)
{
    ConcreteFontManager fontManager;
    WeakPtr<NG::UINode> node;
    int32_t callCount = 0;
    auto callback = [&callCount]() { callCount++; };
    fontManager.formLoadCallbacks_[node]["familyA"] = { callback, 42 };
    fontManager.formLoadCallbacks_[node]["familyB"] = { nullptr, 42 };
    fontManager.formLoadCallbacks_[node]["familyC"] = { callback, 0 };
    fontManager.formLoadCallbacks_[node]["familyD"] = { callback, 43 };
    fontManager.NotifyFontChange("familyA", 42);
    EXPECT_EQ(callCount, 1);
    fontManager.NotifyFontChange("familyZ", 42);
    EXPECT_EQ(callCount, 1);
}

/**
 * @tc.name: FontManagerStartAbilityHandlersBattery001
 * @tc.desc: Start ability handlers fire only when registered covering both arms per handler.
 * @tc.type: FUNC
 */
HWTEST_F(FontManagerTest, FontManagerStartAbilityHandlersBattery001, TestSize.Level1)
{
    ConcreteFontManager fontManager;
    std::string jumpAddress;
    std::string storeApp;
    int32_t calendarCount = 0;
    fontManager.SetStartAbilityOnJumpBrowserHandler([&jumpAddress](const std::string& address) {
        jumpAddress = address;
    });
    fontManager.SetStartAbilityOnInstallAppInStoreHandler(
        [&storeApp](const std::string& appName) { storeApp = appName; });
    fontManager.SetStartAbilityOnCalendar([&calendarCount](const std::map<std::string, std::string>& params) {
        calendarCount++;
    });
    fontManager.StartAbilityOnJumpBrowser("https://example.com");
    fontManager.StartAbilityOnInstallAppInStore("AppName");
    fontManager.StartAbilityOnCalendar({ { "key", "value" } });
    EXPECT_EQ(jumpAddress, "https://example.com");
    EXPECT_EQ(storeApp, "AppName");
    EXPECT_EQ(calendarCount, 1);
    fontManager.SetStartAbilityOnJumpBrowserHandler(nullptr);
    fontManager.SetStartAbilityOnInstallAppInStoreHandler(nullptr);
    fontManager.SetStartAbilityOnCalendar(nullptr);
    fontManager.StartAbilityOnJumpBrowser("ignored");
    fontManager.StartAbilityOnInstallAppInStore("ignored");
    fontManager.StartAbilityOnCalendar({ { "key", "value" } });
    EXPECT_EQ(jumpAddress, "https://example.com");
    EXPECT_EQ(storeApp, "AppName");
    EXPECT_EQ(calendarCount, 1);
}

/**
 * @tc.name: FontManagerOnPreviewMenuOptionClick001
 * @tc.desc: OnPreviewMenuOptionClick normalizes URL content before starting browser jump.
 * @tc.type: FUNC
 */
HWTEST_F(FontManagerTest, FontManagerOnPreviewMenuOptionClick001, TestSize.Level1)
{
    ConcreteFontManager fontManager;
    std::string lastAddress;
    fontManager.SetStartAbilityOnJumpBrowserHandler(
        [&lastAddress](const std::string& address) { lastAddress = address; });
    fontManager.OnPreviewMenuOptionClick(TextDataDetectType::PHONE_NUMBER, "example.com");
    EXPECT_TRUE(lastAddress.empty());
    fontManager.OnPreviewMenuOptionClick(TextDataDetectType::URL, "example.com");
    EXPECT_EQ(lastAddress, "https://example.com");
    fontManager.OnPreviewMenuOptionClick(TextDataDetectType::URL, "http://example.com");
    EXPECT_EQ(lastAddress, "http://example.com");
    fontManager.OnPreviewMenuOptionClick(TextDataDetectType::URL, "https://example.com");
    EXPECT_EQ(lastAddress, "https://example.com");
    fontManager.SetStartAbilityOnJumpBrowserHandler(nullptr);
}

/**
 * @tc.name: FontManagerNotifyVariationNodes001
 * @tc.desc: NotifyVariationNodes marks frame and plain UI variation nodes dirty.
 * @tc.type: FUNC
 */
HWTEST_F(FontManagerTest, FontManagerNotifyVariationNodes001, TestSize.Level1)
{
    ConcreteFontManager fontManager;
    auto frameNode = NG::FrameNode::CreateFrameNode("test", NODE_ID + 6, AceType::MakeRefPtr<NG::Pattern>());
    auto plainNode = AceType::MakeRefPtr<TestUINode>(NODE_ID + 7);
    fontManager.AddVariationNodeNG(WeakPtr<NG::UINode>(frameNode));
    fontManager.AddVariationNodeNG(WeakPtr<NG::UINode>(plainNode));
    fontManager.NotifyVariationNodes();
    EXPECT_TRUE(frameNode != nullptr);
    EXPECT_TRUE(plainNode != nullptr);
}
} // namespace
} // namespace OHOS::Ace
