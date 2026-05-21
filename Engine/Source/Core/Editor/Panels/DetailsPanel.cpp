
#include "Core/Editor/Panels/DetailsPanel.h"
#include "Core/Game/Components/MeshComponent.h"
#include "Core/Game/Components/Light/DirectionalLightComponent.h"
#include "Core/Game/Components/Light/PointLightComponent.h"
#include "Core/Editor/EditorManager.h"
#include "Core/Editor/Drawers/Utility/DrawerUtils.h"
#include "imgui_internal.h"
#include "Core/Editor/Drawers/Utility/ComponentsDrawer.h"
#include "Core/Game/Components/RotatingComponent.h"
#include "Core/Requirements/Components/DestroySceneSwitchingComponent.h"
#include "Core/Requirements/Components/MovementComponent.h"
#include "Core/Requirements/Components/PlayerBehaviorComponent.h"
#include "Core/Requirements/Components/SphereColliderComponent.h"
#include "Core/Requirements/Components/SplineMovementComponent.h"
#include "Core/Requirements/Components/SplinePointComponent.h"


namespace Mint::Core
{
    DetailsPanel::~DetailsPanel() {}

    void DetailsPanel::PostInit()
    {
        IEditorUI::PostInit();

        TWeakObjectPtr<HierarchyPanel> WeakHierarchyPanel = EditorManager::Get().GetPanelManager().GetPanel<HierarchyPanel>();

        if (!WeakHierarchyPanel.IsValid())
        {
            return;
        }

        WeakHierarchyPanel.Get()->OnSelectionChanged.BindRaw(this, &DetailsPanel::UpdateSelectedGameObject);
    }

    void DetailsPanel::ImGuiUpdateInternal(float32 InDeltaTime)
    {
        if (ImGui::Begin(GetPanelName()))
        {
            if (m_CurrentlySelectedObject.IsValid())
            {
                DrawObjectHierarchy();
                DrawSelectedObject();
            }
        }

        ImGui::End();
    }

    void DetailsPanel::DrawObjectHierarchy()
    {
        const float32 WindowWidth = ImGui::GetContentRegionAvail().x;

        const ImGuiWindowFlags ObjectHierarchyFlags = ImGuiChildFlags_Borders | ImGuiChildFlags_ResizeY |
            ImGuiChildFlags_AlwaysUseWindowPadding | ImGuiChildFlags_NavFlattened;
        if (ImGui::BeginChild("##TestWindow", ImVec2(WindowWidth, 100), ObjectHierarchyFlags))
        {
            m_CurrentlySelectedObjectComponents = m_CurrentlySelectedObject.Get()->GetAllComponents();

            DrawObjectTreeRoot();
            DrawObjectsTreeComponents();
            ShowAddComponentPopupWindow();
        }

        ImGui::EndChild();
    }

    void DetailsPanel::DrawObjectTreeRoot()
    {
        ImGui::PushID(m_CurrentlySelectedObject.Get());
        String DisplayObjectName = m_CurrentlySelectedObject.Get()->GetName() + " (" + m_CurrentlySelectedObject.Get()->GetObjectTypeName() + ")";

        if (ImGui::Selectable(DisplayObjectName.c_str(), m_SelectionType == DetailsSelectionType::Object, ImGuiSelectableFlags_SpanAvailWidth))
        {
            m_SelectedObjectHierarchyIndex = INVALID_INDEX;
            m_SelectionType = DetailsSelectionType::Object;
        }

        ImGui::PopID();
    }

    void DetailsPanel::DrawObjectsTreeComponents()
    {
        ImGui::Indent(m_ComponentHierarchyIndent);

        for (int32 Index = 0; Index < m_CurrentlySelectedObjectComponents.Num(); Index++)
        {
            ImGui::PushID(m_CurrentlySelectedObjectComponents[Index].Get());
            String DisplayComponentName = m_CurrentlySelectedObjectComponents[Index].Get()->GetName() +
                " (" + m_CurrentlySelectedObjectComponents[Index].Get()->GetComponentTypeName() + ")";

            if (ImGui::Selectable(DisplayComponentName.c_str(), m_SelectionType == DetailsSelectionType::Component && m_SelectedObjectHierarchyIndex == Index,
                ImGuiSelectableFlags_SpanAvailWidth))
            {
                m_SelectedObjectHierarchyIndex = Index;
                m_SelectionType = DetailsSelectionType::Component;
            }

            ShowRemoveComponentPopupItem(Index);

            ImGui::PopID();
        }
        ImGui::Unindent(m_ComponentHierarchyIndent);
    }

    void DetailsPanel::DrawSelectedObject()
    {
        if (m_SelectionType == DetailsSelectionType::Object)
        {
            DrawSelectedObjectInternal();
        }
        else if (m_SelectionType == DetailsSelectionType::Component)
        {
            DrawSelectedComponentInternal();
        }
    }

    void DetailsPanel::DrawSelectedObjectInternal()
    {
        GameObject* GameObjectPointer = m_CurrentlySelectedObject.Get();
        DrawerUtils::DrawObject(GameObjectPointer);
    }

    void DetailsPanel::DrawSelectedComponentInternal()
    {
        ComponentsDrawer::DrawComponent(m_CurrentlySelectedObjectComponents[m_SelectedObjectHierarchyIndex]);
    }

    void DetailsPanel::ShowAddComponentPopupWindow()
    {
        if (ImGui::BeginPopupContextWindow("DetailsPanelHierarchy",
            ImGuiPopupFlags_NoOpenOverItems | ImGuiPopupFlags_MouseButtonRight))
        {
            DrawAddComponentMenuEntry<MeshComponent>("Add Mesh Component");
            DrawAddComponentMenuEntry<CameraComponent>("Add Camera Component");
            DrawAddComponentMenuEntry<DirectionalLightComponent>("Add Directional Light Component");
            DrawAddComponentMenuEntry<PointLightComponent>("Add Point Light Component");
            DrawAddComponentMenuEntry<RotatingComponent>("Add Rotating Component");

            ImGui::Separator();

            DrawAddComponentMenuEntry<SplinePointComponent>("Add Spline Point Component");
            DrawAddComponentMenuEntry<SphereColliderComponent>("Add Sphere Collider Component");
            DrawAddComponentMenuEntry<MovementComponent>("Add Movement Component");
            DrawAddComponentMenuEntry<SplineMovementComponent>("Add Spline Movement Component");
            DrawAddComponentMenuEntry<DestroySceneSwitchingComponent>("Add Destroy/ChangeScene Component");
            DrawAddComponentMenuEntry<PlayerBehaviorComponent>("Add Player Behavior Component");

            ImGui::EndPopup();
        }
    }

    void DetailsPanel::ShowRemoveComponentPopupItem(int32 InCurrentComponentIndex)
    {
        if (ImGui::BeginPopupContextItem())
        {
            if (ImGui::MenuItem("Remove Component"))
            {
                if (m_SelectedObjectHierarchyIndex == InCurrentComponentIndex)
                {
                    m_SelectedObjectHierarchyIndex = INVALID_INDEX;
                    m_SelectionType = DetailsSelectionType::Object;
                }

                m_CurrentlySelectedObjectComponents[InCurrentComponentIndex].Get()->Destroy();
            }
            ImGui::EndPopup();
        }
    }

    void DetailsPanel::UpdateSelectedGameObject(TWeakObjectPtr<GameObject>& InSelectedObject)
    {
        m_CurrentlySelectedObject = InSelectedObject;

        m_SelectedObjectHierarchyIndex = INVALID_INDEX;
        m_SelectionType = DetailsSelectionType::Object;
    }
}
