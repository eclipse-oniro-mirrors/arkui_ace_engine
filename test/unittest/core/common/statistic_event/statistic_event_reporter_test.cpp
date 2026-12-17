/*
 * Copyright (c) 2025 iSoftStone Information Technology (Group) Co.,Ltd.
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

#include <thread>
#include <vector>

#define protected public
#define private public

#include "core/common/ace_application_info.h"
#include "core/common/statistic_event_reporter.h"
#include "core/components_ng/base/frame_node.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "adapter/ohos/services/uiservice/include/material_statistic_event.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace {
namespace {
constexpr int32_t MAX_PENDING_EVENT_COUNT = 20;
}
class StatisticEventReporterTest : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
};

void StatisticEventReporterTest::SetUpTestSuite()
{
}

void StatisticEventReporterTest::TearDownTestSuite()
{
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test ConvertToEventName
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, ConvertToEventName001, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);
    StatisticEventInfo event = reporter->ConvertToEvent(StatisticEventType::FA_APP_START);
    EXPECT_EQ(event.subEventName, "FA_APP_START");
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test ConvertToEventName of XCOMPONENT
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, ConvertToEventName002, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);
    StatisticEventInfo event = reporter->ConvertToEvent(StatisticEventType::XCOMPONENT_TYPE_USE_STRING);
    EXPECT_EQ(event.eventName, "XCOMPONENT");
    EXPECT_EQ(event.subEventName, "TYPE_USE_STRING");

    event = reporter->ConvertToEvent(StatisticEventType::XCOMPONENT_SET_SURFACE_SIZE);
    EXPECT_EQ(event.eventName, "XCOMPONENT");
    EXPECT_EQ(event.subEventName, "SET_SURFACE_SIZE");

    event = reporter->ConvertToEvent(StatisticEventType::XCOMPONENT_TYPE_COMPONENT);
    EXPECT_EQ(event.eventName, "XCOMPONENT");
    EXPECT_EQ(event.subEventName, "TYPE_COMPONENT");

    event = reporter->ConvertToEvent(StatisticEventType::XCOMPONENT_TYPE_NODE);
    EXPECT_EQ(event.eventName, "XCOMPONENT");
    EXPECT_EQ(event.subEventName, "TYPE_NODE");

    event = reporter->ConvertToEvent(StatisticEventType::XCOMPONENT_NATIVE_ATTACH_NATIVE_ROOT_NODE);
    EXPECT_EQ(event.eventName, "XCOMPONENT");
    EXPECT_EQ(event.subEventName, "NATIVE_ATTACH_NATIVE_ROOT_NODE");

    event = reporter->ConvertToEvent(StatisticEventType::XCOMPONENT_NATIVE_DETACH_NATIVE_ROOT_NODE);
    EXPECT_EQ(event.eventName, "XCOMPONENT");
    EXPECT_EQ(event.subEventName, "NATIVE_DETACH_NATIVE_ROOT_NODE");

    event = reporter->ConvertToEvent(StatisticEventType::XCOMPONENT_SET_ATTRIBUTE_NODE_TYPE);
    EXPECT_EQ(event.eventName, "XCOMPONENT");
    EXPECT_EQ(event.subEventName, "SET_ATTRIBUTE_NODE_TYPE");

    event = reporter->ConvertToEvent(StatisticEventType::XCOMPONENT_SET_ATTRIBUTE_NODE_SURFACE_SIZE);
    EXPECT_EQ(event.eventName, "XCOMPONENT");
    EXPECT_EQ(event.subEventName, "SET_ATTRIBUTE_NODE_SURFACE_SIZE");

    event = reporter->ConvertToEvent(StatisticEventType::XCOMPONENT_TYPE_CHANGED);
    EXPECT_EQ(event.eventName, "XCOMPONENT");
    EXPECT_EQ(event.subEventName, "TYPE_CHANGED");
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test ConvertToEventName of CANVAS
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, ConvertToEventName003, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);
    StatisticEventInfo event = reporter->ConvertToEvent(StatisticEventType::CANVAS_FILL_STYLE_GETTER);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "FILL_STYLE_GETTER");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_LINE_WIDTH_GETTER);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "LINE_WIDTH_GETTER");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_STROKE_STYLE_GETTER);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "STROKE_STYLE_GETTER");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_LINE_CAP_GETTER);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "LINE_CAP_GETTER");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_LINE_JOIN_GETTER);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "LINE_JOIN_GETTER");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_MITER_LIMIT_GETTER);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "MITER_LIMIT_GETTER");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_FONT_GETTER);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "FONT_GETTER");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_TEXT_ALIGN_GETTER);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "TEXT_ALIGN_GETTER");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_TEXT_BASELINE_GETTER);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "TEXT_BASELINE_GETTER");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_GLOBAL_ALPHA_GETTER);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "GLOBAL_ALPHA_GETTER");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_LINE_DASH_OFFSET_GETTER);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "LINE_DASH_OFFSET_GETTER");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_GLOBAL_COMPOSITE_OPERATION_GETTER);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "GLOBAL_COMPOSITE_OPERATION_GETTER");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_SHADOW_BLUR_GETTER);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "SHADOW_BLUR_GETTER");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_SHADOW_COLOR_GETTER);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "SHADOW_COLOR_GETTER");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_SHADOW_OFFSET_X_GETTER);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "SHADOW_OFFSET_X_GETTER");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_SHADOW_OFFSET_Y_GETTER);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "SHADOW_OFFSET_Y_GETTER");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_IMAGE_SMOOTHING_ENABLE_GETTER);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "IMAGE_SMOOTHING_ENABLE_GETTER");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_IMAGE_SMOOTHING_QUALITY_GETTER);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "IMAGE_SMOOTHING_QUALITY_GETTER");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_DIRECTION_GETTER);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "DIRECTION_GETTER");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_FILTER_GETTER);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "FILTER_GETTER");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_LETTER_SPACING_GETTER);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "LETTER_SPACING_GETTER");
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test ConvertToEventName of CANVAS
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, ConvertToEventName004, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);
    StatisticEventInfo event = reporter->ConvertToEvent(StatisticEventType::CANVAS_TASKS_OVERFLOW);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "TASKS_OVERFLOW");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_BITMAP_SIZE_EXCEED_LIMIT);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "BITMAP_SIZE_EXCEED_LIMIT");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_CUSTOM_FONT);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "CUSTOM_FONT");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_NAN_INFINITY_PARAM);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "NAN_INFINITY_PARAM");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_NINE_PARAM_DRAWIMAGE);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "NINE_PARAM_DRAWIMAGE");

    event = reporter->ConvertToEvent(StatisticEventType::CANVAS_GLOBAL_ALPHA_MINUS_ONE);
    EXPECT_EQ(event.eventName, "CANVAS");
    EXPECT_EQ(event.subEventName, "GLOBAL_ALPHA_MINUS_ONE");
}
HWTEST_F(StatisticEventReporterTest, ConvertToEventName005, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);
    StatisticEventInfo event = reporter->ConvertToEvent(StatisticEventType::IMAGEGENERATOR_START_WITH_FOLD_STATE);
    EXPECT_EQ(event.eventName, "IMAGEGENERATOR");
    EXPECT_EQ(event.subEventName, "START_WITH_FOLD_STATE");

    event = reporter->ConvertToEvent(StatisticEventType::IMAGEGENERATOR_START_WITH_EXPEND_STATE);
    EXPECT_EQ(event.eventName, "IMAGEGENERATOR");
    EXPECT_EQ(event.subEventName, "START_WITH_EXPEND_STATE");

    event = reporter->ConvertToEvent(StatisticEventType::IMAGEGENERATOR_EXIT_WITH_FOLD_STATE);
    EXPECT_EQ(event.eventName, "IMAGEGENERATOR");
    EXPECT_EQ(event.subEventName, "EXIT_WITH_FOLD_STATE");

    event = reporter->ConvertToEvent(StatisticEventType::IMAGEGENERATOR_EXIT_WITH_EXPEND_STATE);
    EXPECT_EQ(event.eventName, "IMAGEGENERATOR");
    EXPECT_EQ(event.subEventName, "EXIT_WITH_EXPEND_STATE");

    event = reporter->ConvertToEvent(StatisticEventType::IMAGEGENERATOR_FOLD_STATE);
    EXPECT_EQ(event.eventName, "IMAGEGENERATOR");
    EXPECT_EQ(event.subEventName, "FOLD_STATE");

    event = reporter->ConvertToEvent(StatisticEventType::IMAGEGENERATOR_EXPEND_STATE);
    EXPECT_EQ(event.eventName, "IMAGEGENERATOR");
    EXPECT_EQ(event.subEventName, "EXPEND_STATE");

    event = reporter->ConvertToEvent(StatisticEventType::IMAGEGENERATOR_QUICK_CREATION_MODE);
    EXPECT_EQ(event.eventName, "IMAGEGENERATOR");
    EXPECT_EQ(event.subEventName, "QUICK_CREATION_MODE");

    event = reporter->ConvertToEvent(StatisticEventType::IMAGEGENERATOR_CANVAS_MODE);
    EXPECT_EQ(event.eventName, "IMAGEGENERATOR");
    EXPECT_EQ(event.subEventName, "CANVAS_MODE");

    event = reporter->ConvertToEvent(StatisticEventType::IMAGEGENERATOR_CLICK_GENERATE);
    EXPECT_EQ(event.eventName, "IMAGEGENERATOR");
    EXPECT_EQ(event.subEventName, "CLICK_GENERATE");
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test ConvertToEventName of VIDEO
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, ConvertToEventName006, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);
    StatisticEventInfo event = reporter->ConvertToEvent(StatisticEventType::VIDEO_INVALID_PROGRESS_RATE);
    EXPECT_EQ(event.eventName, "VIDEO");
    EXPECT_EQ(event.subEventName, "INVALID_PROGRESS_RATE");

    event = reporter->ConvertToEvent(StatisticEventType::VIDEO_EXCEED_PROGRESS_RATE);
    EXPECT_EQ(event.eventName, "VIDEO");
    EXPECT_EQ(event.subEventName, "EXCEED_PROGRESS_RATE");
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test SendEvent
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, SendEvent001, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);
    reporter->SendEvent(StatisticEventType::FA_APP_START);
    EXPECT_EQ(reporter->statisitcEventMap_.size(), 1);
    EXPECT_EQ(reporter->totalEventCount_, 1);
    reporter->SendEvent(StatisticEventType::FA_APP_START);
    EXPECT_EQ(reporter->statisitcEventMap_[StatisticEventType::FA_APP_START].eventCount, 2);
    EXPECT_EQ(reporter->totalEventCount_, 2);
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test ReportStatisticEvents
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, ReportStatisticEvents001, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);
    reporter->SendEvent(StatisticEventType::FA_APP_START);
    EXPECT_EQ(reporter->statisitcEventMap_.size(), 1);
    EXPECT_EQ(reporter->totalEventCount_, 1);
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test TryReportStatisticEvents
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, TryReportStatisticEvents001, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);
    reporter->totalEventCount_ = MAX_PENDING_EVENT_COUNT - 1;
    reporter->TryReportStatisticEvents(nullptr);
    EXPECT_EQ(reporter->totalEventCount_, MAX_PENDING_EVENT_COUNT - 1);
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test ForceReportStatisticEvents
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, ForceReportStatisticEvents001, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);
    reporter->SendEvent(StatisticEventType::FA_APP_START);

    reporter->ForceReportStatisticEvents();
    EXPECT_EQ(reporter->totalEventCount_, 0);
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test ConvertToEvent with all event types
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, ConvertToEvent002, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    // Test CALL_SET_CACHE_RANGE
    auto event1 = reporter->ConvertToEvent(StatisticEventType::CALL_SET_CACHE_RANGE);
    EXPECT_EQ(event1.eventName, "LIST");
    EXPECT_EQ(event1.subEventName, "CALL_SET_CACHE_RANGE");

    // Test SEARCH_ONDIDINSERT
    auto event2 = reporter->ConvertToEvent(StatisticEventType::SEARCH_ONDIDINSERT);
    EXPECT_EQ(event2.eventName, "SEARCH");
    EXPECT_EQ(event2.subEventName, "ONDIDINSERT");

    // Test SEARCH_ONWILLDELETE
    auto event3 = reporter->ConvertToEvent(StatisticEventType::SEARCH_ONWILLDELETE);
    EXPECT_EQ(event3.eventName, "SEARCH");
    EXPECT_EQ(event3.subEventName, "ONWILLDELETE");

    // Test SEARCH_ONDIDDELETE
    auto event4 = reporter->ConvertToEvent(StatisticEventType::SEARCH_ONDIDDELETE);
    EXPECT_EQ(event4.eventName, "SEARCH");
    EXPECT_EQ(event4.subEventName, "ONDIDDELETE");

    // Test CLICK_AI_MENU_PHONE_NUMBER
    auto event5 = reporter->ConvertToEvent(StatisticEventType::CLICK_AI_MENU_PHONE_NUMBER);
    EXPECT_EQ(event5.eventName, "CLICK_AI_MENU");
    EXPECT_EQ(event5.subEventName, "PHONE_NUMBER");

    // Test CLICK_AI_MENU_URL
    auto event6 = reporter->ConvertToEvent(StatisticEventType::CLICK_AI_MENU_URL);
    EXPECT_EQ(event6.eventName, "CLICK_AI_MENU");
    EXPECT_EQ(event6.subEventName, "URL");

    // Test CLICK_AI_MENU_EMAIL
    auto event7 = reporter->ConvertToEvent(StatisticEventType::CLICK_AI_MENU_EMAIL);
    EXPECT_EQ(event7.eventName, "CLICK_AI_MENU");
    EXPECT_EQ(event7.subEventName, "EMAIL");

    // Test CLICK_AI_MENU_ADDRESS
    auto event8 = reporter->ConvertToEvent(StatisticEventType::CLICK_AI_MENU_ADDRESS);
    EXPECT_EQ(event8.eventName, "CLICK_AI_MENU");
    EXPECT_EQ(event8.subEventName, "ADDRESS");

    // Test CLICK_AI_MENU_DATE_TIME
    auto event9 = reporter->ConvertToEvent(StatisticEventType::CLICK_AI_MENU_DATE_TIME);
    EXPECT_EQ(event9.eventName, "CLICK_AI_MENU");
    EXPECT_EQ(event9.subEventName, "DATE_TIME");

    // Test CLICK_AI_MENU_ASK_CELIA
    auto event10 = reporter->ConvertToEvent(StatisticEventType::CLICK_AI_MENU_ASK_CELIA);
    EXPECT_EQ(event10.eventName, "CLICK_AI_MENU");
    EXPECT_EQ(event10.subEventName, "ASK_CELIA");

    // Test SCROLL_VISIBLE_CONTENT_CHANGE
    auto event11 = reporter->ConvertToEvent(StatisticEventType::SCROLL_VISIBLE_CONTENT_CHANGE);
    EXPECT_EQ(event11.eventName, "LIST");
    EXPECT_EQ(event11.subEventName, "SCROLL_VISIBLE_CONTENT_CHANGE");
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test ConvertToEvent with invalid event type
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, ConvertToEvent003, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    // Test with an invalid event type (larger than the last valid enum value)
    auto event = reporter->ConvertToEvent(static_cast<StatisticEventType>(999));
    EXPECT_EQ(event.eventName, "");
    EXPECT_EQ(event.subEventName, "");
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test SendEvent with existing event
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, SendEvent002, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    reporter->SendEvent(StatisticEventType::FA_APP_START);
    EXPECT_EQ(reporter->statisitcEventMap_.size(), 1);
    EXPECT_EQ(reporter->totalEventCount_, 1);

    reporter->SendEvent(StatisticEventType::FA_APP_START);
    EXPECT_EQ(reporter->statisitcEventMap_.size(), 1);
    EXPECT_EQ(reporter->statisitcEventMap_[StatisticEventType::FA_APP_START].eventCount, 2);
    EXPECT_EQ(reporter->totalEventCount_, 2);

    reporter->SendEvent(StatisticEventType::FA_APP_START);
    EXPECT_EQ(reporter->statisitcEventMap_.size(), 1);
    EXPECT_EQ(reporter->statisitcEventMap_[StatisticEventType::FA_APP_START].eventCount, 3);
    EXPECT_EQ(reporter->totalEventCount_, 3);
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test SendEvent with multiple different events
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, SendEvent003, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    reporter->SendEvent(StatisticEventType::FA_APP_START);
    reporter->SendEvent(StatisticEventType::CALL_SET_CACHE_RANGE);
    reporter->SendEvent(StatisticEventType::CLICK_AI_MENU_PHONE_NUMBER);

    EXPECT_EQ(reporter->statisitcEventMap_.size(), 3);
    EXPECT_EQ(reporter->totalEventCount_, 3);
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test SendEventSafe can be called from sub threads safely
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, SendEvent004, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    constexpr int32_t threadCount = 8;
    constexpr int32_t eventsPerThread = 1000;
    constexpr int32_t expectedCount = threadCount * eventsPerThread;
    std::vector<std::thread> workers;
    workers.reserve(threadCount);
    for (int32_t i = 0; i < threadCount; i++) {
        workers.emplace_back([reporter, eventsPerThread]() {
            for (int32_t j = 0; j < eventsPerThread; j++) {
                reporter->SendEventSafe(StatisticEventType::FA_APP_START);
            }
        });
    }
    for (auto& worker : workers) {
        worker.join();
    }

    auto iter = reporter->concurrentEventMap_.find(StatisticEventType::FA_APP_START);
    ASSERT_NE(iter, reporter->concurrentEventMap_.end());
    EXPECT_EQ(reporter->concurrentEventMap_.size(), 1);
    EXPECT_EQ(reporter->concurrentEventCount_, expectedCount);
    EXPECT_EQ(iter->second.eventCount, expectedCount);
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test TryReportStatisticEvents with null pipeline
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, TryReportStatisticEvents002, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    reporter->totalEventCount_ = MAX_PENDING_EVENT_COUNT;
    reporter->SendEvent(StatisticEventType::FA_APP_START);

    reporter->TryReportStatisticEvents(nullptr);
    EXPECT_EQ(reporter->totalEventCount_, MAX_PENDING_EVENT_COUNT + 1);
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test TryReportStatisticEvents with threshold not reached
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, TryReportStatisticEvents003, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    reporter->totalEventCount_ = MAX_PENDING_EVENT_COUNT - 1;
    reporter->SendEvent(StatisticEventType::FA_APP_START);

    reporter->TryReportStatisticEvents(nullptr);
    EXPECT_EQ(reporter->totalEventCount_, MAX_PENDING_EVENT_COUNT);
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test ForceReportStatisticEvents with empty map
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, ForceReportStatisticEvents002, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    EXPECT_EQ(reporter->statisitcEventMap_.size(), 0);
    EXPECT_EQ(reporter->concurrentEventMap_.size(), 0);

    reporter->ForceReportStatisticEvents();
    EXPECT_EQ(reporter->totalEventCount_, 0);
    EXPECT_EQ(reporter->statisitcEventMap_.size(), 0);
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test ForceReportStatisticEvents with multiple events
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, ForceReportStatisticEvents003, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    reporter->SendEvent(StatisticEventType::FA_APP_START);
    reporter->SendEvent(StatisticEventType::CALL_SET_CACHE_RANGE);
    reporter->SendEvent(StatisticEventType::SEARCH_ONDIDINSERT);

    EXPECT_EQ(reporter->statisitcEventMap_.size(), 3);
    EXPECT_EQ(reporter->totalEventCount_, 3);

    reporter->ForceReportStatisticEvents();
    EXPECT_EQ(reporter->statisitcEventMap_.size(), 0);
    EXPECT_EQ(reporter->totalEventCount_, 0);
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test reporter initial state
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, InitialState001, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    EXPECT_EQ(reporter->totalEventCount_, 0);
    EXPECT_EQ(reporter->concurrentEventCount_, 0);
    EXPECT_EQ(reporter->statisitcEventMap_.size(), 0);
    EXPECT_EQ(reporter->concurrentEventMap_.size(), 0);
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test multiple calls to ForceReportStatisticEvents
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, ForceReportStatisticEvents004, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    reporter->SendEvent(StatisticEventType::FA_APP_START);
    reporter->ForceReportStatisticEvents();
    EXPECT_EQ(reporter->statisitcEventMap_.size(), 0);

    reporter->ForceReportStatisticEvents();
    EXPECT_EQ(reporter->statisitcEventMap_.size(), 0);
    EXPECT_EQ(reporter->totalEventCount_, 0);
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test SetBundleName
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, SetBundleName001, TestSize.Level1)
{
    AceApplicationInfo::GetInstance().SetPackageName("test");
    auto reporter = std::make_shared<StatisticEventReporter>(0);
    ASSERT_TRUE(reporter != nullptr);
    EXPECT_EQ(reporter->appInfo_.bundleName, "test");

    MockContainer::SetUp();
    auto container = Container::Current();
    container->SetBundleName("testContainer");
    auto reporter2 = std::make_shared<StatisticEventReporter>(1);
    ASSERT_TRUE(reporter2 != nullptr);
    EXPECT_EQ(reporter2->appInfo_.bundleName, "testContainer");
    MockContainer::TearDown();
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test SetBundleName002
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, SetBundleName002, TestSize.Level1)
{
    AceApplicationInfo::GetInstance().SetPackageName("test");
    auto reporter = std::make_shared<StatisticEventReporter>(0);
    ASSERT_TRUE(reporter != nullptr);
    EXPECT_EQ(reporter->appInfo_.bundleName, "test");

    MockContainer::SetUp();
    auto container = Container::Current();
    container->SetBundleName("");
    auto reporter2 = std::make_shared<StatisticEventReporter>(1);
    ASSERT_TRUE(reporter2 != nullptr);
    EXPECT_EQ(reporter2->appInfo_.bundleName, "test");
    MockContainer::TearDown();
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test SendEventSafe basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, SendEventSafe001, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    reporter->SendEventSafe(StatisticEventType::FA_APP_START);
    EXPECT_EQ(reporter->concurrentEventMap_.size(), 1);
    EXPECT_EQ(reporter->concurrentEventCount_, 1);

    reporter->SendEventSafe(StatisticEventType::FA_APP_START);
    EXPECT_EQ(reporter->concurrentEventMap_[StatisticEventType::FA_APP_START].eventCount, 2);
    EXPECT_EQ(reporter->concurrentEventCount_, 2);
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test SendEventSafe with multiple event types
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, SendEventSafe002, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    reporter->SendEventSafe(StatisticEventType::FA_APP_START);
    reporter->SendEventSafe(StatisticEventType::CALL_SET_CACHE_RANGE);
    reporter->SendEventSafe(StatisticEventType::CLICK_AI_MENU_PHONE_NUMBER);

    EXPECT_EQ(reporter->concurrentEventMap_.size(), 3);
    EXPECT_EQ(reporter->concurrentEventCount_, 3);
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test atomic concurrentEventCount_ thread safety
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, ConcurrentEventCountThreadSafety001, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    constexpr int32_t threadCount = 10;
    constexpr int32_t eventsPerThread = 500;
    constexpr int32_t expectedCount = threadCount * eventsPerThread;
    std::vector<std::thread> workers;
    workers.reserve(threadCount);

    for (int32_t i = 0; i < threadCount; i++) {
        workers.emplace_back([reporter, eventsPerThread]() {
            for (int32_t j = 0; j < eventsPerThread; j++) {
                reporter->SendEventSafe(StatisticEventType::FA_APP_START);
            }
        });
    }

    for (auto& worker : workers) {
        worker.join();
    }

    EXPECT_EQ(reporter->concurrentEventCount_, expectedCount);
    EXPECT_EQ(reporter->concurrentEventMap_[StatisticEventType::FA_APP_START].eventCount, expectedCount);
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test ForceReportStatisticEvents merges concurrent events
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, ForceReportStatisticEventsMergesConcurrent001, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    reporter->SendEvent(StatisticEventType::FA_APP_START);
    reporter->SendEventSafe(StatisticEventType::CALL_SET_CACHE_RANGE);
    reporter->SendEventSafe(StatisticEventType::SEARCH_ONDIDINSERT);

    EXPECT_EQ(reporter->totalEventCount_, 1);
    EXPECT_EQ(reporter->concurrentEventCount_, 2);
    EXPECT_EQ(reporter->statisitcEventMap_.size(), 1);
    EXPECT_EQ(reporter->concurrentEventMap_.size(), 2);

    reporter->ForceReportStatisticEvents();

    EXPECT_EQ(reporter->totalEventCount_, 0);
    EXPECT_EQ(reporter->concurrentEventCount_, 0);
    EXPECT_EQ(reporter->statisitcEventMap_.size(), 0);
    EXPECT_EQ(reporter->concurrentEventMap_.size(), 0);
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test concurrent event count reset after ForceReportStatisticEvents
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, ConcurrentCountResetAfterForceReport001, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    reporter->SendEventSafe(StatisticEventType::FA_APP_START);
    reporter->SendEventSafe(StatisticEventType::FA_APP_START);
    reporter->SendEventSafe(StatisticEventType::CALL_SET_CACHE_RANGE);

    EXPECT_EQ(reporter->concurrentEventCount_, 3);
    EXPECT_EQ(reporter->concurrentEventMap_[StatisticEventType::FA_APP_START].eventCount, 2);
    EXPECT_EQ(reporter->concurrentEventMap_[StatisticEventType::CALL_SET_CACHE_RANGE].eventCount, 1);

    reporter->ForceReportStatisticEvents();

    EXPECT_EQ(reporter->concurrentEventCount_, 0);
    EXPECT_EQ(reporter->concurrentEventMap_.size(), 0);
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test mixed SendEvent and SendEventSafe calls
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, MixedSendEventAndSendEventSafe001, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    reporter->SendEvent(StatisticEventType::FA_APP_START);
    reporter->SendEventSafe(StatisticEventType::FA_APP_START);
    reporter->SendEvent(StatisticEventType::CALL_SET_CACHE_RANGE);
    reporter->SendEventSafe(StatisticEventType::SEARCH_ONDIDINSERT);

    EXPECT_EQ(reporter->totalEventCount_, 2);
    EXPECT_EQ(reporter->concurrentEventCount_, 2);
    EXPECT_EQ(reporter->statisitcEventMap_.size(), 2);
    EXPECT_EQ(reporter->concurrentEventMap_.size(), 2);

    reporter->ForceReportStatisticEvents();

    EXPECT_EQ(reporter->totalEventCount_, 0);
    EXPECT_EQ(reporter->concurrentEventCount_, 0);
}

/**
 * @tc.name: StatisticEventReporterTest
 * @tc.desc: Test atomic concurrentEventCount_ value read without lock
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterTest, AtomicCountReadWithoutLock001, TestSize.Level1)
{
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    reporter->SendEventSafe(StatisticEventType::FA_APP_START);
    reporter->SendEventSafe(StatisticEventType::CALL_SET_CACHE_RANGE);

    int32_t countValue = reporter->concurrentEventCount_;
    EXPECT_EQ(countValue, 2);

    reporter->SendEventSafe(StatisticEventType::SEARCH_ONDIDINSERT);
    countValue = reporter->concurrentEventCount_;
    EXPECT_EQ(countValue, 3);
}

namespace {
constexpr int32_t MAX_PENDING_MATERIAL_EVENT_COUNT = 20;
} // namespace

class StatisticEventReporterGapTest : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockContainer::SetUp();
        NG::MockPipelineContext::SetUp();
        NG::MockPipelineContext::GetCurrent()->SetTaskExecutor(AceType::MakeRefPtr<MockTaskExecutor>());
    }

    static void TearDownTestSuite()
    {
        NG::MockPipelineContext::GetCurrent()->SetTaskExecutor(nullptr);
        NG::MockPipelineContext::TearDown();
        MockContainer::TearDown();
    }
};

/**
 * @tc.name: StatisticEventReporterGapConvert001
 * @tc.desc: Test ConvertToEvent cold enum cases.
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterGapTest, StatisticEventReporterGapConvert001, TestSize.Level1)
{
    /**
     * @tc.steps: convert cold enum values that no existing test visits.
     * @tc.expected: each maps to its {eventName, subEventName} pair.
     */
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    struct ColdCase {
        StatisticEventType type;
        const char* eventName;
        const char* subEventName;
    };
    std::vector<ColdCase> coldCases = {
        { StatisticEventType::NAPI_SCOPE_ERROR, "FRAMEWORK", "NAPI_SCOPE_ERROR" },
        { StatisticEventType::WEB_LIKE_FRONTEND, "FRAMEWORK", "WEB_LIKE_FRONTEND" },
        { StatisticEventType::JS_CARD_FRONTEND, "FRAMEWORK", "JS_CARD_FRONTEND" },
        { StatisticEventType::FOCUSBOXSTYLE_MARGIN_STROKEWIDTH_MODIFIER, "FRAMEWORK",
            "FOCUSBOXSTYLE_MARGIN_STROKEWIDTH_MODIFIER" },
        { StatisticEventType::GESTURE_TWO_FINGER_LONGPRESS_TRIGGER_INFO, "FRAMEWORK",
            "GESTURE_TWO_FINGER_LONGPRESS_TRIGGER_INFO" },
        { StatisticEventType::FA_AND_DECLARATIVE_APP_START, "FRAMEWORK", "FA_AND_DECLARATIVE_APP_START" },
        { StatisticEventType::NAVIGATION_HOME_DESTINATION, "NAVIGATION", "HOME_DESTINATION" },
        { StatisticEventType::SHEETPAGE_ATTACH_ERR, "SHEETPAGE", "ATTACH_ERR" },
    };
    for (const auto& cold : coldCases) {
        StatisticEventInfo event = reporter->ConvertToEvent(cold.type);
        EXPECT_EQ(event.eventName, cold.eventName);
        EXPECT_EQ(event.subEventName, cold.subEventName);
    }
}

