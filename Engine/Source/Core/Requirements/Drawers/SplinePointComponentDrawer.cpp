
#include "Core/Requirements/Drawers/SplinePointComponentDrawer.h"

#include "imgui.h"
#include "Core/Editor/Drawers/Components/TransformComponentDrawer.h"
#include "Core/Editor/Drawers/Utility/DrawersConstants.h"
#include "Core/Editor/Drawers/Utility/GeneralTabDrawer.h"
#include "gtc/type_ptr.hpp"


namespace Mint::Core
{
    void SplinePointComponentDrawer::DrawComponent(SplinePointComponent& InSplinePointComponent)
    {
        GeneralTabDrawer::DrawComponentGeneralTab(InSplinePointComponent);
        TransformComponentDrawer::DrawComponentTransform(InSplinePointComponent.GetLocalTransform());

        if (ImGui::CollapsingHeader("Spline Point Component", ImGuiTreeNodeFlags_DefaultOpen))
        {
            if (ImGui::BeginTable("SplinePointTable", 2, ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_BordersInnerV))
            {
                ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::FirstColumnWeight);
                ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::SecondColumnWeight);

                DrawPriorityUI(InSplinePointComponent);
                DrawTangentToPreviousPointUI(InSplinePointComponent);
                DrawTangentToNextPointUI(InSplinePointComponent);

                ImGui::EndTable();
            }
        }
    }

    void SplinePointComponentDrawer::DrawPriorityUI(SplinePointComponent& InSplinePointComponent)
    {
        DrawLabelInternal("Priority");
        AddColumnSized();

        int32 SplinePriorityCopy = InSplinePointComponent.GetPriority();

        if (ImGui::DragInt("##SplinePriority", &SplinePriorityCopy, 1.0f, 0, 64, "%d",
            ImGuiSliderFlags_AlwaysClamp))
        {
            InSplinePointComponent.SetPriority(SplinePriorityCopy);
        }
    }

    void SplinePointComponentDrawer::DrawTangentToPreviousPointUI(SplinePointComponent& InSplinePointComponent)
    {
        DrawLabelInternal("Tangent Previous");
        AddColumnSized();

        Vector3 TangentPreviousPointCopy = InSplinePointComponent.GetTangentToPreviousPoint();

        if (ImGui::DragFloat3("##TangentPreviousPoint", glm::value_ptr(TangentPreviousPointCopy),
            0.1f, 0.0f, 0.0f, "%.1f", ImGuiSliderFlags_ClampOnInput))
        {
            InSplinePointComponent.SetTangentToPreviousPoint(TangentPreviousPointCopy);
        }
    }

    void SplinePointComponentDrawer::DrawTangentToNextPointUI(SplinePointComponent& InSplinePointComponent)
    {
        DrawLabelInternal("Tangent Next");
        AddColumnSized();

        Vector3 TangentNextPointCopy = InSplinePointComponent.GetTangentToNextPoint();

        if (ImGui::DragFloat3("##TangentNextPoint", glm::value_ptr(TangentNextPointCopy),
            0.1f, 0.0f, 0.0f, "%.1f", ImGuiSliderFlags_ClampOnInput))
        {
            InSplinePointComponent.SetTangentToNextPoint(TangentNextPointCopy);
        }

    }

    void SplinePointComponentDrawer::AddColumnSized()
    {
        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));
    }

    void SplinePointComponentDrawer::DrawLabelInternal(const char* InLabel)
    {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();

        ImGui::AlignTextToFramePadding();
        ImGui::Text(InLabel);
    }
}
