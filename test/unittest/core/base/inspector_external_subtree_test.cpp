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

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <memory>
#include <string>
#include <vector>

#include "gtest/gtest.h"

#include "base/geometry/ng/rect_t.h"
#include "base/geometry/rect.h"
#include "base/json/json_util.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/inspector_external_subtree.h"
#include "core/components_ng/base/inspector_filter.h"
#include "core/components_ng/base/inspector_tree_provider_registry.h"
#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
// The external subtree source caps payloads at 4 MiB (excluding NUL); this is
// the size the oversize test allocates to exceed it.
constexpr size_t INSPECTOR_EXTERNAL_MAX_BYTES = 4194304;

// Getter callbacks follow the API memory contract: allocate the buffer with
// malloc(); the engine deep-copies and frees it after the call.
void GapPayloadFromUserData(void* userData, char** inspectorTree)
{
    const auto* payload = static_cast<const std::string*>(userData);
    if (payload == nullptr || payload->empty()) {
        *inspectorTree = nullptr;
        return;
    }
    size_t length = payload->size() + 1;
    char* buffer = static_cast<char*>(malloc(length));
    if (buffer == nullptr) {
        *inspectorTree = nullptr;
        return;
    }
    std::char_traits<char>::copy(buffer, payload->c_str(), length);
    *inspectorTree = buffer;
}

void GapPayloadNull(void* /*userData*/, char** inspectorTree)
{
    *inspectorTree = nullptr;
}

// Distinct getter with the same payload contract; used to register a second,
// independent getter on one node (registration order test). Keep an observable
// side effect so identical code folding cannot merge it with
// GapPayloadFromUserData into one address, which the registry would then treat
// as a re-registration of the same getter.
void GapPayloadFromUserDataAlt(void* userData, char** inspectorTree)
{
    static volatile int altCallCount = 0;
    altCallCount = altCallCount + 1;
    const auto* payload = static_cast<const std::string*>(userData);
    if (!payload || payload->empty()) {
        *inspectorTree = nullptr;
        return;
    }
    size_t length = payload->size() + 1;
    char* buffer = static_cast<char*>(malloc(length));
    if (!buffer) {
        *inspectorTree = nullptr;
        return;
    }
    std::char_traits<char>::copy(buffer, payload->c_str(), length);
    *inspectorTree = buffer;
}

void GapPayloadOversize(void* /*userData*/, char** inspectorTree)
{
    const size_t length = INSPECTOR_EXTERNAL_MAX_BYTES + 2;
    char* buffer = static_cast<char*>(malloc(length));
    if (buffer == nullptr) {
        *inspectorTree = nullptr;
        return;
    }
    // No NUL within the first MAX+1 bytes: strnlen() caps at MAX+1 -> oversize.
    std::fill_n(buffer, length - 1, 'a');
    buffer[length - 1] = '\0';
    *inspectorTree = buffer;
}

RefPtr<FrameNode> CreateHostNode(const char* tag, int32_t id)
{
    return FrameNode::CreateFrameNode(tag, id, AceType::MakeRefPtr<Pattern>());
}

// Registers a payload getter on the host, drives the public conversion entry
// point once, then unregisters. Returns the populated children array.
std::unique_ptr<JsonValue> SpliceOnce(
    const RefPtr<FrameNode>& host, std::string payload, const InspectorFilter& filter)
{
    auto jsonChildrenArray = JsonUtil::CreateArray(true);
    InspectorTreeProviderRegistry::Register(AceType::RawPtr(host), GapPayloadFromUserData, &payload);
    AppendExternalSubtreeToChildren(host, jsonChildrenArray, filter);
    InspectorTreeProviderRegistry::Unregister(AceType::RawPtr(host), GapPayloadFromUserData);
    return jsonChildrenArray;
}

std::unique_ptr<JsonValue> ItemAt(const std::unique_ptr<JsonValue>& array, int32_t index)
{
    if (array == nullptr) {
        return nullptr;
    }
    return array->GetArrayItem(index);
}

