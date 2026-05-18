#pragma once

#include "Core/Game/Components/CameraComponent.h"
#include "Core/Game/Components/EditorCameraMovementComponent.h"
#include "Core/Interfaces/EditorUI.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class CameraSettingsMenuUI: public IEditorUI
    {
        DEFINE_LOG_CATEGORY(CameraSettingsUI);

        public:
            CameraSettingsMenuUI() = default;
            ~CameraSettingsMenuUI() override;

            void PostInit() override;
            void ImGuiUpdate(float32 InDeltaTime) override;

        private:

            void InitializeStartingValues();

            TWeakObjectPtr<CameraComponent> m_EditorCameraComponent = nullptr;
            TWeakObjectPtr<EditorCameraMovementComponent> m_EditorCameraMovementComponent = nullptr;
    };
}