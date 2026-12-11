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

#include <memory>
#include <ostream>

#include "gtest/gtest.h"

#define protected public
#define private public

#include "base/utils/system_properties.h"
#include "core/animation/animator.h"
#include "core/common/focus_animation_manager.h"
#include "core/components/focus_animation/focus_animation_element.h"
#include "core/components/focus_animation/render_focus_animation.h"
#include "core/components/shadow/render_shadow.h"
#include "core/components/shadow/shadow_element.h"

#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace {
namespace {
const RRect RRECT_VALUE = RRect(Rect(10.0, 20.0, 100.0, 50.0));
const RRect OTHER_RRECT_VALUE = RRect(Rect(30.0, 40.0, 200.0, 80.0));
const Color FOCUS_COLOR_VALUE = Color::RED;
const Offset OFFSET_VALUE = Offset(5.0, 6.0);
const Offset OTHER_OFFSET_VALUE = Offset(7.0, 8.0);
const Rect CLIP_RECT_VALUE = Rect(1.0, 2.0, 3.0, 4.0);
const Rect AVAILABLE_RECT_VALUE = Rect(7.0, 8.0, 90.0, 60.0);

RefPtr<RenderFocusAnimation> MakeRenderFocusAnimation()
{
    return AceType::MakeRefPtr<RenderFocusAnimation>();
}

RefPtr<FocusAnimationElement> MakeFocusAnimationElement(
    bool isRoot, const RefPtr<RenderFocusAnimation>& renderFocus = nullptr)
{
    auto element = AceType::MakeRefPtr<FocusAnimationElement>(isRoot);
    if (renderFocus) {
        element->SetRenderNode(renderFocus);
    }
    return element;
}

RefPtr<ShadowElement> MakeShadowElement(const RefPtr<RenderShadow>& renderShadow = nullptr)
{
    auto element = AceType::MakeRefPtr<ShadowElement>();
    if (renderShadow) {
        element->SetRenderNode(renderShadow);
    }
    return element;
}
} // namespace

class FocusAnimationManagerTest : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;

private:
    static inline DeviceType originalDeviceType_ = DeviceType::PHONE;
};

void FocusAnimationManagerTest::SetUpTestSuite()
{
    originalDeviceType_ = SystemProperties::GetDeviceType();
}

void FocusAnimationManagerTest::TearDownTestSuite()
{
    SystemProperties::SetDeviceType(originalDeviceType_);
}

void FocusAnimationManagerTest::SetUp()
{
    // On phone the focus animation needs no animator, which is only created with a pipeline context.
    SystemProperties::SetDeviceType(DeviceType::PHONE);
}

void FocusAnimationManagerTest::TearDown()
{
    SystemProperties::SetDeviceType(DeviceType::PHONE);
}