// Builds a self-nested external-format chain of `levels` objects (each with a
// single external child) wrapped in a JSON array of one element.
std::string BuildDeepExternalPayload(int levels)
{
    std::string node = R"({"elementId":100000,"componentType":"Leaf"})";
    for (int i = 0; i < levels; ++i) {
        node = "{\"elementId\":" + std::to_string(i) +
               ",\"componentType\":\"N\",\"children\":[" + node + "]}";
    }
    return "[" + node + "]";
}

// Counts the converted chain length starting at `node` following "$children".
int CountConvertedChain(const std::unique_ptr<JsonValue>& node)
{
    if (node == nullptr || !node->IsObject()) {
        return 0;
    }
    auto children = node->GetValue("$children");
    if (children == nullptr || !children->IsArray() || children->GetArraySize() == 0) {
        return 1;
    }
    return 1 + CountConvertedChain(children->GetArrayItem(0));
}
} // namespace

class InspectorExternalGapTest : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockPipelineContext::SetUp();
    }
    static void TearDownTestSuite()
    {
        MockPipelineContext::TearDown();
    }
    void SetUp() override
    {
        auto context = MockPipelineContext::GetCurrent();
        if (context != nullptr) {
            context->SetDensity(1.0);
            context->SetDisplayWindowRectInfo(Rect(0, 0, 0, 0));
        }
    }
};

/**
 * @tc.name: InspectorExternalGap001
 * @tc.desc: Null parent and a host without any registered getter both leave
 *           the children array untouched (early returns of
 *           AppendExternalSubtreeToChildren).
 * @tc.type: FUNC
 */
HWTEST_F(InspectorExternalGapTest, InspectorExternalGap001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise inspector external gap 001 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    InspectorFilter filter;
    auto nullArray = JsonUtil::CreateArray(true);
    RefPtr<UINode> nullParent;
    AppendExternalSubtreeToChildren(nullParent, nullArray, filter);
    EXPECT_EQ(nullArray->GetArraySize(), 0);

    auto host = CreateHostNode(V2::XCOMPONENT_ETS_TAG, 800001);
    auto array = JsonUtil::CreateArray(true);
    AppendExternalSubtreeToChildren(host, array, filter);
    EXPECT_EQ(array->GetArraySize(), 0);
}

/**
 * @tc.name: InspectorExternalGap002
 * @tc.desc: A Web-tag host is always routed to the (unit-test no-op) web
 *           splice, independent of the registered getter and of the filter's
 *           web flag, so nothing is appended in either flag state.
 * @tc.type: FUNC
 */
HWTEST_F(InspectorExternalGapTest, InspectorExternalGap002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise inspector external gap 002 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    std::string payload = R"([{"$type":"ShouldNotAppear","$ID":1}])";
    InspectorFilter webOff;
    auto webHost = CreateHostNode(V2::WEB_ETS_TAG, 800002);
    InspectorTreeProviderRegistry::Register(
        AceType::RawPtr(webHost), GapPayloadFromUserData, &payload);
    auto arrayOff = JsonUtil::CreateArray(true);
    AppendExternalSubtreeToChildren(webHost, arrayOff, webOff);
    EXPECT_EQ(arrayOff->GetArraySize(), 0);

    InspectorFilter webOn;
    webOn.SetWebEnable(true);
    auto arrayOn = JsonUtil::CreateArray(true);
    AppendExternalSubtreeToChildren(webHost, arrayOn, webOn);
    EXPECT_EQ(arrayOn->GetArraySize(), 0);
    InspectorTreeProviderRegistry::Unregister(AceType::RawPtr(webHost), nullptr);
}

/**
 * @tc.name: InspectorExternalGap003
 * @tc.desc: Null, empty and whitespace-only payloads short-circuit before any
 *           splice (null getter result, empty JSON string, invalid JSON).
 * @tc.type: FUNC
 */
