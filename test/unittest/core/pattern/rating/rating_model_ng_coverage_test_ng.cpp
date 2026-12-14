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

#include <cmath>
#include <cstdint>
#include <string>

#include "gtest/gtest.h"
#define private public
#define protected public

#include "base/memory/ace_type.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/rating/rating_model_ng.h"
#include "core/components_ng/pattern/rating/rating_pattern.h"
#include "core/common/resource/resource_manager.h"
#include "core/common/resource/resource_object.h"
#include "core/common/resource/resource_parse_utils.h"
#include "core/components/rating/rating_theme.h"
#include "core/components/theme/icon_theme.h"
#include "test/mock/frameworks/core/common/mock_resource_adapter_v2.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/common/mock_container.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr double COV_SCORE_A = 3.0;
constexpr double COV_SCORE_B = 5.0;
const std::string COV_SRC = "resource://test";
constexpr int32_t COV_API_TARGET_VERSION = 12;
} // namespace

class RatingModelNgCovTest : public testing::Test {
public:
    static void SetUpTestCase()
    {
        MockPipelineContext::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            if (type == RatingTheme::TypeId()) {
                return AceType::MakeRefPtr<RatingTheme>();
            } else if (type == IconTheme::TypeId()) {
                return AceType::MakeRefPtr<IconTheme>();
            }
            return nullptr;
        });
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly([](ThemeType type, int32_t) -> RefPtr<Theme> {
            if (type == RatingTheme::TypeId()) {
                return AceType::MakeRefPtr<RatingTheme>();
            } else if (type == IconTheme::TypeId()) {
                return AceType::MakeRefPtr<IconTheme>();
            }
            return nullptr;
        });
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
        MockContainer::SetUp();
        MockContainer::Current()->SetApiTargetVersion(COV_API_TARGET_VERSION);
    }
    static void TearDownTestCase()
    {
        MockContainer::Current()->SetApiTargetVersion(0);
        MockPipelineContext::GetCurrent()->themeManager_ = nullptr;
        MockContainer::TearDown();
        MockPipelineContext::TearDown();
    }
};

/**
 * @tc.name: RatingModelNgSetSrcNullResObj001
 * @tc.desc: Cover SetForegroundSrc/SetSecondarySrc/SetBackgroundSrc null-resObj branches (L242/L262/L282)
 * @tc.type: FUNC
 */
