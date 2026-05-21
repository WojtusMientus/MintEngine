
#include "Core/Editor/MainMenuBar/GameMenuUI.h"
#include "Core/Events/QueuedEvents/EventQueue.h"
#include "Core/Game/Scene/SceneManager.h"
#include "Core/Game/Utility/GameDelegates.h"
#include "imgui.h"


namespace Mint::Core
{
    GameMenuUI::~GameMenuUI() {}

    void GameMenuUI::ImGuiUpdate(float32 InDeltaTime)
    {
        if (ImGui::BeginMenu("Game"))
        {
            DrawPlayMenuItem();
            DrawStopMenuItem();

            ImGui::EndMenu();
        }
    }

    void GameMenuUI::DrawPlayMenuItem()
    {
        if (!SceneManager::Get().IsCurrentSceneValid() || SceneManager::Get().GetWeakSceneRef()->IsPlayLifecycleActive())
        {
            return;
        }

        if (ImGui::MenuItem("Play"))
        {

            EventQueue::Get().EnqueueStaticMulticast(&GameDelegates::OnWorldPreInitPlay);
        }
    }

    void GameMenuUI::DrawStopMenuItem()
    {
        if (!SceneManager::Get().IsCurrentSceneValid() || !SceneManager::Get().GetWeakSceneRef()->IsPlayLifecycleActive())
        {
            return;
        }

        if (ImGui::MenuItem("Stop"))
        {
            EventQueue::Get().EnqueueStaticMulticast(&GameDelegates::OnWorldPreEndPlay);
        }
    }
}
