
#include "Core/Requirements/Drawers/SplineMovementComponentDrawer.h"
#include "Core/Requirements/Components/SplineMovementComponent.h"
#include "Core/Editor/Drawers/Utility/DrawersConstants.h"
#include "imgui.h"
#include "Core/Editor/Drawers/Utility/GeneralTabDrawer.h"


namespace Mint::Core
{
    void SplineMovementComponentDrawer::DrawComponent(SplineMovementComponent& InSplineMovementComponent)
    {
        GeneralTabDrawer::DrawComponentGeneralTab(InSplineMovementComponent);

        if (ImGui::CollapsingHeader("Spline Movement Component", ImGuiTreeNodeFlags_DefaultOpen))
        {
            if (ImGui::BeginTable("SplineMovementTable", 2, ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_BordersInnerV))
            {
                ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::FirstColumnWeight);
                ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::SecondColumnWeight);

                DrawSpeedUI(InSplineMovementComponent);

                ImGui::EndTable();
            }
        }
    }

    void SplineMovementComponentDrawer::DrawSpeedUI(SplineMovementComponent& InSplineMovementComponent)
    {
        DrawLabelInternal("Speed");
        AddColumnSized();

        float32 MovementSpeedCopy = InSplineMovementComponent.GetMovementSpeed();

        if (ImGui::DragFloat("##SplineMovementSpeed", &MovementSpeedCopy, 0.1f, 0.0f, 0.0f, "%.1f",
            ImGuiSliderFlags_ClampOnInput))
        {
            InSplineMovementComponent.SetMovementSpeed(MovementSpeedCopy);
        }
    }

    void SplineMovementComponentDrawer::AddColumnSized()
    {
        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));
    }

    void SplineMovementComponentDrawer::DrawLabelInternal(const char* InLabel)
    {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();

        ImGui::AlignTextToFramePadding();
        ImGui::Text(InLabel);
    }
}
