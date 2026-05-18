
#include "Core/Editor/Drawers/Utility/GeneralTabDrawer.h"
#include "imgui.h"
#include "Core/Editor/Drawers/Utility/DrawersConstants.h"
#include "Core/Interfaces/Nameable.h"


namespace Mint::Core
{
    void GeneralTabDrawer::DrawObjectGeneralTab(INameable& GameObjectToDraw)
    {
        DrawTabInternal("Object Name", GameObjectToDraw);
    }

    void GeneralTabDrawer::DrawComponentGeneralTab(INameable& InComponentToDraw)
    {
        DrawTabInternal("Component Name", InComponentToDraw);
    }

    void GeneralTabDrawer::DrawTabInternal(const char* InInputTextFieldName, INameable& InNameableObjectToDraw)
    {
        if (ImGui::CollapsingHeader("General", ImGuiTreeNodeFlags_DefaultOpen))
        {
            if (ImGui::BeginTable("GeneralTable", 2, ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_BordersInnerV))
            {
                ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::FirstColumnWeight);
                ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::SecondColumnWeight);

                DrawNameLabel(InInputTextFieldName);
                DrawNameInputField(InNameableObjectToDraw);

                ImGui::EndTable();
            }
        }
    }

    void GeneralTabDrawer::DrawNameLabel(const char* InInputTextFieldName)
    {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();

        ImGui::AlignTextToFramePadding();
        ImGui::Text(InInputTextFieldName);
    }

    void GeneralTabDrawer::DrawNameInputField(INameable& InNameableObjectToDraw)
    {
        ImGui::TableNextColumn();

        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));

        strcpy_s(m_InputBuffer, sizeof(m_InputBuffer), InNameableObjectToDraw.GetName().c_str());

        if (ImGui::InputText("##Object Name", m_InputBuffer, sizeof(m_InputBuffer), ImGuiInputTextFlags_EnterReturnsTrue))
        {
            InNameableObjectToDraw.SetName(m_InputBuffer);
        }
    }

}
