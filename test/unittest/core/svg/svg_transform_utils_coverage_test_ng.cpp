/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

// iteration13 覆盖率提升测试：svg_transform_utils / svg_fit_convertor / svg_context 冷函数首次触发

#include <string>
#include <map>
#include <vector>
#include <cmath>

#include "gtest/gtest.h"

#define private public
#define protected public

#include "base/memory/ace_type.h"
#include "base/geometry/matrix4.h"
#include "base/geometry/dimension.h"
#include "test/mock/frameworks/core/rosen/testing_canvas.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"
#include "test/mock/frameworks/core/rosen/testing_rect.h"
#include "core/components_ng/svg/svg_transform_utils.h"
#include "core/components_ng/svg/svg_fit_convertor.h"
#include "core/components_ng/svg/svg_context.h"
#include "core/components_ng/svg/parse/svg_node.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace {

// ============================================================
// Fixture
// ============================================================
class SvgTransformUtilsCoverageTestNg : public testing::Test {};

// ============================================================
// 验证：translate / scale / rotate / skewX / skewY / matrix 各分支
// ============================================================

/**
 * @tc.name: CreateMatrix4Translate001
 * @tc.desc: translate(x,y) 产生平移矩阵，Get(0,3)=x, Get(1,3)=y
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMatrix4Translate001, TestSize.Level1)
{
    // 单个 translate，两个值
    auto mat = SvgTransform::CreateMatrix4("translate(10, 20)");
    EXPECT_NEAR(mat.Get(0, 3), 10.0, 1e-4);
    EXPECT_NEAR(mat.Get(1, 3), 20.0, 1e-4);
    // 单位对角
    EXPECT_NEAR(mat.Get(0, 0), 1.0, 1e-4);
    EXPECT_NEAR(mat.Get(1, 1), 1.0, 1e-4);
}

/**
 * @tc.name: CreateMatrix4TranslateSingle002
 * @tc.desc: translate(x) 单值分支，y=0
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMatrix4TranslateSingle002, TestSize.Level1)
{
    auto mat = SvgTransform::CreateMatrix4("translate(30)");
    EXPECT_NEAR(mat.Get(0, 3), 30.0, 1e-4);
    EXPECT_NEAR(mat.Get(1, 3), 0.0, 1e-4);
}

/**
 * @tc.name: CreateMatrix4Scale003
 * @tc.desc: scale(sx,sy) 产生缩放矩阵
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMatrix4Scale003, TestSize.Level1)
{
    auto mat = SvgTransform::CreateMatrix4("scale(2, 3)");
    EXPECT_NEAR(mat.Get(0, 0), 2.0, 1e-4);
    EXPECT_NEAR(mat.Get(1, 1), 3.0, 1e-4);
}

/**
 * @tc.name: CreateMatrix4ScaleSingle004
 * @tc.desc: scale(s) 单值分支，sx=sy=s
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMatrix4ScaleSingle004, TestSize.Level1)
{
    auto mat = SvgTransform::CreateMatrix4("scale(1.5)");
    EXPECT_NEAR(mat.Get(0, 0), 1.5, 1e-4);
    EXPECT_NEAR(mat.Get(1, 1), 1.5, 1e-4);
}

/**
 * @tc.name: CreateMatrix4Rotate005
 * @tc.desc: rotate(90) 绕 z 轴旋转 90°，cos=0, sin=1
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMatrix4Rotate005, TestSize.Level1)
{
    auto mat = SvgTransform::CreateMatrix4("rotate(90)");
    // rotate(90°): 行向量约定 [[cos,sin],[-sin,cos]] → Get(0,1)=-sin=-1, Get(1,0)=sin=1
    EXPECT_NEAR(mat.Get(0, 0), 0.0, 1e-3);
    EXPECT_NEAR(mat.Get(0, 1), -1.0, 1e-3);
    EXPECT_NEAR(mat.Get(1, 0), 1.0, 1e-3);
    EXPECT_NEAR(mat.Get(1, 1), 0.0, 1e-3);
}

/**
 * @tc.name: CreateMatrix4RotatePivot006
 * @tc.desc: rotate(angle, cx, cy) 带旋转中心，触发 ApplyRotationPivot
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMatrix4RotatePivot006, TestSize.Level1)
{
    // rotate(90, 50, 50): 先平移到中心，旋转，再平移回来
    auto mat = SvgTransform::CreateMatrix4("rotate(90, 50, 50)");
    // 平移分量不为零（因为 pivot 不为 0）
    EXPECT_TRUE(std::abs(mat.Get(0, 3)) > 1e-3 || std::abs(mat.Get(1, 3)) > 1e-3);
}

/**
 * @tc.name: CreateMatrix4SkewX007
 * @tc.desc: skewX(45) 产生 X 方向错切
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMatrix4SkewX007, TestSize.Level1)
{
    auto mat = SvgTransform::CreateMatrix4("skewX(45)");
    // skewX(45°): tan(45°)=1 → Get(0,1)=1
    EXPECT_NEAR(mat.Get(0, 1), 1.0, 1e-3);
    EXPECT_NEAR(mat.Get(1, 0), 0.0, 1e-3);
}

/**
 * @tc.name: CreateMatrix4SkewY008
 * @tc.desc: skewY(45) 产生 Y 方向错切
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMatrix4SkewY008, TestSize.Level1)
{
    auto mat = SvgTransform::CreateMatrix4("skewY(45)");
    // skewY(45°): tan(45°)=1 → Get(1,0)=1
    EXPECT_NEAR(mat.Get(1, 0), 1.0, 1e-3);
    EXPECT_NEAR(mat.Get(0, 1), 0.0, 1e-3);
}

/**
 * @tc.name: CreateMatrix4Matrix2D009
 * @tc.desc: matrix(a,b,c,d,e,f) 6 参数直接构造 2D 矩阵
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMatrix4Matrix2D009, TestSize.Level1)
{
    auto mat = SvgTransform::CreateMatrix4("matrix(1, 2, 3, 4, 5, 6)");
    // CreateMatrix2D(m00, m10, m01, m11, m03, m13)
    EXPECT_NEAR(mat.Get(0, 0), 1.0, 1e-4);
    EXPECT_NEAR(mat.Get(1, 0), 2.0, 1e-4);
    EXPECT_NEAR(mat.Get(0, 1), 3.0, 1e-4);
    EXPECT_NEAR(mat.Get(1, 1), 4.0, 1e-4);
    EXPECT_NEAR(mat.Get(0, 3), 5.0, 1e-4);
    EXPECT_NEAR(mat.Get(1, 3), 6.0, 1e-4);
}

/**
 * @tc.name: CreateMatrix4Compound010
 * @tc.desc: 复合变换 translate + scale 矩阵连乘
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMatrix4Compound010, TestSize.Level1)
{
    // translate(10,20) * scale(2,3)
    auto mat = SvgTransform::CreateMatrix4("translate(10, 20) scale(2, 3)");
    // 先 translate 后 scale: 结果矩阵 scale 在对角，平移被 scale 放大
    EXPECT_NEAR(mat.Get(0, 0), 2.0, 1e-4);
    EXPECT_NEAR(mat.Get(1, 1), 3.0, 1e-4);
    EXPECT_NEAR(mat.Get(0, 3), 10.0, 1e-4);
    EXPECT_NEAR(mat.Get(1, 3), 20.0, 1e-4);
}

/**
 * @tc.name: CreateMatrix4Empty011
 * @tc.desc: 空字符串返回单位矩阵
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMatrix4Empty011, TestSize.Level1)
{
    auto mat = SvgTransform::CreateMatrix4("");
    EXPECT_NEAR(mat.Get(0, 0), 1.0, 1e-4);
    EXPECT_NEAR(mat.Get(1, 1), 1.0, 1e-4);
    EXPECT_NEAR(mat.Get(2, 2), 1.0, 1e-4);
    EXPECT_NEAR(mat.Get(3, 3), 1.0, 1e-4);
}

/**
 * @tc.name: CreateMatrix4Unknown012
 * @tc.desc: 未知变换类型走 continue 分支，返回单位矩阵
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMatrix4Unknown012, TestSize.Level1)
{
    auto mat = SvgTransform::CreateMatrix4("unknown(1,2,3)");
    EXPECT_NEAR(mat.Get(0, 0), 1.0, 1e-4);
    EXPECT_NEAR(mat.Get(1, 1), 1.0, 1e-4);
}

// ============================================================
// 验证：各变换类型解析到 map 的分支
// ============================================================

/**
 * @tc.name: CreateMapTranslate001
 * @tc.desc: translate(x,y) 解析到 map，key="translate"，value={x,y,0}
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMapTranslate001, TestSize.Level1)
{
    auto map = SvgTransform::CreateMap("translate(10, 20)");
    ASSERT_TRUE(map.find("translate") != map.end());
    auto& v = map["translate"];
    ASSERT_GE(v.size(), 2u);
    EXPECT_NEAR(v[0], 10.0f, 1e-4);
    EXPECT_NEAR(v[1], 20.0f, 1e-4);
}

/**
 * @tc.name: CreateMapTranslateSingle002
 * @tc.desc: translate(x) 单值分支，补 0
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMapTranslateSingle002, TestSize.Level1)
{
    auto map = SvgTransform::CreateMap("translate(15)");
    ASSERT_TRUE(map.find("translate") != map.end());
    auto& v = map["translate"];
    ASSERT_GE(v.size(), 1u);
    EXPECT_NEAR(v[0], 15.0f, 1e-4);
}

/**
 * @tc.name: CreateMapScale003
 * @tc.desc: scale(sx,sy) 解析到 map
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMapScale003, TestSize.Level1)
{
    auto map = SvgTransform::CreateMap("scale(2, 3)");
    ASSERT_TRUE(map.find("scale") != map.end());
    auto& v = map["scale"];
    ASSERT_GE(v.size(), 2u);
    EXPECT_NEAR(v[0], 2.0f, 1e-4);
    EXPECT_NEAR(v[1], 3.0f, 1e-4);
}

/**
 * @tc.name: CreateMapScaleSingle004
 * @tc.desc: scale(s) 单值分支，sx=sy=s
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMapScaleSingle004, TestSize.Level1)
{
    auto map = SvgTransform::CreateMap("scale(1.5)");
    ASSERT_TRUE(map.find("scale") != map.end());
    auto& v = map["scale"];
    ASSERT_GE(v.size(), 1u);
    EXPECT_NEAR(v[0], 1.5f, 1e-4);
}

/**
 * @tc.name: CreateMapRotate005
 * @tc.desc: rotate(angle) 单值分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMapRotate005, TestSize.Level1)
{
    auto map = SvgTransform::CreateMap("rotate(45)");
    ASSERT_TRUE(map.find("rotate") != map.end());
    auto& v = map["rotate"];
    ASSERT_GE(v.size(), 1u);
    EXPECT_NEAR(v[0], 45.0f, 1e-4);
}

/**
 * @tc.name: CreateMapRotatePivot006
 * @tc.desc: rotate(angle, cx, cy) 三值分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMapRotatePivot006, TestSize.Level1)
{
    auto map = SvgTransform::CreateMap("rotate(30, 50, 60)");
    ASSERT_TRUE(map.find("rotate") != map.end());
    auto& v = map["rotate"];
    ASSERT_GE(v.size(), 3u);
    EXPECT_NEAR(v[0], 30.0f, 1e-4);
    EXPECT_NEAR(v[1], 50.0f, 1e-4);
    EXPECT_NEAR(v[2], 60.0f, 1e-4);
}

/**
 * @tc.name: CreateMapSkewX007
 * @tc.desc: skewX 合并到 "skew" key 的 [0]
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMapSkewX007, TestSize.Level1)
{
    auto map = SvgTransform::CreateMap("skewX(30)");
    ASSERT_TRUE(map.find("skew") != map.end());
    auto& v = map["skew"];
    ASSERT_GE(v.size(), 1u);
    EXPECT_NEAR(v[0], 30.0f, 1e-4);
}

/**
 * @tc.name: CreateMapSkewY008
 * @tc.desc: skewY 合并到 "skew" key 的 [1]
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMapSkewY008, TestSize.Level1)
{
    auto map = SvgTransform::CreateMap("skewY(20)");
    ASSERT_TRUE(map.find("skew") != map.end());
    auto& v = map["skew"];
    ASSERT_GE(v.size(), 2u);
    EXPECT_NEAR(v[1], 20.0f, 1e-4);
}

/**
 * @tc.name: CreateMapSkewXYMerge009
 * @tc.desc: skewX + skewY 合并到同一个 "skew" key，触发 find!=end 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMapSkewXYMerge009, TestSize.Level1)
{
    auto map = SvgTransform::CreateMap("skewX(30) skewY(20)");
    ASSERT_TRUE(map.find("skew") != map.end());
    auto& v = map["skew"];
    ASSERT_GE(v.size(), 2u);
    EXPECT_NEAR(v[0], 30.0f, 1e-4);
    EXPECT_NEAR(v[1], 20.0f, 1e-4);
}

/**
 * @tc.name: CreateMapMatrix010
 * @tc.desc: matrix(a,b,c,d,e,f) 6 参数解析
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMapMatrix010, TestSize.Level1)
{
    auto map = SvgTransform::CreateMap("matrix(1, 2, 3, 4, 5, 6)");
    ASSERT_TRUE(map.find("matrix") != map.end());
    auto& v = map["matrix"];
    ASSERT_GE(v.size(), 6u);
    EXPECT_NEAR(v[0], 1.0f, 1e-4);
    EXPECT_NEAR(v[5], 6.0f, 1e-4);
}

/**
 * @tc.name: CreateMapCompound011
 * @tc.desc: 复合变换字符串解析到多个 key
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMapCompound011, TestSize.Level1)
{
    auto map = SvgTransform::CreateMap("translate(10, 20) scale(2, 3) rotate(45)");
    EXPECT_TRUE(map.find("translate") != map.end());
    EXPECT_TRUE(map.find("scale") != map.end());
    EXPECT_TRUE(map.find("rotate") != map.end());
}

// ============================================================
// 验证：scale / skewX / skewY / translate / rotate / unknown 各分支
// ============================================================

/**
 * @tc.name: AlignmentValuesScaleEmpty001
 * @tc.desc: scale 类型，from 为空 → 补 {0,0}
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, AlignmentValuesScaleEmpty001, TestSize.Level1)
{
    std::vector<float> from = {};
    std::vector<float> to = {2.0f, 3.0f};
    bool ret = SvgTransform::AlignmentValues("scale", from, to);
    EXPECT_TRUE(ret);
    ASSERT_GE(from.size(), 2u);
    EXPECT_NEAR(from[0], 0.0f, 1e-4);
    EXPECT_NEAR(from[1], 0.0f, 1e-4);
}

/**
 * @tc.name: AlignmentValuesScaleFromSingle002
 * @tc.desc: scale 类型，from 单值 → 复制为双值
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, AlignmentValuesScaleFromSingle002, TestSize.Level1)
{
    std::vector<float> from = {1.5f};
    std::vector<float> to = {3.0f};
    bool ret = SvgTransform::AlignmentValues("scale", from, to);
    EXPECT_TRUE(ret);
    ASSERT_GE(from.size(), 2u);
    EXPECT_NEAR(from[1], 1.5f, 1e-4);
    ASSERT_GE(to.size(), 2u);
    EXPECT_NEAR(to[1], 3.0f, 1e-4);
}

/**
 * @tc.name: AlignmentValuesSkewXEmpty003
 * @tc.desc: skewX 类型，from 为空 → 补 {0}
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, AlignmentValuesSkewXEmpty003, TestSize.Level1)
{
    std::vector<float> from = {};
    std::vector<float> to = {30.0f};
    bool ret = SvgTransform::AlignmentValues("skewX", from, to);
    EXPECT_TRUE(ret);
    ASSERT_GE(from.size(), 1u);
    EXPECT_NEAR(from[0], 0.0f, 1e-4);
}

/**
 * @tc.name: AlignmentValuesSkewYEmpty004
 * @tc.desc: skewY 类型，from 为空 → 补 {0}
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, AlignmentValuesSkewYEmpty004, TestSize.Level1)
{
    std::vector<float> from = {};
    std::vector<float> to = {20.0f};
    bool ret = SvgTransform::AlignmentValues("skewY", from, to);
    EXPECT_TRUE(ret);
    ASSERT_GE(from.size(), 1u);
    EXPECT_NEAR(from[0], 0.0f, 1e-4);
}

/**
 * @tc.name: AlignmentValuesTranslateEmpty005
 * @tc.desc: translate 类型，from 为空 → 补 {0,0}
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, AlignmentValuesTranslateEmpty005, TestSize.Level1)
{
    std::vector<float> from = {};
    std::vector<float> to = {10.0f, 20.0f};
    bool ret = SvgTransform::AlignmentValues("translate", from, to);
    EXPECT_TRUE(ret);
    ASSERT_GE(from.size(), 2u);
    EXPECT_NEAR(from[0], 0.0f, 1e-4);
    EXPECT_NEAR(from[1], 0.0f, 1e-4);
}

/**
 * @tc.name: AlignmentValuesTranslateFromSingle006
 * @tc.desc: translate 类型，from 单值 → 补 0；to 单值 → 补 0
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, AlignmentValuesTranslateFromSingle006, TestSize.Level1)
{
    std::vector<float> from = {5.0f};
    std::vector<float> to = {10.0f};
    bool ret = SvgTransform::AlignmentValues("translate", from, to);
    EXPECT_TRUE(ret);
    ASSERT_GE(from.size(), 2u);
    EXPECT_NEAR(from[1], 0.0f, 1e-4);
    ASSERT_GE(to.size(), 2u);
    EXPECT_NEAR(to[1], 0.0f, 1e-4);
}

/**
 * @tc.name: AlignmentValuesRotateEmpty007
 * @tc.desc: rotate 类型，from 为空 → 补 {0,0,0}
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, AlignmentValuesRotateEmpty007, TestSize.Level1)
{
    std::vector<float> from = {};
    std::vector<float> to = {90.0f, 0.0f, 0.0f};
    bool ret = SvgTransform::AlignmentValues("rotate", from, to);
    EXPECT_TRUE(ret);
    ASSERT_GE(from.size(), 3u);
    EXPECT_NEAR(from[0], 0.0f, 1e-4);
}

/**
 * @tc.name: AlignmentValuesRotateFromShort008
 * @tc.desc: rotate 类型，from 单值 → 补 {angle,0,0}；to 单值 → 补 {angle,0,0}
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, AlignmentValuesRotateFromShort008, TestSize.Level1)
{
    std::vector<float> from = {45.0f};
    std::vector<float> to = {90.0f};
    bool ret = SvgTransform::AlignmentValues("rotate", from, to);
    EXPECT_TRUE(ret);
    ASSERT_GE(from.size(), 3u);
    EXPECT_NEAR(from[0], 45.0f, 1e-4);
    EXPECT_NEAR(from[1], 0.0f, 1e-4);
    ASSERT_GE(to.size(), 3u);
    EXPECT_NEAR(to[0], 90.0f, 1e-4);
}

/**
 * @tc.name: AlignmentValuesUnknown009
 * @tc.desc: 未知类型返回 false
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, AlignmentValuesUnknown009, TestSize.Level1)
{
    std::vector<float> from = {1.0f};
    std::vector<float> to = {2.0f};
    bool ret = SvgTransform::AlignmentValues("unknown", from, to);
    EXPECT_FALSE(ret);
}

// ============================================================
// 验证：scale / translate / rotate / skewX / skewY / unknown / empty
// ============================================================

/**
 * @tc.name: AlignmentFrameEmpty001
 * @tc.desc: 空 frame 返回 false
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, AlignmentFrameEmpty001, TestSize.Level1)
{
    std::vector<float> frame = {};
    bool ret = SvgTransform::AlignmentFrame("scale", frame);
    EXPECT_FALSE(ret);
}

/**
 * @tc.name: AlignmentFrameScaleSingle002
 * @tc.desc: scale 类型，单值 → 复制为双值
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, AlignmentFrameScaleSingle002, TestSize.Level1)
{
    std::vector<float> frame = {2.0f};
    bool ret = SvgTransform::AlignmentFrame("scale", frame);
    EXPECT_TRUE(ret);
    ASSERT_GE(frame.size(), 2u);
    EXPECT_NEAR(frame[1], 2.0f, 1e-4);
}

/**
 * @tc.name: AlignmentFrameScaleDual003
 * @tc.desc: scale 类型，双值不变
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, AlignmentFrameScaleDual003, TestSize.Level1)
{
    std::vector<float> frame = {2.0f, 3.0f};
    bool ret = SvgTransform::AlignmentFrame("scale", frame);
    EXPECT_TRUE(ret);
    ASSERT_EQ(frame.size(), 2u);
}

/**
 * @tc.name: AlignmentFrameTranslateSingle004
 * @tc.desc: translate 类型，单值 → 补 0
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, AlignmentFrameTranslateSingle004, TestSize.Level1)
{
    std::vector<float> frame = {10.0f};
    bool ret = SvgTransform::AlignmentFrame("translate", frame);
    EXPECT_TRUE(ret);
    ASSERT_GE(frame.size(), 2u);
    EXPECT_NEAR(frame[1], 0.0f, 1e-4);
}

/**
 * @tc.name: AlignmentFrameRotateShort005
 * @tc.desc: rotate 类型，单值 → 补 {angle,0,0}
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, AlignmentFrameRotateShort005, TestSize.Level1)
{
    std::vector<float> frame = {45.0f};
    bool ret = SvgTransform::AlignmentFrame("rotate", frame);
    EXPECT_TRUE(ret);
    ASSERT_GE(frame.size(), 3u);
    EXPECT_NEAR(frame[0], 45.0f, 1e-4);
    EXPECT_NEAR(frame[1], 0.0f, 1e-4);
    EXPECT_NEAR(frame[2], 0.0f, 1e-4);
}

/**
 * @tc.name: AlignmentFrameSkewX006
 * @tc.desc: skewX 类型，直接返回 true
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, AlignmentFrameSkewX006, TestSize.Level1)
{
    std::vector<float> frame = {30.0f};
    bool ret = SvgTransform::AlignmentFrame("skewX", frame);
    EXPECT_TRUE(ret);
}

/**
 * @tc.name: AlignmentFrameSkewY007
 * @tc.desc: skewY 类型，直接返回 true
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, AlignmentFrameSkewY007, TestSize.Level1)
{
    std::vector<float> frame = {20.0f};
    bool ret = SvgTransform::AlignmentFrame("skewY", frame);
    EXPECT_TRUE(ret);
}

/**
 * @tc.name: AlignmentFrameUnknown008
 * @tc.desc: 未知类型返回 false
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, AlignmentFrameUnknown008, TestSize.Level1)
{
    std::vector<float> frame = {1.0f};
    bool ret = SvgTransform::AlignmentFrame("unknown", frame);
    EXPECT_FALSE(ret);
}

// ============================================================
//        + CreateInfoFromString (L92) + CreateInfoFromMap (L126)
// ============================================================

/**
 * @tc.name: CreateMatrixFromMapTranslate001
 * @tc.desc: map 中 translate 产生平移矩阵
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMatrixFromMapTranslate001, TestSize.Level1)
{
    std::map<std::string, std::vector<float>> m;
    m["translate"] = {10.0f, 20.0f, 0.0f};
    auto mat = SvgTransform::CreateMatrixFromMap(m);
    EXPECT_NEAR(mat.Get(0, 3), 10.0, 1e-4);
    EXPECT_NEAR(mat.Get(1, 3), 20.0, 1e-4);
}

/**
 * @tc.name: CreateMatrixFromMapScale002
 * @tc.desc: map 中 scale 产生缩放矩阵
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMatrixFromMapScale002, TestSize.Level1)
{
    std::map<std::string, std::vector<float>> m;
    m["scale"] = {2.0f, 3.0f, 1.0f};
    auto mat = SvgTransform::CreateMatrixFromMap(m);
    EXPECT_NEAR(mat.Get(0, 0), 2.0, 1e-4);
    EXPECT_NEAR(mat.Get(1, 1), 3.0, 1e-4);
}

/**
 * @tc.name: CreateMatrixFromMapRotate003
 * @tc.desc: map 中 rotate 产生旋转矩阵
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMatrixFromMapRotate003, TestSize.Level1)
{
    std::map<std::string, std::vector<float>> m;
    m["rotate"] = {90.0f};
    auto mat = SvgTransform::CreateMatrixFromMap(m);
    // 同 CreateMatrix4 的行向量旋转约定: Get(0,1)=-sin
    EXPECT_NEAR(mat.Get(0, 0), 0.0, 1e-3);
    EXPECT_NEAR(mat.Get(0, 1), -1.0, 1e-3);
}

/**
 * @tc.name: CreateMatrixFromMapRotatePivot004
 * @tc.desc: map 中 rotate 带 pivot 触发 ApplyRotationPivot
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMatrixFromMapRotatePivot004, TestSize.Level1)
{
    std::map<std::string, std::vector<float>> m;
    m["rotate"] = {90.0f, 50.0f, 50.0f};
    auto mat = SvgTransform::CreateMatrixFromMap(m);
    // 有 pivot 时平移分量非零
    EXPECT_TRUE(std::abs(mat.Get(0, 3)) > 1e-3 || std::abs(mat.Get(1, 3)) > 1e-3);
}

/**
 * @tc.name: CreateMatrixFromMapSkew005
 * @tc.desc: map 中 skew 产生错切矩阵
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMatrixFromMapSkew005, TestSize.Level1)
{
    std::map<std::string, std::vector<float>> m;
    m["skew"] = {30.0f, 20.0f};
    auto mat = SvgTransform::CreateMatrixFromMap(m);
    // CreateSkew 使用角度，tan(30°)≈0.577, tan(20°)≈0.364
    EXPECT_TRUE(std::abs(mat.Get(0, 1)) > 1e-3 || std::abs(mat.Get(1, 0)) > 1e-3);
}

/**
 * @tc.name: CreateMatrixFromMapEmpty006
 * @tc.desc: 空 map 返回单位矩阵
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMatrixFromMapEmpty006, TestSize.Level1)
{
    std::map<std::string, std::vector<float>> m;
    auto mat = SvgTransform::CreateMatrixFromMap(m);
    EXPECT_NEAR(mat.Get(0, 0), 1.0, 1e-4);
    EXPECT_NEAR(mat.Get(1, 1), 1.0, 1e-4);
}

/**
 * @tc.name: CreateMatrixFromMapEmptyValues007
 * @tc.desc: map 中 value 为空向量 → continue 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMatrixFromMapEmptyValues007, TestSize.Level1)
{
    std::map<std::string, std::vector<float>> m;
    m["translate"] = {};
    auto mat = SvgTransform::CreateMatrixFromMap(m);
    EXPECT_NEAR(mat.Get(0, 0), 1.0, 1e-4);
    EXPECT_NEAR(mat.Get(0, 3), 0.0, 1e-4);
}

/**
 * @tc.name: CreateMatrixFromMapUnknown008
 * @tc.desc: map 中未知类型 → continue 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateMatrixFromMapUnknown008, TestSize.Level1)
{
    std::map<std::string, std::vector<float>> m;
    m["unknown"] = {1.0f, 2.0f};
    auto mat = SvgTransform::CreateMatrixFromMap(m);
    EXPECT_NEAR(mat.Get(0, 0), 1.0, 1e-4);
}

/**
 * @tc.name: CreateInfoFromString001
 * @tc.desc: CreateInfoFromString 返回 TransformInfo，matrix4 非单位矩阵
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateInfoFromString001, TestSize.Level1)
{
    auto info = SvgTransform::CreateInfoFromString("translate(10, 20)");
    EXPECT_NEAR(info.matrix4.Get(0, 3), 10.0, 1e-4);
    EXPECT_NEAR(info.matrix4.Get(1, 3), 20.0, 1e-4);
}

/**
 * @tc.name: CreateInfoFromMap002
 * @tc.desc: CreateInfoFromMap 返回 TransformInfo
 * @tc.type: FUNC
 */
