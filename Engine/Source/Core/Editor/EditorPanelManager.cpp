
#include "Core/Editor/EditorPanelManager.h"

#include "Core/Editor/Panels/ShadowMapPanel.h"
#include "Core/Editor/Panels/ViewportPanel.h"


namespace Mint::Core
{
    EditorPanelManager::~EditorPanelManager() {}

    void EditorPanelManager::Init()
    {
        IEditorUI::Init();


        m_EditorPanels.Add(std::make_unique<HierarchyPanel>());
        m_EditorPanels.Add(std::make_unique<DetailsPanel>());
        m_EditorPanels.Add(std::make_unique<ViewportPanel>());
        m_EditorPanels.Add(std::make_unique<ShadowMapPanel>());

        for (const TUniquePtr<EditorPanel>& Panel : m_EditorPanels)
        {
            if (IsValidRaw(Panel.get()))
            {
                Panel.get()->Init();
            }
        }
    }

    void EditorPanelManager::PostInit()
    {
        IEditorUI::PostInit();

        for (const TUniquePtr<EditorPanel>& Panel : m_EditorPanels)
        {
            if (IsValidRaw(Panel.get()))
            {
                Panel.get()->PostInit();
            }
        }
    }

    void EditorPanelManager::ImGuiUpdate(float32 InDeltaTime)
    {
        for (const TUniquePtr<EditorPanel>& Panel : m_EditorPanels)
        {
            if (IsValidRaw(Panel.get()))
            {
                Panel.get()->ImGuiUpdate(InDeltaTime);
            }
        }
    }
}
