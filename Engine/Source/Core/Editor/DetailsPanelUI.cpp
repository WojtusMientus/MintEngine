
#include "Core/Editor/DetailsPanelUI.h"

#include "imgui.h"
#include "imgui_internal.h"
#include "Core/Editor/EditorUIManager.h"
#include "Core/Editor/Drawers/GeneralTabDrawer.h"
#include "Core/Editor/Drawers/MeshComponentDrawer.h"
#include "Core/Editor/Drawers/TransformComponentDrawer.h"
#include "Core/Game/Components/MeshComponent.h"


namespace Mint::Core
{
    DetailsPanelUI::~DetailsPanelUI() {}

    void DetailsPanelUI::PostInit()
    {
        IEditorUI::PostInit();
        EditorUIManager::Get().GetHierarchyPanelUI().OnSelectionChanged.BindRaw(this,
            &DetailsPanelUI::UpdateSelectedGameObject);
    }

    void DetailsPanelUI::ImGuiUpdate(float32 InDeltaTime)
    {
        if (ImGui::Begin("Details Panel"))
        {
            if (m_CurrentlySelectedObject.IsValid())
            {
                DrawObjectHierarchy();
                DrawSelectedObject();
            }
        }

        ImGui::End();
    }

    void DetailsPanelUI::DrawObjectHierarchy()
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

    void DetailsPanelUI::DrawObjectTreeRoot()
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

    void DetailsPanelUI::DrawObjectsTreeComponents()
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

    void DetailsPanelUI::DrawSelectedObject()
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

    void DetailsPanelUI::DrawSelectedObjectInternal()
    {
        GeneralTabDrawer::DrawObjectGeneralTab(*m_CurrentlySelectedObject.Get());
        TransformComponentDrawer::DrawObjectTransform(m_CurrentlySelectedObject.Get()->GetTransform());
    }

    void DetailsPanelUI::DrawSelectedComponentInternal()
    {
        if (!IsValidEditor(m_CurrentlySelectedObjectComponents[m_SelectedObjectHierarchyIndex]))
        {
            return;
        }

        IComponent* ComponentPointer = m_CurrentlySelectedObjectComponents[m_SelectedObjectHierarchyIndex].Get();
        switch (ComponentPointer->GetType())
        {
            case ComponentType::None: return;
            case ComponentType::MeshComponent:
            {
                MeshComponent* MeshComponentPointer = static_cast<MeshComponent*>(ComponentPointer);
                MeshComponentDrawer::DrawMeshComponent(*MeshComponentPointer);
                break;
            }
            default: return;
        }
    }

    void DetailsPanelUI::ShowAddComponentPopupWindow()
    {
        if (ImGui::BeginPopupContextWindow("DetailsPanelHierarchy",
            ImGuiPopupFlags_NoOpenOverItems | ImGuiPopupFlags_MouseButtonRight))
        {
            if (ImGui::MenuItem("Add Mesh Component"))
            {
                m_CurrentlySelectedObject.Get()->AddComponent<MeshComponent>();
                m_CurrentlySelectedObjectComponents = m_CurrentlySelectedObject.Get()->GetAllComponents();

                m_SelectionType = DetailsSelectionType::Component;
                m_SelectedObjectHierarchyIndex = m_CurrentlySelectedObjectComponents.Num() - 1;
            }
            ImGui::EndPopup();
        }
    }

    void DetailsPanelUI::ShowRemoveComponentPopupItem(int32 InCurrentComponentIndex)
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

    void DetailsPanelUI::UpdateSelectedGameObject(TWeakObjectPtr<GameObject>& InSelectedObject)
    {
        m_CurrentlySelectedObject = InSelectedObject;

        m_SelectedObjectHierarchyIndex = INVALID_INDEX;
        m_SelectionType = DetailsSelectionType::Object;
    }
}
