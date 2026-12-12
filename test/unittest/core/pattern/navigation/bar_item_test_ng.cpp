/*
 * Copyright (c) 2022-2023 Huawei Device Co., Ltd.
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

#include "mock_navigation_route.h"

#define protected public
#define private public

#include "core/components/common/layout/constants.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/image/image_pattern.h"
#include "core/components_ng/pattern/navigation/bar_item_node.h"
#include "core/components_ng/pattern/navigation/bar_item_pattern.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string TOAST_ETS_TAG = "Toast";
const std::string BAR_ITEM_ETS_TAG = "BarItem";
const std::string EMPTY_STRING = "";
const std::string BAR_ITEM_TEXT = "text";
const std::string EMPTY_TEXT;
constexpr char BAR_ITEM_BRANCH_ICON[] = "barItemBranchIcon";

// Branch-test environment: pipeline + container wired together so GetNavigationBarTheme() (which resolves
// the pipeline through Container::Current()->GetPipelineContext()) can find the mock theme manager.
void SetUpBarItemBranchEnvironment(RefPtr<NavigationBarTheme>& navigationTheme)
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp(MockPipelineContext::GetCurrent());
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    navigationTheme = AceType::MakeRefPtr<NavigationBarTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(navigationTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(navigationTheme));
}

void TearDownBarItemBranchEnvironment()
{
    MockContainer::TearDown();
    MockPipelineContext::TearDown();
}
} // namespace

class BarItemTestNg : public testing::Test {
public:
    void InitBarItemTestNg();
    void DestroyBarItemObject();

    RefPtr<BarItemNode> frameNode_;
    RefPtr<BarItemPattern> barItemPattern_;
};

void BarItemTestNg::DestroyBarItemObject()
{
    frameNode_ = nullptr;
    barItemPattern_ = nullptr;
}

void BarItemTestNg::InitBarItemTestNg()
{
    auto barItemNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    frameNode_ = BarItemNode::GetOrCreateBarItemNode(
        V2::BAR_ITEM_ETS_TAG, barItemNodeId, []() { return AceType::MakeRefPtr<BarItemPattern>(); });
    ASSERT_NE(frameNode_, nullptr);
    frameNode_->InitializePatternAndContext();
    barItemPattern_ = frameNode_->GetPattern<BarItemPattern>();
    ASSERT_NE(barItemPattern_, nullptr);
    auto textNode = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<TextPattern>(); });
    frameNode_->SetTextNode(textNode);
}

/**
 * @tc.name: CreateLayoutProperty001
 * @tc.desc: Test CreateLayoutProperty interface.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, CreateLayoutProperty001, TestSize.Level1)
{
    auto barItemPattern = AceType::MakeRefPtr<BarItemPattern>();
    auto ret = barItemPattern->CreateLayoutProperty();
    EXPECT_NE(ret, nullptr);
}

/**
 * @tc.name: CreateLayoutAlgorithm001
 * @tc.desc: Test CreateLayoutAlgorithm interface.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, CreateLayoutAlgorithm001, TestSize.Level1)
{
    auto barItemPattern = AceType::MakeRefPtr<BarItemPattern>();
    auto ret = barItemPattern->CreateLayoutAlgorithm();
    EXPECT_NE(ret, nullptr);
}

/**
 * @tc.name: CreateEventHub001
 * @tc.desc: Test CreateEventHub interface.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, CreateEventHub001, TestSize.Level1)
{
    auto barItemPattern = AceType::MakeRefPtr<BarItemPattern>();
    auto ret = barItemPattern->CreateEventHub();
    EXPECT_NE(ret, nullptr);
}

/**
 * @tc.name: IsAtomicNode002
 * @tc.desc: Test IsAtomicNode interface.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, IsAtomicNode002, TestSize.Level1)
{
    auto barItemPattern = AceType::MakeRefPtr<BarItemPattern>();
    auto ret = barItemPattern->IsAtomicNode();
    EXPECT_NE(ret, true);
}

/**
 * @tc.name: OnModifyDone001
 * @tc.desc: Test OnModifyDone interface.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, OnModifyDone001, TestSize.Level1)
{
    auto itemNode = FrameNode::CreateFrameNode(TOAST_ETS_TAG, 0, AceType::MakeRefPtr<BarItemPattern>());
    EXPECT_TRUE(itemNode != nullptr);
    auto barItemPattern = AceType::MakeRefPtr<BarItemPattern>();
    barItemPattern->clickListener_ = nullptr;
    barItemPattern->AttachToFrameNode(itemNode);
    barItemPattern->OnModifyDone();
}

/**
 * @tc.name: OnModifyDone002
 * @tc.desc: Test OnModifyDone interface.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, OnModifyDone002, TestSize.Level1)
{
    auto itemNode = FrameNode::CreateFrameNode(TOAST_ETS_TAG, 0, AceType::MakeRefPtr<BarItemPattern>());
    EXPECT_TRUE(itemNode != nullptr);
    auto barItemPattern = AceType::MakeRefPtr<BarItemPattern>();
    barItemPattern->clickListener_ = AceType::MakeRefPtr<ClickEvent>(nullptr);
    barItemPattern->AttachToFrameNode(itemNode);
    barItemPattern->OnModifyDone();
}

/**
 * @tc.name: IsAtomicNode001
 * @tc.desc: Test IsAtomicNode interface.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, IsAtomicNode001, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto barItemNode = BarItemNode::GetOrCreateBarItemNode(
        V2::BAR_ITEM_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<Pattern>(); });
    auto ret = barItemNode->IsAtomicNode();
    EXPECT_EQ(ret, false);
}

/**
 * @tc.name: SetTextNode001
 * @tc.desc: Test SetTextNode interface.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, SetTextNode001, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto barItemNode = BarItemNode::GetOrCreateBarItemNode(
        V2::BAR_ITEM_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<Pattern>(); });
    barItemNode->SetTextNode(nullptr);
    EXPECT_EQ(barItemNode->text_, nullptr);
}

/**
 * @tc.name: GetTextNode001
 * @tc.desc: Test GetTextNode interface.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, GetTextNode001, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto barItemNode = BarItemNode::GetOrCreateBarItemNode(
        V2::BAR_ITEM_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<Pattern>(); });
    auto ret = barItemNode->GetTextNode();
    EXPECT_EQ(ret, nullptr);
}

/**
 * @tc.name: SetIconNode001
 * @tc.desc: Test SetIconNode interface.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, SetIconNode001, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto barItemNode = BarItemNode::GetOrCreateBarItemNode(
        V2::BAR_ITEM_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<Pattern>(); });
    barItemNode->SetIconNode(nullptr);
    EXPECT_EQ(barItemNode->icon_, nullptr);
}

/**
 * @tc.name: GetIconNode001
 * @tc.desc: Test GetIconNode interface.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, GetIconNode001, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto barItemNode = BarItemNode::GetOrCreateBarItemNode(
        V2::BAR_ITEM_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<Pattern>(); });
    auto ret = barItemNode->GetIconNode();
    EXPECT_EQ(ret, nullptr);
}

/**
 * @tc.name: SetIconNodeWhenHideTextValue001
 * @tc.desc: Test SetIconNode interface.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, SetIconNodeWhenHideTextValue001, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto barItemNode = BarItemNode::GetOrCreateBarItemNode(
        V2::BAR_ITEM_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<Pattern>(); });
    int32_t iconNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    barItemNode->SetIsHideItemText(true);
    auto barItemIcon = FrameNode::GetOrCreateFrameNode(
        V2::SYMBOL_ETS_TAG, iconNodeId, []() { return AceType::MakeRefPtr<TextPattern>(); });
    barItemNode->SetIconNode(barItemIcon);

    EXPECT_EQ(barItemNode->isHideText_, true);
    EXPECT_NE(barItemNode->icon_, nullptr);
    auto icon = barItemNode->icon_;
    EXPECT_EQ(icon->GetId(), iconNodeId);
}

/**
 * @tc.name: SetIconNodeWhenHideTextValue002
 * @tc.desc: Test GetIconNode interface.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, SetIconNodeWhenHideTextValue002, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto barItemNode = BarItemNode::GetOrCreateBarItemNode(
        V2::BAR_ITEM_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<Pattern>(); });
    int32_t iconNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    barItemNode->SetIsHideItemText(false);
    auto barItemIcon = FrameNode::GetOrCreateFrameNode(V2::SYMBOL_ETS_TAG, iconNodeId,
        []() { return AceType::MakeRefPtr<TextPattern>(); });
    barItemNode->SetIconNode(barItemIcon);

    EXPECT_EQ(barItemNode->isHideText_, false);
    EXPECT_NE(barItemNode->icon_, nullptr);
    auto icon = barItemNode->icon_;
    EXPECT_EQ(icon->GetId(), iconNodeId);
}

/**
 * @tc.name: BarItemPattern001
 * @tc.desc: Test barItem pattern.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, BarItemPattern001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. initialization.
     */
    InitBarItemTestNg();
    auto iconNode = FrameNode::GetOrCreateFrameNode(V2::IMAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<ImagePattern>(); });
    ASSERT_NE(iconNode, nullptr);
    frameNode_->SetIconNode(iconNode);

    /**
     * @tc.steps: step2. test whether active icon can be set successful.
     * @tc.expected: active icon getting from Get function is equal to icon by setting function.
     */
    ImageSourceInfo activeIconInfo("");
    barItemPattern_->SetActiveIconImageSourceInfo(activeIconInfo);
    EXPECT_EQ(barItemPattern_->GetActiveIconImageSourceInfo(), activeIconInfo);

    /**
     * @tc.steps: step3. test whether initial icon can be set successful.
     * @tc.expected: initial icon getting from Get function is equal to icon by Set function.
     */
    ImageSourceInfo initialIconInfo("");
    barItemPattern_->SetInitialIconImageSourceInfo(initialIconInfo);
    EXPECT_EQ(barItemPattern_->GetInitialIconImageSourceInfo(), initialIconInfo);

    /**
     * @tc.steps: step4. test whether toolbar item status is active.
     * @tc.expected: toolbar item status is active.
     */
    barItemPattern_->SetToolbarItemStatus(NavToolbarItemStatus::ACTIVE);
    EXPECT_EQ(barItemPattern_->GetToolbarItemStatus(), NavToolbarItemStatus::ACTIVE);

    /**
     * @tc.steps: step5. test whether toolbar icon status is initial.
     * @tc.expected: toolbar icon status is initial.
     */
    barItemPattern_->SetCurrentIconStatus(ToolbarIconStatus::INITIAL);
    EXPECT_EQ(barItemPattern_->GetCurrentIconStatus(), ToolbarIconStatus::INITIAL);
    DestroyBarItemObject();
}