/**
 * @tc.name: SetFocusAnimationProperties001
 * @tc.desc: Test SetFocusAnimationProperties when no focus animation element is pushed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetFocusAnimationProperties001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set focus animation properties without any pushed element
     * @tc.expected: nothing happens
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    manager->SetFocusAnimationProperties(RRECT_VALUE, FOCUS_COLOR_VALUE, OFFSET_VALUE, true);
    manager->SetUseRoot(true);
    manager->SetFocusAnimationProperties(RRECT_VALUE, FOCUS_COLOR_VALUE, OFFSET_VALUE, true);
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
}

/**
 * @tc.name: SetFocusAnimationProperties002
 * @tc.desc: Test SetFocusAnimationProperties updates the top focus animation of the stack.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetFocusAnimationProperties002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a focus animation element and set focus animation properties
     * @tc.expected: the properties are set on the pushed render node
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, renderFocus));
    manager->SetFocusAnimationProperties(RRECT_VALUE, FOCUS_COLOR_VALUE, OFFSET_VALUE, false);
    EXPECT_EQ(renderFocus->rrect_, RRECT_VALUE);
    EXPECT_DOUBLE_EQ(renderFocus->offset_.GetX(), OFFSET_VALUE.GetX());
    EXPECT_DOUBLE_EQ(renderFocus->offset_.GetY(), OFFSET_VALUE.GetY());
}

/**
 * @tc.name: SetFocusAnimationProperties003
 * @tc.desc: Test SetFocusAnimationProperties only updates the top focus animation of the stack.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetFocusAnimationProperties003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push two focus animation elements and set focus animation properties
     * @tc.expected: only the top render node is updated
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto bottomRenderFocus = MakeRenderFocusAnimation();
    auto topRenderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, bottomRenderFocus));
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, topRenderFocus));
    manager->SetFocusAnimationProperties(RRECT_VALUE, FOCUS_COLOR_VALUE, OFFSET_VALUE, false);
    EXPECT_EQ(bottomRenderFocus->rrect_, RRect());
    EXPECT_EQ(topRenderFocus->rrect_, RRECT_VALUE);
}

/**
 * @tc.name: SetFocusAnimationProperties004
 * @tc.desc: Test SetFocusAnimationProperties updates the root focus animation and cancels the top one.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetFocusAnimationProperties004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a root element and a common element, then use the root element
     * @tc.expected: the properties are set on the root render node, the common one is cancelled
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderFocus = MakeRenderFocusAnimation();
    auto rootRenderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, renderFocus));
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(true, rootRenderFocus));
    manager->StartFocusAnimation();
    ASSERT_TRUE(renderFocus->isDisplay_);
    manager->SetUseRoot(true);
    manager->SetFocusAnimationProperties(RRECT_VALUE, FOCUS_COLOR_VALUE, OFFSET_VALUE, false);
    EXPECT_EQ(rootRenderFocus->rrect_, RRECT_VALUE);
    EXPECT_FALSE(renderFocus->isDisplay_);
}

/**
 * @tc.name: SetFocusAnimationProperties005
 * @tc.desc: Test SetFocusAnimationProperties does nothing when the root element is used but not pushed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetFocusAnimationProperties005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a common element only, then use the root element and set properties
     * @tc.expected: the common render node is neither updated nor cancelled
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, renderFocus));
    manager->StartFocusAnimation();
    manager->SetUseRoot(true);
    manager->SetFocusAnimationProperties(RRECT_VALUE, FOCUS_COLOR_VALUE, OFFSET_VALUE, false);
    EXPECT_EQ(renderFocus->rrect_, RRect());
    EXPECT_TRUE(renderFocus->isDisplay_);
}

/**
 * @tc.name: SetFocusAnimationProperties006
 * @tc.desc: Test SetFocusAnimationProperties does nothing when the root element is used without common element.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetFocusAnimationProperties006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a root element only, then use the root element and set properties
     * @tc.expected: the root render node is not updated
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto rootRenderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(true, rootRenderFocus));
    manager->SetUseRoot(true);
    manager->SetFocusAnimationProperties(RRECT_VALUE, FOCUS_COLOR_VALUE, OFFSET_VALUE, false);
    EXPECT_EQ(rootRenderFocus->rrect_, RRect());
}

/**
 * @tc.name: SetFocusAnimationProperties007
 * @tc.desc: Test SetFocusAnimationProperties when the top focus animation is destroyed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetFocusAnimationProperties007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a focus animation element, then destroy its render node and set properties
     * @tc.expected: nothing happens
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    RefPtr<RenderFocusAnimation> renderFocus;
    {
        renderFocus = MakeRenderFocusAnimation();
        auto element = MakeFocusAnimationElement(false, renderFocus);
        manager->PushFocusAnimationElement(element);
    }
    ASSERT_NE(renderFocus, nullptr);
    renderFocus = nullptr;
    manager->SetFocusAnimationProperties(RRECT_VALUE, FOCUS_COLOR_VALUE, OFFSET_VALUE, false);
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
}

/**
 * @tc.name: SetFocusAnimationProperties008
 * @tc.desc: Test SetFocusAnimationProperties keeps the common focus animation when the root one is destroyed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetFocusAnimationProperties008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a root element and a common element, then destroy the root render node
     * @tc.expected: the common focus animation is not cancelled
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderFocus = MakeRenderFocusAnimation();
    RefPtr<RenderFocusAnimation> rootRenderFocus;
    {
        rootRenderFocus = MakeRenderFocusAnimation();
        auto rootElement = MakeFocusAnimationElement(true, rootRenderFocus);
        manager->PushFocusAnimationElement(rootElement);
    }
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, renderFocus));
    manager->StartFocusAnimation();
    rootRenderFocus = nullptr;
    manager->SetUseRoot(true);
    manager->SetFocusAnimationProperties(RRECT_VALUE, FOCUS_COLOR_VALUE, OFFSET_VALUE, false);
    EXPECT_TRUE(renderFocus->isDisplay_);
    EXPECT_EQ(renderFocus->rrect_, RRect());
}

/**
 * @tc.name: SetFocusAnimationProperties009
 * @tc.desc: Test SetFocusAnimationProperties updates the root focus animation when the common one is destroyed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetFocusAnimationProperties009, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a root element and a common element, then destroy the common render node
     * @tc.expected: the root render node is updated
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    RefPtr<RenderFocusAnimation> renderFocus;
    {
        renderFocus = MakeRenderFocusAnimation();
        auto element = MakeFocusAnimationElement(false, renderFocus);
        manager->PushFocusAnimationElement(element);
    }
    auto rootRenderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(true, rootRenderFocus));
    renderFocus = nullptr;
    manager->SetUseRoot(true);
    manager->SetFocusAnimationProperties(RRECT_VALUE, FOCUS_COLOR_VALUE, OFFSET_VALUE, false);
    EXPECT_EQ(rootRenderFocus->rrect_, RRECT_VALUE);
}

/**
 * @tc.name: SetFocusAnimationProperties010
 * @tc.desc: Test SetFocusAnimationProperties displays the top focus animation for a key event.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetFocusAnimationProperties010, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a focus animation element and mark the focus change as key event
     * @tc.expected: the following properties are displayed with the indent state
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, renderFocus));
    manager->SetIsKeyEvent(true);
    manager->SetFocusAnimationProperties(RRECT_VALUE, FOCUS_COLOR_VALUE, OFFSET_VALUE, true);
    EXPECT_TRUE(renderFocus->isDisplay_);
    EXPECT_TRUE(renderFocus->isIndented_);

    /**
     * @tc.steps: step2. set properties with no indent
     * @tc.expected: the indent state is updated
     */
    manager->SetFocusAnimationProperties(OTHER_RRECT_VALUE, FOCUS_COLOR_VALUE, OTHER_OFFSET_VALUE, false);
    EXPECT_FALSE(renderFocus->isIndented_);
}