/**
 * @tc.name: StatisticEventReporterGapInvalidType001
 * @tc.desc: Test SendEvent/SendEventSafe reject unknown event types.
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterGapTest, StatisticEventReporterGapInvalidType001, TestSize.Level1)
{
    /**
     * @tc.steps: send an undefined enum value through both entry points.
     * @tc.expected: both maps and counters stay empty.
     */
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    const auto invalidType = static_cast<StatisticEventType>(999);
    reporter->SendEvent(invalidType);
    EXPECT_TRUE(reporter->statisitcEventMap_.empty());
    EXPECT_EQ(reporter->totalEventCount_, 0);

    reporter->SendEventSafe(invalidType);
    EXPECT_TRUE(reporter->concurrentEventMap_.empty());
    EXPECT_EQ(reporter->concurrentEventCount_, 0);

    // a valid event right after still works
    reporter->SendEvent(StatisticEventType::FA_APP_START);
    EXPECT_EQ(reporter->statisitcEventMap_.size(), 1u);
    EXPECT_EQ(reporter->totalEventCount_, 1);
}

/**
 * @tc.name: StatisticEventReporterGapMaterialAppend001
 * @tc.desc: Test SendMaterialNodeStat/SendOverlayMaterialArea append and reject.
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterGapTest, StatisticEventReporterGapMaterialAppend001, TestSize.Level1)
{
    /**
     * @tc.steps: append node stat and overlay area events up to and beyond the limit.
     * @tc.expected: appends succeed until size 21, further appends are rejected.
     */
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    RichMaterialNodeStatData nodeData;
    for (int32_t i = 0; i <= MAX_PENDING_MATERIAL_EVENT_COUNT; ++i) {
        reporter->SendMaterialNodeStat(nodeData);
    }
    EXPECT_EQ(reporter->pendingMaterialEvents_.size(),
        static_cast<size_t>(MAX_PENDING_MATERIAL_EVENT_COUNT + 1));
    EXPECT_EQ(reporter->pendingMaterialEvents_[0].type, MaterialStatisticEventType::MATERIAL_NODE_STAT);
    // size 21 > 20: rejected
    reporter->SendMaterialNodeStat(nodeData);
    EXPECT_EQ(reporter->pendingMaterialEvents_.size(),
        static_cast<size_t>(MAX_PENDING_MATERIAL_EVENT_COUNT + 1));

    reporter->pendingMaterialEvents_.clear();
    RichOverlayMaterialAreaData areaData;
    for (int32_t i = 0; i <= MAX_PENDING_MATERIAL_EVENT_COUNT; ++i) {
        reporter->SendOverlayMaterialArea(areaData);
    }
    EXPECT_EQ(reporter->pendingMaterialEvents_.size(),
        static_cast<size_t>(MAX_PENDING_MATERIAL_EVENT_COUNT + 1));
    EXPECT_EQ(reporter->pendingMaterialEvents_[0].type, MaterialStatisticEventType::MATERIAL_OVERLAY_AREA);
    reporter->SendOverlayMaterialArea(areaData);
    EXPECT_EQ(reporter->pendingMaterialEvents_.size(),
        static_cast<size_t>(MAX_PENDING_MATERIAL_EVENT_COUNT + 1));
}