HWTEST_F(InspectorExternalGapTest, InspectorExternalGap003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise inspector external gap 003 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    InspectorFilter filter;
    auto host = CreateHostNode(V2::XCOMPONENT_ETS_TAG, 800003);

    auto nullArray = JsonUtil::CreateArray(true);
    InspectorTreeProviderRegistry::Register(AceType::RawPtr(host), GapPayloadNull, nullptr);
    AppendExternalSubtreeToChildren(host, nullArray, filter);
    EXPECT_EQ(nullArray->GetArraySize(), 0);

    auto emptyArray = SpliceOnce(host, "", filter);
    EXPECT_EQ(emptyArray->GetArraySize(), 0);

    auto blankArray = SpliceOnce(host, "   ", filter);
    EXPECT_EQ(blankArray->GetArraySize(), 0);

    auto garbageArray = SpliceOnce(host, "not a json payload", filter);
    EXPECT_EQ(garbageArray->GetArraySize(), 0);
}

/**
 * @tc.name: InspectorExternalGap004
 * @tc.desc: Valid-but-non-array payloads (object, empty array) and arrays of
 *           non-object primitives: object is rejected, empty array appends
 *           nothing, primitives are spliced verbatim (non-object branch).
 * @tc.type: FUNC
 */
HWTEST_F(InspectorExternalGapTest, InspectorExternalGap004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise inspector external gap 004 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    InspectorFilter filter;
    auto host = CreateHostNode(V2::XCOMPONENT_ETS_TAG, 800004);

    auto objectArray = SpliceOnce(host, R"({"$type":"Single","$ID":1})", filter);
    EXPECT_EQ(objectArray->GetArraySize(), 0);

    auto emptyArrayPayload = SpliceOnce(host, "[]", filter);
    EXPECT_EQ(emptyArrayPayload->GetArraySize(), 0);

    auto primitiveArray = SpliceOnce(host, R"([123, "abc"])", filter);
    ASSERT_EQ(primitiveArray->GetArraySize(), 2);
    auto first = ItemAt(primitiveArray, 0);
    ASSERT_NE(first, nullptr);
    EXPECT_EQ(first->GetInt(), 123);
    auto second = ItemAt(primitiveArray, 1);
    ASSERT_NE(second, nullptr);
    EXPECT_EQ(second->GetString(), "abc");
}

/**
 * @tc.name: InspectorExternalGap005
 * @tc.desc: Per-item format detection: native "$type" schema (and objects
 *           carrying both "$type" and "elementId") is spliced verbatim, while
 *           elementId/componentType objects are converted; objects with none
 *           of those keys are spliced verbatim.
 * @tc.type: FUNC
 */
HWTEST_F(InspectorExternalGapTest, InspectorExternalGap005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise inspector external gap 005 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    InspectorFilter filter;
    auto host = CreateHostNode(V2::XCOMPONENT_ETS_TAG, 800005);
    std::string payload = R"([
        {"$type": "Text", "$ID": 1},
        {"elementId": 2, "componentType": "Btn"},
        {"$type": "NativeWithId", "elementId": 9},
        {"foo": "bar"}
    ])";
    auto array = SpliceOnce(host, payload, filter);
    ASSERT_EQ(array->GetArraySize(), 4);

    auto nativeItem = ItemAt(array, 0);
    ASSERT_NE(nativeItem, nullptr);
    EXPECT_EQ(nativeItem->GetString("$type"), "Text");
    EXPECT_EQ(nativeItem->GetInt("$ID", -1), 1);

    auto converted = ItemAt(array, 1);
    ASSERT_NE(converted, nullptr);
    EXPECT_EQ(converted->GetString("$type"), "Btn");
    EXPECT_EQ(converted->GetInt("$ID", -1), 2);
    EXPECT_FALSE(converted->Contains("elementId"));
    EXPECT_FALSE(converted->Contains("componentType"));

    // Has "$type" => treated as native even though elementId is present.
    auto nativeWithId = ItemAt(array, 2);
    ASSERT_NE(nativeWithId, nullptr);
    EXPECT_EQ(nativeWithId->GetString("$type"), "NativeWithId");
    EXPECT_FALSE(nativeWithId->Contains("$ID"));

    auto unknown = ItemAt(array, 3);
    ASSERT_NE(unknown, nullptr);
    EXPECT_EQ(unknown->GetString("foo"), "bar");
}

