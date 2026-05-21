
#include "Core/Editor/Panels/HierarchyPanel.h"
#include "Core/Game/Scene/SceneManager.h"
#include "imgui.h"


namespace Mint::Core
{
    HierarchyPanel::~HierarchyPanel() {}

    void HierarchyPanel::PostInit()
    {
        IEditorUI::PostInit();

        SceneManager::Get().OnSceneLoaded.BindRaw(this, &HierarchyPanel::HandleNewSceneLoaded);
        SceneManager::Get().OnSceneDeletionStart.BindRaw(this, &HierarchyPanel::HandleSceneDeletionStart);
    }

    void HierarchyPanel::ImGuiUpdateInternal(float32 InDeltaTime)
    {
        if (!m_SelectedGameObject.IsValid())
        {
            m_SelectedGameObject = nullptr;
        }

        GameObject* CurrentSelectedGameObjectRaw = m_SelectedGameObject.Get();

        if (ImGui::Begin(GetPanelName()))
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

    void HierarchyPanel::DrawHierarchyObjects()
    {
        int32 CurrentObjectCount = m_WeakSceneObjects.Num();

        for (int32 Index = 0; Index < CurrentObjectCount; Index++)
        {
            const TWeakObjectPtr<GameObject> CurrentObject = m_WeakSceneObjects[Index];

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

    void HierarchyPanel::ShowRemoveObjectPopupItem(const TWeakObjectPtr<GameObject>& InCurrentObject)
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

    void HierarchyPanel::ShowAddObjectPopupWindow()
    {
        if (SceneManager::Get().IsCurrentSceneValid() && ImGui::BeginPopupContextWindow("HierarchyContextWindow", ImGuiPopupFlags_NoOpenOverItems | ImGuiPopupFlags_MouseButtonRight))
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

    void HierarchyPanel::ClearCurrentSelection()
    {
        m_SelectedGameObject = TWeakObjectPtr<GameObject>(nullptr);
        OnSelectionChanged.Broadcast(m_SelectedGameObject);
    }

    void HierarchyPanel::HandleNewSceneLoaded()
    {
        m_CurrentScene = SceneManager::Get().GetWeakSceneRef();

        if (m_CurrentScene.IsValid())
        {
            OnGameObjectAddedHandle = m_CurrentScene.Get()->OnObjectAdded.BindRaw(this, &HierarchyPanel::UpdateCachedSceneObjectsReference);
            OnGameObjectRemovedHandle = m_CurrentScene.Get()->OnObjectDeleted.BindRaw(this, &HierarchyPanel::UpdateCachedSceneObjectsReference);
            UpdateCachedSceneObjectsReference();
        }
    }

    void HierarchyPanel::HandleSceneDeletionStart()
    {
        if (m_CurrentScene.IsValid())
        {
            m_CurrentScene.Get()->OnObjectAdded.Remove(OnGameObjectAddedHandle);
            m_CurrentScene.Get()->OnObjectDeleted.Remove(OnGameObjectRemovedHandle);
        }

        m_CurrentScene = TWeakObjectPtr<Scene>(nullptr);

        m_WeakSceneObjects.Empty();
        ClearCurrentSelection();
    }

    void HierarchyPanel::UpdateCachedSceneObjectsReference()
    {
        if (m_CurrentScene.IsValid())
        {
            m_WeakSceneObjects.Empty();
            m_WeakSceneObjects = m_CurrentScene.Get()->GetWeakSceneObjects();
        }
    }
}
