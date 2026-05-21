
#include "Core/Requirements/Drawers/MovementComponentDrawer.h"
#include "Core/Editor/Drawers/Utility/DrawersConstants.h"
#include "Core/Editor/Drawers/Utility/GeneralTabDrawer.h"
#include "Core/Requirements/Components/MovementComponent.h"
#include "imgui.h"
#include "gtc/type_ptr.hpp"


namespace Mint::Core
{
    void MovementComponentDrawer::DrawComponent(MovementComponent& InMovementComponent)
    {
        GeneralTabDrawer::DrawComponentGeneralTab(InMovementComponent);

        if (ImGui::CollapsingHeader("Movement Component", ImGuiTreeNodeFlags_DefaultOpen))
        {
            if (ImGui::BeginTable("MovementTable", 2, ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_BordersInnerV))
            {
                ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::FirstColumnWeight);
                ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::SecondColumnWeight);

                DrawDirectionUI(InMovementComponent);
                DrawSpeedUI(InMovementComponent);

                ImGui::EndTable();
            }
        }
    }

    void MovementComponentDrawer::DrawDirectionUI(MovementComponent& InMovementComponent)
    {
        DrawLabelInternal("Direction");
        AddColumnSized();

        Vector3 MovementDirectionCopy = InMovementComponent.GetMovementDirection();

        if (ImGui::DragFloat3("##MovementDirection", glm::value_ptr(MovementDirectionCopy), 0.1f, 0.0f, 0.0f, "%.1f",
            ImGuiSliderFlags_ClampOnInput))
        {
            InMovementComponent.SetMovementDirection(MovementDirectionCopy);
        }
    }

    void MovementComponentDrawer::DrawSpeedUI(MovementComponent& InMovementComponent)
    {
        DrawLabelInternal("Speed");
        AddColumnSized();

        float32 MovementSpeedCopy = InMovementComponent.GetMovementSpeed();

        if (ImGui::DragFloat("##MovementSpeed", &MovementSpeedCopy, 0.1f, 0.0f, 0.0f, "%.1f",
            ImGuiSliderFlags_ClampOnInput))
        {
            InMovementComponent.SetMovementSpeed(MovementSpeedCopy);
        }
    }

    void MovementComponentDrawer::AddColumnSized()
    {
        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));
    }

    void MovementComponentDrawer::DrawLabelInternal(const char* InLabel)
    {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();

        ImGui::AlignTextToFramePadding();
        ImGui::Text(InLabel);
    }
}
