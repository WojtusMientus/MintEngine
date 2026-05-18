
#include "Core/Camera/Camera.h"

#include "Core/Camera/CameraUtils.h"
#include "Core/Math/MathUtils.h"


namespace Mint::Core
{
    Camera::Camera(const CameraProperties &InProperties): m_CameraProperties(InProperties)
    {
        RecalculateProjectionMatrix();
    }

    void Camera::SetCameraType(CameraType InCameraType)
    {
        m_CameraProperties.CameraType = InCameraType;
        RecalculateProjectionMatrix();
    }

    void Camera::SetCameraFOV(float32 InFOVDegrees)
    {
        m_CameraProperties.PerspectiveProperties.FOV = InFOVDegrees;
        RecalculatePerspectiveProjectionMatrix();
    }

    void Camera::SetCameraAspectRatio(const Vector2& InAspectRatio)
    {
        ASSERT_RETURN(InAspectRatio.y > 0.0f);
        m_CameraProperties.PerspectiveProperties.AspectRatio = InAspectRatio;
        RecalculateProjectionMatrix();
    }

    void Camera::SetPerspectiveCameraWidth(float32 InWidth)
    {
        m_CameraProperties.PerspectiveProperties.AspectRatio.x = InWidth;
        RecalculateProjectionMatrix();
    }

    void Camera::SetPerspectiveCameraHeight(float32 InHeight)
    {
        ASSERT_RETURN(InHeight > 0.0f);
        m_CameraProperties.PerspectiveProperties.AspectRatio.y = InHeight;
        RecalculateProjectionMatrix();
    }

    void Camera::SetOrthoCameraSize(const Vector2& InSize)
    {
        m_CameraProperties.OrthographicProperties.Size = InSize;
        RecalculateProjectionMatrix();
    }

    void Camera::SetOrthoCameraWidth(float32 InWidth)
    {
        m_CameraProperties.OrthographicProperties.Size.x = InWidth;
        RecalculateProjectionMatrix();
    }

    void Camera::SetOrthoCameraHeight(float32 InHeight)
    {
        m_CameraProperties.OrthographicProperties.Size.y = InHeight;
        RecalculateProjectionMatrix();
    }

    void Camera::SetCameraNearPlane(float32 InNearPlane)
    {
        m_CameraProperties.Near = InNearPlane;
        RecalculateProjectionMatrix();
    }

    void Camera::SetCameraFarPlane(float32 InFarPlane)
    {
        m_CameraProperties.Far = InFarPlane;
        RecalculateProjectionMatrix();
    }

    void Camera::SetCameraPerspectiveProperties(const PerspectiveCameraProperties& InProperties)
    {
        m_CameraProperties.PerspectiveProperties = InProperties;
        RecalculateProjectionMatrix();
    }

    void Camera::SetCameraOrthographicProperties(const OrthographicCameraProperties& InProperties)
    {
        m_CameraProperties.OrthographicProperties = InProperties;
        RecalculateProjectionMatrix();
    }

    void Camera::RecalculateProjectionMatrix()
    {
        switch (m_CameraProperties.CameraType)
        {
            case CameraType::Perspective:
                RecalculatePerspectiveProjectionMatrix();
                break;

            case CameraType::Orthographic:
                RecalculateOrthographicProjectionMatrix();
                break;

            default:
                break;
        }
    }

    void Camera::RecalculatePerspectiveProjectionMatrix()
    {
        m_ProjectionMatrix = CameraUtils::GetPerspectiveProjectionMatrix(m_CameraProperties.PerspectiveProperties.FOV,
            m_CameraProperties.PerspectiveProperties.AspectRatio.x / m_CameraProperties.PerspectiveProperties.AspectRatio.y,
                    m_CameraProperties.Near, m_CameraProperties.Far);
    }

    void Camera::RecalculateOrthographicProjectionMatrix()
    {
        m_ProjectionMatrix = CameraUtils::GetOrthographicProjectionMatrix(-m_CameraProperties.OrthographicProperties.Size.x / 2,
            m_CameraProperties.OrthographicProperties.Size.x / 2, -m_CameraProperties.OrthographicProperties.Size.y / 2,
            m_CameraProperties.OrthographicProperties.Size.y / 2, m_CameraProperties.Near, m_CameraProperties.Far);
    }
}