/**
 * @tc.name: BarItemPattern001
 * @tc.desc: Test barItem pattern.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, BarItemPattern002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. initialization.
     */
    InitBarItemTestNg();
    auto iconNode = FrameNode::GetOrCreateFrameNode(V2::IMAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<ImagePattern>(); });
    ASSERT_NE(iconNode, nullptr);
    frameNode_->SetIconNode(iconNode);
    bool hideText = true;
    frameNode_->SetIsHideItemText(hideText);

    /**
     * @tc.steps: step2. test whether active icon can be set successful.
     * @tc.expected: active icon getting from Get function is equal to icon by setting function.
     */
    ImageSourceInfo activeIconInfo("");
    barItemPattern_->SetActiveIconImageSourceInfo(activeIconInfo);
    EXPECT_EQ(barItemPattern_->GetActiveIconImageSourceInfo(), activeIconInfo);

    /**
     * @tc.steps: step3. test whether initial icon can be set successful.
     * @tc.expected: initial icon getting from Get function is equal to icon by Set function.
     */
    ImageSourceInfo initialIconInfo("");
    barItemPattern_->SetInitialIconImageSourceInfo(initialIconInfo);
    EXPECT_EQ(barItemPattern_->GetInitialIconImageSourceInfo(), initialIconInfo);

    /**
     * @tc.steps: step4. test whether toolbar item status is active.
     * @tc.expected: toolbar item status is active.
     */
    barItemPattern_->SetToolbarItemStatus(NavToolbarItemStatus::ACTIVE);
    EXPECT_EQ(barItemPattern_->GetToolbarItemStatus(), NavToolbarItemStatus::ACTIVE);

    /**
     * @tc.steps: step5. test whether toolbar icon status is initial.
     * @tc.expected: toolbar icon status is initial.
     */
    barItemPattern_->SetCurrentIconStatus(ToolbarIconStatus::INITIAL);
    EXPECT_EQ(barItemPattern_->GetCurrentIconStatus(), ToolbarIconStatus::INITIAL);
    DestroyBarItemObject();
}

