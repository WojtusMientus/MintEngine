
#include "Core/Assets/Scenes/Management/SceneRegistry.h"
#include "Core/Assets/Scenes/Management/SceneMetaData.h"


namespace Mint::Core
{

    void SceneRegistry::Init()
    {
        RegisterDefaultEngineScenes();
        MT_LOG_INFO("Init");
    }

    const SceneMetaData& SceneRegistry::GetSceneMetaData(const uint64 SceneID)
    {
        CHECK_MESSAGE(Get().m_SceneRegistry.contains(SceneID), "Cannot Find Scene!");
        return Get().m_SceneRegistry[SceneID];
    }

    TArray<const SceneMetaData*> SceneRegistry::GetAllScenesMetaData()
    {
        TArray<const SceneMetaData*> ModelMetaData;
        ModelMetaData.Reserve(Get().m_SceneRegistry.size());

        for (const auto& Element: Get().m_SceneRegistry)
        {
            ModelMetaData.Add(&Element.second);
        }

        return ModelMetaData;
    }

    void SceneRegistry::RegisterDefaultEngineScenes()
    {
        AddSceneToRegistry(SceneMetaData::MainScene);
        AddSceneToRegistry(SceneMetaData::StartScene);
        AddSceneToRegistry(SceneMetaData::WinScene);
        AddSceneToRegistry(SceneMetaData::LoseScene);
    }

    void SceneRegistry::AddSceneToRegistry(const SceneMetaData& InSceneMetaData)
    {
        auto Success = m_SceneRegistry.try_emplace(InSceneMetaData.ID, InSceneMetaData);
        ASSERT(Success.second);
    }
}
