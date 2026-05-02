#pragma once

#include "Core/Game/Object/GameObject.h"
#include "Core/Interfaces/EditorUI.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    enum class DetailsSelectionType: uint8
    {
        None,
        Object,
        Component
    };


    class DetailsPanelUI: public IEditorUI, public ITrackedObject
    {
        DEFINE_LOG_CATEGORY(DetailsPanelUI)

        public:
            DetailsPanelUI() = default;
            ~DetailsPanelUI() override;

            void PostInit() override;
            void ImGuiUpdate(float32 InDeltaTime) override;


        private:

            void DrawObjectHierarchy();

            void DrawObjectTreeRoot();
            void DrawObjectsTreeComponents();

            void DrawSelectedObject();
            void DrawSelectedObjectInternal();
            void DrawSelectedComponentInternal();

            void ShowAddComponentPopupWindow();
            void ShowRemoveComponentPopupItem(int32 InCurrentComponentIndex);

            void UpdateSelectedGameObject(TWeakObjectPtr<GameObject>& InSelectedObject);


            TWeakObjectPtr<GameObject> m_CurrentlySelectedObject = nullptr;
            TArray<TWeakObjectPtr<IComponent>> m_CurrentlySelectedObjectComponents;

            int32 m_SelectedObjectHierarchyIndex = INVALID_INDEX;
            DetailsSelectionType m_SelectionType = DetailsSelectionType::None;

            uint32 m_ComponentHierarchyIndent = 10.0f;
    };
}