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

#include <string>

#include "base/geometry/calc_dimension.h"
#include "base/geometry/dimension.h"
#include "bridge/declarative_frontend/engine/jsi/js_ui_index.h"
#include "core/components/common/properties/color.h"
#include "core/components/common/properties/text_style.h"
#include "frameworks/bridge/declarative_frontend/engine/js_types.h"
#include "frameworks/bridge/declarative_frontend/jsview/js_container_span.h"
#include "test/mock/frameworks/bridge/js_frontend/engine/jsi/mock_ark_js_runtime.h"

using namespace testing::ext;

namespace OHOS::Ace::Framework {
namespace {
constexpr char BACKGROUND_COLOR_HEX[] = "#FF00FF00";
constexpr char BORDER_COLOR_HEX[] = "#FFFF0000";
constexpr char BORDER_WIDTH_STR[] = "10";
constexpr double BORDER_WIDTH_VALUE = 10.0;
constexpr double RADIUS_VALUE = 20.0;

// Only the keys that ParseTextBackgroundStyle reads through ArkUIIndex need to be
// registered in the string cache for these tests, kept as a data table instead of
// a function-like macro over ARK_UI_KEY.
struct IndexedCacheKey {
    const char* name;
    ArkUIIndex index;
};
constexpr IndexedCacheKey PARSED_STYLE_KEYS[] = {
    { "color", ArkUIIndex::COLOR },
    { "radius", ArkUIIndex::RADIUS },
    { "borderColor", ArkUIIndex::BORDER_COLOR },
    { "borderWidth", ArkUIIndex::BORDER_WIDTH },
};

JSRef<JSObject> MakeStyleObject(panda::ecmascript::EcmaVM* vm)
{
    return JsiRef<JsiObject>::Make(JsiObject(panda::ObjectRef::New(vm)));
}
} // namespace

class JSContainerSpanParseTest : public testing::Test {
public:
    void SetUp() override
    {
        panda::RuntimeOption option;
        option.SetLogLevel(panda::RuntimeOption::LOG_LEVEL::ERROR);
        vm_ = panda::JSNApi::CreateJSVM(option);
        ASSERT_NE(vm_, nullptr);
        SetMockEcmaVm(vm_);
        ASSERT_TRUE(panda::ExternalStringCache::RegisterStringCacheTable(vm_, cacheTableSize));
        for (const IndexedCacheKey& key : PARSED_STYLE_KEYS) {
            panda::ExternalStringCache::SetCachedString(vm_, key.name, static_cast<int32_t>(key.index));
        }
    }

    void TearDown() override
    {
        SetMockEcmaVm(nullptr);
        if (vm_ != nullptr) {
            panda::JSNApi::DestroyJSVM(vm_);
            vm_ = nullptr;
        }
    }

protected:
    static constexpr int32_t cacheTableSize = 100;
    panda::ecmascript::EcmaVM* vm_ = nullptr;
};

/**
 * @tc.name: TextBackgroundStyleBorderFamilyBattery001
 * @tc.desc: Test ParseTextBackgroundStyle with color/borderColor/borderWidth/radius set on the js object
 * @tc.target: js_container_span.cpp:75:0
 * @tc.target: js_container_span.cpp:78:0
 * @tc.type: FUNC
 */
HWTEST_F(JSContainerSpanParseTest, TextBackgroundStyleBorderFamilyBattery001, TestSize.Level1)
{
    // ===== 靶点 js_container_span.cpp:75 =====
    // ===== 靶点 js_container_span.cpp:78 =====
    panda::LocalScope scope(vm_);
    JSRef<JSObject> obj = MakeStyleObject(vm_);
    obj->SetProperty("color", std::string(BACKGROUND_COLOR_HEX));
    obj->SetProperty("borderColor", std::string(BORDER_COLOR_HEX));
    obj->SetProperty("borderWidth", std::string(BORDER_WIDTH_STR));
    obj->SetProperty("radius", RADIUS_VALUE);

    TextBackgroundStyle style = JSContainerSpan::ParseTextBackgroundStyle(obj, false);

    Color expectedBackground;
    ASSERT_TRUE(Color::ParseColorString(BACKGROUND_COLOR_HEX, expectedBackground));
    Color expectedBorder;
    ASSERT_TRUE(Color::ParseColorString(BORDER_COLOR_HEX, expectedBorder));
    EXPECT_EQ(style.backgroundColor.value_or(Color()), expectedBackground);
    EXPECT_EQ(style.borderColor.value_or(Color()), expectedBorder);
    EXPECT_EQ(style.borderWidth.value_or(Dimension()), Dimension(BORDER_WIDTH_VALUE, DimensionUnit::VP));
    ASSERT_TRUE(style.backgroundRadius.has_value());
    EXPECT_EQ(style.backgroundRadius->radiusTopLeft.value_or(Dimension()),
        Dimension(RADIUS_VALUE, DimensionUnit::VP));
    EXPECT_FALSE(style.backgroundRadius->multiValued);
}

/**
 * @tc.name: TextBackgroundStyleBorderAbsentBattery001
 * @tc.desc: Test ParseTextBackgroundStyle keeps defaults when border props are absent or not parsable
 * @tc.target: js_container_span.cpp:75:1
 * @tc.target: js_container_span.cpp:78:1
 * @tc.type: FUNC
 */
HWTEST_F(JSContainerSpanParseTest, TextBackgroundStyleBorderAbsentBattery001, TestSize.Level1)
{
    // ===== 靶点 js_container_span.cpp:75 =====
    // ===== 靶点 js_container_span.cpp:78 =====
    panda::LocalScope scope(vm_);
    JSRef<JSObject> emptyObj = MakeStyleObject(vm_);
    TextBackgroundStyle absent = JSContainerSpan::ParseTextBackgroundStyle(emptyObj, false);
    EXPECT_FALSE(absent.backgroundColor.has_value());
    EXPECT_FALSE(absent.borderColor.has_value());
    EXPECT_FALSE(absent.borderWidth.has_value());
    EXPECT_FALSE(absent.backgroundRadius.has_value());

    JSRef<JSObject> boolObj = MakeStyleObject(vm_);
    boolObj->SetProperty("borderColor", true);
    boolObj->SetProperty("borderWidth", false);
    TextBackgroundStyle unparsable = JSContainerSpan::ParseTextBackgroundStyle(boolObj, false);
    EXPECT_FALSE(unparsable.borderColor.has_value());
    EXPECT_FALSE(unparsable.borderWidth.has_value());
}
} // namespace OHOS::Ace::Framework
