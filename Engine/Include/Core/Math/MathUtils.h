
#pragma once

#include "Core/Aliases/Types.h"
#include "Core/Utilities/CoreMacros.h"
#include "ext/matrix_transform.hpp"
#include "glm/gtx/quaternion.hpp"


namespace Mint::Core
{

    struct Vec2
    {
        inline static Vector2 Zero = Vector2(0.0f);
        inline static Vector2 One = Vector2(1.0f);

        inline static Vector2 Right = Vector2(1.0f, 0.0f);
        inline static Vector2 Left = Vector2(-1.0f, 0.0f);

        inline static Vector2 Up = Vector2(0.0f, 1.0f);
        inline static Vector2 Down = Vector2(0.0f, -1.0f);
    };

    struct Vec3
    {
        inline static Vector3 Zero = Vector3(0.0f);
        inline static Vector3 One = Vector3(1.0f);

        inline static Vector3 Right = Vector3(1.0f, 0.0f, 0.0f);
        inline static Vector3 Left = Vector3(-1.0f, 0.0f, 0.0f);

        inline static Vector3 Up = Vector3(0.0f, 1.0f, 0.0f);
        inline static Vector3 Down = Vector3(0.0f, -1.0f, 0.0f);

        inline static Vector3 Forward = Vector3(0.0f, 0.0f, 1.0f);
        inline static Vector3 Back = Vector3(0.0f, 0.0f, -1.0f);
    };

    struct Vec4
    {
        inline static Vector4 Zero = Vector4(0.0f);
        inline static Vector4 One = Vector4(1.0f);
    };

    struct Color
    {
        inline static Vector3 White = Vector3(1.0f);
        inline static Vector3 Black = Vector3(0.0f);

        inline static Vector3 Red = Vector3(1.0f, 0.0f, 0.0f);
        inline static Vector3 Green = Vector3(0.0f, 1.0f, 0.0f);
        inline static Vector3 Blue = Vector3(0.0f, 0.0f, 1.0f);

        inline static Vector3 Yellow = Vector3(1.0f, 1.0f, 0.0f);
        inline static Vector3 Cyan = Vector3(0.0f, 1.0f, 1.0f);
        inline static Vector3 Magenta = Vector3(1.0f, 0.0f, 1.0f);
    };


    struct Mat4
    {
        inline static Matrix4 Identity = Matrix4(1.0f);
    };


    struct Math
    {

        inline static constexpr float32 PI = glm::pi<float32>();

        template<typename T>
        NO_DISCARD FORCEINLINE static T RadiansToDegrees(const T InRadians) { return glm::degrees(InRadians); }
        template<typename T>
        NO_DISCARD FORCEINLINE static T DegreesToRadians(const T InDegrees) { return glm::radians(InDegrees); }

        NO_DISCARD FORCEINLINE static Vector3 ToEulerAngles(const Quat& InQuat) { return glm::eulerAngles(InQuat); }

        NO_DISCARD FORCEINLINE static Quat InverseQuat(const Quat& InQuat) { return glm::inverse(InQuat); }


        NO_DISCARD FORCEINLINE static Matrix3 TransposeMatrix(const Matrix3& InMatrix) { return glm::transpose(InMatrix); }
        NO_DISCARD FORCEINLINE static Matrix3 InverseMatrix(const Matrix3& InMatrix) { return glm::inverse(InMatrix); }

        NO_DISCARD FORCEINLINE static Matrix4 TransposeMatrix(const Matrix4& InMatrix) { return glm::transpose(InMatrix); }
        NO_DISCARD FORCEINLINE static Matrix4 InverseMatrix(const Matrix4& InMatrix) { return glm::inverse(InMatrix); }


        NO_DISCARD FORCEINLINE static float32 Sin(float32 InDegrees) { return glm::sin(glm::radians(InDegrees)); }
        NO_DISCARD FORCEINLINE static float32 Cos(float32 InDegrees) { return glm::cos(glm::radians(InDegrees)); }

        NO_DISCARD FORCEINLINE static float32 Dot(Vector3 InVector1, Vector3 InVector2) { return glm::dot(InVector1, InVector2); }


        template<typename T>
        NO_DISCARD FORCEINLINE static T Lerp(const T& InFirstValue, const T& InSecondValue, float32 InValueT)
            { return glm::mix(InFirstValue, InSecondValue, InValueT); }


        template<typename T>
        NO_DISCARD FORCEINLINE static T Floor(const T& InValue) { return glm::floor(InValue); }
        template<typename T>
        NO_DISCARD FORCEINLINE static T Ceil(const T& InValue) { return glm::ceil(InValue); }


        template<typename T>
        NO_DISCARD FORCEINLINE static T Normalize(const T& InValue) { return glm::normalize(InValue); }
        template<typename T>
        NO_DISCARD FORCEINLINE static float32 Length(const T& InValue) { return glm::length(InValue); }
        template<typename T>
        NO_DISCARD FORCEINLINE static float32 LengthSquared(const T& InValue) { return glm::length2(InValue); }



        NO_DISCARD FORCEINLINE static Matrix4 LookAt(const Vector3& InPosition, const Vector3& InTarget, const Vector3& InUpVector)
            { return glm::lookAt(InPosition, InTarget, InUpVector); }



        NO_DISCARD FORCEINLINE static float32 ClampFloat(float32 InValue, float32 MinValue, float32 MaxValue)
            { return glm::clamp(InValue, MinValue, MaxValue); }

        template <typename T>
        NO_DISCARD FORCEINLINE static T Max(const T& FirstValue, const T& SecondValue) { return glm::max(FirstValue, SecondValue); }

        template <typename T>
        NO_DISCARD FORCEINLINE static T Min(const T& FirstValue, const T& SecondValue) { return glm::min(FirstValue, SecondValue); }

        NO_DISCARD FORCEINLINE static int32 Pow(int32 InValue, int32 InPower) { return glm::pow(InValue, InPower); }
        NO_DISCARD FORCEINLINE static float32 Pow(float32 InValue, float32 InPower) { return glm::pow(InValue, InPower); }

        NO_DISCARD FORCEINLINE static int32 Round(int32 InValue) { return glm::round(InValue); }
        NO_DISCARD FORCEINLINE static float32 Round(float32 InValue) { return glm::round(InValue); }


        NO_DISCARD FORCEINLINE static Quat AngleAxis(const Vector3& InAxis, float32 InDegreesAngle)
        { return glm::angleAxis(glm::radians(InDegreesAngle), InAxis);  }



        NO_DISCARD FORCEINLINE static Quat QuatFromDegrees(const Vector3& InRotationDegrees)
            { return Quat(Math::DegreesToRadians(InRotationDegrees)); }

        NO_DISCARD FORCEINLINE static Quat QuatFromRadians(const Vector3& InRotationRadians)
            { return Quat(InRotationRadians); }


        NO_DISCARD FORCEINLINE static int32 ToInt(const String& InString)  { return std::stoi(InString); }

    };
}
