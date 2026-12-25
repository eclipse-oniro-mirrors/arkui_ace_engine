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

#include <functional>
#include <limits>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "gtest/gtest.h"

#include "interfaces/inner_api/ace_kit/src/view/frame_node_impl.h"
#include "interfaces/inner_api/ace_kit/src/view/scroller_impl.h"

#include "core/components/scroll/scroll_controller_base.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/grid/grid_pattern.h"
#include "core/components_ng/pattern/list/list_pattern.h"
#include "core/components_ng/pattern/scroll/scroll_pattern.h"
#include "core/components_ng/pattern/scrollable/scrollable_controller.h"
#include "core/components_ng/pattern/waterflow/water_flow_pattern.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::Ace::Kit;

namespace OHOS::Ace {
namespace {
constexpr int32_t SCROLLER_ID = 100;
constexpr double OFFSET_X = 10.0;
constexpr double OFFSET_Y = 20.0;
} // namespace

/**
 * @brief Minimal ScrollControllerBase double that lets each case drive the
 *        offset / IsAtEnd / AnimateTo results deterministically.
 */
class TestScrollController : public ScrollControllerBase {
    DECLARE_ACE_TYPE(TestScrollController, ScrollControllerBase);

public:
    TestScrollController() = default;
    ~TestScrollController() override = default;

    Offset GetCurrentOffset() const override
    {
        return Offset(offsetX_, offsetY_);
    }

    bool IsAtEnd() const override
    {
        return atEnd_;
    }

    bool AnimateTo(const Dimension& position, float duration, const RefPtr<Curve>& curve, bool smooth,
        bool canOverScroll) override
    {
        animateCalled_ = true;
        animatePosition_ = position;
        animateDuration_ = duration;
        animateSmooth_ = smooth;
        animateCanOverScroll_ = canOverScroll;
        return animateResult_;
    }

    double offsetX_ = 0.0;
    double offsetY_ = 0.0;
    bool atEnd_ = true;
    bool animateResult_ = true;
    bool animateCalled_ = false;
    Dimension animatePosition_ = Dimension(0.0);
    float animateDuration_ = 0.0f;
    bool animateSmooth_ = false;
    bool animateCanOverScroll_ = false;
};

/**
 * @brief Concrete ScrollerData double. Equality is identity based so the
 *        ScrollerImpl::operator== equal / not-equal paths are controllable.
 */
class TestScrollerData : public Kit::ScrollerImpl::ScrollerData {
    DECLARE_ACE_TYPE(TestScrollerData, Kit::ScrollerImpl::ScrollerData);

public:
    TestScrollerData() = default;
    ~TestScrollerData() override = default;

    bool operator==(const Ace::RefPtr<ScrollerData>& other) const override
    {
        return AceType::RawPtr(other) == this;
    }

    const WeakPtr<ScrollControllerBase>& GetController() const override
    {
        return controller_;
    }

    void AddObserver(const ScrollerObserver& observer, int32_t id) override
    {
        observer_ = observer;
        addObserverId_ = id;
        addObserverCount_++;
    }

    void RemoveObserver(int32_t id) override
    {
        removeObserverId_ = id;
        removeObserverCount_++;
    }

