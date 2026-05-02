
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "Core/Engine/MintEngine.h"
#include "Core/Window.h"
#include "Core/Editor/EditorUIManager.h"

#include "Core/Editor/CameraSettingsMenuUI.h"
#include "glfw/glfw3.h"


namespace Mint::Core
{
    EditorUIManager::~EditorUIManager() {}

    void EditorUIManager::Init()
    {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& IO = ImGui::GetIO();
        IO.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
        IO.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls
        IO.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
        IO.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
        IO.ConfigFlags |= ImGuiWindowFlags_MenuBar;

        ImGuiStyle& Style = ImGui::GetStyle();
        Style.FramePadding = ImVec2(Style.FramePadding.x, 2);
        Style.ItemSpacing = ImVec2(Style.ItemSpacing.x, 3);

        m_WindowsMenuUI.Init();
        m_CameraSettingsUI.Init();

        MT_LOG_INFO("Init");
    }

    void EditorUIManager::PostInit()
    {
        ImGui_ImplGlfw_InitForOpenGL(MintEngine::Get().GetWindow().GetRawWindow(), true);
        ImGui_ImplOpenGL3_Init("#version 410");

        m_WindowsMenuUI.PostInit();
        m_CameraSettingsUI.PostInit();

        MT_LOG_INFO("Post Init");
    }

    void EditorUIManager::Update(float32 InDeltaTime)
    {
        ImGuiIO& IO = ImGui::GetIO();
        IO.DisplaySize = ImVec2(MintEngine::Get().GetWindow().GetResolutionWidth(),
            MintEngine::Get().GetWindow().GetResolutionHeight());

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::ShowDemoWindow();

        m_WindowsMenuUI.ImGuiUpdate(InDeltaTime);
        m_CameraSettingsUI.ImGuiUpdate(InDeltaTime);

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        if (IO.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
        {
            GLFWwindow* backup_current_context = glfwGetCurrentContext();
            ImGui::UpdatePlatformWindows();
            ImGui::RenderPlatformWindowsDefault();
            glfwMakeContextCurrent(backup_current_context);
        }

    }

    void EditorUIManager::Shutdown()
    {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
    }
}

