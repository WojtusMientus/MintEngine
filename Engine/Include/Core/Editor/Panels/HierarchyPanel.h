#pragma once

#include "EditorPanel.h"
#include "Core/Game/Object/GameObject.h"
#include "Core/Game/Scene/Scene.h"
#include "Core/Interfaces/EditorUI.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class HierarchyPanel: public EditorPanel
    {
        DECLARE_EDITOR_PANEL(Hierarchy);

        public:

            DEFINE_MULTICAST_DELEGATE_ONE_PARAM(OnSelectionChanged, TWeakObjectPtr<GameObject>& /* SelectedGameObject */);

            HierarchyPanel() = default;
            ~HierarchyPanel() override;

            void PostInit() override;
            void ImGuiUpdateInternal(float32 InDeltaTime) override;

        private:

            void DrawHierarchyObjects();

            void ShowRemoveObjectPopupItem(const TWeakObjectPtr<GameObject>& InCurrentObject);
            void ShowAddObjectPopupWindow();

            void ClearCurrentSelection();

            void HandleNewSceneLoaded();
            void HandleSceneDeletionStart();

            void UpdateCachedSceneObjectsReference();



            TWeakObjectPtr<Scene> m_CurrentScene;
            TArray<TWeakObjectPtr<GameObject>> m_WeakSceneObjects;

            TWeakObjectPtr<GameObject> m_SelectedGameObject;

            DelegateHandle OnGameObjectAddedHandle;
            DelegateHandle OnGameObjectRemovedHandle;
    };
}