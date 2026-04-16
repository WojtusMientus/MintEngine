
#include "Core/Camera/Camera.h"
#include "GLM/ext/matrix_transform.hpp"
#include "GLM/ext/matrix_clip_space.hpp"


namespace Mint::Core
{
    Camera::Camera(const CameraProperties &InProperties): m_CameraProperties(InProperties)
    {
    }

    Camera::~Camera()
    {
    }

    void Camera::Init()
    {
        RecalculateViewProjectionMatrix();
        MT_LOG_INFO("Init");
    }

    void Camera::SetPosition(const Vector3 &InPosition)
    {
        m_Position = InPosition;
        RecalculateViewProjectionMatrix();
    }

    void Camera::SetCameraType(CameraType InCameraType)
    {
        m_CameraProperties.CameraType = InCameraType;
        RecalculateViewProjectionMatrix();
    }

    void Camera::RecalculateViewMatrix()
    {
        m_ViewMatrix = glm::translate(Matrix4(1.0f), -m_Position);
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

    void Camera::RecalculateViewProjectionMatrix()
    {
        RecalculateViewMatrix();
        RecalculateProjectionMatrix();
        m_ViewProjectionMatrix = m_ProjectionMatrix * m_ViewMatrix;
    }

    void Camera::RecalculatePerspectiveProjectionMatrix()
    {
        m_ProjectionMatrix = glm::perspective(glm::radians(m_CameraProperties.PerspectiveProperties.FOV),
            m_CameraProperties.PerspectiveProperties.Width / m_CameraProperties.PerspectiveProperties.Height,
                    m_CameraProperties.Near, m_CameraProperties.Far);
    }

    void Camera::RecalculateOrthographicProjectionMatrix()
    {
        m_ProjectionMatrix = glm::ortho(m_CameraProperties.OrthographicProperties.Left,
            m_CameraProperties.OrthographicProperties.Right, m_CameraProperties.OrthographicProperties.Bottom,
            m_CameraProperties.OrthographicProperties.Top, m_CameraProperties.Near, m_CameraProperties.Far);
    }
}