/**
 * @tc.name: SetIsHideItemText001
 * @tc.desc: Test SetIsHideItemText interface.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, SetToolBarItemHideText001, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto barItemNode = BarItemNode::GetOrCreateBarItemNode(
        V2::BAR_ITEM_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<Pattern>(); });
    bool hideText = true;
    barItemNode->SetIsHideItemText(hideText);
    bool result = barItemNode->isHideText_;
    EXPECT_EQ(result, hideText);
}

/**
 * @tc.name: SetIsHideItemText002
 * @tc.desc: Test SetIsHideItemText interface.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, SetToolBarItemHideText002, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto barItemNode = BarItemNode::GetOrCreateBarItemNode(
        V2::BAR_ITEM_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<Pattern>(); });
    bool showText = false;
    barItemNode->SetIsHideItemText(showText);
    bool result = barItemNode->isHideText_;
    EXPECT_EQ(result, showText);
}

/**
 * @tc.name: IsHideItemText001
 * @tc.desc: Test IsHideItemText interface.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, IsToolBarItemHideText001, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto barItemNode = BarItemNode::GetOrCreateBarItemNode(
        V2::BAR_ITEM_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<Pattern>(); });
    bool hideText = true;
    barItemNode->SetIsHideItemText(hideText);
    bool result = barItemNode->IsHideText();
    EXPECT_EQ(result, hideText);
}

/**
 * @tc.name: IsHideItemText002
 * @tc.desc: Test IsHideItemText interface.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, IsToolBarItemHideText002, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto barItemNode = BarItemNode::GetOrCreateBarItemNode(
        V2::BAR_ITEM_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<Pattern>(); });
    bool showText = false;
    barItemNode->SetIsHideItemText(showText);
    bool result = barItemNode->IsHideText();
    EXPECT_EQ(result, showText);
}

// ===================== Branch coverage tests for bar_item_pattern.cpp =====================

/**
 * @tc.name: BarItemPatternUpdateSymbolBarButton001
 * @tc.desc: Branch: if (symbol != nullptr) = true in UpdateSymbolBarButton (symbol -> symbol);
 *           Branch: if (iconNode->GetTag() == V2::SYMBOL_ETS_TAG) = true in
 *           UpdateBarItemActiveStatusResource / UpdateBarItemTextAndIconStatusResource;
 *           Branch: if (status == NavToolbarItemStatus::ACTIVE) = true and
 *           if (!barItemNode->IsHideText()) = true in UpdateBarItemTextAndIconStatusResource.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, BarItemPatternUpdateSymbolBarButton001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set up environment and init barItem with a symbol icon node.
     */
    RefPtr<NavigationBarTheme> navigationTheme;
    SetUpBarItemBranchEnvironment(navigationTheme);
    InitBarItemTestNg();
    auto symbolIconNode = FrameNode::GetOrCreateFrameNode(V2::SYMBOL_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TextPattern>(); });
    ASSERT_NE(symbolIconNode, nullptr);
    frameNode_->SetIconNode(symbolIconNode);

    /**
     * @tc.steps: step2. set an active icon symbol and active status.
     */
    std::optional<WeakPtr<FrameNode>> symbolCalledWith;
    auto symbol = [&symbolCalledWith](WeakPtr<NG::FrameNode> weakNode) { symbolCalledWith = weakNode; };
    barItemPattern_->SetActiveIconSymbol(symbol);
    barItemPattern_->SetToolbarItemStatus(NavToolbarItemStatus::ACTIVE);

    /**
     * @tc.steps: step3. call UpdateBarItemActiveStatusResource.
     */
    barItemPattern_->UpdateBarItemActiveStatusResource();

    /**
     * @tc.steps: step4. check results.
     * @tc.expected: symbol -> symbol branch keeps the symbol icon node, the symbol callback ran on it,
     *               the symbol color list and text color are updated and the icon status becomes ACTIVE.
     */
    auto iconNode = frameNode_->GetIconNode();
    ASSERT_NE(iconNode, nullptr);
    EXPECT_EQ(iconNode, symbolIconNode);
    EXPECT_EQ(iconNode->GetTag(), V2::SYMBOL_ETS_TAG);
    ASSERT_TRUE(symbolCalledWith.has_value());
    auto calledNode = symbolCalledWith->Upgrade();
    ASSERT_NE(calledNode, nullptr);
    EXPECT_EQ(calledNode, symbolIconNode);
    auto symbolProperty = symbolIconNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(symbolProperty, nullptr);
    EXPECT_EQ(symbolProperty->GetSymbolColorListValue({}),
        std::vector<Color> { navigationTheme->GetToolbarActiveIconColor() });
    auto textNode = AceType::DynamicCast<FrameNode>(frameNode_->GetTextNode());
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    EXPECT_EQ(textLayoutProperty->GetTextColorValue(Color()), navigationTheme->GetToolBarItemActiveFontColor());
    EXPECT_EQ(barItemPattern_->GetCurrentIconStatus(), ToolbarIconStatus::ACTIVE);

    DestroyBarItemObject();
    TearDownBarItemBranchEnvironment();
}

