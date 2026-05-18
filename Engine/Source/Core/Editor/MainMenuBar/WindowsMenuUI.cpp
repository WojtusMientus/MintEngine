
#include "Core/Editor/MainMenuBar/WindowsMenuUI.h"
#include "imgui.h"
#include "Core/Editor/EditorManager.h"


namespace Mint::Core
{
    WindowsMenuUI::~WindowsMenuUI() {}

    void WindowsMenuUI::PostInit()
    {
        IEditorUI::PostInit();
        m_PanelManagerReference = &EditorManager::Get().GetPanelManager();
    }

    void WindowsMenuUI::ImGuiUpdate(float32 InDeltaTime)
    {
        DrawWindowsMenu();
    }

    void WindowsMenuUI::DrawWindowsMenu()
    {
        if (!IsValidRaw(m_PanelManagerReference))
        {
            return;
        }

        if (ImGui::BeginMenu("Windows"))
        {
            const TArray<TUniquePtr<EditorPanel>>& AllEditorPanels = m_PanelManagerReference->GetEditorPanels();

            for (const TUniquePtr<EditorPanel>& CurrentEditorPanel : AllEditorPanels)
            {
                if (!IsValidRaw(CurrentEditorPanel.get()))
                {
                    continue;
                }

                if (ImGui::MenuItem(CurrentEditorPanel->GetPanelName(), nullptr, CurrentEditorPanel->IsVisible()))
                {
                    CurrentEditorPanel->ToggleVisibility();
                }
            }

            ImGui::EndMenu();
        }
    }
}

