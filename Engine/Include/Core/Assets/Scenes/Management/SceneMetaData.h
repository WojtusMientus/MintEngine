
#pragma once

#include "Core/Aliases/Types.h"
#include "Core/Game/Scene/Scene.h"
#include "Core/Utilities/Constants.h"


namespace Mint::Core
{
    struct SceneMetaData
    {
        uint32 ID;
        String Name;
        String Path;

        static SceneMetaData MainScene;
        static SceneMetaData StartScene;
        static SceneMetaData WinScene;
        static SceneMetaData LoseScene;
    };

    inline SceneMetaData SceneMetaData::MainScene = {

        1,
        "Main Scene",
        Paths::Scenes::Default,
    };

    inline SceneMetaData SceneMetaData::StartScene = {

        2,
        "Start Scene",
        Paths::Scenes::Start,
    };

    inline SceneMetaData SceneMetaData::WinScene = {

        3,
        "Win Scene",
        Paths::Scenes::Win,
    };

    inline SceneMetaData SceneMetaData::LoseScene = {

        4,
        "Lose Scene",
        Paths::Scenes::Lose,
    };

}