HWTEST_F(RatingModelNgCovTest, RatingModelNgSetSrcNullResObj001, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create(COV_SCORE_A, false);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    RefPtr<ResourceObject> nullResObj;  // nullptr

    // flag=false + resObj=nullptr -> if(!resObj) true branch (uses value string directly).
    RatingModelNG::SetForegroundSrc(frameNode, COV_SRC, false, nullResObj);
    RatingModelNG::SetSecondarySrc(frameNode, COV_SRC, false, nullResObj);
    RatingModelNG::SetBackgroundSrc(frameNode, COV_SRC, false, nullResObj);

    auto layoutProp = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    EXPECT_TRUE(layoutProp->HasForegroundImageSourceInfo());
    EXPECT_TRUE(layoutProp->HasSecondaryImageSourceInfo());
    EXPECT_TRUE(layoutProp->HasBackgroundImageSourceInfo());
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: RatingModelNgStringTypeToStr001
 * @tc.desc: Cover StringTypeToStr switch cases (BACKGROUND/FOREGROUND/SECONDARY)
 * @tc.type: FUNC
 */
HWTEST_F(RatingModelNgCovTest, RatingModelNgStringTypeToStr001, TestSize.Level1)
{
    EXPECT_EQ(RatingModelNG::StringTypeToStr(RatingUriType::BACKGROUND_URI), "BackgroundUri");
    EXPECT_EQ(RatingModelNG::StringTypeToStr(RatingUriType::FOREGROUND_URI), "ForegroundUri");
    EXPECT_EQ(RatingModelNG::StringTypeToStr(RatingUriType::SECONDARY_URI), "SecondaryUri");
}

/**
 * @tc.name: RatingModelNgGetResMediaPath001
 * @tc.desc: Cover GetResMediaPath RAWFILE + params branch (L44 true, L45 true, L46) and the
 *           non-null resObj path (L139 false). Mirrors SetForegroundSrc_WithResourceObj setup.
 * @tc.type: FUNC
 */
HWTEST_F(RatingModelNgCovTest, RatingModelNgGetResMediaPath001, TestSize.Level1)
{
    const int32_t resId = 200;
    const std::string bundle = "com.cov.test";
    const std::string module = "entry";
    AddMockResourceData(resId, std::string("/cov/rawfile.png"));
    auto mockAdapter = AceType::MakeRefPtr<MockResourceAdapterV2>();
    RefPtr<ResourceAdapter> adapter = mockAdapter;
    ResourceManager::GetInstance().AddResourceAdapter(bundle, module, 0, adapter, true);

    RatingModelNG rating;
    rating.Create(COV_SCORE_A, false);
    std::vector<ResourceObjectParams> params;
    ResourceObjectParams p;
    p.value = "rawfile_name";            // params[0].value has_value -> L44 true
    params.push_back(p);
    auto resObj = AceType::MakeRefPtr<ResourceObject>(
        resId, static_cast<int32_t>(ResourceType::RAWFILE), params, bundle, module, 0);
    // resObj non-null -> enters GetResMediaPath; RAWFILE + params -> L44 true, L45 true, L46 GetRawfile.
    rating.SetForegroundSrc("", false, resObj);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProp = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    EXPECT_TRUE(layoutProp->HasForegroundImageSourceInfo());

    ResourceManager::GetInstance().RemoveResourceAdapter(bundle, module, 0);
    ResetMockResourceData();
}

/**
 * @tc.name: RatingModelNgGetResMediaPath002
 * @tc.desc: Cover GetResMediaPath STRING + id==-1 + params branch (L44 true, L45 false, L48,
 *           L51 true, L52 true, L53 GetStringByName).
 * @tc.type: FUNC
 */
HWTEST_F(RatingModelNgCovTest, RatingModelNgGetResMediaPath002, TestSize.Level1)
{
    const std::string bundle = "com.cov.test2";
    const std::string module = "entry";
    AddMockResourceDataByName(std::string("str_name"), std::string("/cov/str.png"));
    auto mockAdapter = AceType::MakeRefPtr<MockResourceAdapterV2>();
    RefPtr<ResourceAdapter> adapter = mockAdapter;
    ResourceManager::GetInstance().AddResourceAdapter(bundle, module, 0, adapter, true);

    RatingModelNG rating;
    rating.Create(COV_SCORE_A, false);
    std::vector<ResourceObjectParams> params;
    ResourceObjectParams p;
    p.value = "str_name";                // params[0].value has_value
    params.push_back(p);
    // id==-1 + STRING + params -> L52 true -> GetStringByName.
    auto resObj = AceType::MakeRefPtr<ResourceObject>(
        -1, static_cast<int32_t>(ResourceType::STRING), params, bundle, module, 0);
    rating.SetForegroundSrc("", false, resObj);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProp = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    EXPECT_TRUE(layoutProp->HasForegroundImageSourceInfo());

    ResourceManager::GetInstance().RemoveResourceAdapter(bundle, module, 0);
    ResetMockResourceData();
}

/**
 * @tc.name: RatingModelNgSetRatingScoreStatic001
 * @tc.desc: Cover SetRatingScoreStatic L94 true branch via CreateRating (calls Static) + second Static call.
 * @tc.type: FUNC
 */
HWTEST_F(RatingModelNgCovTest, RatingModelNgSetRatingScoreStatic001, TestSize.Level1)
{
    // CreateRating calls SetRatingScoreStatic(COV_SCORE_A) (first call, HasRatingScore=false -> L94 false).
    RatingModelNG rating;
    rating.CreateRating(COV_SCORE_A, false);
    // Second static call with a different value -> HasRatingScore=true && !NearEqual -> L94 true.
    RatingModelNG::SetRatingScoreStatic(COV_SCORE_B);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintProp = frameNode->GetPaintProperty<RatingRenderProperty>();
    ASSERT_NE(paintProp, nullptr);
    EXPECT_DOUBLE_EQ(paintProp->GetRatingScore().value_or(-1.0), COV_SCORE_B);
    ViewStackProcessor::GetInstance()->Finish();
}
} // namespace OHOS::Ace::NG
