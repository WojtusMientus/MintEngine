#pragma once

#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class SceneSerializer
    {
        DEFINE_STATIC_LOG_CATEGORY(SceneSerializer)

        public:

            static void Serialize(Scene* InScene, const String& InFilePath);
            static void Deserialize(Scene* InEmptyScene, const String& InFilePath);
    };
}