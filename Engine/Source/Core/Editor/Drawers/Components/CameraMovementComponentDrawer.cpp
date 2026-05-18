
#include "Core/Editor/Drawers/Components/CameraMovementComponentDrawer.h"
#include "Core/Editor/Drawers/Utility/DrawersConstants.h"
#include "Core/Game/Components/EditorCameraMovementComponent.h"
#include "imgui.h"


namespace Mint::Core
{
    void CameraMovementComponentDrawer::DrawComponent(
        EditorCameraMovementComponent& InCameraMovementComponent)
    {
        if (ImGui::BeginTable("##EditorCameraMovementComponent", 2, ImGuiTableFlags_BordersInnerV | ImGuiTableColumnFlags_WidthMask_))
        {
            ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::FirstColumnFixedSize);
            ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::SecondColumnFixedSize);

            DrawCameraMovementSpeedUI(InCameraMovementComponent);
            DrawCameraRotationSpeedUI(InCameraMovementComponent);

            ImGui::EndTable();
        }
    }

    void CameraMovementComponentDrawer::DrawCameraMovementSpeedUI(
        EditorCameraMovementComponent& InCameraMovementComponent)
    {
        DrawLabelInternal("Flying Speed");

        float32 CameraMovementSpeed = InCameraMovementComponent.GetMovementProperties().MovementSpeed;

        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));

        if (ImGui::DragFloat("##MovementSpeed", &CameraMovementSpeed, 1, 1, 100, "%.1f", ImGuiSliderFlags_ClampOnInput))
        {
            InCameraMovementComponent.SetCameraMovementSpeed(CameraMovementSpeed);
        }
    }

    void CameraMovementComponentDrawer::DrawCameraRotationSpeedUI(
        EditorCameraMovementComponent& InCameraMovementComponent)
    {
        DrawLabelInternal("Rotation Speed");

        float32 CameraRotationSpeed = InCameraMovementComponent.GetMovementProperties().RotationSpeed;

        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));

        if (ImGui::DragFloat("##RotationSpeed", &CameraRotationSpeed, 1, 10, 500, "%.1f", ImGuiSliderFlags_ClampOnInput))
        {
            InCameraMovementComponent.SetCameraRotationSpeed(CameraRotationSpeed);
        }
    }

    void CameraMovementComponentDrawer::DrawLabelInternal(const char* InLabel)
    {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();

        ImGui::AlignTextToFramePadding();
        ImGui::Text(InLabel);
    }
}
