
#include "Core/Requirements/Drawers/PlayerBehaviorComponentDrawer.h"

#include "imgui.h"
#include "Core/Editor/Drawers/Utility/DrawersConstants.h"
#include "Core/Editor/Drawers/Utility/GeneralTabDrawer.h"
#include "Core/Requirements/Components/PlayerBehaviorComponent.h"


namespace Mint::Core
{
    void PlayerBehaviorComponentDrawer::DrawComponent(PlayerBehaviorComponent& InPlayerBehaviorComponent)
    {
        GeneralTabDrawer::DrawComponentGeneralTab(InPlayerBehaviorComponent);

        if (ImGui::CollapsingHeader("Player Behavior Component", ImGuiTreeNodeFlags_DefaultOpen))
        {
            if (ImGui::BeginTable("PlayerBehaviorTable", 2, ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_BordersInnerV))
            {
                ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::FirstColumnWeight);
                ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::SecondColumnWeight);

                DrawProjectileSpeedUI(InPlayerBehaviorComponent);

                ImGui::EndTable();
            }
        }
    }

    void PlayerBehaviorComponentDrawer::DrawProjectileSpeedUI(PlayerBehaviorComponent& InPlayerBehaviorComponent)
    {
        DrawLabelInternal("Projectile Speed");
        AddColumnSized();

        float32 ProjectileSpeedCopy = InPlayerBehaviorComponent.GetProjectileSpeed();

        if (ImGui::DragFloat("##ProjectileSpeed", &ProjectileSpeedCopy, 1.0f, .1f, 100.0f, "%.1f", ImGuiSliderFlags_AlwaysClamp))
        {
            InPlayerBehaviorComponent.SetProjectileSpeed(ProjectileSpeedCopy);
        }
    }

    void PlayerBehaviorComponentDrawer::AddColumnSized()
    {
        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));
    }

    void PlayerBehaviorComponentDrawer::DrawLabelInternal(const char* InLabel)
    {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();

        ImGui::AlignTextToFramePadding();
        ImGui::Text(InLabel);
    }
}
