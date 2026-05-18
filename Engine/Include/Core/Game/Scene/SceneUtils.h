
#pragma once

#include "SceneManager.h"
#include "Core/Game/Components/CameraComponent.h"
#include "Core/Utilities/CoreMacros.h"
#include "Core/Utilities/WeakObjectPtr.h"


namespace Mint::Core
{
    struct SceneUtils
    {
        NO_DISCARD FORCEINLINE static TWeakObjectPtr<CameraComponent> GetCurrentSceneEditorCameraComponent()
        {
            TWeakObjectPtr<Scene> CurrentScene = SceneManager::Get().GetWeakSceneRef();
            if (!CurrentScene.IsValid())
            {
                return TWeakObjectPtr<CameraComponent>(nullptr);
            }

            const FlyingEditorCamera& FlyingCamera = CurrentScene.Get()->GetFlyingEditorCameraObject();
            return TWeakObjectPtr<CameraComponent>(FlyingCamera.GetComponent<CameraComponent>());
        }

        NO_DISCARD FORCEINLINE static TWeakObjectPtr<EditorCameraMovementComponent>
            GetCurrentSceneEditorCameraMovementComponent()
        {
            TWeakObjectPtr<Scene> CurrentScene = SceneManager::Get().GetWeakSceneRef();
            if (!CurrentScene.IsValid())
            {
                return TWeakObjectPtr<EditorCameraMovementComponent>(nullptr);
            }

            const FlyingEditorCamera& FlyingCamera = CurrentScene.Get()->GetFlyingEditorCameraObject();
            return TWeakObjectPtr<EditorCameraMovementComponent>(FlyingCamera.GetComponent<EditorCameraMovementComponent>());
        }



    };
}