/**
 * @tc.name: InspectorExternalGap006
 * @tc.desc: Missing componentType yields empty "$type"; missing elementId
 *           yields "$ID" -1 (degradation branches of PutExternalNodeFields).
 * @tc.type: FUNC
 */
HWTEST_F(InspectorExternalGapTest, InspectorExternalGap006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise inspector external gap 006 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    InspectorFilter filter;
    auto host = CreateHostNode(V2::XCOMPONENT_ETS_TAG, 800006);
    std::string payload = R"([
        {"elementId":5},
        {"componentType":"Foo"}
    ])";
    auto array = SpliceOnce(host, payload, filter);
    ASSERT_EQ(array->GetArraySize(), 2);

    auto noType = ItemAt(array, 0);
    ASSERT_NE(noType, nullptr);
    EXPECT_EQ(noType->GetString("$type"), "");
    EXPECT_EQ(noType->GetInt("$ID", -1), 5);

    auto noId = ItemAt(array, 1);
    ASSERT_NE(noId, nullptr);
    EXPECT_EQ(noId->GetString("$type"), "Foo");
    EXPECT_EQ(noId->GetInt("$ID", -1), -1);
}

/**
 * @tc.name: InspectorExternalGap007
 * @tc.desc: screenRect conversion: object rect becomes "$rect", missing and
 *           non-object rects omit "$rect", partial rects default missing
 *           fields to 0 and negative values are preserved by ToBounds.
 * @tc.type: FUNC
 */
HWTEST_F(InspectorExternalGapTest, InspectorExternalGap007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise inspector external gap 007 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    InspectorFilter filter;
    auto host = CreateHostNode(V2::XCOMPONENT_ETS_TAG, 800007);
    std::string payload = R"([
        {"elementId": 10, "componentType": "A",
            "screenRect": {"x": 10.0, "y": 20.0, "width": 30.0, "height": 40.0}},
        {"elementId": 11, "componentType": "B"},
        {"elementId": 12, "componentType": "C", "screenRect": 5},
        {"elementId": 13, "componentType": "D", "screenRect": {"x": 5.0}},
        {"elementId": 14, "componentType": "E",
            "screenRect": {"x": -10.0, "y": -20.0, "width": -30.0, "height": -40.0}}
    ])";
    auto array = SpliceOnce(host, payload, filter);
    ASSERT_EQ(array->GetArraySize(), 5);

    auto full = ItemAt(array, 0);
    ASSERT_NE(full, nullptr);
    EXPECT_EQ(full->GetString("$rect"), "[10.00, 20.00],[40.00,60.00]");

    auto missing = ItemAt(array, 1);
    ASSERT_NE(missing, nullptr);
    EXPECT_FALSE(missing->Contains("$rect"));

    auto nonObject = ItemAt(array, 2);
    ASSERT_NE(nonObject, nullptr);
    EXPECT_FALSE(nonObject->Contains("$rect"));

    auto partial = ItemAt(array, 3);
    ASSERT_NE(partial, nullptr);
    EXPECT_EQ(partial->GetString("$rect"), "[5.00, 0.00],[5.00,0.00]");

    auto negative = ItemAt(array, 4);
    ASSERT_NE(negative, nullptr);
    EXPECT_TRUE(negative->Contains("$rect"));
    EXPECT_EQ(negative->GetString("$rect"), "[-10.00, -20.00],[-40.00,-60.00]");
}

/**
 * @tc.name: InspectorExternalGap008
 * @tc.desc: screenRect is screen-space and "$rect" is window-relative: the
 *           window origin is subtracted (px origin divided by density).
 * @tc.type: FUNC
 */
