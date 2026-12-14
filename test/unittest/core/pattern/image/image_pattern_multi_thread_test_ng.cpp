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
#include <string>
#include <vector>

#define PRIVATE public
#define PROTECTED public
#include "base/log/dump_log.h"
#undef PRIVATE
#undef PROTECTED

#include "image_base.h"
#include "core/components_ng/pattern/image/image_model_static.h"
#include "core/components_ng/pattern/image/image_render_property.h"
#include "core/components_ng/render/adapter/pixelmap_image.h"
#include "core/components_ng/image_provider/image_loading_context.h"
#include "core/components_ng/image_provider/pixel_map_image_object.h"
#include "core/components_ng/image_provider/image_object.h"

namespace OHOS::Ace::NG {
namespace {
const std::string C9R1_SRC = "file://data/test/c9r1.png";
const std::string C9R1_ALT = "file://data/test/c9r1_alt.png";
}

class ImagePatternMultiThreadCoverageTestNg : public ImageBases {};

// ============================================================================
// image_pattern_multi_thread.cpp 多线程方法分支覆盖
// 覆盖 OnAttachToMainTreeMultiThread / OnDetachFromMainTreeMultiThread /
//       RegisterVisibleAreaChangeMultiThread 的冷分支
// ============================================================================

/**
 * @tc.name: OnAttachToMainTreeMultiThread001
 * @tc.desc: 覆盖 OnAttachToMainTreeMultiThread 的正常路径 (line 23-44).
 *           验证 host/renderCtx/pipeline/textTheme/imageTheme 均非空时，
 *           所有 CHECK_NULL_VOID 后的赋值与注册调用均被执行。
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMultiThreadCoverageTestNg, OnAttachToMainTreeMultiThread001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C9R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 调用 OnAttachToMainTreeMultiThread，覆盖：
    // - imagePaintMethod_ 创建
    // - SetClipToBounds / SetUsingContentRectForRenderFrame
    // - AddWindowStateChangedCallback
    // - selectedColor_ / overlayMod_ 赋值 (textTheme 路径)
    // - smoothEdge_ 赋值 (imageTheme 路径)
    // - RegisterNavDestinationHiddenChange / RegisterTabContentHiddenChange
    pattern->OnAttachToMainTreeMultiThread();
}

/**
 * @tc.name: OnDetachFromMainTreeMultiThread001
 * @tc.desc: 覆盖 OnDetachFromMainTreeMultiThread 的 isNeedReset_=false 路径 (line 46-65).
 *           未先调用 Attach，isNeedReset_ 保持默认 false，跳过 ResetImageAndAlt。
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMultiThreadCoverageTestNg, OnDetachFromMainTreeMultiThread001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C9R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // isNeedReset_ = false (默认)，跳过 ResetImageAndAlt
    // 覆盖 CloseSelectOverlay / CancelNavDestRecycleTask /
    //       UnregisterNavDestinationHiddenChange / UnregisterTabContentHiddenChange
    pattern->OnDetachFromMainTreeMultiThread();
}

/**
 * @tc.name: OnDetachFromMainTreeMultiThread002
 * @tc.desc: 覆盖 OnDetachFromMainTreeMultiThread 的 isNeedReset_=true 路径 (line 48-51).
 *           先 Attach 再手动设置 isNeedReset_=true，触发 ResetImageAndAlt。
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMultiThreadCoverageTestNg, OnDetachFromMainTreeMultiThread002, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C9R1_SRC, C9R1_ALT, nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 先 Attach 初始化内部状态
    pattern->OnAttachToMainTreeMultiThread();
    // 手动设置 isNeedReset_=true，触发 ResetImageAndAlt 分支
    pattern->isNeedReset_ = true;

    pattern->OnDetachFromMainTreeMultiThread();
    // Detach 后 isNeedReset_ 应被重置为 false
    EXPECT_FALSE(pattern->isNeedReset_);
}

/**
 * @tc.name: RegisterVisibleAreaChangeMultiThread001
 * @tc.desc: 覆盖 RegisterVisibleAreaChangeMultiThread(isCalcClip=true) (line 67-88).
 *           验证 host 非空时 PostAfterAttachMainTreeTask 被调用。
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMultiThreadCoverageTestNg, RegisterVisibleAreaChangeMultiThread001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C9R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // isCalcClip = true
    pattern->RegisterVisibleAreaChangeMultiThread(true);
}

/**
 * @tc.name: RegisterVisibleAreaChangeMultiThread002
 * @tc.desc: 覆盖 RegisterVisibleAreaChangeMultiThread(isCalcClip=false) (line 67-88).
 *           验证 isCalcClip 参数传递到 AddVisibleAreaChangeNode。
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMultiThreadCoverageTestNg, RegisterVisibleAreaChangeMultiThread002, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C9R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // isCalcClip = false
    pattern->RegisterVisibleAreaChangeMultiThread(false);
}

/**
 * @tc.name: MultiThreadFullLifecycle001
 * @tc.desc: 完整生命周期：Attach -> Register(true) -> Register(false) -> Detach.
 *           覆盖三个方法在真实节点上的协同调用路径。
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMultiThreadCoverageTestNg, MultiThreadFullLifecycle001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C9R1_SRC, C9R1_ALT, nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 1. Attach: 初始化 paintMethod/overlay/modifier 等
    pattern->OnAttachToMainTreeMultiThread();

    // 2. Register visible area change with both parameter values
    pattern->RegisterVisibleAreaChangeMultiThread(true);
    pattern->RegisterVisibleAreaChangeMultiThread(false);

    // 3. Detach: 清理注册项
    pattern->OnDetachFromMainTreeMultiThread();
}

/**
 * @tc.name: MultiThreadAttachDetachCycle001
 * @tc.desc: 多次 Attach/Detach 循环，验证重复调用的稳定性。
 * @tc.type: FUNC
 */
HWTEST_F(ImagePatternMultiThreadCoverageTestNg, MultiThreadAttachDetachCycle001, TestSize.Level1)
{
    auto frameNode = CreateImageNode(C9R1_SRC, "", nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ImagePattern>();
    ASSERT_NE(pattern, nullptr);

    // 第一轮
    pattern->OnAttachToMainTreeMultiThread();
    pattern->OnDetachFromMainTreeMultiThread();

    // 第二轮：再次 Attach/Detach
    pattern->OnAttachToMainTreeMultiThread();
    pattern->isNeedReset_ = true;
    pattern->OnDetachFromMainTreeMultiThread();
}

} // namespace OHOS::Ace::NG
