#pragma once

#include "EditorPanel.h"
#include "imgui.h"
#include "Core/Game/Object/GameObject.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    enum class DetailsSelectionType: uint8
    {
        None,
        Object,
        Component
    };


    class DetailsPanel: public EditorPanel
    {
        DECLARE_EDITOR_PANEL(Details);

        public:
            DetailsPanel() = default;
            ~DetailsPanel() override;

            void PostInit() override;
            void ImGuiUpdateInternal(float32 InDeltaTime) override;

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

            template<typename ComponentClass>
            void DrawAddComponentMenuEntry(const char* InLabel);



            TWeakObjectPtr<GameObject> m_CurrentlySelectedObject = nullptr;
            TArray<TWeakObjectPtr<IComponent>> m_CurrentlySelectedObjectComponents;

            int32 m_SelectedObjectHierarchyIndex = INVALID_INDEX;
            DetailsSelectionType m_SelectionType = DetailsSelectionType::None;

            uint32 m_ComponentHierarchyIndent = 10.0f;
    };

    template<typename ComponentClass>
    void DetailsPanel::DrawAddComponentMenuEntry(const char* InLabel)
    {
        static_assert(std::is_base_of_v<IComponent, ComponentClass>, "ComponentClass must derive from IComponent!");

        if (ImGui::MenuItem(InLabel))
        {
            m_CurrentlySelectedObject.Get()->AddComponent<ComponentClass>();
            m_CurrentlySelectedObjectComponents = m_CurrentlySelectedObject.Get()->GetAllComponents();

            m_SelectionType = DetailsSelectionType::Component;
            m_SelectedObjectHierarchyIndex = m_CurrentlySelectedObjectComponents.Num() - 1;
        }
    }
}
