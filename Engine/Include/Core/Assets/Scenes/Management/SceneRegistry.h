#pragma once

#include "SceneMetaData.h"
#include "Core/Interfaces/ISubsystem.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{

    class SceneRegistry: public ISubsystem<SceneRegistry>
    {
        DEFINE_LOG_CATEGORY_OVERRIDE(SceneRegistry)

        public:
            SceneRegistry() = default;
            ~SceneRegistry() override = default;

            void Init() override;

            static const SceneMetaData& GetSceneMetaData(const uint64 SceneID);
            static TArray<const SceneMetaData*> GetAllScenesMetaData();

        private:

            void RegisterDefaultEngineScenes();
            void AddSceneToRegistry(const SceneMetaData& InSceneMetaData);

            TMap<uint32, SceneMetaData> m_SceneRegistry;
    };
}