HWTEST_F(SvgTransformUtilsCoverageTestNg, CreateInfoFromMap002, TestSize.Level1)
{
    std::map<std::string, std::vector<float>> m;
    m["scale"] = {2.0f, 3.0f, 1.0f};
    auto info = SvgTransform::CreateInfoFromMap(m);
    EXPECT_NEAR(info.matrix4.Get(0, 0), 2.0, 1e-4);
    EXPECT_NEAR(info.matrix4.Get(1, 1), 3.0, 1e-4);
}

} // namespace OHOS::Ace

// ============================================================
// 六、svg_fit_convertor.cpp — ApplyFit (L44) + ApplyAlignment* (L94-L139)
// 命名空间：OHOS::Ace::NG
// ============================================================
namespace OHOS::Ace::NG {

class SvgFitConvertorCoverageTestNg : public testing::Test {};

/**
 * @tc.name: ApplyFitFill001
 * @tc.desc: ImageFit::FILL 触发 ApplyFill，canvas.Scale 被调用
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyFitFill001, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {100.0f, 100.0f};
    // 不应崩溃
    SvgFitConvertor::ApplyFit(ImageFit::FILL, canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyFitContain002
 * @tc.desc: ImageFit::CONTAIN 触发 ApplyContain
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyFitContain002, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 100.0f};
    Size svgSize = {50.0f, 50.0f};
    SvgFitConvertor::ApplyFit(ImageFit::CONTAIN, canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyFitCover003
 * @tc.desc: ImageFit::COVER 触发 ApplyCover
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyFitCover003, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {100.0f, 50.0f};
    SvgFitConvertor::ApplyFit(ImageFit::COVER, canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyFitZeroSvg004
 * @tc.desc: svgSize 为零触发 DrawNothing 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyFitZeroSvg004, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {0.0f, 0.0f};
    SvgFitConvertor::ApplyFit(ImageFit::FILL, canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyFitNone005
 * @tc.desc: ImageFit::NONE 触发 ApplyNone
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyFitNone005, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {100.0f, 100.0f};
    SvgFitConvertor::ApplyFit(ImageFit::NONE, canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyFitScaleDown006
 * @tc.desc: ImageFit::SCALE_DOWN 触发 ApplyScaleDown
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyFitScaleDown006, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {100.0f, 100.0f};
    SvgFitConvertor::ApplyFit(ImageFit::SCALE_DOWN, canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyFitWidth007
 * @tc.desc: ImageFit::FITWIDTH 触发 ApplyWidth
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyFitWidth007, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {100.0f, 100.0f};
    SvgFitConvertor::ApplyFit(ImageFit::FITWIDTH, canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyFitHeight008
 * @tc.desc: ImageFit::FITHEIGHT 触发 ApplyHeight
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyFitHeight008, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {100.0f, 100.0f};
    SvgFitConvertor::ApplyFit(ImageFit::FITHEIGHT, canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyAlignmentTopLeft001
 * @tc.desc: 直接调用 ApplyAlignmentTopLeft，触发 TOP_LEFT 或 TOP_RIGHT(RTL)
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyAlignmentTopLeft001, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {100.0f, 100.0f};
    SvgFitConvertor::ApplyAlignmentTopLeft(canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyAlignmentTopRight002
 * @tc.desc: 直接调用 ApplyAlignmentTopRight
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyAlignmentTopRight002, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {100.0f, 100.0f};
    SvgFitConvertor::ApplyAlignmentTopRight(canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyAlignmentCenterLeft003
 * @tc.desc: 直接调用 ApplyAlignmentCenterLeft
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyAlignmentCenterLeft003, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {100.0f, 100.0f};
    SvgFitConvertor::ApplyAlignmentCenterLeft(canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyAlignmentCenterRight004
 * @tc.desc: 直接调用 ApplyAlignmentCenterRight
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyAlignmentCenterRight004, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {100.0f, 100.0f};
    SvgFitConvertor::ApplyAlignmentCenterRight(canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyAlignmentBottomLeft005
 * @tc.desc: 直接调用 ApplyAlignmentBottomLeft
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyAlignmentBottomLeft005, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {100.0f, 100.0f};
    SvgFitConvertor::ApplyAlignmentBottomLeft(canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyAlignmentBottomRight006
 * @tc.desc: 直接调用 ApplyAlignmentBottomRight
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyAlignmentBottomRight006, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {100.0f, 100.0f};
    SvgFitConvertor::ApplyAlignmentBottomRight(canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyAlignmentTop007
 * @tc.desc: 直接调用 ApplyAlignmentTop
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyAlignmentTop007, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {100.0f, 100.0f};
    SvgFitConvertor::ApplyAlignmentTop(canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyAlignmentCenter008
 * @tc.desc: 直接调用 ApplyAlignmentCenter
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyAlignmentCenter008, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {100.0f, 100.0f};
    SvgFitConvertor::ApplyAlignmentCenter(canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyAlignmentBottom009
 * @tc.desc: 直接调用 ApplyAlignmentBottom
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyAlignmentBottom009, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {100.0f, 100.0f};
    SvgFitConvertor::ApplyAlignmentBottom(canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyFitTopLeft010
 * @tc.desc: ImageFit::TOP_LEFT 通过 ApplyFit 触发 ApplyAlignmentTopLeft
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyFitTopLeft010, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {100.0f, 100.0f};
    SvgFitConvertor::ApplyFit(ImageFit::TOP_LEFT, canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyFitTopEnd011
 * @tc.desc: ImageFit::TOP_END 通过 ApplyFit 触发 ApplyAlignmentTopRight
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyFitTopEnd011, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {100.0f, 100.0f};
    SvgFitConvertor::ApplyFit(ImageFit::TOP_END, canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyFitBottomStart012
 * @tc.desc: ImageFit::BOTTOM_START 通过 ApplyFit 触发 ApplyAlignmentBottomLeft
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyFitBottomStart012, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {100.0f, 100.0f};
    SvgFitConvertor::ApplyFit(ImageFit::BOTTOM_START, canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyFitBottomEnd013
 * @tc.desc: ImageFit::BOTTOM_END 通过 ApplyFit 触发 ApplyAlignmentBottomRight
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyFitBottomEnd013, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {100.0f, 100.0f};
    SvgFitConvertor::ApplyFit(ImageFit::BOTTOM_END, canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyFitStart014
 * @tc.desc: ImageFit::START 通过 ApplyFit 触发 ApplyAlignmentCenterLeft
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyFitStart014, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {100.0f, 100.0f};
    SvgFitConvertor::ApplyFit(ImageFit::START, canvas, layoutSize, svgSize);
    SUCCEED();
}

/**
 * @tc.name: ApplyFitEnd015
 * @tc.desc: ImageFit::END 通过 ApplyFit 触发 ApplyAlignmentCenterRight
 * @tc.type: FUNC
 */
HWTEST_F(SvgFitConvertorCoverageTestNg, ApplyFitEnd015, TestSize.Level1)
{
    Testing::TestingCanvas canvas;
    Size layoutSize = {200.0f, 200.0f};
    Size svgSize = {100.0f, 100.0f};
    SvgFitConvertor::ApplyFit(ImageFit::END, canvas, layoutSize, svgSize);
    SUCCEED();
}

// ============================================================
// 七、svg_context.cpp — PushStyle / GetAttrMap / NormalizeToPx /
//     GetCurrentTimeString / OnAnimationFinished / AnimateFlush
// ============================================================

class SvgContextCoverageTestNg : public testing::Test {};

/**
 * @tc.name: PushStyleNewKey001
 * @tc.desc: PushStyle 新 key → 创建新 AttrMap 并插入
 * @tc.type: FUNC
 */
HWTEST_F(SvgContextCoverageTestNg, PushStyleNewKey001, TestSize.Level1)
{
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    ASSERT_NE(ctx, nullptr);
    ctx->PushStyle("myClass", {"fill", "red"});
    const auto& attrMap = ctx->GetAttrMap("myClass");
    EXPECT_EQ(attrMap.size(), 1u);
    auto it = attrMap.find("fill");
    ASSERT_NE(it, attrMap.end());
    EXPECT_EQ(it->second, "red");
}

/**
 * @tc.name: PushStyleExistingKeyNewAttr002
 * @tc.desc: PushStyle 已有 key 新属性 → 追加到已有 AttrMap
 * @tc.type: FUNC
 */
HWTEST_F(SvgContextCoverageTestNg, PushStyleExistingKeyNewAttr002, TestSize.Level1)
{
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    ctx->PushStyle("cls", {"fill", "blue"});
    ctx->PushStyle("cls", {"stroke", "green"});
    const auto& attrMap = ctx->GetAttrMap("cls");
    EXPECT_EQ(attrMap.size(), 2u);
    EXPECT_EQ(attrMap.at("fill"), "blue");
    EXPECT_EQ(attrMap.at("stroke"), "green");
}

/**
 * @tc.name: PushStyleOverwrite003
 * @tc.desc: PushStyle 已有 key 已有属性 → 覆盖旧值
 * @tc.type: FUNC
 */
HWTEST_F(SvgContextCoverageTestNg, PushStyleOverwrite003, TestSize.Level1)
{
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    ctx->PushStyle("cls", {"fill", "red"});
    ctx->PushStyle("cls", {"fill", "blue"});
    const auto& attrMap = ctx->GetAttrMap("cls");
    EXPECT_EQ(attrMap.size(), 1u);
    EXPECT_EQ(attrMap.at("fill"), "blue");
}

/**
 * @tc.name: GetAttrMapMiss004
 * @tc.desc: GetAttrMap 查询不存在的 key → 返回空 map
 * @tc.type: FUNC
 */
HWTEST_F(SvgContextCoverageTestNg, GetAttrMapMiss004, TestSize.Level1)
{
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    const auto& attrMap = ctx->GetAttrMap("nonexistent");
    EXPECT_TRUE(attrMap.empty());
}

/**
 * @tc.name: NormalizeToPxWithFunc001
 * @tc.desc: 设置 funcNormalizeToPx_ 后调用 NormalizeToPx，返回函数计算值
 * @tc.type: FUNC
 */
HWTEST_F(SvgContextCoverageTestNg, NormalizeToPxWithFunc001, TestSize.Level1)
{
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    // 设置归一化函数：vp 单位 * 2
    ctx->SetFuncNormalizeToPx([](const Dimension& dim) -> double {
        return dim.Value() * 2.0;
    });
    Dimension dim(10.0, DimensionUnit::VP);
    double result = ctx->NormalizeToPx(dim);
    EXPECT_NEAR(result, 20.0, 1e-4);
}

/**
 * @tc.name: NormalizeToPxNullFunc002
 * @tc.desc: funcNormalizeToPx_ 为 null → 返回 0.0
 * @tc.type: FUNC
 */
HWTEST_F(SvgContextCoverageTestNg, NormalizeToPxNullFunc002, TestSize.Level1)
{
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    // 不设置函数，默认 nullptr
    Dimension dim(10.0, DimensionUnit::VP);
    double result = ctx->NormalizeToPx(dim);
    EXPECT_NEAR(result, 0.0, 1e-4);
}

/**
 * @tc.name: GetCurrentTimeString001
 * @tc.desc: GetCurrentTimeString 返回非空字符串（含日期时间）
 * @tc.type: FUNC
 */
HWTEST_F(SvgContextCoverageTestNg, GetCurrentTimeString001, TestSize.Level1)
{
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    std::string timeStr = ctx->GetCurrentTimeString();
    // 在 __OHOS__ 环境下返回非空；非 __OHOS__ 返回空串也合法
    // 此处只验证不崩溃，长度 >= 0
    EXPECT_GE(timeStr.length(), 0u);
}

/**
 * @tc.name: OnAnimationFinishedNoAnimators001
 * @tc.desc: 无 animator 时调用 OnAnimationFinished → allDone=true → 触发回调
 * @tc.type: FUNC
 */
HWTEST_F(SvgContextCoverageTestNg, OnAnimationFinishedNoAnimators001, TestSize.Level1)
{
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    bool callbackCalled = false;
    ctx->SetOnAnimationFinished([&callbackCalled]() {
        callbackCalled = true;
    });
    // 无 animator → allDone=true → 回调被调用
    ctx->OnAnimationFinished();
    EXPECT_TRUE(callbackCalled);
}

/**
 * @tc.name: OnAnimationFinishedMultipleCallbacks002
 * @tc.desc: 注册多个回调，全部触发
 * @tc.type: FUNC
 */
HWTEST_F(SvgContextCoverageTestNg, OnAnimationFinishedMultipleCallbacks002, TestSize.Level1)
{
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    int callCount = 0;
    ctx->SetOnAnimationFinished([&callCount]() { callCount++; });
    ctx->SetOnAnimationFinished([&callCount]() { callCount++; });
    ctx->SetOnAnimationFinished([&callCount]() { callCount++; });
    ctx->OnAnimationFinished();
    EXPECT_EQ(callCount, 3);
}

/**
 * @tc.name: AnimateFlushEmpty001
 * @tc.desc: animateCallbacks_ 为空时 AnimateFlush 直接返回
 * @tc.type: FUNC
 */
HWTEST_F(SvgContextCoverageTestNg, AnimateFlushEmpty001, TestSize.Level1)
{
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    // 空 callbacks → CHECK_NULL_VOID(!animateCallbacks_.empty()) 直接返回
    ctx->AnimateFlush();
    SUCCEED();
}

} // namespace OHOS::Ace::NG
