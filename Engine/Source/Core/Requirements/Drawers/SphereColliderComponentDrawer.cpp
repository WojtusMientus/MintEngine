
#include "Core/Requirements/Drawers/SphereColliderComponentDrawer.h"
#include "Core/Editor/Drawers/Utility/DrawersConstants.h"
#include "imgui.h"
#include "Core/Editor/Drawers/Components/TransformComponentDrawer.h"
#include "Core/Editor/Drawers/Utility/GeneralTabDrawer.h"
#include "Core/Utilities/ConversionUtils.h"


namespace Mint::Core
{
    void SphereColliderComponentDrawer::DrawComponent(SphereColliderComponent& InSphereColliderComponent)
    {
        GeneralTabDrawer::DrawComponentGeneralTab(InSphereColliderComponent);
        TransformComponentDrawer::DrawComponentTransform(InSphereColliderComponent.GetLocalTransform());

        if (ImGui::CollapsingHeader("Sphere Collider Component", ImGuiTreeNodeFlags_DefaultOpen))
        {
            if (ImGui::BeginTable("SphereColliderTable", 2, ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_BordersInnerV))
            {
                ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::FirstColumnWeight);
                ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::SecondColumnWeight);

                DrawRadiusUI(InSphereColliderComponent);
                DrawCollisionChannelUI(InSphereColliderComponent);

                ImGui::EndTable();
            }
        }
    }

    void SphereColliderComponentDrawer::DrawRadiusUI(SphereColliderComponent& InSphereColliderComponent)
    {
        DrawLabelInternal("Radius");
        AddColumnSized();

        float32 RadiusCopy = InSphereColliderComponent.GetRadius();

        if (ImGui::DragFloat("##ColliderRadius", &RadiusCopy, 1.0f, .1f, 100.0f, "%.1f", ImGuiSliderFlags_AlwaysClamp))
        {
            InSphereColliderComponent.SetRadius(RadiusCopy);
        }
    }

    void SphereColliderComponentDrawer::DrawCollisionChannelUI(SphereColliderComponent& InSphereColliderComponent)
    {
        DrawLabelInternal("Channel");
        AddColumnSized();

        uint32 CollisionChannelIndex = static_cast<uint32>(InSphereColliderComponent.GetCollisionChannel());

        if (ImGui::BeginCombo("##CollisionChannels", m_CollisionChannelsNames[CollisionChannelIndex].c_str()))
        {
            for (int32 Index = 0; Index < m_CollisionChannelsNames.Num(); Index++)
            {
                const bool IsSelected = CollisionChannelIndex == Index;

                if (ImGui::Selectable(m_CollisionChannelsNames[Index].c_str(), IsSelected))
                {
                    InSphereColliderComponent.SetCollisionChannel(m_CollisionChannels[Index]);
                }

                if (IsSelected)
                {
                    ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
        }
    }

    void SphereColliderComponentDrawer::AddColumnSized()
    {
        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));
    }

    void SphereColliderComponentDrawer::DrawLabelInternal(const char* InLabel)
    {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();

        ImGui::AlignTextToFramePadding();
        ImGui::Text(InLabel);
    }
}
