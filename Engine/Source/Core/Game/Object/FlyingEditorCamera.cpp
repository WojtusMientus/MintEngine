
#include "Core/Game/Object/FlyingEditorCamera.h"
#include "Core/Game/Components/CameraComponent.h"


namespace Mint::Core
{
    void FlyingEditorCamera::Init(Scene* InOwningScene)
    {
        GameObject::Init(InOwningScene);

        InitializeCameraComponent();
        InitializeMovementComponent();
    }

    void FlyingEditorCamera::InitPlay()
    {
        GameObject::InitPlay();
        SetCameraEnabled(false);
    }

    void FlyingEditorCamera::EndPlay()
    {
        GameObject::EndPlay();
        SetCameraEnabled(true);
    }

    void FlyingEditorCamera::InitializeCameraComponent()
    {
        m_EditorCameraComponent = AddComponent<CameraComponent>();

        if (!m_EditorCameraComponent.IsValid())
        {
            return;
        }

        m_EditorCameraComponent.Get()->SetCameraEnabled(true);
        m_EditorCameraComponent.Get()->SetPriority(CameraComponent::EditorCameraPriority);
    }

    void FlyingEditorCamera::InitializeMovementComponent()
    {
        m_EditorCameraMovementComponent = AddComponent<EditorCameraMovementComponent>();
    }

    void FlyingEditorCamera::SetCameraEnabled(bool InIsEnabled)
    {
        if (m_EditorCameraComponent.IsValid())
        {
            m_EditorCameraComponent.Get()->SetCameraEnabled(InIsEnabled);
        }
    }
}
