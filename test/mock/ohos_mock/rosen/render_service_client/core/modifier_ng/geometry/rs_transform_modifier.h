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

#ifndef FOUNDATION_ACE_TEST_MOCK_OHOS_MOCK_RENDER_SERVICE_CLIENT_CORE_MODIFIER_NG_GEOMETRY_RS_TRANSFORM_MODIFIER_H
#define FOUNDATION_ACE_TEST_MOCK_OHOS_MOCK_RENDER_SERVICE_CLIENT_CORE_MODIFIER_NG_GEOMETRY_RS_TRANSFORM_MODIFIER_H
#include "modifier_ng/rs_modifier_ng.h"
#include "ui/rs_render_context_types.h"
namespace OHOS::Rosen::ModifierNG {
class RSTransformModifier : public RSModifier {
public:
    RSModifierType GetType() const override
    {
        return RSModifierType::TRANSFORM;
    }
    void SetSandBox(std::optional<Vector2f> parentPosition)
    {
        sandBox_ = parentPosition;
        properties_[RSPropertyType::SANDBOX] =
            std::make_shared<RSAnimatableProperty<std::optional<Vector2f>>>(parentPosition);
    }
    void SetPositionZ(float positionZ)
    {
        positionZ_ = positionZ;
        properties_[RSPropertyType::POSITION_Z] = std::make_shared<RSAnimatableProperty<float>>(positionZ);
    }
    void SetPositionZApplicableCamera3D(bool isApplicable)
    {
        positionZApplicableCamera3D_ = isApplicable;
        properties_[RSPropertyType::POSITION_Z_APPLICABLE_CAMERA3D] =
            std::make_shared<RSAnimatableProperty<bool>>(isApplicable);
    }
    void SetPivot(const Vector2f& pivot, bool animatable = true)
    {
        pivot_ = pivot;
        properties_[RSPropertyType::PIVOT] = std::make_shared<RSAnimatableProperty<Vector2f>>(pivot);
    }
    void SetPivotZ(float pivotZ)
    {
        pivotZ_ = pivotZ;
        properties_[RSPropertyType::PIVOT_Z] = std::make_shared<RSAnimatableProperty<float>>(pivotZ);
    }
    std::optional<Vector2f> GetSandBox() const
    {
        return sandBox_;
    }
    float GetPositionZ() const
    {
        return positionZ_;
    }
    bool GetPositionZApplicableCamera3D() const
    {
        return positionZApplicableCamera3D_;
    }
    Vector2f GetPivot() const
    {
        return pivot_;
    }
    float GetPivotZ() const
    {
        return pivotZ_;
    }
    void SetQuaternion(const Quaternion& quaternion)
    {
        quaternion_ = quaternion;
        properties_[RSPropertyType::QUATERNION] = std::make_shared<RSAnimatableProperty<Quaternion>>(quaternion);
    }
    void SetRotation(float degree)
    {
        rotation_ = degree;
        properties_[RSPropertyType::ROTATION] = std::make_shared<RSAnimatableProperty<float>>(degree);
    }
    void SetRotationX(float degree)
    {
        rotationX_ = degree;
        properties_[RSPropertyType::ROTATION_X] = std::make_shared<RSAnimatableProperty<float>>(degree);
    }
    void SetRotationY(float degree)
    {
        rotationY_ = degree;
        properties_[RSPropertyType::ROTATION_Y] = std::make_shared<RSAnimatableProperty<float>>(degree);
    }
    Quaternion GetQuaternion() const
    {
        return quaternion_;
    }
    float GetRotation() const
    {
        return rotation_;
    }
    float GetRotationX() const
    {
        return rotationX_;
    }
    float GetRotationY() const
    {
        return rotationY_;
    }
    void SetCameraDistance(float cameraDistance)
    {
        cameraDistance_ = cameraDistance;
        properties_[RSPropertyType::CAMERA_DISTANCE] = std::make_shared<RSAnimatableProperty<float>>(cameraDistance);
    }
    void SetTranslate(const Vector2f& translate)
    {
        translate_ = translate;
        properties_[RSPropertyType::TRANSLATE] = std::make_shared<RSAnimatableProperty<Vector2f>>(translate);
    }
    void SetTranslateZ(float translate)
    {
        translateZ_ = translate;
        properties_[RSPropertyType::TRANSLATE_Z] = std::make_shared<RSAnimatableProperty<float>>(translate);
    }
    float GetCameraDistance() const
    {
        return cameraDistance_;
    }
    Vector2f GetTranslate() const
    {
        return translate_;
    }
    float GetTranslateZ() const
    {
        return translateZ_;
    }
    void SetScale(const Vector2f& scale)
    {
        scale_ = scale;
        properties_[RSPropertyType::SCALE] = std::make_shared<RSAnimatableProperty<Vector2f>>(scale);
    }
    void SetScaleZ(float scaleZ)
    {
        scaleZ_ = scaleZ;
        properties_[RSPropertyType::SCALE_Z] = std::make_shared<RSAnimatableProperty<float>>(scaleZ);
    }
    void SetSkew(const Vector3f& skew)
    {
        skew_ = skew;
        properties_[RSPropertyType::SKEW] = std::make_shared<RSAnimatableProperty<Vector3f>>(skew);
    }
    void SetPersp(const Vector4f& persp)
    {
        persp_ = persp;
        properties_[RSPropertyType::PERSP] = std::make_shared<RSAnimatableProperty<Vector4f>>(persp);
    }
    Vector2f GetScale() const
    {
        return scale_;
    }
    float GetScaleZ() const
    {
        return scaleZ_;
    }
    Vector3f GetSkew() const
    {
        return skew_;
    }
    Vector4f GetPersp() const
    {
        return persp_;
    }
    std::optional<Vector2f> sandBox_ {};
    float positionZ_ {};
    bool positionZApplicableCamera3D_ {};
    Vector2f pivot_ { 0.5f, 0.5f };
    float pivotZ_ {};
    Quaternion quaternion_ {};
    float rotation_ {};
    float rotationX_ {};
    float rotationY_ {};
    float cameraDistance_ {};
    Vector2f translate_ {};
    float translateZ_ {};
    Vector2f scale_ { 1, 1 };
    float scaleZ_ {};
    Vector3f skew_ {};
    Vector4f persp_ {};
};
} // namespace OHOS::Rosen::ModifierNG

#endif // FOUNDATION_ACE_TEST_MOCK_OHOS_MOCK_RENDER_SERVICE_CLIENT_CORE_MODIFIER_NG_GEOMETRY_RS_TRANSFORM_MODIFIER_H
