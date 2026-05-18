
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "Core/Engine/MintEngine.h"
#include "Core/Window.h"
#include "Core/Editor/EditorManager.h"
#include "glfw/glfw3.h"
#include "imgui_internal.h"



namespace Mint::Core
{
    EditorManager::~EditorManager() {}

    void EditorManager::Init()
    {
        InitImGui();

        m_PanelManager.Init();
        m_MenuBarManager.Init();

        MT_LOG_INFO("Init");
    }

    void EditorManager::PostInit()
    {
        PostInitImGui();

        m_PanelManager.PostInit();
        m_MenuBarManager.PostInit();

        MT_LOG_INFO("Post Init");
    }

    void EditorManager::Update(float32 InDeltaTime)
    {
        BeginUpdateImGui();
        SetupDockSpace();

        ImGui::ShowDemoWindow();

        m_MenuBarManager.ImGuiUpdate(InDeltaTime);
        m_PanelManager.ImGuiUpdate(InDeltaTime);

        EndUpdateImGui();
    }

    void EditorManager::Shutdown()
    {
        ShutdownImGui();
    }

    void EditorManager::InitImGui()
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

    }

    void EditorManager::PostInitImGui()
    {
        ImGui_ImplGlfw_InitForOpenGL(MintEngine::Get().GetWindow().GetRawWindow(), true);
        ImGui_ImplOpenGL3_Init("#version 410");
    }

    void EditorManager::BeginUpdateImGui()
    {
        ImGuiIO& IO = ImGui::GetIO();
        IO.DisplaySize = ImVec2(MintEngine::Get().GetWindow().GetWindowWidth(),
            MintEngine::Get().GetWindow().GetWindowHeight());

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
    }

    void EditorManager::EndUpdateImGui()
    {
        ImGuiIO& IO = ImGui::GetIO();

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

    void EditorManager::ShutdownImGui()
    {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
    }

    void EditorManager::SetupDockSpace()
    {
        // ImGuiID DockspaceID = ImGui::GetID("EngineDockspace");
        // ImGuiViewport* MainViewport = ImGui::GetMainViewport();

        // if (ImGui::DockBuilderGetNode(DockspaceID) == nullptr)
        // {
        //     ImGui::DockBuilderAddNode(DockspaceID, ImGuiDockNodeFlags_DockSpace);
        //     ImGui::DockBuilderSetNodeSize(DockspaceID, MainViewport->Size);
        //
        //     ImGuiID DockSpaceRightID = 0;
        //     ImGuiID DockSpaceMainID = DockspaceID;
        //     ImGui::DockBuilderSplitNode(DockSpaceMainID, ImGuiDir_Right, 0.20f, &DockSpaceRightID, &DockSpaceMainID);
        //
        //     ImGuiID DockSpaceRightTopID = 0;
        //     ImGuiID DockSpaceRightBottomID = 0;
        //     ImGui::DockBuilderSplitNode(DockSpaceRightID, ImGuiDir_Up, 0.50f, &DockSpaceRightTopID, &DockSpaceRightBottomID);
        //
        //     ImGui::DockBuilderDockWindow("Game", dock_id_main);
        //     ImGui::DockBuilderDockWindow("Properties", dock_id_left_top);
        //     ImGui::DockBuilderDockWindow("Scene", dock_id_left_bottom);
        //     ImGui::DockBuilderFinish(DockspaceID);
        // }
        //
        // ImGui::DockSpaceOverViewport(DockspaceID, MainViewport, ImGuiDockNodeFlags_PassthruCentralNode);

        ImGui::DockSpaceOverViewport(0, nullptr);
    }
}

