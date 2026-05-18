#pragma once

#include "Core/Interfaces/EditorUI.h"
#include "Core/Utilities/Core.h"
#include "MainMenuBar/CameraSettingsMenuUI.h"
#include "MainMenuBar/FileMenuUI.h"
#include "MainMenuBar/GameMenuUI.h"
#include "MainMenuBar/TextureSettingsMenuUI.h"
#include "MainMenuBar/WindowsMenuUI.h"


namespace Mint::Core
{
    class EditorMenuBarManager: public IEditorUI
    {
        DEFINE_LOG_CATEGORY(EditorMenuBarManager)

        public:
            EditorMenuBarManager() = default;
            ~EditorMenuBarManager() override;

            void Init() override;
            void PostInit() override;
            void ImGuiUpdate(float32 InDeltaTime) override;


            NO_DISCARD FORCEINLINE FileMenuUI& GetFileMenu() { return m_FileMenuBar; }

            NO_DISCARD FORCEINLINE WindowsMenuUI& GetWindowsMenu() { return m_WindowsMenuBar; }
            NO_DISCARD FORCEINLINE CameraSettingsMenuUI& GetCameraSettingsMenu() { return m_CameraSettingsMenu; }

            NO_DISCARD FORCEINLINE TextureSettingsMenuUI& GetTextureSettingsMenu() { return m_TextureSettingsMenu; }

            NO_DISCARD FORCEINLINE GameMenuUI& GetGameMenu() { return m_GameMenu; }


        private:

            FileMenuUI m_FileMenuBar = FileMenuUI();

            WindowsMenuUI m_WindowsMenuBar = WindowsMenuUI();
            CameraSettingsMenuUI m_CameraSettingsMenu = CameraSettingsMenuUI();

            TextureSettingsMenuUI m_TextureSettingsMenu = TextureSettingsMenuUI();

            GameMenuUI m_GameMenu = GameMenuUI();
    };
}
