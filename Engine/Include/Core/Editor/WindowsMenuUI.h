#pragma once

#include "DetailsPanelUI.h"
#include "HierarchyPanelUI.h"
#include "Core/Interfaces/EditorUI.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class WindowsMenuUI: public IEditorUI
    {
        public:
            WindowsMenuUI() = default;
            ~WindowsMenuUI() override;

            void Init() override;
            void PostInit() override;
            void ImGuiUpdate(float32 InDeltaTime) override;

            NO_DISCARD FORCEINLINE HierarchyPanelUI& GetHierarchyPanelUI() { return m_HierarchyPanelUI; }
            NO_DISCARD FORCEINLINE DetailsPanelUI& GetDetailsPanelUI() { return m_DetailsPanelUI; }

        private:

            void DrawWindowsMenu();

            HierarchyPanelUI m_HierarchyPanelUI = HierarchyPanelUI();
            DetailsPanelUI m_DetailsPanelUI = DetailsPanelUI();

            bool m_ShowHierarchyPanel = true;
            bool m_ShowDetailsPanel = true;

    };
}