/**
 * @tc.name: StatisticEventReporterGapTryReportMaterial001
 * @tc.desc: Test TryReportMaterialEvents threshold behavior.
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterGapTest, StatisticEventReporterGapTryReportMaterial001, TestSize.Level1)
{
    /**
     * @tc.steps: fill pending material events below and at the threshold.
     * @tc.expected: below the threshold nothing is drained; at the threshold
     *               exactly the batch is swapped out.
     */
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    RichMaterialNodeStatData nodeData;
    for (int32_t i = 0; i < MAX_PENDING_MATERIAL_EVENT_COUNT - 1; ++i) {
        reporter->SendMaterialNodeStat(nodeData);
    }
    auto earlyBatch = reporter->TryReportMaterialEvents();
    EXPECT_TRUE(earlyBatch.empty());
    EXPECT_EQ(reporter->pendingMaterialEvents_.size(),
        static_cast<size_t>(MAX_PENDING_MATERIAL_EVENT_COUNT - 1));

    reporter->SendMaterialNodeStat(nodeData);
    auto batch = reporter->TryReportMaterialEvents();
    EXPECT_EQ(batch.size(), static_cast<size_t>(MAX_PENDING_MATERIAL_EVENT_COUNT));
    EXPECT_TRUE(reporter->pendingMaterialEvents_.empty());
}

