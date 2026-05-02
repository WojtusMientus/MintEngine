#pragma once


#include "CameraSettingsMenuUI.h"
#include "DetailsPanelUI.h"
#include "HierarchyPanelUI.h"
#include "WindowsMenuUI.h"
#include "Core/Interfaces/ISubsystem.h"
#include "Core/Utilities/Core.h"


struct ImGuiIO;


namespace Mint::Core
{
    class EditorUIManager: public ISubsystem<EditorUIManager>
    {
        DEFINE_LOG_CATEGORY_OVERRIDE(EditorUIManager);

        public:

            EditorUIManager() = default;
            ~EditorUIManager() override;

            void Init() override;
            void PostInit() override;
            void Update(float32 InDeltaTime) override;
            void Shutdown() override;

            NO_DISCARD HierarchyPanelUI& GetHierarchyPanelUI() { return m_WindowsMenuUI.GetHierarchyPanelUI(); }
            NO_DISCARD DetailsPanelUI& GetDetailsPanelUI() { return m_WindowsMenuUI.GetDetailsPanelUI(); }

        private:

            WindowsMenuUI m_WindowsMenuUI = WindowsMenuUI();
            CameraSettingsMenuUI m_CameraSettingsUI = CameraSettingsMenuUI();
    };
}
