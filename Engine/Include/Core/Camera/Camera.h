#pragma once

#include "Core/Utilities/Core.h"


namespace Mint::Core
{

    enum class CameraType: uint8
    {
        Perspective = 0,
        Orthographic = 1
    };

    struct PerspectiveCameraProperties
    {
        float32 FOV = 75;
        Vector2 AspectRatio = Vector2(16, 9);
    };

    struct OrthographicCameraProperties
    {
        Vector2 Size = Vector2(20, 20);
    };

    struct CameraProperties
    {
        CameraType CameraType = CameraType::Perspective;

        PerspectiveCameraProperties PerspectiveProperties;
        OrthographicCameraProperties OrthographicProperties;

        float32 Near = 0.1f;
        float32 Far = 1000.0f;
    };

    class Camera
    {
        DEFINE_LOG_CATEGORY(Camera)

        public:

            Camera(const CameraProperties& InProperties = CameraProperties());
            ~Camera() = default;

            void SetCameraType(CameraType InCameraType);

            void SetCameraFOV(float32 InFOVDegrees);
            void SetCameraAspectRatio(const Vector2& InAspectRatio);
            void SetPerspectiveCameraWidth(float32 InWidth);
            void SetPerspectiveCameraHeight(float32 InHeight);

            void SetOrthoCameraSize(const Vector2& InSize);
            void SetOrthoCameraWidth(float32 InWidth);
            void SetOrthoCameraHeight(float32 InHeight);

            void SetCameraNearPlane(float32 InNearPlane);
            void SetCameraFarPlane(float32 InFarPlane);

            void SetCameraPerspectiveProperties(const PerspectiveCameraProperties& InProperties);
            void SetCameraOrthographicProperties(const OrthographicCameraProperties& InProperties);

            NO_DISCARD FORCEINLINE bool IsCameraPerspective() const
                { return m_CameraProperties.CameraType == CameraType::Perspective; }
            NO_DISCARD FORCEINLINE bool IsCameraOrthographic() const
                { return m_CameraProperties.CameraType == CameraType::Orthographic; }

            NO_DISCARD FORCEINLINE const Matrix4& GetProjectionMatrix() const { return m_ProjectionMatrix; }

            NO_DISCARD FORCEINLINE CameraProperties GetCameraProperties() { return m_CameraProperties; }
            NO_DISCARD FORCEINLINE const CameraProperties& GetCameraProperties() const { return m_CameraProperties; }

        private:

            void RecalculateProjectionMatrix();
            void RecalculatePerspectiveProjectionMatrix();
            void RecalculateOrthographicProjectionMatrix();

            Matrix4 m_ProjectionMatrix = Matrix4(1.0f);
            CameraProperties m_CameraProperties = CameraProperties();
    };
}
