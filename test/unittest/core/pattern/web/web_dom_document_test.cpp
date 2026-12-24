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
#include <shared_mutex>
#include <utility>

#include "gtest/gtest.h"

#include "base/json/json_util.h"

#define private public
#include "core/components_ng/pattern/web/web_dom_document.h"
#undef private

using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr char INITIAL_DOM[] = R"({
    "$attrs": {"url": "https://example.com", "title": "Example"},
    "$child": {"$ID": 1, "$type": "body", "$children": [
        {"$ID": 2, "$type": "img", "$attrs": {"src": "old.png"}}
    ]}
})";

class TrackedSnapshot final : public JsonValue {
public:
    explicit TrackedSnapshot(JsonObject* object) : JsonValue(object, true) {}

    ~TrackedSnapshot() override
    {
        // The child borrows its attributes from the JSON tree released by the base destructor.
        EXPECT_TRUE(child.expired());
    }

    std::weak_ptr<WebDomNode> child;
};
} // namespace

class WebDomDocumentTest : public testing::Test {
protected:
    WebDomDocument document_;

    void ExpectEmptyDocument()
    {
        EXPECT_FALSE(document_.IsValid());
        EXPECT_EQ(document_.snapshot_, nullptr);
        EXPECT_EQ(document_.root_, nullptr);
        EXPECT_TRUE(document_.idToNodeMap_.empty());
        EXPECT_EQ(document_.active_, nullptr);
        EXPECT_TRUE(document_.GetUrl().empty());
        EXPECT_TRUE(document_.GetTitle().empty());
        EXPECT_EQ(document_.GetNodeById(1), nullptr);
        EXPECT_EQ(document_.GetNodeById(2), nullptr);
        auto children = document_.ExportToJson();
        ASSERT_NE(children, nullptr);
        EXPECT_EQ(children->GetArraySize(), 0);
    }
};

/**
 * @tc.name: CreateFromJsonObject_ReleaseNodesBeforeSnapshot
 * @tc.desc: Replacing the snapshot releases both the tree and the node index before their backing JSON.
 * @tc.type: FUNC
 */
HWTEST_F(WebDomDocumentTest, CreateFromJsonObject_ReleaseNodesBeforeSnapshot, TestSize.Level1)
{
    auto json = JsonUtil::ParseJsonString(INITIAL_DOM);
    ASSERT_NE(json, nullptr);
    auto snapshot = std::make_unique<TrackedSnapshot>(json->ReleaseJsonObject());
    auto* tracked = snapshot.get();
    document_.CreateFromJsonObject(std::move(snapshot));
    ASSERT_EQ(document_.snapshot_.get(), tracked);
    auto child = document_.idToNodeMap_.find(2);
    ASSERT_NE(child, document_.idToNodeMap_.end());
    tracked->child = child->second;
    ASSERT_FALSE(tracked->child.expired());

    document_.CreateFromJsonString(R"({"$child":{"$ID":3,"$type":"div"}})");
    ASSERT_TRUE(document_.IsValid());
    EXPECT_NE(document_.GetNodeById(3), nullptr);
}

/**
 * @tc.name: CreateFromJsonString_InvalidReplacement
 * @tc.desc: Invalid snapshots must clear the previous tree and its metadata.
 * @tc.type: FUNC
 */
HWTEST_F(WebDomDocumentTest, CreateFromJsonString_InvalidReplacement, TestSize.Level1)
{
    for (const auto* input : { "invalid json", "[]", R"({"$attrs":{"title":"Orphan"}})", R"({"$child":[]})" }) {
        SCOPED_TRACE(input);
        document_.CreateFromJsonString(INITIAL_DOM);
        ASSERT_TRUE(document_.IsValid());
        ASSERT_EQ(document_.GetImageUrlById(2), "old.png");

        document_.CreateFromJsonString(input);
        ExpectEmptyDocument();
    }
}

/**
 * @tc.name: CreateFromJsonObject_NullAndRecovery
 * @tc.desc: A null snapshot clears the document and a later valid snapshot restores it.
 * @tc.type: FUNC
 */
HWTEST_F(WebDomDocumentTest, CreateFromJsonObject_NullAndRecovery, TestSize.Level1)
{
    document_.CreateFromJsonString(INITIAL_DOM);
    ASSERT_TRUE(document_.IsValid());
    document_.CreateFromJsonObject(nullptr);
    ExpectEmptyDocument();

    document_.CreateFromJsonObject(JsonUtil::ParseJsonString(INITIAL_DOM));
    ASSERT_TRUE(document_.IsValid());
    EXPECT_EQ(document_.GetUrl(), "https://example.com");
    EXPECT_EQ(document_.GetTitle(), "Example");
    EXPECT_EQ(document_.GetImageUrlById(2), "old.png");
}

/**
 * @tc.name: CreateFromJsonObject_ReplaceAndScroll
 * @tc.desc: Only the new tree remains accessible and its attributes survive a scroll update.
 * @tc.type: FUNC
 */
HWTEST_F(WebDomDocumentTest, CreateFromJsonObject_ReplaceAndScroll, TestSize.Level1)
{
    document_.CreateFromJsonString(INITIAL_DOM);
    ASSERT_TRUE(document_.IsValid());
    document_.CreateFromJsonObject(JsonUtil::ParseJsonString(R"({
        "$child": {"$ID": 3, "$type": "div", "y": 20,
            "$attrs": {"scrollLeft": 0, "scrollTop": 5, "xpath": "/div"}}
    })"));
    ASSERT_TRUE(document_.IsValid());
    EXPECT_TRUE(document_.GetUrl().empty());
    EXPECT_TRUE(document_.GetTitle().empty());
    EXPECT_EQ(document_.GetNodeById(1), nullptr);
    EXPECT_EQ(document_.GetNodeById(2), nullptr);

    document_.UpdateScrollInfoFromJsonString(R"({"$ID":3,"scrollTop":15})");
    auto node = document_.GetNodeById(3);
    ASSERT_NE(node, nullptr);
    EXPECT_FLOAT_EQ(node->rect.GetY(), 10.0f);
    EXPECT_EQ(document_.GetXpathById(3), "/div");
}
} // namespace OHOS::Ace::NG
