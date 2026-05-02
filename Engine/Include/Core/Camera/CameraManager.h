#pragma once


#include "CameraUtils.h"
#include "Core/Game/Components/CameraComponent.h"
#include "Core/Interfaces/ISubsystem.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{

    class CameraManager: public ISubsystem<CameraManager>
    {
        DEFINE_LOG_CATEGORY_OVERRIDE(CameraManager)

        public:
            CameraManager() = default;
            ~CameraManager() override = default;

            void RegisterSceneCamera(CameraComponent* InCameraComponent);
            void UnregisterSceneCamera(const CameraComponent* InCameraComponent);

            void ResolveCurrentCamera();
            void SetCurrentCamera(CameraComponent* InCameraComponent);


            NO_DISCARD FORCEINLINE TWeakObjectPtr<CameraComponent> GetCurrentCamera() const { return m_CurrentCamera; }

            NO_DISCARD FORCEINLINE Matrix4 GetProjectionMatrix() const
                { return CanUseCurrentCameraInternal() ? m_CurrentCamera.Get()->GetProjectionMatrix() :
                CameraUtils::GetDefaultProjectionMatrix(); }

            NO_DISCARD FORCEINLINE Matrix4 GetViewMatrix() const
                { return CanUseCurrentCameraInternal() ? m_CurrentCamera.Get()->GetViewMatrix() :
                Math::InverseMatrix(glm::translate(Mat4::Identity, Vector3(0.0f, 0.0f, 10.0f))); }

            NO_DISCARD FORCEINLINE Matrix4 GetViewProjectionMatrix() const
                { return GetProjectionMatrix() * GetViewMatrix(); }

            NO_DISCARD FORCEINLINE static bool CanUseCamera(const TWeakObjectPtr<CameraComponent>& InCamera)
                { return InCamera.IsValid() && InCamera.Get()->IsEnabled(); }


        private:

            NO_DISCARD FORCEINLINE bool CanUseCurrentCameraInternal() const { return CanUseCamera(m_CurrentCamera); }

            TWeakObjectPtr<CameraComponent> m_CurrentCamera = TWeakObjectPtr<CameraComponent>(nullptr);
            TArray<TWeakObjectPtr<CameraComponent>> m_WeakRegisteredCameras;
    };
}
