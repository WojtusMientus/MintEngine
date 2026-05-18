
#include "Core/Editor/Panels/ShadowMapPanel.h"

#include "imgui.h"
#include "imgui_internal.h"
#include "Core/Renderer/Renderer.h"


namespace Mint::Core
{
    ShadowMapPanel::~ShadowMapPanel() {}

    void ShadowMapPanel::ImGuiUpdateInternal(float32 InDeltaTime)
    {
        if (ImGui::Begin(GetPanelName(), nullptr))
        {
            uint32 DepthMapTextureID = Renderer::Get().GetRenderContext().ShadowContext.MainLightShadowData.ShadowMapTextureID;
                ImVec2 ViewportPanelSize = ImGui::GetContentRegionAvail();

            if (DepthMapTextureID != 0)
            {
                ImGui::Image((uint64)DepthMapTextureID, ViewportPanelSize, ImVec2(0, 1), ImVec2(1, 0));
            }
            else
            {
                ImVec2 HalfViewportPanelSize = ImVec2(ViewportPanelSize.x / 2.0f, ViewportPanelSize.y / 2.0f);
                ImVec2 CenterOfPanel = ImVec2(ImGui::GetCursorPos().x + HalfViewportPanelSize.x,
                    ImGui::GetCursorPos().y + HalfViewportPanelSize.y);

                ImVec2 TextWidth = ImGui::CalcTextSize("No Shadow Map available.");

                ImVec2 FinalCursorPosition = ImVec2(CenterOfPanel.x - TextWidth.x / 2.0f , CenterOfPanel.y);

                ImGui::SetCursorPos(FinalCursorPosition);
                ImGui::TextDisabled("No Shadow Map available.");
            }
        }

        ImGui::End();
    }
}
