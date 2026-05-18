#pragma once

#include "Core/Interfaces/EditorUI.h"
#include "Core/Utilities/Core.h"
#include "Panels/DetailsPanel.h"
#include "Panels/HierarchyPanel.h"


namespace Mint::Core
{
    class EditorPanelManager: public IEditorUI
    {
        DEFINE_LOG_CATEGORY(EditorPanelManager)

        public:

            EditorPanelManager() = default;
            ~EditorPanelManager() override;

            void Init() override;
            void PostInit() override;
            void ImGuiUpdate(float32 InDeltaTime) override;

            NO_DISCARD FORCEINLINE const TArray<TUniquePtr<EditorPanel>>& GetEditorPanels() const
                { return m_EditorPanels; }

            template <typename PanelClass>
            NO_DISCARD FORCEINLINE TWeakObjectPtr<PanelClass> GetPanel()
            {
                static_assert(std::is_base_of_v<EditorPanel, PanelClass>,
                    "Panel must be a subclass of EditorPanel!");

                for (int32 Index = 0; Index < m_EditorPanels.Num(); Index++)
                {
                    EditorPanel* RawPanel = m_EditorPanels[Index].get();

                    if (IsValidRaw(RawPanel) && RawPanel->GetType() == PanelClass::StaticType())
                    {
                        return TWeakObjectPtr<PanelClass>(dynamic_cast<PanelClass*>(RawPanel));
                    }
                }

                return TWeakObjectPtr<PanelClass>(nullptr);
            }



        private:

            TArray<TUniquePtr<EditorPanel>> m_EditorPanels;
    };
}