/**
 * @tc.name: StatisticEventReporterGapReportMaterial001
 * @tc.desc: Test ReportMaterialStatisticEvents empty and non-empty paths.
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterGapTest, StatisticEventReporterGapReportMaterial001, TestSize.Level1)
{
    /**
     * @tc.steps: report an empty vector then a filled one.
     * @tc.expected: empty input returns without touching the adapter.
     */
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    reporter->ReportMaterialStatisticEvents({});
    EXPECT_TRUE(reporter->pendingMaterialEvents_.empty());

    MaterialStatisticEventInfo info;
    info.type = MaterialStatisticEventType::MATERIAL_NODE_STAT;
    reporter->ReportMaterialStatisticEvents({ info });
}

/**
 * @tc.name: StatisticEventReporterGapForceReportMaterial001
 * @tc.desc: Test ForceReportMaterialEvents drains pending material events.
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterGapTest, StatisticEventReporterGapForceReportMaterial001, TestSize.Level1)
{
    /**
     * @tc.steps: fill pending material events then force report.
     * @tc.expected: all pending events are drained through the report path.
     */
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);

    RichOverlayMaterialAreaData areaData;
    for (int32_t i = 0; i < 5; ++i) {
        reporter->SendOverlayMaterialArea(areaData);
    }
    reporter->ForceReportMaterialEvents();
    EXPECT_TRUE(reporter->pendingMaterialEvents_.empty());
}

