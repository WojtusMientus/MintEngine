
#include "Core/Editor/HierarchyPanelUI.h"
#include "Core/Game/Scene/SceneManager.h"
#include "imgui.h"


namespace Mint::Core
{
    HierarchyPanelUI::~HierarchyPanelUI() {}

    void HierarchyPanelUI::PostInit()
    {
        IEditorUI::PostInit();

        m_CurrentScene = SceneManager::Get().GetWeakSceneRef();

        if (m_CurrentScene.IsValid())
        {
            m_CurrentScene.Get()->OnObjectAdded.BindRaw(this, &HierarchyPanelUI::UpdateCachedSceneObjectsReference);
            m_CurrentScene.Get()->OnObjectDeleted.BindRaw(this, &HierarchyPanelUI::UpdateCachedSceneObjectsReference);
            UpdateCachedSceneObjectsReference();
        }
    }

    void HierarchyPanelUI::ImGuiUpdate(float32 InDeltaTime)
    {
        if (!m_SelectedGameObject.IsValid())
        {
            m_SelectedGameObject = nullptr;
        }

        GameObject* CurrentSelectedGameObjectRaw = m_SelectedGameObject.Get();

        if (ImGui::Begin("Hierarchy"))
        {
            ImGui::BeginChild("HierarchyContent");
            DrawHierarchyObjects();
            ShowAddObjectPopupWindow();

            if (ImGui::IsWindowHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Left))
            {
                ClearCurrentSelection();
            }

            ImGui::EndChild();
        }

        if (CurrentSelectedGameObjectRaw != m_SelectedGameObject.Get())
        {
            OnSelectionChanged.Broadcast(m_SelectedGameObject);
        }

        ImGui::End();
    }

    void HierarchyPanelUI::DrawHierarchyObjects()
    {
        for (const TWeakObjectPtr<GameObject>& CurrentObject: m_WeakSceneObjects)
        {
            if (!CurrentObject.IsValid())
            {
                return;
            }

            ImGui::PushID(CurrentObject.Get()->GetID());
            if (ImGui::Selectable(CurrentObject.Get()->GetName().c_str(), m_SelectedGameObject.Get() == CurrentObject.Get()))
            {
                m_SelectedGameObject = CurrentObject.Get();
            }

            ShowRemoveObjectPopupItem(CurrentObject);
            ImGui::PopID();
        }
    }

    void HierarchyPanelUI::ShowRemoveObjectPopupItem(const TWeakObjectPtr<GameObject>& InCurrentObject)
    {
        if (ImGui::BeginPopupContextItem())
        {
            if (ImGui::MenuItem("Remove Object"))
            {
                if (m_SelectedGameObject.Get() == InCurrentObject.Get())
                {
                    ClearCurrentSelection();
                }
                InCurrentObject.Get()->Destroy();
            }
            ImGui::EndPopup();
        }
    }

    void HierarchyPanelUI::ShowAddObjectPopupWindow()
    {
        if (ImGui::BeginPopupContextWindow("HierarchyContextWindow", ImGuiPopupFlags_NoOpenOverItems | ImGuiPopupFlags_MouseButtonRight))
        {
            if (ImGui::MenuItem("Add Object"))
            {
                TWeakObjectPtr<Scene> CurrentScene = SceneManager::Get().GetWeakSceneRef();
                if (CurrentScene.IsValid())
                {
                    m_SelectedGameObject = CurrentScene.Get()->AddGameObject();
                }
            }
            ImGui::EndPopup();
        }
    }

    void HierarchyPanelUI::ClearCurrentSelection()
    {
        m_SelectedGameObject = TWeakObjectPtr<GameObject>(nullptr);
    }

    void HierarchyPanelUI::UpdateCachedSceneObjectsReference()
    {
        if (m_CurrentScene.IsValid())
        {
            m_WeakSceneObjects.Empty();
            m_WeakSceneObjects = m_CurrentScene.Get()->GetWeakSceneObjects();
        }
    }
}