/**
 * @tc.name: SetFocusAnimationProperties011
 * @tc.desc: Test SetFocusAnimationProperties with clip rect when no focus animation element is pushed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetFocusAnimationProperties011, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a root element only and set properties with a clip rect
     * @tc.expected: the root render node is not updated
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto rootRenderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(true, rootRenderFocus));
    manager->SetUseRoot(true);
    manager->SetFocusAnimationProperties(RRECT_VALUE, FOCUS_COLOR_VALUE, OFFSET_VALUE, CLIP_RECT_VALUE);
    EXPECT_EQ(rootRenderFocus->rrect_, RRect());
}

/**
 * @tc.name: SetFocusAnimationProperties012
 * @tc.desc: Test SetFocusAnimationProperties with clip rect always updates the top focus animation.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetFocusAnimationProperties012, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a root element and a common element, then use the root element
     * @tc.expected: the common render node is updated instead of the root one
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderFocus = MakeRenderFocusAnimation();
    auto rootRenderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, renderFocus));
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(true, rootRenderFocus));
    manager->SetUseRoot(true);
    manager->SetFocusAnimationProperties(RRECT_VALUE, FOCUS_COLOR_VALUE, OFFSET_VALUE, CLIP_RECT_VALUE);
    EXPECT_EQ(renderFocus->rrect_, RRECT_VALUE);
    EXPECT_DOUBLE_EQ(renderFocus->offset_.GetX(), OFFSET_VALUE.GetX());
    EXPECT_EQ(rootRenderFocus->rrect_, RRect());
}

/**
 * @tc.name: SetFocusAnimationProperties013
 * @tc.desc: Test SetFocusAnimationProperties with clip rect when the top focus animation is destroyed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetFocusAnimationProperties013, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a focus animation element, then destroy its render node
     * @tc.expected: setting properties with a clip rect does nothing
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    RefPtr<RenderFocusAnimation> renderFocus;
    {
        renderFocus = MakeRenderFocusAnimation();
        auto element = MakeFocusAnimationElement(false, renderFocus);
        manager->PushFocusAnimationElement(element);
    }
    renderFocus = nullptr;
    manager->SetFocusAnimationProperties(RRECT_VALUE, FOCUS_COLOR_VALUE, OFFSET_VALUE, CLIP_RECT_VALUE);
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
}

/**
 * @tc.name: SetAvailableRect001
 * @tc.desc: Test the available rect is used as paint rect of the pushed focus animation.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetAvailableRect001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set an available rect and push a focus animation element
     * @tc.expected: the paint rect of the render node is the available rect
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderFocus = MakeRenderFocusAnimation();
    manager->SetAvailableRect(AVAILABLE_RECT_VALUE);
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, renderFocus));
    EXPECT_EQ(renderFocus->GetPaintRect(), AVAILABLE_RECT_VALUE);
}

/**
 * @tc.name: PushFocusAnimationElement001
 * @tc.desc: Test PushFocusAnimationElement with null element.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PushFocusAnimationElement001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a null element
     * @tc.expected: nothing is pushed
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    manager->PushFocusAnimationElement(nullptr);
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
}

/**
 * @tc.name: PushFocusAnimationElement002
 * @tc.desc: Test PushFocusAnimationElement with an element of another type.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PushFocusAnimationElement002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a shadow element
     * @tc.expected: nothing is pushed
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    manager->PushFocusAnimationElement(MakeShadowElement(AceType::MakeRefPtr<RenderShadow>()));
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
}

/**
 * @tc.name: PushFocusAnimationElement003
 * @tc.desc: Test PushFocusAnimationElement with an element which has no render node.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PushFocusAnimationElement003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a focus animation element without render node
     * @tc.expected: nothing is pushed
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false));
    manager->SetUseRoot(true);
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(true));
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
}

/**
 * @tc.name: PushFocusAnimationElement004
 * @tc.desc: Test PushFocusAnimationElement with an element whose render node is not a focus animation.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PushFocusAnimationElement004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a focus animation element holding a shadow render node
     * @tc.expected: nothing is pushed
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto element = MakeFocusAnimationElement(false);
    element->SetRenderNode(AceType::MakeRefPtr<RenderShadow>());
    manager->PushFocusAnimationElement(element);
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
}

/**
 * @tc.name: PushFocusAnimationElement005
 * @tc.desc: Test PushFocusAnimationElement pushes a common element to the focus animation stack.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PushFocusAnimationElement005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a common element and a root element
     * @tc.expected: the common element is the current focus animation
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderFocus = MakeRenderFocusAnimation();
    auto rootRenderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, renderFocus));
    EXPECT_EQ(manager->GetRenderFocusAnimation(), renderFocus);
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(true, rootRenderFocus));
    EXPECT_EQ(manager->GetRenderFocusAnimation(), renderFocus);
}

/**
 * @tc.name: PushFocusAnimationElement006
 * @tc.desc: Test PushFocusAnimationElement pushes a root element to the root focus animation stack.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PushFocusAnimationElement006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a root element only and use the root element
     * @tc.expected: there is no current focus animation
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderFocus = MakeRenderFocusAnimation();
    auto rootRenderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(true, rootRenderFocus));
    manager->SetUseRoot(true);
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);

    /**
     * @tc.steps: step2. push a common element
     * @tc.expected: the root element is the current focus animation
     */
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, renderFocus));
    EXPECT_EQ(manager->GetRenderFocusAnimation(), rootRenderFocus);
}

