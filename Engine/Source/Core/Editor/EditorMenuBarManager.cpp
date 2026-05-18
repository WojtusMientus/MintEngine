
#include "Core/Editor/EditorMenuBarManager.h"

#include "imgui.h"
#include "Core/Game/Scene/SceneManager.h"
#include "Core/Utilities/Serialization/SceneSerializer.h"


namespace Mint::Core
{
    EditorMenuBarManager::~EditorMenuBarManager(){}

    void EditorMenuBarManager::Init()
    {
        IEditorUI::Init();

        m_FileMenuBar.Init();

        m_WindowsMenuBar.Init();
        m_CameraSettingsMenu.Init();

        m_TextureSettingsMenu.Init();

        m_GameMenu.Init();
    }

    void EditorMenuBarManager::PostInit()
    {
        IEditorUI::PostInit();

        m_FileMenuBar.PostInit();

        m_WindowsMenuBar.PostInit();
        m_CameraSettingsMenu.PostInit();

        m_TextureSettingsMenu.PostInit();

        m_GameMenu.PostInit();
    }

    void EditorMenuBarManager::ImGuiUpdate(float32 InDeltaTime)
    {
        if (ImGui::BeginMainMenuBar())
        {
            m_FileMenuBar.ImGuiUpdate(InDeltaTime);

            m_WindowsMenuBar.ImGuiUpdate(InDeltaTime);
            m_CameraSettingsMenu.ImGuiUpdate(InDeltaTime);

            m_TextureSettingsMenu.ImGuiUpdate(InDeltaTime);

            m_GameMenu.ImGuiUpdate(InDeltaTime);

            ImGui::EndMainMenuBar();
        }
    }
}
