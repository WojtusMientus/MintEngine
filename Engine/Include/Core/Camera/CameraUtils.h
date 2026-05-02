
#pragma once
#include "Camera.h"
#include "Core/Aliases/Types.h"
#include "Core/Math/MathUtils.h"
#include "Core/Utilities/CoreMacros.h"
#include "ext/matrix_clip_space.hpp"


namespace Mint::Core
{
    struct CameraUtils
    {
        NO_DISCARD FORCEINLINE static Matrix4 GetPerspectiveProjectionMatrix(float32 InDegreesFOV,
            float32 InAspectRatio, float32 InNearPlane, float32 InFarPlane)
        {
            return  glm::perspective(Math::DegreesToRadians(InDegreesFOV), InAspectRatio, InNearPlane, InFarPlane);
        }

        NO_DISCARD FORCEINLINE static Matrix4 GetDefaultProjectionMatrix(const CameraProperties& InProperties
            = CameraProperties())
        {
            return  glm::perspective(Math::DegreesToRadians(InProperties.PerspectiveProperties.FOV),
                InProperties.PerspectiveProperties.Width / InProperties.PerspectiveProperties.Height,
                InProperties.Near, InProperties.Far);
        }

        NO_DISCARD FORCEINLINE static Matrix4 GetOrthographicProjectionMatrix(float32 InLeft, float32 InRight,
            float32 InBottom, float32 InTop, float32 InNearPlane, float32 InFarPlane)
        {
            return  glm::ortho(InLeft, InRight, InBottom, InTop, InNearPlane, InFarPlane);
        }
    };
}
