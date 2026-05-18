
#include "Core/Editor/Drawers/Components/PointLightComponentDrawer.h"
#include "Core/Editor/Drawers/Utility/DrawersConstants.h"
#include "Core/Editor/Drawers/Utility/GeneralTabDrawer.h"
#include "Core/Editor/Drawers/Components/TransformComponentDrawer.h"
#include "Core/Game/Components/Light/PointLightComponent.h"
#include "gtc/type_ptr.hpp"
#include "imgui.h"


namespace Mint::Core
{
    void PointLightComponentDrawer::DrawComponent(PointLightComponent& InPointLightComponent)
    {
        GeneralTabDrawer::DrawComponentGeneralTab(InPointLightComponent);
        TransformComponentDrawer::DrawComponentTransform(InPointLightComponent.GetLocalTransform());

        DrawPointlLightUI(InPointLightComponent);
    }

    void PointLightComponentDrawer::DrawPointlLightUI(PointLightComponent& InPointLightComponent)
    {
        if (ImGui::CollapsingHeader("Point Light Component", ImGuiTreeNodeFlags_DefaultOpen))
        {
            if (ImGui::BeginTable("PointLightTable", 2, ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_BordersInnerV))
            {
                ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::FirstColumnWeight);
                ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::SecondColumnWeight);

                DrawMainColorUI(InPointLightComponent);
                DrawRadiusUI(InPointLightComponent);
                DrawEnabledUI(InPointLightComponent);

                ImGui::EndTable();
            }
        }
    }

    void PointLightComponentDrawer::DrawMainColorUI(PointLightComponent& InPointLightComponent)
    {
        DrawLabelInternal("BaseColor");
        AddColumnSized();

        Vector3 MainColorCopy = InPointLightComponent.GetBaseColor();

        if (ImGui::ColorEdit3("##BaseColor", glm::value_ptr(MainColorCopy)))
        {
            InPointLightComponent.SetBaseColor(MainColorCopy);
        }
    }

    void PointLightComponentDrawer::DrawRadiusUI(PointLightComponent& InPointLightComponent)
    {
        DrawLabelInternal("Radius");
        AddColumnSized();

        float32 LightRadiusCopy = InPointLightComponent.GetRadius();

        if (ImGui::DragFloat("##LightRadius", &LightRadiusCopy, 0.1f, 0, 100, "%.1f",
            ImGuiSliderFlags_AlwaysClamp))
        {
            InPointLightComponent.SetRadius(LightRadiusCopy);
        }
    }

    void PointLightComponentDrawer::DrawEnabledUI(PointLightComponent& InPointLightComponent)
    {
        DrawLabelInternal("Is Enabled");
        AddColumnSized();

        bool IsLightEnabledCopy = InPointLightComponent.IsLightEnabled();

        if (ImGui::Checkbox("##IsLightEnabled", &IsLightEnabledCopy))
        {
            InPointLightComponent.SetLightEnabled(IsLightEnabledCopy);
        }
    }

    void PointLightComponentDrawer::AddColumnSized()
    {
        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));
    }

    void PointLightComponentDrawer::DrawLabelInternal(const char* InLabel)
    {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();

        ImGui::AlignTextToFramePadding();
        ImGui::Text(InLabel);
    }
}
