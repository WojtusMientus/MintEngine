
#include "Core/Requirements/Drawers/DestroySceneSwitchingComponentDrawer.h"
#include "Core/Editor/Drawers/Utility/DrawersConstants.h"
#include "Core/Editor/Drawers/Utility/GeneralTabDrawer.h"
#include "Core/Requirements/Components/DestroySceneSwitchingComponent.h"
#include "imgui.h"


namespace Mint::Core
{
    void DestroySceneSwitchingComponentDrawer::DrawComponent(
        DestroySceneSwitchingComponent& InDestroySceneSwitchingComponent)
    {
        GeneralTabDrawer::DrawComponentGeneralTab(InDestroySceneSwitchingComponent);

        if (ImGui::CollapsingHeader("Destroy/SceneSwitching Component", ImGuiTreeNodeFlags_DefaultOpen))
        {
            if (ImGui::BeginTable("DestroySceneSwitchingTable", 2, ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_BordersInnerV))
            {
                ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::FirstColumnWeight);
                ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::SecondColumnWeight);

                DrawDestroyCollisionChannelUI(InDestroySceneSwitchingComponent);
                DrawSceneSwitchCollisionChannelUI(InDestroySceneSwitchingComponent);
                DrawSceneSwitchID_UI(InDestroySceneSwitchingComponent);

                ImGui::EndTable();
            }
        }
    }

    void DestroySceneSwitchingComponentDrawer::DrawDestroyCollisionChannelUI(
        DestroySceneSwitchingComponent& InDestroySceneSwitchingComponent)
    {
        DrawLabelInternal("Destroy Channel");
        AddColumnSized();

        uint32 DestroyCollisionChannelIndex = static_cast<uint32>(InDestroySceneSwitchingComponent.GetDestroyObjectCollisionChannel());

        if (ImGui::BeginCombo("##DestroyCollisionChannel", m_CollisionChannelsNames[DestroyCollisionChannelIndex].c_str()))
        {
            for (int32 Index = 0; Index < m_CollisionChannelsNames.Num(); Index++)
            {
                const bool IsSelected = DestroyCollisionChannelIndex == Index;

                if (ImGui::Selectable(m_CollisionChannelsNames[Index].c_str(), IsSelected))
                {
                    InDestroySceneSwitchingComponent.SetDestroyObjectCollisionChannel(m_CollisionChannels[Index]);
                }

                if (IsSelected)
                {
                    ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
        }
    }

    void DestroySceneSwitchingComponentDrawer::DrawSceneSwitchCollisionChannelUI(
        DestroySceneSwitchingComponent& InDestroySceneSwitchingComponent)
    {
        DrawLabelInternal("Scene Switch Channel");
        AddColumnSized();

        uint32 SwitchSceneCollisionChannelIndex = static_cast<uint32>(InDestroySceneSwitchingComponent.GetSceneSwitchCollisionChannel());

        if (ImGui::BeginCombo("##SceneSwitchCollisionChannel", m_CollisionChannelsNames[SwitchSceneCollisionChannelIndex].c_str()))
        {
            for (int32 Index = 0; Index < m_CollisionChannelsNames.Num(); Index++)
            {
                const bool IsSelected = SwitchSceneCollisionChannelIndex == Index;

                if (ImGui::Selectable(m_CollisionChannelsNames[Index].c_str(), IsSelected))
                {
                    InDestroySceneSwitchingComponent.SetSceneSwitchCollisionChannel(m_CollisionChannels[Index]);
                }

                if (IsSelected)
                {
                    ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
        }
    }

    void DestroySceneSwitchingComponentDrawer::DrawSceneSwitchID_UI(
        DestroySceneSwitchingComponent& InDestroySceneSwitchingComponent)
    {
        DrawLabelInternal("Scene ID");
        AddColumnSized();

        int32 SceneIDCopy = InDestroySceneSwitchingComponent.GetSwitchSceneID();

        if (ImGui::DragInt("##SwitchSceneID", &SceneIDCopy, 1, 1, 4, "%d", ImGuiSliderFlags_AlwaysClamp))
        {
            InDestroySceneSwitchingComponent.SetSwitchSceneID(SceneIDCopy);
        }
    }

    void DestroySceneSwitchingComponentDrawer::AddColumnSized()
    {
        ImGui::TableNextColumn();
        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));
    }

    void DestroySceneSwitchingComponentDrawer::DrawLabelInternal(const char* InLabel)
    {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();

        ImGui::AlignTextToFramePadding();
        ImGui::Text(InLabel);
    }
}