/**
 * @tc.name: PushFocusAnimationElement007
 * @tc.desc: Test PushFocusAnimationElement cancels the previous top focus animation.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PushFocusAnimationElement007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a common element, start it and push another one
     * @tc.expected: the previous top focus animation is cancelled
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto bottomRenderFocus = MakeRenderFocusAnimation();
    auto topRenderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, bottomRenderFocus));
    manager->StartFocusAnimation();
    ASSERT_TRUE(bottomRenderFocus->isDisplay_);
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, topRenderFocus));
    EXPECT_FALSE(bottomRenderFocus->isDisplay_);
    EXPECT_FALSE(topRenderFocus->isDisplay_);
}

/**
 * @tc.name: PushFocusAnimationElement008
 * @tc.desc: Test PushFocusAnimationElement cancels the previous top root focus animation.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PushFocusAnimationElement008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push two common elements, start them and push a root element
     * @tc.expected: the common focus animations keep displayed
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto bottomRenderFocus = MakeRenderFocusAnimation();
    auto topRenderFocus = MakeRenderFocusAnimation();
    auto rootRenderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, bottomRenderFocus));
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, topRenderFocus));
    manager->StartFocusAnimation();
    ASSERT_TRUE(topRenderFocus->isDisplay_);
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(true, rootRenderFocus));
    EXPECT_TRUE(topRenderFocus->isDisplay_);

    /**
     * @tc.steps: step2. start the root focus animation and push another root element
     * @tc.expected: the previous root focus animation is cancelled
     */
    rootRenderFocus->isDisplay_ = true;
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(true, MakeRenderFocusAnimation()));
    EXPECT_FALSE(rootRenderFocus->isDisplay_);
}

/**
 * @tc.name: PushFocusAnimationElement009
 * @tc.desc: Test PushFocusAnimationElement when the previous top focus animation is destroyed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PushFocusAnimationElement009, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push an element, destroy its render node and push a new element
     * @tc.expected: the new element is pushed
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    RefPtr<RenderFocusAnimation> expiredRenderFocus;
    {
        expiredRenderFocus = MakeRenderFocusAnimation();
        auto element = MakeFocusAnimationElement(false, expiredRenderFocus);
        manager->PushFocusAnimationElement(element);
    }
    expiredRenderFocus = nullptr;
    auto renderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, renderFocus));
    EXPECT_EQ(manager->GetRenderFocusAnimation(), renderFocus);
}

/**
 * @tc.name: PopFocusAnimationElement001
 * @tc.desc: Test PopFocusAnimationElement when no focus animation element is pushed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PopFocusAnimationElement001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. pop with an empty stack
     * @tc.expected: nothing happens
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    manager->PopFocusAnimationElement();
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
}

/**
 * @tc.name: PopFocusAnimationElement002
 * @tc.desc: Test PopFocusAnimationElement starts the focus animation below the popped one.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PopFocusAnimationElement002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push two elements and pop the top one
     * @tc.expected: the remaining focus animation becomes the current one and is started
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto bottomRenderFocus = MakeRenderFocusAnimation();
    auto topRenderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, bottomRenderFocus));
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, topRenderFocus));
    manager->PopFocusAnimationElement();
    EXPECT_EQ(manager->GetRenderFocusAnimation(), bottomRenderFocus);
    EXPECT_TRUE(bottomRenderFocus->isDisplay_);
}

/**
 * @tc.name: PopFocusAnimationElement003
 * @tc.desc: Test PopFocusAnimationElement does not start the focus animation when the root element is used.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PopFocusAnimationElement003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push two elements, use the root element and pop the top one
     * @tc.expected: the remaining focus animation is not started
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto bottomRenderFocus = MakeRenderFocusAnimation();
    auto rootRenderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, bottomRenderFocus));
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(true, rootRenderFocus));
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, MakeRenderFocusAnimation()));
    manager->SetUseRoot(true);
    manager->PopFocusAnimationElement();
    EXPECT_EQ(manager->GetRenderFocusAnimation(), rootRenderFocus);
    EXPECT_FALSE(bottomRenderFocus->isDisplay_);
}

/**
 * @tc.name: PopFocusAnimationElement004
 * @tc.desc: Test PopFocusAnimationElement until the stack is empty.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PopFocusAnimationElement004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push one element and pop it twice
     * @tc.expected: there is no focus animation left
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, MakeRenderFocusAnimation()));
    manager->PopFocusAnimationElement();
    manager->PopFocusAnimationElement();
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
}

/**
 * @tc.name: PopFocusAnimationElement005
 * @tc.desc: Test PopFocusAnimationElement when the focus animation below the popped one is destroyed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PopFocusAnimationElement005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push two elements, destroy the bottom render node and pop the top one
     * @tc.expected: there is no current focus animation
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    RefPtr<RenderFocusAnimation> bottomRenderFocus;
    {
        bottomRenderFocus = MakeRenderFocusAnimation();
        auto element = MakeFocusAnimationElement(false, bottomRenderFocus);
        manager->PushFocusAnimationElement(element);
    }
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, MakeRenderFocusAnimation()));
    bottomRenderFocus = nullptr;
    manager->PopFocusAnimationElement();
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
}

/**
 * @tc.name: PopRootFocusAnimationElement001
 * @tc.desc: Test PopRootFocusAnimationElement when no root focus animation element is pushed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PopRootFocusAnimationElement001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. pop the root stack with an empty one
     * @tc.expected: nothing happens
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    manager->PopRootFocusAnimationElement();
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
}

/**
 * @tc.name: PopRootFocusAnimationElement002
 * @tc.desc: Test PopRootFocusAnimationElement removes the root focus animation only.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PopRootFocusAnimationElement002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a common element and a root element, then pop the root element
     * @tc.expected: the root focus animation is removed, the common one is kept
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderFocus = MakeRenderFocusAnimation();
    auto rootRenderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, renderFocus));
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(true, rootRenderFocus));
    manager->SetUseRoot(true);
    ASSERT_EQ(manager->GetRenderFocusAnimation(), rootRenderFocus);
    manager->PopRootFocusAnimationElement();
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
    manager->SetUseRoot(false);
    EXPECT_EQ(manager->GetRenderFocusAnimation(), renderFocus);
}

/**
 * @tc.name: StartFocusAnimation001
 * @tc.desc: Test StartFocusAnimation when no focus animation element is pushed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, StartFocusAnimation001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. start with an empty stack
     * @tc.expected: nothing happens
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    manager->StartFocusAnimation();
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
}

/**
 * @tc.name: StartFocusAnimation002
 * @tc.desc: Test StartFocusAnimation starts the top focus animation only.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, StartFocusAnimation002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push two elements and start the focus animation
     * @tc.expected: only the top focus animation is displayed
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto bottomRenderFocus = MakeRenderFocusAnimation();
    auto topRenderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, bottomRenderFocus));
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, topRenderFocus));
    manager->StartFocusAnimation();
    EXPECT_FALSE(bottomRenderFocus->isDisplay_);
    EXPECT_TRUE(topRenderFocus->isDisplay_);
}

/**
 * @tc.name: StartFocusAnimation003
 * @tc.desc: Test StartFocusAnimation when the top focus animation is destroyed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, StartFocusAnimation003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push an element, destroy its render node and start the focus animation
     * @tc.expected: nothing happens
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    RefPtr<RenderFocusAnimation> renderFocus;
    {
        renderFocus = MakeRenderFocusAnimation();
        auto element = MakeFocusAnimationElement(false, renderFocus);
        manager->PushFocusAnimationElement(element);
    }
    renderFocus = nullptr;
    manager->StartFocusAnimation();
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
}

/**
 * @tc.name: StartFocusAnimation004
 * @tc.desc: Test StartFocusAnimation starts the top focus animation even when the root element is used.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, StartFocusAnimation004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a common element and a root element, then use the root element
     * @tc.expected: the common focus animation is started, the root one is not
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderFocus = MakeRenderFocusAnimation();
    auto rootRenderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, renderFocus));
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(true, rootRenderFocus));
    manager->SetUseRoot(true);
    manager->StartFocusAnimation();
    EXPECT_TRUE(renderFocus->isDisplay_);
    EXPECT_FALSE(rootRenderFocus->isDisplay_);
}

/**
 * @tc.name: StopFocusAnimation001
 * @tc.desc: Test StopFocusAnimation when no focus animation element is pushed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, StopFocusAnimation001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. stop with an empty stack
     * @tc.expected: nothing happens
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    manager->StopFocusAnimation();
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
}

/**
 * @tc.name: StopFocusAnimation002
 * @tc.desc: Test StopFocusAnimation stops the top focus animation only.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, StopFocusAnimation002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push two focus animations owning an animator and stop the focus animation
     * @tc.expected: only the animator of the top focus animation is stopped
     */
    SystemProperties::SetDeviceType(DeviceType::TV);
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto bottomRenderFocus = MakeRenderFocusAnimation();
    auto topRenderFocus = MakeRenderFocusAnimation();
    bottomRenderFocus->animator_ = AceType::MakeRefPtr<Animator>("bottomFocusAnimation");
    topRenderFocus->animator_ = AceType::MakeRefPtr<Animator>("topFocusAnimation");
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, bottomRenderFocus));
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, topRenderFocus));
    manager->StopFocusAnimation();
    EXPECT_EQ(bottomRenderFocus->animator_->GetStatus(), Animator::Status::IDLE);
    EXPECT_EQ(topRenderFocus->animator_->GetStatus(), Animator::Status::STOPPED);
}