/**
 * @tc.name: BarItemPatternUpdateSymbolBarButton002
 * @tc.desc: Branch: if (symbol != nullptr) = false in UpdateSymbolBarButton (symbol -> image);
 *           Branch: if (barItemNode->GetTextNode()) guarded removal is not hit since text is not hidden.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, BarItemPatternUpdateSymbolBarButton002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set up environment and init barItem with a mounted symbol icon node.
     */
    RefPtr<NavigationBarTheme> navigationTheme;
    SetUpBarItemBranchEnvironment(navigationTheme);
    InitBarItemTestNg();
    auto symbolIconNode = FrameNode::GetOrCreateFrameNode(V2::SYMBOL_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TextPattern>(); });
    ASSERT_NE(symbolIconNode, nullptr);
    frameNode_->SetIconNode(symbolIconNode);
    frameNode_->AddChild(symbolIconNode);
    // no active icon symbol set: symbol stays null so the symbol -> image branch is taken
    barItemPattern_->SetToolbarItemStatus(NavToolbarItemStatus::ACTIVE);
    barItemPattern_->SetActiveIconImageSourceInfo(ImageSourceInfo(BAR_ITEM_BRANCH_ICON));

    /**
     * @tc.steps: step2. call UpdateBarItemActiveStatusResource.
     */
    barItemPattern_->UpdateBarItemActiveStatusResource();

    /**
     * @tc.steps: step3. check results.
     * @tc.expected: the symbol icon node is replaced by a new image node carrying the active image source.
     */
    auto iconNode = frameNode_->GetIconNode();
    ASSERT_NE(iconNode, nullptr);
    EXPECT_NE(iconNode, symbolIconNode);
    EXPECT_EQ(iconNode->GetTag(), V2::IMAGE_ETS_TAG);
    auto imageIconNode = AceType::DynamicCast<FrameNode>(iconNode);
    ASSERT_NE(imageIconNode, nullptr);
    auto imageLayoutProperty = imageIconNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(imageLayoutProperty, nullptr);
    EXPECT_EQ(imageLayoutProperty->GetImageSourceInfo().value(),
        barItemPattern_->GetActiveIconImageSourceInfo());
    EXPECT_EQ(barItemPattern_->GetCurrentIconStatus(), ToolbarIconStatus::ACTIVE);

    DestroyBarItemObject();
    TearDownBarItemBranchEnvironment();
}