HWTEST_F(InspectorExternalGapTest, InspectorExternalGap008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise inspector external gap 008 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    context->SetDensity(2.0);
    context->SetDisplayWindowRectInfo(Rect(200, 400, 2000, 3000));

    InspectorFilter filter;
    auto host = CreateHostNode(V2::XCOMPONENT_ETS_TAG, 800008);
    std::string payload = R"([{"elementId": 15, "componentType": "A",
        "screenRect": {"x": 150.0, "y": 263.0, "width": 10.0, "height": 10.0}}])";
    auto array = SpliceOnce(host, payload, filter);
    ASSERT_EQ(array->GetArraySize(), 1);
    auto node = ItemAt(array, 0);
    ASSERT_NE(node, nullptr);
    // window vp origin = (200/2, 400/2) = (100, 200).
    EXPECT_EQ(node->GetString("$rect"), "[50.00, 63.00],[60.00,73.00]");
}

/**
 * @tc.name: InspectorExternalGap009
 * @tc.desc: Non-positive or NaN density falls back to 1.0 (no divide-by-zero);
 *           with density 0 the px origin is used unscaled.
 * @tc.type: FUNC
 */
HWTEST_F(InspectorExternalGapTest, InspectorExternalGap009, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise inspector external gap 009 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    context->SetDisplayWindowRectInfo(Rect(100, 200, 1000, 1000));
    std::string payload = R"([{"elementId": 16, "componentType": "A",
        "screenRect": {"x": 150.0, "y": 263.0, "width": 10.0, "height": 10.0}}])";
    InspectorFilter filter;
    auto host = CreateHostNode(V2::XCOMPONENT_ETS_TAG, 800009);

    context->SetDensity(0.0);
    auto zeroArray = SpliceOnce(host, payload, filter);
    ASSERT_EQ(zeroArray->GetArraySize(), 1);
    auto zeroNode = ItemAt(zeroArray, 0);
    ASSERT_NE(zeroNode, nullptr);
    EXPECT_EQ(zeroNode->GetString("$rect"), "[50.00, 63.00],[60.00,73.00]");

    context->SetDensity(-2.0);
    auto negArray = SpliceOnce(host, payload, filter);
    ASSERT_EQ(negArray->GetArraySize(), 1);
    auto negNode = ItemAt(negArray, 0);
    ASSERT_NE(negNode, nullptr);
    EXPECT_EQ(negNode->GetString("$rect"), "[50.00, 63.00],[60.00,73.00]");

    context->SetDensity(std::nan(""));
    auto nanArray = SpliceOnce(host, payload, filter);
    ASSERT_EQ(nanArray->GetArraySize(), 1);
    auto nanNode = ItemAt(nanArray, 0);
    ASSERT_NE(nanNode, nullptr);
    EXPECT_EQ(nanNode->GetString("$rect"), "[50.00, 63.00],[60.00,73.00]");
}

/**
 * @tc.name: InspectorExternalGap010
 * @tc.desc: attributes conversion: object attributes become "$attrs";
 *           non-object attributes and absent attributes omit "$attrs".
 * @tc.type: FUNC
 */
HWTEST_F(InspectorExternalGapTest, InspectorExternalGap010, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise inspector external gap 010 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    InspectorFilter filter;
    auto host = CreateHostNode(V2::XCOMPONENT_ETS_TAG, 800010);
    std::string payload = R"([
        {"elementId": 20, "componentType": "A", "attributes": {"a": 1, "text": "hi"}},
        {"elementId": 21, "componentType": "B", "attributes": 5},
        {"elementId": 22, "componentType": "C"}
    ])";
    auto array = SpliceOnce(host, payload, filter);
    ASSERT_EQ(array->GetArraySize(), 3);

    auto withAttrs = ItemAt(array, 0);
    ASSERT_NE(withAttrs, nullptr);
    auto attrs = withAttrs->GetValue("$attrs");
    ASSERT_NE(attrs, nullptr);
    EXPECT_EQ(attrs->GetInt("a", 0), 1);
    EXPECT_EQ(attrs->GetString("text"), "hi");

    auto badAttrs = ItemAt(array, 1);
    ASSERT_NE(badAttrs, nullptr);
    EXPECT_FALSE(badAttrs->Contains("$attrs"));

    auto noAttrs = ItemAt(array, 2);
    ASSERT_NE(noAttrs, nullptr);
    EXPECT_FALSE(noAttrs->Contains("$attrs"));
}