/**
 * @tc.name: StopFocusAnimation003
 * @tc.desc: Test StopFocusAnimation when the top focus animation is destroyed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, StopFocusAnimation003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push an element, destroy its render node and stop the focus animation
     * @tc.expected: nothing happens
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    RefPtr<RenderFocusAnimation> renderFocus;
    {
        renderFocus = MakeRenderFocusAnimation();
        auto element = MakeFocusAnimationElement(false, renderFocus);
        manager->PushFocusAnimationElement(element);
    }
    renderFocus = nullptr;
    manager->StopFocusAnimation();
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
}

/**
 * @tc.name: CancelFocusAnimation001
 * @tc.desc: Test CancelFocusAnimation when no focus animation element is pushed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, CancelFocusAnimation001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. cancel with empty stacks
     * @tc.expected: nothing happens
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    manager->CancelFocusAnimation();
    manager->SetUseRoot(true);
    manager->CancelFocusAnimation();
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
}

/**
 * @tc.name: CancelFocusAnimation002
 * @tc.desc: Test CancelFocusAnimation cancels the top focus animation only.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, CancelFocusAnimation002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push two elements, start them and cancel the focus animation
     * @tc.expected: only the top focus animation is cancelled
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto bottomRenderFocus = MakeRenderFocusAnimation();
    auto topRenderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, bottomRenderFocus));
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, topRenderFocus));
    manager->StartFocusAnimation();
    ASSERT_TRUE(topRenderFocus->isDisplay_);
    manager->CancelFocusAnimation();
    EXPECT_FALSE(topRenderFocus->isDisplay_);
}

/**
 * @tc.name: CancelFocusAnimation003
 * @tc.desc: Test CancelFocusAnimation cancels the root focus animation when the root element is used.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, CancelFocusAnimation003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a common element and a root element, then use the root element
     * @tc.expected: the root focus animation is cancelled, the common one keeps displayed
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderFocus = MakeRenderFocusAnimation();
    auto rootRenderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, renderFocus));
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(true, rootRenderFocus));
    manager->StartFocusAnimation();
    rootRenderFocus->isDisplay_ = true;
    manager->SetUseRoot(true);
    manager->CancelFocusAnimation();
    EXPECT_FALSE(rootRenderFocus->isDisplay_);
    EXPECT_TRUE(renderFocus->isDisplay_);
}

/**
 * @tc.name: CancelFocusAnimation004
 * @tc.desc: Test CancelFocusAnimation does nothing when the root element is used but not pushed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, CancelFocusAnimation004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a common element only, then use the root element and cancel
     * @tc.expected: the common focus animation keeps displayed
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, renderFocus));
    manager->StartFocusAnimation();
    manager->SetUseRoot(true);
    manager->CancelFocusAnimation();
    EXPECT_TRUE(renderFocus->isDisplay_);
}

/**
 * @tc.name: CancelFocusAnimation005
 * @tc.desc: Test CancelFocusAnimation when the top focus animation is destroyed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, CancelFocusAnimation005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push an element, destroy its render node and cancel the focus animation
     * @tc.expected: nothing happens
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    RefPtr<RenderFocusAnimation> renderFocus;
    {
        renderFocus = MakeRenderFocusAnimation();
        auto element = MakeFocusAnimationElement(false, renderFocus);
        manager->PushFocusAnimationElement(element);
    }
    renderFocus = nullptr;
    manager->CancelFocusAnimation();
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
}

/**
 * @tc.name: GetRenderFocusAnimation001
 * @tc.desc: Test GetRenderFocusAnimation returns the top focus animation of the used stack.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, GetRenderFocusAnimation001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a common element and a root element
     * @tc.expected: the common focus animation is returned
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderFocus = MakeRenderFocusAnimation();
    auto rootRenderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, renderFocus));
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(true, rootRenderFocus));
    EXPECT_EQ(manager->GetRenderFocusAnimation(), renderFocus);

    /**
     * @tc.steps: step2. use the root element
     * @tc.expected: the root focus animation is returned
     */
    manager->SetUseRoot(true);
    EXPECT_EQ(manager->GetRenderFocusAnimation(), rootRenderFocus);
}