/**
 * @tc.name: BarItemPatternUpdateImageBarButton001
 * @tc.desc: Branch: if (symbol != nullptr) = true in UpdateImageBarButton (image -> symbol).
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, BarItemPatternUpdateImageBarButton001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set up environment and init barItem with a mounted image icon node.
     */
    RefPtr<NavigationBarTheme> navigationTheme;
    SetUpBarItemBranchEnvironment(navigationTheme);
    InitBarItemTestNg();
    auto imageIconNode = FrameNode::GetOrCreateFrameNode(V2::IMAGE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<ImagePattern>(); });
    ASSERT_NE(imageIconNode, nullptr);
    frameNode_->SetIconNode(imageIconNode);
    frameNode_->AddChild(imageIconNode);
    // icon status ACTIVE so the initial icon symbol is used
    barItemPattern_->SetCurrentIconStatus(ToolbarIconStatus::ACTIVE);
    std::optional<WeakPtr<FrameNode>> symbolCalledWith;
    auto symbol = [&symbolCalledWith](WeakPtr<NG::FrameNode> weakNode) { symbolCalledWith = weakNode; };
    barItemPattern_->SetInitialIconSymbol(symbol);
    barItemPattern_->SetToolbarItemStatus(NavToolbarItemStatus::ACTIVE);

    /**
     * @tc.steps: step2. call UpdateBarItemActiveStatusResource.
     */
    barItemPattern_->UpdateBarItemActiveStatusResource();

    /**
     * @tc.steps: step3. check results.
     * @tc.expected: the image icon node is replaced by a symbol node and the symbol callback ran on it.
     */
    auto iconNode = frameNode_->GetIconNode();
    ASSERT_NE(iconNode, nullptr);
    EXPECT_NE(iconNode, imageIconNode);
    EXPECT_EQ(iconNode->GetTag(), V2::SYMBOL_ETS_TAG);
    ASSERT_TRUE(symbolCalledWith.has_value());
    auto calledNode = symbolCalledWith->Upgrade();
    ASSERT_NE(calledNode, nullptr);
    EXPECT_EQ(calledNode, iconNode);
    EXPECT_EQ(barItemPattern_->GetCurrentIconStatus(), ToolbarIconStatus::INITIAL);

    DestroyBarItemObject();
    TearDownBarItemBranchEnvironment();
}