/**
 * @tc.name: InspectorExternalGap011
 * @tc.desc: children conversion: external children are recursively converted,
 *           native children spliced verbatim; empty and non-array children
 *           omit "$children".
 * @tc.type: FUNC
 */
HWTEST_F(InspectorExternalGapTest, InspectorExternalGap011, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise inspector external gap 011 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    InspectorFilter filter;
    auto host = CreateHostNode(V2::XCOMPONENT_ETS_TAG, 800011);
    std::string payload = R"([
        {"elementId": 30, "componentType": "Parent", "children": [
            {"elementId": 31, "componentType": "ExtChild"},
            {"$type": "NativeLeaf", "$ID": 32}
        ]},
        {"elementId": 33, "componentType": "EmptyChildren", "children": []},
        {"elementId": 34, "componentType": "BadChildren", "children": {"k": 1}}
    ])";
    auto array = SpliceOnce(host, payload, filter);
    ASSERT_EQ(array->GetArraySize(), 3);

    auto parent = ItemAt(array, 0);
    ASSERT_NE(parent, nullptr);
    auto children = parent->GetValue("$children");
    ASSERT_NE(children, nullptr);
    ASSERT_EQ(children->GetArraySize(), 2);
    auto extChild = children->GetArrayItem(0);
    ASSERT_NE(extChild, nullptr);
    EXPECT_EQ(extChild->GetString("$type"), "ExtChild");
    EXPECT_EQ(extChild->GetInt("$ID", -1), 31);
    auto nativeChild = children->GetArrayItem(1);
    ASSERT_NE(nativeChild, nullptr);
    EXPECT_EQ(nativeChild->GetString("$type"), "NativeLeaf");

    auto emptyChildren = ItemAt(array, 1);
    ASSERT_NE(emptyChildren, nullptr);
    EXPECT_FALSE(emptyChildren->Contains("$children"));

    auto badChildren = ItemAt(array, 2);
    ASSERT_NE(badChildren, nullptr);
    EXPECT_FALSE(badChildren->Contains("$children"));
}

/**
 * @tc.name: InspectorExternalGap012
 * @tc.desc: Deep chains are either converted up to the max conversion depth
 *           (128) or rejected wholesale when the linked cJSON parser rejects
 *           the nesting first; in no case does the conversion recurse without
 *           bound or emit more nodes than the depth cap.
 * @tc.type: FUNC
 */
HWTEST_F(InspectorExternalGapTest, InspectorExternalGap012, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise inspector external gap 012 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    InspectorFilter filter;
    auto host = CreateHostNode(V2::XCOMPONENT_ETS_TAG, 800012);
    const int inputLevels = 140;
    auto array = SpliceOnce(host, BuildDeepExternalPayload(inputLevels), filter);
    ASSERT_LE(array->GetArraySize(), 1);

    int chainLength = 0;
    if (array->GetArraySize() == 1) {
        auto root = ItemAt(array, 0);
        ASSERT_NE(root, nullptr);
        EXPECT_EQ(root->GetString("$type"), "N");
        chainLength = CountConvertedChain(root);
    }
    // Truncated near the 128-node depth cap (or dropped when the payload
    // cannot be parsed at all), strictly below the input depth.
    EXPECT_LT(chainLength, inputLevels);
    EXPECT_LE(chainLength, 130);
}

/**
 * @tc.name: InspectorExternalGap012b
 * @tc.desc: A deep chain that stays within the parser nesting limit is
 *           converted in full, proving the recursion covers the whole chain.
 * @tc.type: FUNC
 */