/**
 * @tc.name: GetRenderFocusAnimation002
 * @tc.desc: Test GetRenderFocusAnimation returns null when the root element is used but not pushed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, GetRenderFocusAnimation002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a common element only, then use the root element
     * @tc.expected: null is returned
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, renderFocus));
    manager->SetUseRoot(true);
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
}

/**
 * @tc.name: SetUseRoot001
 * @tc.desc: Test SetUseRoot cancels the root focus animation when the root element is no longer used.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetUseRoot001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a root element, display it and use the root element
     * @tc.expected: the root focus animation keeps displayed
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderFocus = MakeRenderFocusAnimation();
    auto rootRenderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, renderFocus));
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(true, rootRenderFocus));
    rootRenderFocus->isDisplay_ = true;
    manager->SetUseRoot(true);
    EXPECT_TRUE(rootRenderFocus->isDisplay_);
    EXPECT_EQ(manager->GetRenderFocusAnimation(), rootRenderFocus);

    /**
     * @tc.steps: step2. use the common element again
     * @tc.expected: the root focus animation is cancelled
     */
    manager->SetUseRoot(false);
    EXPECT_FALSE(rootRenderFocus->isDisplay_);
    EXPECT_EQ(manager->GetRenderFocusAnimation(), renderFocus);
}

/**
 * @tc.name: SetUseRoot002
 * @tc.desc: Test SetUseRoot with an empty root stack or a destroyed root focus animation.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetUseRoot002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. use the common element with an empty root stack
     * @tc.expected: nothing happens
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    manager->SetUseRoot(true);
    manager->SetUseRoot(false);
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);

    /**
     * @tc.steps: step2. push a root element, destroy its render node and use the common element
     * @tc.expected: nothing happens
     */
    RefPtr<RenderFocusAnimation> rootRenderFocus;
    {
        rootRenderFocus = MakeRenderFocusAnimation();
        auto rootElement = MakeFocusAnimationElement(true, rootRenderFocus);
        manager->PushFocusAnimationElement(rootElement);
    }
    rootRenderFocus = nullptr;
    manager->SetUseRoot(true);
    manager->SetUseRoot(false);
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
}

/**
 * @tc.name: SetIsKeyEvent001
 * @tc.desc: Test SetIsKeyEvent when no focus animation element is pushed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetIsKeyEvent001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. mark a key event with empty stacks
     * @tc.expected: nothing happens
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    manager->SetIsKeyEvent(true);
    manager->SetUseRoot(true);
    manager->SetIsKeyEvent(true);
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
}

/**
 * @tc.name: SetIsKeyEvent002
 * @tc.desc: Test SetIsKeyEvent marks the top focus animation only.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetIsKeyEvent002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push two elements and mark a key event
     * @tc.expected: only the top focus animation is marked
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto bottomRenderFocus = MakeRenderFocusAnimation();
    auto topRenderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, bottomRenderFocus));
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, topRenderFocus));
    manager->SetIsKeyEvent(true);
    EXPECT_FALSE(bottomRenderFocus->isKeyEvent_);
    EXPECT_TRUE(topRenderFocus->isKeyEvent_);

    /**
     * @tc.steps: step2. mark a pointer event
     * @tc.expected: the key event mark of the top focus animation is cleared
     */
    manager->SetIsKeyEvent(false);
    EXPECT_FALSE(topRenderFocus->isKeyEvent_);
}

