
#include "Core/Editor/Drawers/Components/CameraComponentDrawer.h"
#include "imgui.h"
#include "Core/Camera/Camera.h"
#include "Core/Editor/Drawers/Utility/DrawersConstants.h"
#include "Core/Editor/Drawers/Utility/GeneralTabDrawer.h"
#include "Core/Editor/Drawers/Components/TransformComponentDrawer.h"
#include "Core/Game/Components/CameraComponent.h"


namespace Mint::Core
{
    void CameraComponentDrawer::DrawComponent(CameraComponent& InCameraComponent)
    {
        GeneralTabDrawer::DrawComponentGeneralTab(InCameraComponent);
        TransformComponentDrawer::DrawComponentTransform(InCameraComponent.GetLocalTransform());

        if (ImGui::CollapsingHeader("Camera Component", ImGuiTreeNodeFlags_DefaultOpen))
        {
            if (ImGui::BeginTable("##ObjectCameraComponent", 2, ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_BordersInnerV))
            {
                ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::FirstColumnWeight);
                ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::SecondColumnWeight);

                DrawPriorityUI(InCameraComponent);
                DrawEnabledUI(InCameraComponent);
                ImGui::Separator();

                DrawCameraTypeLabel();
                DrawCameraTypeCombo(InCameraComponent);
                DrawTypeSpecificUI(InCameraComponent);
                DrawGeneralCameraUI(InCameraComponent);

                ImGui::EndTable();
            }
        }
    }

    void CameraComponentDrawer::DrawCameraComponentMenuItem(CameraComponent& InCameraComponent)
    {
        if (ImGui::BeginTable("##EditorCameraComponent", 2, ImGuiTableFlags_BordersInnerV | ImGuiTableColumnFlags_WidthMask_))
        {
            ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::FirstColumnFixedSize);
            ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::SecondColumnFixedSize);

            DrawCameraTypeLabel();
            DrawCameraTypeCombo(InCameraComponent);
            DrawTypeSpecificUI(InCameraComponent);
            DrawGeneralCameraUI(InCameraComponent);

            ImGui::EndTable();
        }
    }

    void CameraComponentDrawer::DrawCameraTypeLabel()
    {
        DrawLabelInternal("Type");
    }

    void CameraComponentDrawer::DrawCameraTypeCombo(CameraComponent& InCameraComponent)
    {
        const int32 CameraTypeToNameIndex = ConvertCameraTypeToNameIndex(InCameraComponent.GetCameraType());

        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));

        if (ImGui::BeginCombo("##CameraTypes", m_CameraTypesNames[CameraTypeToNameIndex]))
        {
            for (int32 Index = 0; Index < m_CameraTypesNames.Num(); Index++)
            {
                const bool IsSelected = CameraTypeToNameIndex == Index;

                if (ImGui::Selectable(m_CameraTypesNames[Index], IsSelected))
                {
                    InCameraComponent.SetCameraType(ConvertIndexToCameraType(Index));
                }

                if (IsSelected)
                {
                    ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
        }
    }

    void CameraComponentDrawer::DrawTypeSpecificUI(CameraComponent& InCameraComponent)
    {
        if (InCameraComponent.GetCameraType() == CameraType::Perspective)
        {
            DrawPerspectiveSpecificUI(InCameraComponent);
        }
        else if (InCameraComponent.GetCameraType() == CameraType::Orthographic)
        {
            DrawOrthographicSpecificUI(InCameraComponent);
        }
    }

    void CameraComponentDrawer::DrawPerspectiveSpecificUI(CameraComponent& InCameraComponent)
    {
        DrawPerspectiveFOVUI(InCameraComponent);
        DrawPerspectiveAspectRatioUI(InCameraComponent);
    }

    void CameraComponentDrawer::DrawOrthographicSpecificUI(CameraComponent& InCameraComponent)
    {
        DrawOrthographicSizeUI(InCameraComponent);
    }

    void CameraComponentDrawer::DrawGeneralCameraUI(CameraComponent& InCameraComponent)
    {
        DrawNearPlaneUI(InCameraComponent);
        DrawFarPlaneUI(InCameraComponent);
    }

    void CameraComponentDrawer::DrawLabelInternal(const char* InLabel)
    {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();

        ImGui::AlignTextToFramePadding();
        ImGui::Text(InLabel);
    }

    void CameraComponentDrawer::DrawPerspectiveFOVUI(CameraComponent& InCameraComponent)
    {
        DrawLabelInternal("FOV");

        float32 CameraFOV = InCameraComponent.GetCameraProperties().PerspectiveProperties.FOV;

        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));

        if (ImGui::DragFloat("##FOV", &CameraFOV, 1, 20, 150, "%.0f", ImGuiSliderFlags_ClampOnInput))
        {
            InCameraComponent.SetPerspectiveCameraFOV(CameraFOV);
        }
    }

    void CameraComponentDrawer::DrawPerspectiveAspectRatioUI(CameraComponent& InCameraComponent)
    {
        DrawLabelInternal("Aspect Ratio");

        Vector2 AspectRatio = InCameraComponent.GetCameraProperties().PerspectiveProperties.AspectRatio;

        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));

        if (ImGui::DragFloat2("##AspectRatio", &AspectRatio[0], 1, 1, 0, "%.0f", ImGuiSliderFlags_ClampOnInput))
        {
            InCameraComponent.SetPerspectiveCameraWidth(AspectRatio.x);
            InCameraComponent.SetPerspectiveCameraHeight(AspectRatio.y);
        }
    }

    void CameraComponentDrawer::DrawNearPlaneUI(CameraComponent& InCameraComponent)
    {
        DrawLabelInternal("Near Plane");

        float32 NearPlane = InCameraComponent.GetCameraProperties().Near;

        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));

        if (ImGui::DragFloat("##NearPlane", &NearPlane, 0.1f, 0.1f, 2000, "%.1f", ImGuiSliderFlags_ClampOnInput))
        {
            InCameraComponent.SetCameraNearPlane(NearPlane);
        }
    }

    void CameraComponentDrawer::DrawFarPlaneUI(CameraComponent& InCameraComponent)
    {
        DrawLabelInternal("Far Plane");

        float32 FarPlane = InCameraComponent.GetCameraProperties().Far;

        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));

        if (ImGui::DragFloat("##FarPlane", &FarPlane, 0.1f, 0.1f, 2000, "%.1f", ImGuiSliderFlags_ClampOnInput))
        {
            InCameraComponent.SetCameraFarPlane(FarPlane);
        }
    }

    void CameraComponentDrawer::DrawOrthographicSizeUI(CameraComponent& InCameraComponent)
    {
        DrawLabelInternal("Ortho Size");

        Vector2 Size = InCameraComponent.GetCameraProperties().OrthographicProperties.Size;

        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));

        if (ImGui::DragFloat2("##OrthoSize", &Size[0], 1, 1, 0, "%.0f", ImGuiSliderFlags_ClampOnInput))
        {
            InCameraComponent.SetOrthoCameraWidth(Size.x);
            InCameraComponent.SetOrthoCameraHeight(Size.y);
        }
    }

    void CameraComponentDrawer::DrawPriorityUI(CameraComponent& InCameraComponent)
    {
        DrawLabelInternal("Priority");

        int32 Priority = InCameraComponent.GetPriority();

        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));

        if (ImGui::DragInt("##Priority", &Priority, 1, 1, 64, "%d", ImGuiSliderFlags_ClampOnInput))
        {
            InCameraComponent.SetPriority(Priority);
        }
    }

    void CameraComponentDrawer::DrawEnabledUI(CameraComponent& InCameraComponent)
    {
        DrawLabelInternal("Is Enabled");

        bool IsEnabledRaw = InCameraComponent.IsCameraEnabledRaw();

        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));

        if (ImGui::Checkbox("##IsEnabled", &IsEnabledRaw))
        {
            InCameraComponent.SetCameraEnabled(IsEnabledRaw);;
        }
    }

    int32 CameraComponentDrawer::ConvertCameraTypeToNameIndex(CameraType InCameraType)
    {
        switch (InCameraType)
        {
            case CameraType::Perspective: return 0;
            case CameraType::Orthographic: return 1;
        }
        return 0;
    }

    CameraType CameraComponentDrawer::ConvertIndexToCameraType(int32 InNameIndex)
    {
        switch (InNameIndex)
        {
            case 0: return CameraType::Perspective;
            case 1: return CameraType::Orthographic;
            default: return CameraType::Perspective;
        }
    }
}