/**
 * @tc.name: BarItemPatternUpdateImageBarButton002
 * @tc.desc: Branch: if (symbol != nullptr) = false in UpdateImageBarButton (image -> image).
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, BarItemPatternUpdateImageBarButton002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set up environment and init barItem with an image icon node.
     */
    RefPtr<NavigationBarTheme> navigationTheme;
    SetUpBarItemBranchEnvironment(navigationTheme);
    InitBarItemTestNg();
    auto imageIconNode = FrameNode::GetOrCreateFrameNode(V2::IMAGE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<ImagePattern>(); });
    ASSERT_NE(imageIconNode, nullptr);
    frameNode_->SetIconNode(imageIconNode);
    // no active icon symbol set: symbol stays null so the image -> image branch is taken
    barItemPattern_->SetToolbarItemStatus(NavToolbarItemStatus::ACTIVE);
    barItemPattern_->SetActiveIconImageSourceInfo(ImageSourceInfo(BAR_ITEM_BRANCH_ICON));

    /**
     * @tc.steps: step2. call UpdateBarItemActiveStatusResource.
     */
    barItemPattern_->UpdateBarItemActiveStatusResource();

    /**
     * @tc.steps: step3. check results.
     * @tc.expected: the icon node is kept and its image source info is refreshed with the active info.
     */
    auto iconNode = frameNode_->GetIconNode();
    ASSERT_NE(iconNode, nullptr);
    EXPECT_EQ(iconNode, imageIconNode);
    auto imageLayoutProperty = imageIconNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(imageLayoutProperty, nullptr);
    EXPECT_EQ(imageLayoutProperty->GetImageSourceInfo().value(),
        barItemPattern_->GetActiveIconImageSourceInfo());
    EXPECT_EQ(barItemPattern_->GetCurrentIconStatus(), ToolbarIconStatus::ACTIVE);

    DestroyBarItemObject();
    TearDownBarItemBranchEnvironment();
}

