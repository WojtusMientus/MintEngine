
#include "Core/Editor/Drawers/Components/DirectionalLightComponentDrawer.h"
#include "Core/Editor/Drawers/Utility/GeneralTabDrawer.h"
#include "Core/Editor/Drawers/Components/TransformComponentDrawer.h"
#include "Core/Game/Components/Light/DirectionalLightComponent.h"
#include "imgui.h"
#include "Core/Editor/Drawers/Utility/DrawersConstants.h"
#include "gtc/type_ptr.hpp"


namespace Mint::Core
{
    void DirectionalLightComponentDrawer::DrawComponent(
        DirectionalLightComponent& InDirectionalLightComponent)
    {
        GeneralTabDrawer::DrawComponentGeneralTab(InDirectionalLightComponent);
        TransformComponentDrawer::DrawComponentTransform(InDirectionalLightComponent.GetLocalTransform());

        DrawDirectionalLightUI(InDirectionalLightComponent);
    }

    void DirectionalLightComponentDrawer::DrawDirectionalLightUI(DirectionalLightComponent& InDirectionalLightComponent)
    {
        if (ImGui::CollapsingHeader("Directional Light Component", ImGuiTreeNodeFlags_DefaultOpen))
        {
            if (ImGui::BeginTable("DirectionalLightTable", 2, ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_BordersInnerV))
            {
                ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::FirstColumnWeight);
                ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::SecondColumnWeight);

                DrawAmbientColorUI(InDirectionalLightComponent);
                DrawMainColorUI(InDirectionalLightComponent);
                DrawCanCastShadowsUI(InDirectionalLightComponent);
                DrawEnabledUI(InDirectionalLightComponent);

                ImGui::EndTable();
            }
        }
    }

    void DirectionalLightComponentDrawer::DrawAmbientColorUI(DirectionalLightComponent& InDirectionalLightComponent)
    {
        DrawLabelInternal("Ambient Color");
        AddColumnSized();

        Vector3 AmbientColorCopy = InDirectionalLightComponent.GetAmbientColor();

        if (ImGui::ColorEdit3("##AmbientColor", glm::value_ptr(AmbientColorCopy)))
        {
            InDirectionalLightComponent.SetAmbientColor(AmbientColorCopy);
        }
    }

    void DirectionalLightComponentDrawer::DrawMainColorUI(DirectionalLightComponent& InDirectionalLightComponent)
    {
        DrawLabelInternal("Color");
        AddColumnSized();

        Vector3 MainColorCopy = InDirectionalLightComponent.GetBaseColor();

        if (ImGui::ColorEdit3("##MainColor", glm::value_ptr(MainColorCopy)))
        {
            InDirectionalLightComponent.SetBaseColor(MainColorCopy);
        }
    }

    void DirectionalLightComponentDrawer::DrawCanCastShadowsUI(DirectionalLightComponent& InDirectionalLightComponent)
    {
        DrawLabelInternal("Cast Shadows");
        AddColumnSized();

        bool CanCastShadowsCopy = InDirectionalLightComponent.CanCastShadows();

        if (ImGui::Checkbox("##CastShadows", &CanCastShadowsCopy))
        {
            InDirectionalLightComponent.SetCastShadowsEnabled(CanCastShadowsCopy);
        }
    }

    void DirectionalLightComponentDrawer::DrawEnabledUI(DirectionalLightComponent& InDirectionalLightComponent)
    {
        DrawLabelInternal("Is Enabled");
        AddColumnSized();

        bool IsLightEnabledCopy = InDirectionalLightComponent.IsLightEnabled();

        if (ImGui::Checkbox("##IsLightEnabled", &IsLightEnabledCopy))
        {
            InDirectionalLightComponent.SetLightEnabled(IsLightEnabledCopy);
        }
    }

    void DirectionalLightComponentDrawer::AddColumnSized()
    {
        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));
    }

    void DirectionalLightComponentDrawer::DrawLabelInternal(const char* InLabel)
    {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();

        ImGui::AlignTextToFramePadding();
        ImGui::Text(InLabel);
    }
}
