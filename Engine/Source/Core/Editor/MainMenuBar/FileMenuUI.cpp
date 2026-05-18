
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

            for (const SceneMetaData* SceneMetaData : RegisteredScenes)
            {
                if (!IsValidRaw(SceneMetaData))
                {
                    continue;
                }

                if (ImGui::MenuItem(SceneMetaData->Name.c_str()))
                {
                    SceneManager::Get().LoadScene(*SceneMetaData);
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