HWTEST_F(InspectorExternalGapTest, InspectorExternalGap012b, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise inspector external gap 012b and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    InspectorFilter filter;
    auto host = CreateHostNode(V2::XCOMPONENT_ETS_TAG, 8000121);
    const int inputLevels = 40;
    auto array = SpliceOnce(host, BuildDeepExternalPayload(inputLevels), filter);
    ASSERT_EQ(array->GetArraySize(), 1);

    auto root = ItemAt(array, 0);
    ASSERT_NE(root, nullptr);
    EXPECT_EQ(root->GetString("$type"), "N");
    // 40 wrapper nodes plus the leaf.
    EXPECT_EQ(CountConvertedChain(root), inputLevels + 1);
}

/**
 * @tc.name: InspectorExternalGap013
 * @tc.desc: Duplicate external nodes (same elementId) are both spliced: the
 *           splice path performs no de-duplication.
 * @tc.type: FUNC
 */
HWTEST_F(InspectorExternalGapTest, InspectorExternalGap013, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise inspector external gap 013 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    InspectorFilter filter;
    auto host = CreateHostNode(V2::XCOMPONENT_ETS_TAG, 800013);
    std::string payload = R"([
        {"elementId": 1, "componentType": "Dup"},
        {"elementId": 1, "componentType": "Dup"}
    ])";
    auto array = SpliceOnce(host, payload, filter);
    ASSERT_EQ(array->GetArraySize(), 2);
    for (int32_t index = 0; index < 2; ++index) {
        auto node = ItemAt(array, index);
        ASSERT_NE(node, nullptr);
        EXPECT_EQ(node->GetString("$type"), "Dup");
        EXPECT_EQ(node->GetInt("$ID", -1), 1);
    }
}

/**
 * @tc.name: InspectorExternalGap014
 * @tc.desc: An oversize provider payload (> 4 MiB) is skipped: the children
 *           array stays empty and nothing is spliced.
 * @tc.type: FUNC
 */
HWTEST_F(InspectorExternalGapTest, InspectorExternalGap014, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise inspector external gap 014 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    InspectorFilter filter;
    auto host = CreateHostNode(V2::XCOMPONENT_ETS_TAG, 800014);
    auto array = JsonUtil::CreateArray(true);
    InspectorTreeProviderRegistry::Register(AceType::RawPtr(host), GapPayloadOversize, nullptr);
    AppendExternalSubtreeToChildren(host, array, filter);
    EXPECT_EQ(array->GetArraySize(), 0);
    InspectorTreeProviderRegistry::Unregister(AceType::RawPtr(host), nullptr);
}

/**
 * @tc.name: InspectorExternalGap015
 * @tc.desc: Multiple getters on one host are spliced in registration order and
 *           their payloads concatenate.
 * @tc.type: FUNC
 */
HWTEST_F(InspectorExternalGapTest, InspectorExternalGap015, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise inspector external gap 015 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    InspectorFilter filter;
    auto host = CreateHostNode(V2::XCOMPONENT_ETS_TAG, 800015);
    std::string payloadA = R"([{"$type":"First","$ID":1}])";
    std::string payloadB = R"([{"$type":"Second","$ID":2}])";
    EXPECT_NE(GapPayloadFromUserData, GapPayloadFromUserDataAlt);
    InspectorTreeProviderRegistry::Register(AceType::RawPtr(host), GapPayloadFromUserData, &payloadA);
    InspectorTreeProviderRegistry::Register(AceType::RawPtr(host), GapPayloadFromUserDataAlt, &payloadB);

    auto array = JsonUtil::CreateArray(true);
    AppendExternalSubtreeToChildren(host, array, filter);
    ASSERT_EQ(array->GetArraySize(), 2);
    auto first = ItemAt(array, 0);
    ASSERT_NE(first, nullptr);
    EXPECT_EQ(first->GetString("$type"), "First");
    auto second = ItemAt(array, 1);
    ASSERT_NE(second, nullptr);
    EXPECT_EQ(second->GetString("$type"), "Second");

    InspectorTreeProviderRegistry::Unregister(AceType::RawPtr(host), nullptr);
}
} // namespace OHOS::Ace::NG
