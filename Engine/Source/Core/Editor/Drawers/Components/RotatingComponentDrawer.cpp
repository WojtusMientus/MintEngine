
#include "Core/Editor/Drawers/Components/RotatingComponentDrawer.h"
#include "Core/Editor/Drawers/Utility/DrawersConstants.h"
#include "Core/Editor/Drawers/Utility/GeneralTabDrawer.h"
#include "gtc/type_ptr.hpp"
#include "imgui.h"


namespace Mint::Core
{
    void RotatingComponentDrawer::DrawComponent(RotatingComponent& InRotatingComponent)
    {
        GeneralTabDrawer::DrawComponentGeneralTab(InRotatingComponent);

        DrawRotatingUI(InRotatingComponent);
    }

    void RotatingComponentDrawer::DrawRotatingUI(RotatingComponent& InRotatingComponent)
    {
        if (ImGui::CollapsingHeader("Rotating Component", ImGuiTreeNodeFlags_DefaultOpen))
        {
            if (ImGui::BeginTable("RotatingComponentTable", 2, ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_BordersInnerV))
            {
                ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::FirstColumnWeight);
                ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::SecondColumnWeight);

                DrawRotationAxisUI(InRotatingComponent);
                DrawRotationSpeedUI(InRotatingComponent);

                ImGui::EndTable();
            }
        }
    }

    void RotatingComponentDrawer::DrawRotationAxisUI(RotatingComponent& InRotatingComponent)
    {
        DrawLabelInternal("Rotation Axis");
        AddColumnSized();

        Vector3 RotationAxisCopy = InRotatingComponent.GetRotationAxis();

        if (ImGui::DragFloat3("##RotationAxis", glm::value_ptr(RotationAxisCopy), 0.1f, 0, 0,
            "%.1f", ImGuiSliderFlags_ClampOnInput))
        {
            InRotatingComponent.SetRotationAxis(RotationAxisCopy);
        }
    }

    void RotatingComponentDrawer::DrawRotationSpeedUI(RotatingComponent& InRotatingComponent)
    {
        DrawLabelInternal("Speed");
        AddColumnSized();

        float32 RotationSpeedCopy = InRotatingComponent.GetRotationSpeed();

        if (ImGui::DragFloat("##RotationSpeed", &RotationSpeedCopy, 0.1f, 0, 720, "%.1f",
            ImGuiSliderFlags_AlwaysClamp))
        {
            InRotatingComponent.SetRotationSpeed(RotationSpeedCopy);
        }
    }

    void RotatingComponentDrawer::AddColumnSized()
    {
        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));
    }

    void RotatingComponentDrawer::DrawLabelInternal(const char* InLabel)
    {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();

        ImGui::AlignTextToFramePadding();
        ImGui::Text(InLabel);
    }
}
