#pragma once


#include "EditorMenuBarManager.h"
#include "MainMenuBar/CameraSettingsMenuUI.h"
#include "MainMenuBar/WindowsMenuUI.h"
#include "Core/Interfaces/ISubsystem.h"


struct ImGuiIO;


namespace Mint::Core
{
    class EditorManager: public ISubsystem<EditorManager>
    {
        DEFINE_LOG_CATEGORY_OVERRIDE(EditorUIManager);

        public:

            EditorManager() = default;
            ~EditorManager() override;

            void Init() override;
            void PostInit() override;
            void Update(float32 InDeltaTime) override;
            void Shutdown() override;

            NO_DISCARD FORCEINLINE EditorPanelManager& GetPanelManager() { return m_PanelManager; }
            NO_DISCARD FORCEINLINE EditorMenuBarManager& GetMenuBarManager() { return m_MenuBarManager; }

        private:

            void InitImGui();
            void PostInitImGui();

            void BeginUpdateImGui();
            void EndUpdateImGui();

            void ShutdownImGui();

            void SetupDockSpace();


            EditorPanelManager m_PanelManager = EditorPanelManager();
            EditorMenuBarManager m_MenuBarManager = EditorMenuBarManager();
    };
}
