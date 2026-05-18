
#include "Core/Assets/Textures/Management/TextureManager.h"
#include "Core/Editor/Drawers/Utility/DrawersConstants.h"
#include "Core/Editor/MainMenuBar/TextureSettingsMenuUI.h"
#include "imgui.h"


namespace Mint::Core
{
    TextureSettingsMenuUI::~TextureSettingsMenuUI() {}

    void TextureSettingsMenuUI::ImGuiUpdate(float32 InDeltaTime)
    {
        if (ImGui::BeginMenu("Texture Settings"))
        {
            if (ImGui::BeginTable("##TextureSettings", 2, ImGuiTableFlags_BordersInnerV | ImGuiTableColumnFlags_WidthMask_))
            {
                ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::FirstColumnFixedSize);
                ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::SecondColumnFixedSize);

                DrawTextureMinFilterRow();
                DrawTextureMagFilterRow();

                ImGui::EndTable();
            }
            ImGui::EndMenu();
        }
    }

    void TextureSettingsMenuUI::DrawTextureMinFilterRow()
    {
        DrawLabelInternal("Min Filter");
        DrawMinFilterCombo();
    }

    void TextureSettingsMenuUI::DrawTextureMagFilterRow()
    {
        DrawLabelInternal("Mag Filter");
        DrawMagFilterCombo();
    }

    void TextureSettingsMenuUI::DrawMinFilterCombo()
    {
        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));

        if (ImGui::BeginCombo("##MinFiltering", m_TextureMinFilteringNames[m_SelectedMinFilterIndex]))
        {
            for (int32 Index = 0; Index < m_TextureMinFilteringNames.Num(); Index++)
            {
                const bool IsSelected = m_SelectedMinFilterIndex == Index;

                if (ImGui::Selectable(m_TextureMinFilteringNames[Index], IsSelected))
                {
                    m_SelectedMinFilterIndex = Index;
                    TextureManager::Get().UpdateMinFiltering(m_TextureMinFilteringTypes[m_SelectedMinFilterIndex]);
                }

                if (IsSelected)
                {
                    ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
        }
    }

    void TextureSettingsMenuUI::DrawMagFilterCombo()
    {
        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));

        if (ImGui::BeginCombo("##MagFiltering", m_TextureMagFilteringNames[m_SelectedMagFilterIndex]))
        {
            for (int32 Index = 0; Index < m_TextureMagFilteringNames.Num(); Index++)
            {
                const bool IsSelected = m_SelectedMagFilterIndex == Index;

                if (ImGui::Selectable(m_TextureMagFilteringNames[Index], IsSelected))
                {
                    m_SelectedMagFilterIndex = Index;
                    TextureManager::Get().UpdateMagFiltering(m_TextureMagFilteringTypes[m_SelectedMagFilterIndex]);
                }

                if (IsSelected)
                {
                    ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
        }
    }

    void TextureSettingsMenuUI::DrawLabelInternal(const char* InLabel)
    {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();

        ImGui::AlignTextToFramePadding();
        ImGui::Text(InLabel);
    }

}
