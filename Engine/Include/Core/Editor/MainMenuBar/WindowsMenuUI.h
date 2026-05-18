#pragma once

#include "Core/Editor/EditorPanelManager.h"
#include "Core/Interfaces/EditorUI.h"


namespace Mint::Core
{
    class WindowsMenuUI: public IEditorUI
    {
        public:
            WindowsMenuUI() = default;
            ~WindowsMenuUI() override;

            void PostInit() override;
            void ImGuiUpdate(float32 InDeltaTime) override;

        private:

            void DrawWindowsMenu();

            EditorPanelManager* m_PanelManagerReference = nullptr;
    };
}