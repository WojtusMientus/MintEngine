
#include "Core/Editor/Panels/ViewportPanel.h"
#include "Core/Renderer/Renderer.h"
#include "imgui.h"
#include "Core/Game/Scene/SceneManager.h"
#include "Core/Input/InputManager.h"


namespace Mint::Core
{
    ViewportPanel::~ViewportPanel() {}

    void ViewportPanel::ImGuiUpdateInternal(float32 InDeltaTime)
    {
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));

        m_WasWindowHoveredLastFrame = m_WasWindowHovered;
        m_WasWindowHovered = false;

        // ImGuiWindowFlags PanelFlags = ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse;


        if (ImGui::Begin(GetPanelName(), nullptr))
        {
            ImVec2 ViewportPanelSize = ImGui::GetContentRegionAvail();

            if (ViewportPanelSize.x != m_ViewportProperties.Width || ViewportPanelSize.y != m_ViewportProperties.Height)
            {
                m_ViewportProperties.Width = ViewportPanelSize.x;
                m_ViewportProperties.Height = ViewportPanelSize.y;
                Renderer::Get().SetRenderTargetSize(m_ViewportProperties.Width, m_ViewportProperties.Height);
            }
            uint32 FinalRenderTexture = Renderer::Get().GetRenderContext().FrameContext.SceneColorTextureID;
            ImGui::Image((uint64)FinalRenderTexture, ViewportPanelSize, ImVec2(0, 1), ImVec2(1, 0));

            if (ImGui::IsWindowHovered())
            {
                m_WasWindowHovered = true;
            }
        }
        HandleWindowHover();

        ImGui::PopStyleVar();
        ImGui::End();
    }

    void ViewportPanel::HandleWindowHover() const
    {
        if (m_WasWindowHovered == m_WasWindowHoveredLastFrame)
        {
            return;
        }

        InputManager::Get().SetEditorContextEnabled(m_WasWindowHovered);
    }
}
