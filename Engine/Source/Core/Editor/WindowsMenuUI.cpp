
#include "Core/Editor/WindowsMenuUI.h"

#include "imgui.h"

namespace Mint::Core
{
    WindowsMenuUI::~WindowsMenuUI() {}

    void WindowsMenuUI::Init()
    {
        IEditorUI::Init();
        m_HierarchyPanelUI.Init();
        m_DetailsPanelUI.Init();
    }

    void WindowsMenuUI::PostInit()
    {
        IEditorUI::PostInit();
        m_HierarchyPanelUI.PostInit();
        m_DetailsPanelUI.PostInit();
    }

    void WindowsMenuUI::ImGuiUpdate(float32 InDeltaTime)
    {
        DrawWindowsMenu();

        if (m_ShowHierarchyPanel)
        {
            m_HierarchyPanelUI.ImGuiUpdate(InDeltaTime);
        }

        if (m_ShowDetailsPanel)
        {
            m_DetailsPanelUI.ImGuiUpdate(InDeltaTime);
        }
    }

    void WindowsMenuUI::DrawWindowsMenu()
    {
        if (ImGui::BeginMainMenuBar())
        {
            if (ImGui::BeginMenu("Windows"))
            {
                if (ImGui::MenuItem("Hierarchy Panel", nullptr, m_ShowHierarchyPanel))
                {
                    m_ShowHierarchyPanel = !m_ShowHierarchyPanel;
                }

                if (ImGui::MenuItem("Details Panel", nullptr, m_ShowDetailsPanel))
                {
                    m_ShowDetailsPanel = !m_ShowDetailsPanel;
                }

                ImGui::EndMenu();
            }

            ImGui::EndMainMenuBar();
        }
    }
}
