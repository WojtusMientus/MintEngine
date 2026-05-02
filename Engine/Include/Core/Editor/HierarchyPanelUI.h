#pragma once

#include "Core/Game/Object/GameObject.h"
#include "Core/Game/Scene/Scene.h"
#include "Core/Interfaces/EditorUI.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class HierarchyPanelUI: public IEditorUI, public ITrackedObject
    {
        DEFINE_LOG_CATEGORY(HierarchyPanelUI)

        public:

            DEFINE_MULTICAST_DELEGATE_ONE_PARAM(OnSelectionChanged, TWeakObjectPtr<GameObject>& /* SelectedGameObject */);

            HierarchyPanelUI() = default;
            ~HierarchyPanelUI() override;

            void PostInit() override;
            void ImGuiUpdate(float32 InDeltaTime) override;

        private:

            void DrawHierarchyObjects();

            void ShowRemoveObjectPopupItem(const TWeakObjectPtr<GameObject>& InCurrentObject);
            void ShowAddObjectPopupWindow();

            void ClearCurrentSelection();

            void UpdateCachedSceneObjectsReference();


            TWeakObjectPtr<Scene> m_CurrentScene;
            TArray<TWeakObjectPtr<GameObject>> m_WeakSceneObjects;

            TWeakObjectPtr<GameObject> m_SelectedGameObject;
    };
}