/**
 * @tc.name: StatisticEventReporterGapTryReport001
 * @tc.desc: Test TryReportStatisticEvents early return without pending work.
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterGapTest, StatisticEventReporterGapTryReport001, TestSize.Level1)
{
    /**
     * @tc.steps: call TryReportStatisticEvents with a valid pipeline but no
     *            pending statistic or material events.
     * @tc.expected: the threshold early return keeps every map untouched.
     */
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);
    auto pipeline = NG::MockPipelineContext::GetCurrent();
    ASSERT_TRUE(pipeline);

    reporter->TryReportStatisticEvents(pipeline.GetRawPtr());
    EXPECT_TRUE(reporter->statisitcEventMap_.empty());
    EXPECT_TRUE(reporter->concurrentEventMap_.empty());
    EXPECT_TRUE(reporter->pendingMaterialEvents_.empty());
    EXPECT_EQ(reporter->totalEventCount_, 0);
}

/**
 * @tc.name: StatisticEventReporterGapTryReport002
 * @tc.desc: Test TryReportStatisticEvents threshold flush and posted lambda.
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterGapTest, StatisticEventReporterGapTryReport002, TestSize.Level1)
{
    /**
     * @tc.steps: accumulate 20 statistic and 20 material events, then flush.
     * @tc.expected: maps are swapped out and counters reset; the posted lambda
     *               reports both statistic and material events without crash.
     */
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);
    auto pipeline = NG::MockPipelineContext::GetCurrent();
    ASSERT_TRUE(pipeline);

    auto executor = AceType::DynamicCast<MockTaskExecutor>(pipeline->GetTaskExecutor());
    ASSERT_TRUE(executor);

    for (int32_t i = 0; i < MAX_PENDING_EVENT_COUNT; ++i) {
        reporter->SendEvent(StatisticEventType::FA_APP_START);
    }
    reporter->SendEventSafe(StatisticEventType::XCOMPONENT_TYPE_USE_STRING);
    RichMaterialNodeStatData nodeData;
    for (int32_t i = 0; i < MAX_PENDING_MATERIAL_EVENT_COUNT; ++i) {
        reporter->SendMaterialNodeStat(nodeData);
    }

    reporter->TryReportStatisticEvents(pipeline.GetRawPtr());
    EXPECT_TRUE(reporter->statisitcEventMap_.empty());
    EXPECT_EQ(reporter->totalEventCount_, 0);
    EXPECT_TRUE(reporter->concurrentEventMap_.empty());
    EXPECT_EQ(reporter->concurrentEventCount_, 0);
    EXPECT_TRUE(reporter->pendingMaterialEvents_.empty());
}

