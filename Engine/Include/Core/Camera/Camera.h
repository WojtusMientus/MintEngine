#pragma once

#include "Core/Utilities/Core.h"


namespace Mint::Core
{

    enum class CameraType: uint8
    {
        None,
        Perspective,
        Orthographic
    };

    struct PerspectiveCameraProperties
    {
        float32 FOV = 75;
        float32 Width = 1600;
        float32 Height = 900;
    };

    struct OrthographicCameraProperties
    {
        float32 Right = 1.0f;
        float32 Left = -1.0f;
        float32 Top = 1.0f;
        float32 Bottom = -1.0f;
    };

    struct CameraProperties
    {
        float32 Near = 0.01f;
        float32 Far = 1000.0f;

        PerspectiveCameraProperties PerspectiveProperties;
        OrthographicCameraProperties OrthographicProperties;

        CameraType CameraType = CameraType::Perspective;
    };

    class Camera: public ILifecycle
    {
        DEFINE_LOG_CATEGORY(Camera)

        public:

            Camera(const CameraProperties& InProperties = CameraProperties());
            ~Camera();

            void Init() override;

            void SetPosition(const Vector3& InPosition);
            void SetCameraType(CameraType InCameraType);

            NO_DISCARD FORCEINLINE Matrix4 GetViewProjectionMatrix() { return m_ViewProjectionMatrix; }

        private:

            void RecalculateViewMatrix();
            void RecalculateProjectionMatrix();
            void RecalculateViewProjectionMatrix();

            void RecalculatePerspectiveProjectionMatrix();
            void RecalculateOrthographicProjectionMatrix();

            Matrix4 m_ProjectionMatrix = Matrix4(1.0f);
            Matrix4 m_ViewMatrix = Matrix4(1.0f);
            Matrix4 m_ViewProjectionMatrix = Matrix4(1.0f);

            Vector3 m_Position = Vector3(0.0f, 0.0f, 5.0f);

            CameraProperties m_CameraProperties = CameraProperties();
    };
}
