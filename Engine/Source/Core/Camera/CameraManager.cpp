
#include "Core/Camera/CameraManager.h"

#include "Core/Game/Scene/SceneManager.h"
#include "Core/Utilities/ArrayUtils.h"


namespace Mint::Core
{
    void CameraManager::RegisterSceneCamera(CameraComponent* InCameraComponent)
    {
        if (!IsValidRaw(InCameraComponent))
        {
            return;
        }

        m_WeakRegisteredCameras.Add(TWeakObjectPtr<CameraComponent>(InCameraComponent));
    }

    void CameraManager::UnregisterSceneCamera(const CameraComponent* InCameraComponent)
    {
        if (!IsValidRaw(InCameraComponent))
        {
            return;
        }

        const int32 ComponentIndex = ArrayUtils::FindWeakObjectIndex(m_WeakRegisteredCameras, InCameraComponent);
        if (ComponentIndex != INVALID_INDEX)
        {
            m_WeakRegisteredCameras.RemoveAt(ComponentIndex);
        }
        ResolveCurrentCamera();
    }

    void CameraManager::ResolveCurrentCamera()
    {
        TWeakObjectPtr<CameraComponent> ResolvedCamera;
        uint32 BestPriority = 0;

        for (const TWeakObjectPtr<CameraComponent>& CurrentCamera : m_WeakRegisteredCameras)
        {
            if (!CanUseCamera(CurrentCamera))
            {
                continue;
            }

            if (!ResolvedCamera.IsValid() || CurrentCamera.Get()->GetPriority() > BestPriority)
            {
                ResolvedCamera = CurrentCamera;
                BestPriority = CurrentCamera.Get()->GetPriority();
            }
        }

        m_CurrentCamera = ResolvedCamera;
    }

    void CameraManager::SetCurrentCamera(CameraComponent* InCameraComponent)
    {
        TWeakObjectPtr<CameraComponent> WeakCamera(InCameraComponent);

        if (!CanUseCamera(WeakCamera))
        {
            return;
        }

        m_CurrentCamera = WeakCamera;
    }

    void CameraManager::UpdateSceneContext()
    {
        m_SceneContext.CameraPosition = GetCameraPosition();
        m_SceneContext.ViewProjectionMat = GetViewProjectionMatrix();
    }
}