/**
 * @tc.name: StatisticEventReporterGapTryReport003
 * @tc.desc: Test TryReportStatisticEvents flush driven by material events only.
 * @tc.type: FUNC
 */
HWTEST_F(StatisticEventReporterGapTest, StatisticEventReporterGapTryReport003, TestSize.Level1)
{
    /**
     * @tc.steps: accumulate only material events up to the swap threshold and
     *            call TryReportStatisticEvents below the statistic threshold.
     * @tc.expected: material batch is drained and reported by the lambda while
     *               the statistic maps stay untouched.
     */
    auto reporter = std::make_shared<StatisticEventReporter>();
    ASSERT_TRUE(reporter != nullptr);
    auto pipeline = NG::MockPipelineContext::GetCurrent();
    ASSERT_TRUE(pipeline);

    auto executor = AceType::DynamicCast<MockTaskExecutor>(pipeline->GetTaskExecutor());
    ASSERT_TRUE(executor);

    RichOverlayMaterialAreaData areaData;
    for (int32_t i = 0; i < MAX_PENDING_MATERIAL_EVENT_COUNT; ++i) {
        reporter->SendOverlayMaterialArea(areaData);
    }
    reporter->TryReportStatisticEvents(pipeline.GetRawPtr());
    EXPECT_TRUE(reporter->pendingMaterialEvents_.empty());
    EXPECT_EQ(reporter->totalEventCount_, 0);
}
} // namespace OHOS::Ace