/**
 * @tc.name: BarItemPatternUpdateBarItemTextAndIconStatusResource001
 * @tc.desc: Branch: if (status == NavToolbarItemStatus::ACTIVE) = false in
 *           UpdateBarItemTextAndIconStatusResource.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, BarItemPatternUpdateBarItemTextAndIconStatusResource001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set up environment and init barItem with a symbol icon node, status stays NORMAL.
     */
    RefPtr<NavigationBarTheme> navigationTheme;
    SetUpBarItemBranchEnvironment(navigationTheme);
    InitBarItemTestNg();
    auto symbolIconNode = FrameNode::GetOrCreateFrameNode(V2::SYMBOL_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TextPattern>(); });
    ASSERT_NE(symbolIconNode, nullptr);
    frameNode_->SetIconNode(symbolIconNode);

    /**
     * @tc.steps: step2. call UpdateBarItemActiveStatusResource with NORMAL status.
     */
    barItemPattern_->UpdateBarItemActiveStatusResource();

    /**
     * @tc.steps: step3. check results.
     * @tc.expected: the status-gated update block is skipped, icon status stays INITIAL and the text
     *               color is not updated.
     */
    EXPECT_EQ(barItemPattern_->GetToolbarItemStatus(), NavToolbarItemStatus::NORMAL);
    EXPECT_EQ(barItemPattern_->GetCurrentIconStatus(), ToolbarIconStatus::INITIAL);
    auto textNode = AceType::DynamicCast<FrameNode>(frameNode_->GetTextNode());
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    EXPECT_FALSE(textLayoutProperty->HasTextColor());

    DestroyBarItemObject();
    TearDownBarItemBranchEnvironment();
}

/**
 * @tc.name: BarItemPatternUpdateBarItemTextAndIconStatusResource002
 * @tc.desc: Branch: if (!barItemNode->IsHideText()) = false and
 *           if (barItemNode->GetTextNode()) = true in UpdateBarItemTextAndIconStatusResource.
 * @tc.type: FUNC
 */
HWTEST_F(BarItemTestNg, BarItemPatternUpdateBarItemTextAndIconStatusResource002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set up environment and init barItem with mounted text and symbol icon nodes.
     */
    RefPtr<NavigationBarTheme> navigationTheme;
    SetUpBarItemBranchEnvironment(navigationTheme);
    InitBarItemTestNg();
    auto textNode = frameNode_->GetTextNode();
    ASSERT_NE(textNode, nullptr);
    frameNode_->AddChild(textNode);
    auto symbolIconNode = FrameNode::GetOrCreateFrameNode(V2::SYMBOL_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TextPattern>(); });
    ASSERT_NE(symbolIconNode, nullptr);
    frameNode_->SetIconNode(symbolIconNode);
    frameNode_->AddChild(symbolIconNode);
    frameNode_->SetIsHideItemText(true);
    std::optional<WeakPtr<FrameNode>> symbolCalledWith;
    auto symbol = [&symbolCalledWith](WeakPtr<NG::FrameNode> weakNode) { symbolCalledWith = weakNode; };
    barItemPattern_->SetActiveIconSymbol(symbol);
    barItemPattern_->SetToolbarItemStatus(NavToolbarItemStatus::ACTIVE);

    /**
     * @tc.steps: step2. call UpdateBarItemActiveStatusResource.
     */
    barItemPattern_->UpdateBarItemActiveStatusResource();

    /**
     * @tc.steps: step3. check results.
     * @tc.expected: the hidden text node is removed from the barItem children.
     */
    bool textNodeStillChild = false;
    for (const auto& child : frameNode_->GetChildren()) {
        if (child == textNode) {
            textNodeStillChild = true;
        }
    }
    EXPECT_FALSE(textNodeStillChild);
    EXPECT_EQ(frameNode_->GetIconNode(), symbolIconNode);
    EXPECT_EQ(barItemPattern_->GetCurrentIconStatus(), ToolbarIconStatus::ACTIVE);

    DestroyBarItemObject();
    TearDownBarItemBranchEnvironment();
}
} // namespace OHOS::Ace::NG
