
#include "Core/Editor/MainMenuBar/FileMenuUI.h"
#include "Core/Assets/Scenes/Management/SceneMetaData.h"
#include "Core/Assets/Scenes/Management/SceneRegistry.h"
#include "Core/Engine/MintEngine.h"
#include "Core/Game/Scene/SceneManager.h"
#include "imgui.h"


namespace Mint::Core
{
    FileMenuUI::~FileMenuUI() {}

    void FileMenuUI::ImGuiUpdate(float32 InDeltaTime)
    {
        if (ImGui::BeginMenu("File"))
        {
            DrawSaveMenuItem();
            DrawLoadMenuItem();
            DrawExitMenuItem();

            ImGui::EndMenu();
        }
    }

    void FileMenuUI::DrawSaveMenuItem()
    {
        if (ImGui::MenuItem("Save"))
        {
            SceneManager::Get().SaveScene();
        }
    }

    void FileMenuUI::DrawLoadMenuItem()
    {
        if (ImGui::BeginMenu("Load"))
        {
            const TArray<const SceneMetaData*> RegisteredScenes = SceneRegistry::GetAllScenesMetaData();

            const uint32 CurrentSceneID = SceneManager::Get().IsCurrentSceneValid() ?  SceneManager::Get().GetWeakSceneRef().Get()->GetID() : 0;

            for (int32 Index = 0; Index < RegisteredScenes.Num(); Index++)
            {
                if (!IsValidRaw(RegisteredScenes[Index]))
                {
                    continue;
                }

                bool IsSelected = Index + 1 == CurrentSceneID;

                if (ImGui::MenuItem(RegisteredScenes[Index]->Name.c_str(), nullptr, IsSelected))
                {
                    SceneManager::Get().LoadScene(*RegisteredScenes[Index]);
                }
            }

            ImGui::EndMenu();
        }
    }

    void FileMenuUI::DrawExitMenuItem()
    {
        if (ImGui::MenuItem("Exit"))
        {
            MintEngine::Get().CloseEngine();
        }
    }
}
