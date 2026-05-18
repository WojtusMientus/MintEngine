#pragma once

#include "Component.h"
#include "SceneComponent.h"
#include "Core/Camera/Camera.h"


namespace Mint::Core
{
    class CameraComponent: public SceneComponent
    {
        DECLARE_COMPONENT(CameraComponent);

        public:
            CameraComponent() = default;
            ~CameraComponent() override = default;

            void Init(GameObject* InGameObject) override;
            void PostInit() override;
            void Shutdown() override;

            void SetCameraType(CameraType InCameraType);

            void SetPerspectiveCameraFOV(float32 InFOVDegrees);
            void SetPerspectiveCameraAspectRatio(const Vector2& InAspectRatio);
            void SetPerspectiveCameraWidth(float32 InWidth);
            void SetPerspectiveCameraHeight(float32 InHeight);

            void SetOrthoSize(const Vector2& InSize);
            void SetOrthoCameraWidth(float32 InWidth);
            void SetOrthoCameraHeight(float32 InHeight);

            void SetCameraNearPlane(float32 InNearPlane);
            void SetCameraFarPlane(float32 InFarPlane);


            NO_DISCARD FORCEINLINE const Matrix4& GetProjectionMatrix() const
                { return m_Camera.GetProjectionMatrix(); }

            NO_DISCARD FORCEINLINE Matrix4 GetViewMatrix() const
                { return Math::InverseMatrix(GetWorldMatrix()); }

            NO_DISCARD FORCEINLINE Matrix4 GetViewProjectionMatrix() const
                { return GetProjectionMatrix() * GetViewMatrix(); }

            NO_DISCARD FORCEINLINE CameraType GetCameraType() const
                { return m_Camera.GetCameraProperties().CameraType; }

            NO_DISCARD FORCEINLINE CameraProperties GetCameraProperties()
                { return m_Camera.GetCameraProperties(); }
            NO_DISCARD FORCEINLINE const CameraProperties& GetCameraProperties() const
             { return m_Camera.GetCameraProperties(); }

            void SetPriority(uint32 InPriority);
            NO_DISCARD FORCEINLINE uint32 GetPriority() const { return m_Priority; }

            void SetCameraEnabled(bool InIsEnabled);
            NO_DISCARD FORCEINLINE bool IsCameraEnabled() const { return m_IsEnabled && !IsPendingDestroy() &&
                (IsInitialized() || IsActive()); }
            NO_DISCARD FORCEINLINE bool IsCameraEnabledRaw() const { return m_IsEnabled; }


            static constexpr uint32 EditorCameraPriority = UINT_MAX;

        private:

            Camera m_Camera = Camera();
            uint32 m_Priority = DefaultCameraPriority;
            bool m_IsEnabled = true;

            inline static uint32 DefaultCameraPriority = 1;
    };
}