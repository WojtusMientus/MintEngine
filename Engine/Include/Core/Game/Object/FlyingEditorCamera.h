#pragma once

#include "GameObject.h"
#include "Core/Game/Components/CameraComponent.h"
#include "Core/Game/Components/EditorCameraMovementComponent.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class FlyingEditorCamera: public GameObject
    {
        DEFINE_LOG_CATEGORY(EditorCamera)

        public:
            FlyingEditorCamera() = default;
            ~FlyingEditorCamera() override = default;

            void Init(Scene* InOwningScene) override;

            void InitPlay() override;
            void EndPlay() override;

        private:

            void InitializeCameraComponent();
            void InitializeMovementComponent();

            void SetCameraEnabled(bool InIsEnabled);


            TWeakObjectPtr<CameraComponent> m_EditorCameraComponent;
            TWeakObjectPtr<EditorCameraMovementComponent> m_EditorCameraMovementComponent;
    };
}
