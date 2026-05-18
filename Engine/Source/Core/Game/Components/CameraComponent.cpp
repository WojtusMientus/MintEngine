
#include "Core/Game/Components/CameraComponent.h"
#include "Core/Camera/CameraManager.h"

namespace Mint::Core
{
    void CameraComponent::Init(GameObject* InGameObject)
    {
        SceneComponent::Init(InGameObject);
        CameraManager::Get().RegisterSceneCamera(this);
    }

    void CameraComponent::PostInit()
    {
        SceneComponent::PostInit();
        CameraManager::Get().ResolveCurrentCamera();
    }

    void CameraComponent::Shutdown()
    {
        CameraManager::Get().UnregisterSceneCamera(this);
        CameraManager::Get().ResolveCurrentCamera();
        SceneComponent::Shutdown();
    }

    void CameraComponent::SetCameraType(CameraType InCameraType)
    {
        m_Camera.SetCameraType(InCameraType);
    }

    void CameraComponent::SetPerspectiveCameraFOV(float32 InFOVDegrees)
    {
        m_Camera.SetCameraFOV(InFOVDegrees);
    }

    void CameraComponent::SetPerspectiveCameraAspectRatio(const Vector2& InAspectRatio)
    {
        m_Camera.SetCameraAspectRatio(InAspectRatio);
    }

    void CameraComponent::SetPerspectiveCameraWidth(float32 InWidth)
    {
       m_Camera.SetPerspectiveCameraWidth(InWidth);
    }

    void CameraComponent::SetPerspectiveCameraHeight(float32 InHeight)
    {
        m_Camera.SetPerspectiveCameraHeight(InHeight);
    }

    void CameraComponent::SetOrthoSize(const Vector2& InSize)
    {
        m_Camera.SetOrthoCameraSize(InSize);
    }

    void CameraComponent::SetOrthoCameraWidth(float32 InWidth)
    {
        m_Camera.SetOrthoCameraWidth(InWidth);
    }

    void CameraComponent::SetOrthoCameraHeight(float32 InHeight)
    {
        m_Camera.SetOrthoCameraHeight(InHeight);
    }

    void CameraComponent::SetCameraNearPlane(float32 InNearPlane)
    {
        m_Camera.SetCameraNearPlane(InNearPlane);
    }

    void CameraComponent::SetCameraFarPlane(float32 InFarPlane)
    {
        m_Camera.SetCameraFarPlane(InFarPlane);
    }

    void CameraComponent::SetPriority(uint32 InPriority)
    {
        m_Priority = InPriority;
        CameraManager::Get().ResolveCurrentCamera();
    }

    void CameraComponent::SetCameraEnabled(bool InIsEnabled)
    {
        m_IsEnabled = InIsEnabled;
        CameraManager::Get().ResolveCurrentCamera();
    }
}
