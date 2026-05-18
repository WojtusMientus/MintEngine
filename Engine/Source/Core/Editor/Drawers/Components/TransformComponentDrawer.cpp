
#include "Core/Editor/Drawers/Components/TransformComponentDrawer.h"
#include "Core/Editor/Drawers/Utility/DrawersConstants.h"
#include "gtc/type_ptr.inl"
#include "imgui.h"


namespace Mint::Core
{
    void TransformComponentDrawer::DrawObjectTransform(Transform& InTransform)
    {
        DrawTransformInternal(InTransform, "Transform");
    }

    void TransformComponentDrawer::DrawComponentTransform(Transform& InTransform)
    {
        DrawTransformInternal(InTransform, "Transform (Local)");
    }

    void TransformComponentDrawer::DrawTransformInternal(Transform& InTransform, const char* InTransformLabel)
    {
        Vector3 LocationCopy = InTransform.GetLocation();
        Vector3 RotationDegreesCopy = InTransform.GetRotationDegrees();
        Vector3 ScaleCopy = InTransform.GetScale();

        if (ImGui::CollapsingHeader(InTransformLabel, ImGuiTreeNodeFlags_DefaultOpen))
        {
            if (ImGui::BeginTable("TransformTable", 2, ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_BordersInnerV))
            {
                ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::FirstColumnWeight);
                ImGui::TableSetupColumn("VectorValue", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::SecondColumnWeight);

                DrawRow("Location", LocationCopy, InTransform, &Transform::SetTranslation);
                DrawRow("Rotation", RotationDegreesCopy, InTransform, &Transform::SetRotationDegrees);
                DrawRow("Scale", ScaleCopy, InTransform, &Transform::SetScale);

                ImGui::EndTable();
            }
        }
    }

    void TransformComponentDrawer::DrawRow(const char* InValueName, Vector3& InValueToChange, Transform& InTransform,
                                  void(Transform::* InFunctionToBind)(const Vector3&))
    {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();

        ImGui::PushID(InValueName);

        ImGui::AlignTextToFramePadding();
        ImGui::Text(InValueName);

        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));

        if (ImGui::DragFloat3("##Value", glm::value_ptr(InValueToChange), 0.1f,
            0, 0 ,"%0.2f", ImGuiSliderFlags_ColorMarkers))
        {
            (InTransform.*InFunctionToBind)(InValueToChange);
        }

        ImGui::PopID();
    }
}