    WeakPtr<ScrollControllerBase> controller_;
    // Keeps the pattern-bound controller alive: ScrollerData only stores a WeakPtr,
    // so a locally created controller would be destroyed on helper return.
    RefPtr<ScrollControllerBase> keepAlive_;
    ScrollerObserver observer_;
    int32_t addObserverId_ = -1;
    int32_t addObserverCount_ = 0;
    int32_t removeObserverId_ = -1;
    int32_t removeObserverCount_ = 0;
};

/**
 * @brief A Scroller subclass that is NOT a ScrollerImpl, used to exercise the
 *        DynamicCast failure branch of operator==.
 */
class FakeScroller : public Kit::Scroller {
    DECLARE_ACE_TYPE(FakeScroller, Kit::Scroller);

public:
    void AddObserver(const Observer& observer, int32_t id) override {}
    void RemoveObserver(int32_t id) override {}
    double GetCurrentOffsetX() override
    {
        return 0.0;
    }
    double GetCurrentOffsetY() override
    {
        return 0.0;
    }
    bool IsAtEnd() override
    {
        return false;
    }
    bool IsAtStart() override
    {
        return false;
    }
    double GetContentBottom(const RefPtr<FrameNode>& node) override
    {
        return 0.0;
    }
    double GetContentTop(const RefPtr<FrameNode>& node) override
    {
        return 0.0;
    }
    bool AnimateTo(const Dimension& position, float duration, const RefPtr<Curve>& curve, bool smooth,
        bool canOverScroll) override
    {
        return false;
    }
    bool operator==(const Ace::RefPtr<Scroller>& other) const override
    {
        return false;
    }
    RefPtr<FrameNode> GetBindingFrameNode() override
    {
        return nullptr;
    }
    void SetCanOverScroll(bool canOverScroll) override {}
};

class ScrollerImplTest : public testing::Test {};

namespace {
RefPtr<Kit::ScrollerImpl::ScrollerData> CreateData(const RefPtr<ScrollControllerBase>& controller)
{
    auto data = AceType::MakeRefPtr<TestScrollerData>();
    data->controller_ = controller;
    return data;
}

RefPtr<Kit::ScrollerImpl::ScrollerData> CreatePatternData(const RefPtr<NG::ScrollablePattern>& pattern)
{
    auto controller = AceType::MakeRefPtr<NG::ScrollableController>();
    controller->SetScrollPattern(pattern);
    auto data = CreateData(controller);
    auto testData = AceType::DynamicCast<TestScrollerData>(data);
    if (testData) {
        testData->keepAlive_ = controller;
    }
    return data;
}

RefPtr<Kit::ScrollerImpl> CreateScroller(const RefPtr<Kit::ScrollerImpl::ScrollerData>& data)
{
    return AceType::MakeRefPtr<Kit::ScrollerImpl>(data);
}
} // namespace

/**
 * @tc.name: ScrollerImplTest001
 * @tc.desc: AddObserver with empty onTouchEvent only stores the non-touch callbacks.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 001 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto data = AceType::DynamicCast<TestScrollerData>(CreateData(nullptr));
    ASSERT_NE(data, nullptr);
    auto scroller = CreateScroller(data);

    Kit::Scroller::Observer observer;
    bool reachStartCalled = false;
    observer.onReachStartEvent = [&reachStartCalled]() { reachStartCalled = true; };
    scroller->AddObserver(observer, SCROLLER_ID);

    EXPECT_EQ(data->addObserverCount_, 1);
    EXPECT_EQ(data->addObserverId_, SCROLLER_ID);
    EXPECT_FALSE(data->observer_.onTouchEvent);
    ASSERT_NE(data->observer_.onReachStartEvent, nullptr);
    data->observer_.onReachStartEvent();
    EXPECT_TRUE(reachStartCalled);
}

/**
 * @tc.name: ScrollerImplTest002
 * @tc.desc: AddObserver with a non-empty onTouchEvent wraps it into a TouchEventImpl.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 002 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto data = AceType::DynamicCast<TestScrollerData>(CreateData(nullptr));
    ASSERT_NE(data, nullptr);
    auto scroller = CreateScroller(data);

    Kit::Scroller::Observer observer;
    observer.onTouchEvent = [](TouchEventInfo& info) {};
    scroller->AddObserver(observer, SCROLLER_ID + 1);

    EXPECT_EQ(data->addObserverCount_, 1);
    EXPECT_EQ(data->addObserverId_, SCROLLER_ID + 1);
    EXPECT_TRUE(data->observer_.onTouchEvent);
}

/**
 * @tc.name: ScrollerImplTest003
 * @tc.desc: RemoveObserver forwards the id to ScrollerData.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 003 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto data = AceType::DynamicCast<TestScrollerData>(CreateData(nullptr));
    ASSERT_NE(data, nullptr);
    auto scroller = CreateScroller(data);

    scroller->RemoveObserver(SCROLLER_ID + 2);
    EXPECT_EQ(data->removeObserverCount_, 1);
    EXPECT_EQ(data->removeObserverId_, SCROLLER_ID + 2);
}

/**
 * @tc.name: ScrollerImplTest004
 * @tc.desc: GetCurrentOffsetX returns 0 when no controller is available.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 004 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto scroller = CreateScroller(CreateData(nullptr));
    EXPECT_DOUBLE_EQ(scroller->GetCurrentOffsetX(), 0.0);
}

/**
 * @tc.name: ScrollerImplTest005
 * @tc.desc: GetCurrentOffsetY returns 0 when no controller is available.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 005 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto scroller = CreateScroller(CreateData(nullptr));
    EXPECT_DOUBLE_EQ(scroller->GetCurrentOffsetY(), 0.0);
}

/**
 * @tc.name: ScrollerImplTest006
 * @tc.desc: GetCurrentOffsetX/Y return the controller offset when present.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 006 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto controller = AceType::MakeRefPtr<TestScrollController>();
    controller->offsetX_ = OFFSET_X;
    controller->offsetY_ = OFFSET_Y;
    auto scroller = CreateScroller(CreateData(controller));

    EXPECT_DOUBLE_EQ(scroller->GetCurrentOffsetX(), OFFSET_X);
    EXPECT_DOUBLE_EQ(scroller->GetCurrentOffsetY(), OFFSET_Y);
}

/**
 * @tc.name: ScrollerImplTest007
 * @tc.desc: IsAtEnd returns false when no controller is available.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 007 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto scroller = CreateScroller(CreateData(nullptr));
    EXPECT_FALSE(scroller->IsAtEnd());
}

/**
 * @tc.name: ScrollerImplTest008
 * @tc.desc: IsAtEnd propagates the controller true result.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 008 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto controller = AceType::MakeRefPtr<TestScrollController>();
    controller->atEnd_ = true;
    auto scroller = CreateScroller(CreateData(controller));
    EXPECT_TRUE(scroller->IsAtEnd());
}

/**
 * @tc.name: ScrollerImplTest009
 * @tc.desc: IsAtEnd propagates the controller false result.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest009, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 009 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto controller = AceType::MakeRefPtr<TestScrollController>();
    controller->atEnd_ = false;
    auto scroller = CreateScroller(CreateData(controller));
    EXPECT_FALSE(scroller->IsAtEnd());
}

/**
 * @tc.name: ScrollerImplTest010
 * @tc.desc: IsAtStart returns false when the controller is not scrollable (no pattern).
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest010, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 010 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto controller = AceType::MakeRefPtr<TestScrollController>();
    auto scroller = CreateScroller(CreateData(controller));
    EXPECT_FALSE(scroller->IsAtStart());
}

/**
 * @tc.name: ScrollerImplTest011
 * @tc.desc: IsAtStart uses the scroll pattern IsAtTop result (fresh scroll is at top).
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest011, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 011 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto pattern = AceType::MakeRefPtr<NG::ScrollPattern>();
    auto scroller = CreateScroller(CreatePatternData(pattern));
    EXPECT_TRUE(scroller->IsAtStart());
}

/**
 * @tc.name: ScrollerImplTest012
 * @tc.desc: IsAtStart reflects GridPattern reachStart state.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest012, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 012 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto gridPattern = AceType::MakeRefPtr<NG::GridPattern>();
    gridPattern->GetMutableLayoutInfo().reachStart_ = true;
    auto scroller = CreateScroller(CreatePatternData(gridPattern));
    EXPECT_TRUE(scroller->IsAtStart());
}

/**
 * @tc.name: ScrollerImplTest013
 * @tc.desc: AnimateTo returns false when no controller is available.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest013, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 013 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto scroller = CreateScroller(CreateData(nullptr));
    EXPECT_FALSE(scroller->AnimateTo(Dimension(1.0), 100.0f, nullptr, false, false));
}

/**
 * @tc.name: ScrollerImplTest014
 * @tc.desc: AnimateTo forwards the parameters and propagates the true result.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest014, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 014 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto controller = AceType::MakeRefPtr<TestScrollController>();
    controller->animateResult_ = true;
    auto scroller = CreateScroller(CreateData(controller));

    bool result = scroller->AnimateTo(Dimension(5.0), 200.0f, nullptr, true, true);
    EXPECT_TRUE(result);
    EXPECT_TRUE(controller->animateCalled_);
    EXPECT_DOUBLE_EQ(controller->animatePosition_.Value(), 5.0);
    EXPECT_FLOAT_EQ(controller->animateDuration_, 200.0f);
    EXPECT_TRUE(controller->animateSmooth_);
    EXPECT_TRUE(controller->animateCanOverScroll_);
}

/**
 * @tc.name: ScrollerImplTest015
 * @tc.desc: AnimateTo propagates the controller false result.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest015, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 015 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto controller = AceType::MakeRefPtr<TestScrollController>();
    controller->animateResult_ = false;
    auto scroller = CreateScroller(CreateData(controller));
    EXPECT_FALSE(scroller->AnimateTo(Dimension(0.0), 0.0f, nullptr, false, false));
}

/**
 * @tc.name: ScrollerImplTest016
 * @tc.desc: operator== returns false for a null RefPtr (not a ScrollerImpl).
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest016, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 016 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto scroller = CreateScroller(CreateData(nullptr));
    Ace::RefPtr<Kit::Scroller> other;
    EXPECT_FALSE(scroller->operator==(other));
}

/**
 * @tc.name: ScrollerImplTest017
 * @tc.desc: operator== returns false for a non-ScrollerImpl Scroller.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest017, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 017 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto scroller = CreateScroller(CreateData(nullptr));
    Ace::RefPtr<Kit::Scroller> other = AceType::MakeRefPtr<FakeScroller>();
    EXPECT_FALSE(scroller->operator==(other));
}

/**
 * @tc.name: ScrollerImplTest018
 * @tc.desc: operator== returns true when both ScrollerImpl share the same data.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest018, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 018 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto data = CreateData(nullptr);
    auto scroller = CreateScroller(data);
    Ace::RefPtr<Kit::Scroller> other = CreateScroller(data);
    EXPECT_TRUE(scroller->operator==(other));
}

/**
 * @tc.name: ScrollerImplTest019
 * @tc.desc: operator== returns false when the two ScrollerImpl have different data.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest019, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 019 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto scroller = CreateScroller(CreateData(nullptr));
    Ace::RefPtr<Kit::Scroller> other = CreateScroller(CreateData(nullptr));
    EXPECT_FALSE(scroller->operator==(other));
}

/**
 * @tc.name: ScrollerImplTest020
 * @tc.desc: GetBindingFrameNode returns null when there is no scrollable pattern.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest020, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 020 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto controller = AceType::MakeRefPtr<TestScrollController>();
    auto scroller = CreateScroller(CreateData(controller));
    EXPECT_FALSE(scroller->GetBindingFrameNode());
}

/**
 * @tc.name: ScrollerImplTest021
 * @tc.desc: GetBindingFrameNode returns null when the pattern has no host node.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest021, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 021 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto pattern = AceType::MakeRefPtr<NG::ScrollPattern>();
    auto scroller = CreateScroller(CreatePatternData(pattern));
    EXPECT_FALSE(scroller->GetBindingFrameNode());
}

/**
 * @tc.name: ScrollerImplTest022
 * @tc.desc: GetBindingFrameNode creates and caches a Kit node when host has none.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest022, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 022 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto node = NG::FrameNode::GetOrCreateFrameNode(
        "ScrollerImplTestNode022", 9022, []() { return AceType::MakeRefPtr<NG::ScrollPattern>(); });
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<NG::ScrollPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_FALSE(node->GetKitNode());

    auto scroller = CreateScroller(CreatePatternData(pattern));
    auto kitNode = scroller->GetBindingFrameNode();
    ASSERT_NE(kitNode, nullptr);
    EXPECT_EQ(node->GetKitNode(), kitNode);

    auto cachedNode = scroller->GetBindingFrameNode();
    EXPECT_EQ(cachedNode, kitNode);
}

/**
 * @tc.name: ScrollerImplTest023
 * @tc.desc: GetBindingFrameNode returns the pre-existing Kit node cache hit.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest023, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 023 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto node = NG::FrameNode::GetOrCreateFrameNode(
        "ScrollerImplTestNode023", 9023, []() { return AceType::MakeRefPtr<NG::ScrollPattern>(); });
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<NG::ScrollPattern>();
    ASSERT_NE(pattern, nullptr);

    Ace::RefPtr<Kit::FrameNode> preset = AceType::MakeRefPtr<Kit::FrameNodeImpl>(AceType::RawPtr(node));
    node->SetKitNode(preset);

    auto scroller = CreateScroller(CreatePatternData(pattern));
    auto kitNode = scroller->GetBindingFrameNode();
    ASSERT_NE(kitNode, nullptr);
    EXPECT_EQ(kitNode, preset);
}

/**
 * @tc.name: ScrollerImplTest024
 * @tc.desc: SetCanOverScroll is a no-op when there is no scrollable pattern.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest024, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 024 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto controller = AceType::MakeRefPtr<TestScrollController>();
    auto scroller = CreateScroller(CreateData(controller));
    scroller->SetCanOverScroll(true);
    SUCCEED();
}

/**
 * @tc.name: ScrollerImplTest025
 * @tc.desc: SetCanOverScroll forwards to the scrollable pattern.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest025, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 025 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto pattern = AceType::MakeRefPtr<NG::ScrollPattern>();
    auto scroller = CreateScroller(CreatePatternData(pattern));
    scroller->SetCanOverScroll(true);
    EXPECT_TRUE(pattern->GetCanOverScroll());
}

/**
 * @tc.name: ScrollerImplTest026
 * @tc.desc: GetContentTop dispatches the ListPattern branch.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest026, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 026 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto pattern = AceType::MakeRefPtr<NG::ListPattern>();
    auto scroller = CreateScroller(CreatePatternData(pattern));
    EXPECT_DOUBLE_EQ(scroller->GetContentTop(nullptr), 0.0);
}

/**
 * @tc.name: ScrollerImplTest027
 * @tc.desc: GetContentTop takes the scrollable-edge path for a grid that is not at start.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest027, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 027 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto gridPattern = AceType::MakeRefPtr<NG::GridPattern>();
    gridPattern->GetMutableLayoutInfo().reachStart_ = false;
    auto scroller = CreateScroller(CreatePatternData(gridPattern));
    EXPECT_DOUBLE_EQ(scroller->GetContentTop(nullptr), 0.0);
}

/**
 * @tc.name: ScrollerImplTest028
 * @tc.desc: GetContentTop takes the content-edge path for a grid that is at start.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest028, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 028 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto gridPattern = AceType::MakeRefPtr<NG::GridPattern>();
    gridPattern->GetMutableLayoutInfo().reachStart_ = true;
    auto scroller = CreateScroller(CreatePatternData(gridPattern));
    EXPECT_DOUBLE_EQ(scroller->GetContentTop(nullptr), 0.0);
}

/**
 * @tc.name: ScrollerImplTest029
 * @tc.desc: GetContentTop dispatches the ScrollPattern branch through the content edge.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest029, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 029 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto pattern = AceType::MakeRefPtr<NG::ScrollPattern>();
    auto scroller = CreateScroller(CreatePatternData(pattern));
    EXPECT_DOUBLE_EQ(scroller->GetContentTop(nullptr), 0.0);
}

/**
 * @tc.name: ScrollerImplTest030
 * @tc.desc: GetContentTop uses the scrollable edge for WaterFlow whose item start is false.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest030, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 030 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto waterFlowPattern = AceType::MakeRefPtr<NG::WaterFlowPattern>();
    auto scroller = CreateScroller(CreatePatternData(waterFlowPattern));
    EXPECT_DOUBLE_EQ(scroller->GetContentTop(nullptr), 0.0);
}

/**
 * @tc.name: ScrollerImplTest032
 * @tc.desc: GetContentTop returns 0 when no scrollable pattern is available.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest032, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 032 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto controller = AceType::MakeRefPtr<TestScrollController>();
    auto scroller = CreateScroller(CreateData(controller));
    EXPECT_DOUBLE_EQ(scroller->GetContentTop(nullptr), 0.0);
}

/**
 * @tc.name: ScrollerImplTest033
 * @tc.desc: GetContentBottom dispatches the ListPattern branch (min of edges).
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest033, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 033 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto pattern = AceType::MakeRefPtr<NG::ListPattern>();
    auto scroller = CreateScroller(CreatePatternData(pattern));
    EXPECT_DOUBLE_EQ(scroller->GetContentBottom(nullptr), 0.0);
}

/**
 * @tc.name: ScrollerImplTest034
 * @tc.desc: GetContentBottom dispatches the GridPattern branch.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest034, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 034 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto gridPattern = AceType::MakeRefPtr<NG::GridPattern>();
    auto scroller = CreateScroller(CreatePatternData(gridPattern));
    EXPECT_DOUBLE_EQ(scroller->GetContentBottom(nullptr), 0.0);
}

/**
 * @tc.name: ScrollerImplTest035
 * @tc.desc: GetContentBottom dispatches the ScrollPattern branch through the content edge.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest035, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 035 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto pattern = AceType::MakeRefPtr<NG::ScrollPattern>();
    auto scroller = CreateScroller(CreatePatternData(pattern));
    EXPECT_DOUBLE_EQ(scroller->GetContentBottom(nullptr), 0.0);
}

/**
 * @tc.name: ScrollerImplTest036
 * @tc.desc: GetContentBottom uses the scrollable edge for WaterFlow whose item end is false.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest036, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 036 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto waterFlowPattern = AceType::MakeRefPtr<NG::WaterFlowPattern>();
    auto scroller = CreateScroller(CreatePatternData(waterFlowPattern));
    EXPECT_DOUBLE_EQ(scroller->GetContentBottom(nullptr), 0.0);
}

/**
 * @tc.name: ScrollerImplTest038
 * @tc.desc: GetContentBottom returns 0 when no scrollable pattern is available.
 * @tc.type: FUNC
 */
HWTEST_F(ScrollerImplTest, ScrollerImplTest038, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise scroller impl test 038 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto controller = AceType::MakeRefPtr<TestScrollController>();
    auto scroller = CreateScroller(CreateData(controller));
    EXPECT_DOUBLE_EQ(scroller->GetContentBottom(nullptr), 0.0);
}
} // namespace OHOS::Ace