/**
 * @tc.name: SetIsKeyEvent003
 * @tc.desc: Test SetIsKeyEvent marks the root focus animation when the root element is used.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetIsKeyEvent003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a common element and a root element, then use the root element
     * @tc.expected: only the root focus animation is marked
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderFocus = MakeRenderFocusAnimation();
    auto rootRenderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, renderFocus));
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(true, rootRenderFocus));
    manager->SetUseRoot(true);
    manager->SetIsKeyEvent(true);
    EXPECT_FALSE(renderFocus->isKeyEvent_);
    EXPECT_TRUE(rootRenderFocus->isKeyEvent_);
}

/**
 * @tc.name: SetIsKeyEvent004
 * @tc.desc: Test SetIsKeyEvent does nothing when the root element is used but not pushed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetIsKeyEvent004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a common element only, then use the root element and mark a key event
     * @tc.expected: the common focus animation is not marked
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderFocus = MakeRenderFocusAnimation();
    manager->PushFocusAnimationElement(MakeFocusAnimationElement(false, renderFocus));
    manager->SetUseRoot(true);
    manager->SetIsKeyEvent(true);
    EXPECT_FALSE(renderFocus->isKeyEvent_);
}

/**
 * @tc.name: SetIsKeyEvent005
 * @tc.desc: Test SetIsKeyEvent when the top focus animation is destroyed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetIsKeyEvent005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push an element, destroy its render node and mark a key event
     * @tc.expected: nothing happens
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    RefPtr<RenderFocusAnimation> renderFocus;
    {
        renderFocus = MakeRenderFocusAnimation();
        auto element = MakeFocusAnimationElement(false, renderFocus);
        manager->PushFocusAnimationElement(element);
    }
    renderFocus = nullptr;
    manager->SetIsKeyEvent(true);
    EXPECT_EQ(manager->GetRenderFocusAnimation(), nullptr);
}

/**
 * @tc.name: PushShadow001
 * @tc.desc: Test PushShadow ignores a null element.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PushShadow001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a null element
     * @tc.expected: nothing is pushed to the shadow stack
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    manager->PushShadow(nullptr);
    EXPECT_EQ(manager->shadowStack_.size(), 0);

    /**
     * @tc.steps: step2. push a shadow element, then set its properties
     * @tc.expected: the properties are set on the shadow pushed afterwards
     */
    SystemProperties::SetDeviceType(DeviceType::TV);
    auto renderShadow = AceType::MakeRefPtr<RenderShadow>();
    manager->PushShadow(MakeShadowElement(renderShadow));
    manager->SetShadowProperties(RRECT_VALUE, OFFSET_VALUE);
    EXPECT_TRUE(renderShadow->isDisplay_);
}

/**
 * @tc.name: PushShadow002
 * @tc.desc: Test PushShadow ignores an element of another type.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PushShadow002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a focus animation element, then set shadow properties
     * @tc.expected: nothing is pushed to the shadow stack
     */
    SystemProperties::SetDeviceType(DeviceType::TV);
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderFocus = MakeRenderFocusAnimation();
    manager->PushShadow(MakeFocusAnimationElement(false, renderFocus));
    manager->SetShadowProperties(RRECT_VALUE, OFFSET_VALUE);
    manager->CancelShadow();
    EXPECT_EQ(manager->shadowStack_.size(), 0);
    EXPECT_FALSE(renderFocus->isDisplay_);
}

/**
 * @tc.name: PushShadow003
 * @tc.desc: Test PushShadow ignores a shadow element which has no render node.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PushShadow003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a shadow element without render node, then set shadow properties
     * @tc.expected: nothing is pushed to the shadow stack
     */
    SystemProperties::SetDeviceType(DeviceType::TV);
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    manager->PushShadow(MakeShadowElement());
    manager->SetShadowProperties(RRECT_VALUE, OFFSET_VALUE);
    manager->SetShadowProperties(RRECT_VALUE, OFFSET_VALUE, CLIP_RECT_VALUE);
    manager->CancelShadow();
    EXPECT_EQ(manager->shadowStack_.size(), 0);
}

/**
 * @tc.name: PushShadow004
 * @tc.desc: Test PushShadow ignores a shadow element whose render node is not a shadow.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PushShadow004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a shadow element holding a focus animation render node
     * @tc.expected: nothing is pushed to the shadow stack
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto element = MakeShadowElement();
    element->SetRenderNode(MakeRenderFocusAnimation());
    manager->PushShadow(element);
    EXPECT_EQ(manager->shadowStack_.size(), 0);
}

/**
 * @tc.name: PushShadow005
 * @tc.desc: Test PushShadow pushes a shadow element to the shadow stack.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PushShadow005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a shadow element, then display it
     * @tc.expected: the shadow is displayed with its properties
     */
    SystemProperties::SetDeviceType(DeviceType::TV);
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderShadow = AceType::MakeRefPtr<RenderShadow>();
    manager->PushShadow(MakeShadowElement(renderShadow));
    manager->SetShadowProperties(RRECT_VALUE, OFFSET_VALUE);
    EXPECT_TRUE(renderShadow->isDisplay_);
    EXPECT_EQ(renderShadow->rrect_, RRECT_VALUE);
    EXPECT_DOUBLE_EQ(renderShadow->offset_.GetX(), OFFSET_VALUE.GetX());
}

/**
 * @tc.name: PopShadow001
 * @tc.desc: Test PopShadow with an empty shadow stack.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PopShadow001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. pop an empty shadow stack
     * @tc.expected: the shadow stack stays empty
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    manager->PopShadow();
    EXPECT_EQ(manager->shadowStack_.size(), 0);

    /**
     * @tc.steps: step2. push a shadow element and pop it, then set shadow properties
     * @tc.expected: the shadow stack is empty again and the popped shadow is not displayed
     */
    SystemProperties::SetDeviceType(DeviceType::TV);
    auto renderShadow = AceType::MakeRefPtr<RenderShadow>();
    manager->PushShadow(MakeShadowElement(renderShadow));
    manager->PopShadow();
    EXPECT_EQ(manager->shadowStack_.size(), 0);
    manager->SetShadowProperties(RRECT_VALUE, OFFSET_VALUE);
    EXPECT_FALSE(renderShadow->isDisplay_);
}

