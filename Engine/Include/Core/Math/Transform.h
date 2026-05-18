
#pragma once

#include "MathUtils.h"
#include "Core/Aliases/Types.h"
#include "Core/Utilities/CoreMacros.h"


namespace Mint::Core
{
    class Transform
    {
        public:

            Transform() = default;
            ~Transform() = default;
            Transform(const Vector3& InTranslation): Translation(InTranslation) {}


            void SetTranslation(const Vector3& InTranslation) { Translation = InTranslation; }

            void SetRotationQuat(const Quat& InRotationQuat)
            {
                Rotation = Math::Normalize(InRotationQuat);
                RotationDegrees = Math::RadiansToDegrees(Math::ToEulerAngles(Rotation));
            }
            void SetRotationDegrees(const Vector3& InRotationDegrees)
            {
                RotationDegrees = InRotationDegrees;
                Rotation =  Math::Normalize(Math::QuatFromDegrees(InRotationDegrees));
            }
            void SetRotationRadians(const Vector3& InRotationEulerAngles)
            {
                RotationDegrees = Math::RadiansToDegrees(InRotationEulerAngles);
                Rotation =  Math::Normalize(Math::QuatFromRadians(InRotationEulerAngles));
            }

            void SetScale(const Vector3& InScale) { Scale = InScale; }

            NO_DISCARD FORCEINLINE const Vector3& GetLocation() const { return Translation; }
            NO_DISCARD FORCEINLINE const Vector3& GetRotationDegrees() const { return RotationDegrees; }
            NO_DISCARD FORCEINLINE const Quat& GetRotationQuat() const { return Rotation; }
            NO_DISCARD FORCEINLINE const Vector3& GetScale() const { return Scale; }

            NO_DISCARD FORCEINLINE Matrix4 GetModelMatrix() const
            {
                return glm::translate(Matrix4(1.0f), Translation) *
                    glm::toMat4(Rotation) * glm::scale(Matrix4(1.0f), Scale);
            }

            NO_DISCARD FORCEINLINE Matrix3 GetNormalMatrix() const
            {
                const Matrix3 RotationScaleMat = Matrix3(GetModelMatrix());
                return Math::TransposeMatrix(Math::InverseMatrix(RotationScaleMat));
            }

            NO_DISCARD FORCEINLINE Vector3 GetRight() const { return Rotation * Vec3::Right; }
            NO_DISCARD FORCEINLINE Vector3 GetUp() const { return Rotation * Vec3::Up; }
            NO_DISCARD FORCEINLINE Vector3 GetForward() const { return Rotation * Vec3::Forward; }

        private:

            Vector3 Translation = Vec3::Zero;
            Quat Rotation = Quat(Vec3::Zero);
            Vector3 Scale = Vec3::One;

            Vector3 RotationDegrees = Vec3::Zero;
    };
}