/**
 * @tc.name: PopShadow002
 * @tc.desc: Test PopShadow removes the top shadow of the stack.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, PopShadow002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a shadow element and pop it, then set shadow properties
     * @tc.expected: the shadow keeps its initial state
     */
    SystemProperties::SetDeviceType(DeviceType::TV);
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderShadow = AceType::MakeRefPtr<RenderShadow>();
    manager->PushShadow(MakeShadowElement(renderShadow));
    manager->PopShadow();
    manager->SetShadowProperties(RRECT_VALUE, OFFSET_VALUE);
    EXPECT_FALSE(renderShadow->isDisplay_);
    EXPECT_EQ(renderShadow->rrect_, RRect());
}

/**
 * @tc.name: SetShadowProperties001
 * @tc.desc: Test SetShadowProperties sets the properties of the top shadow.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetShadowProperties001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push two shadow elements and set shadow properties
     * @tc.expected: only the top shadow is updated
     */
    SystemProperties::SetDeviceType(DeviceType::TV);
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto bottomRenderShadow = AceType::MakeRefPtr<RenderShadow>();
    auto topRenderShadow = AceType::MakeRefPtr<RenderShadow>();
    manager->PushShadow(MakeShadowElement(bottomRenderShadow));
    manager->PushShadow(MakeShadowElement(topRenderShadow));
    manager->SetShadowProperties(RRECT_VALUE, OFFSET_VALUE);
    EXPECT_FALSE(bottomRenderShadow->isDisplay_);
    EXPECT_TRUE(topRenderShadow->isDisplay_);
    EXPECT_EQ(topRenderShadow->rrect_, RRECT_VALUE);
    EXPECT_DOUBLE_EQ(topRenderShadow->offset_.GetY(), OFFSET_VALUE.GetY());
}

/**
 * @tc.name: SetShadowProperties002
 * @tc.desc: Test SetShadowProperties when the top shadow is destroyed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetShadowProperties002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a shadow element, destroy its render node and set shadow properties
     * @tc.expected: nothing happens
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    RefPtr<RenderShadow> renderShadow;
    {
        renderShadow = AceType::MakeRefPtr<RenderShadow>();
        auto element = MakeShadowElement(renderShadow);
        manager->PushShadow(element);
    }
    renderShadow = nullptr;
    EXPECT_EQ(manager->shadowStack_.size(), 1);
    manager->SetShadowProperties(RRECT_VALUE, OFFSET_VALUE);
    manager->SetShadowProperties(RRECT_VALUE, OFFSET_VALUE, CLIP_RECT_VALUE);
    manager->CancelShadow();
    manager->PopShadow();
    EXPECT_EQ(manager->shadowStack_.size(), 0);
}

/**
 * @tc.name: SetShadowProperties003
 * @tc.desc: Test SetShadowProperties with a clip rect sets the clip rect of the top shadow.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, SetShadowProperties003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a shadow element and set shadow properties with a clip rect
     * @tc.expected: the shadow is displayed and clipped with the clip rect
     */
    SystemProperties::SetDeviceType(DeviceType::TV);
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto renderShadow = AceType::MakeRefPtr<RenderShadow>();
    manager->PushShadow(MakeShadowElement(renderShadow));
    manager->SetShadowProperties(RRECT_VALUE, OFFSET_VALUE, CLIP_RECT_VALUE);
    EXPECT_TRUE(renderShadow->isDisplay_);
    EXPECT_TRUE(renderShadow->isNeedClip_);
    EXPECT_EQ(renderShadow->clipRect_, CLIP_RECT_VALUE);
    EXPECT_EQ(renderShadow->rrect_, RRECT_VALUE);
}

/**
 * @tc.name: CancelShadow001
 * @tc.desc: Test CancelShadow cancels the top shadow only.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, CancelShadow001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push two displayed shadow elements and cancel the shadow
     * @tc.expected: only the top shadow is cancelled
     */
    SystemProperties::SetDeviceType(DeviceType::TV);
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    auto bottomRenderShadow = AceType::MakeRefPtr<RenderShadow>();
    auto topRenderShadow = AceType::MakeRefPtr<RenderShadow>();
    bottomRenderShadow->isDisplay_ = true;
    topRenderShadow->isDisplay_ = true;
    manager->PushShadow(MakeShadowElement(bottomRenderShadow));
    manager->PushShadow(MakeShadowElement(topRenderShadow));
    manager->CancelShadow();
    EXPECT_TRUE(bottomRenderShadow->isDisplay_);
    EXPECT_FALSE(topRenderShadow->isDisplay_);
}

/**
 * @tc.name: CancelShadow002
 * @tc.desc: Test CancelShadow when the top shadow is destroyed.
 * @tc.type: FUNC
 */
HWTEST_F(FocusAnimationManagerTest, CancelShadow002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push a shadow element, destroy its render node and cancel the shadow
     * @tc.expected: nothing happens
     */
    auto manager = AceType::MakeRefPtr<FocusAnimationManager>();
    RefPtr<RenderShadow> renderShadow;
    {
        renderShadow = AceType::MakeRefPtr<RenderShadow>();
        auto element = MakeShadowElement(renderShadow);
        manager->PushShadow(element);
    }
    renderShadow = nullptr;
    manager->CancelShadow();
    EXPECT_EQ(manager->shadowStack_.size(), 1);
}
} // namespace OHOS::Ace
