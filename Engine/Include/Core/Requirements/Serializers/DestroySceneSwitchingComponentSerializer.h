#pragma once

#include "Core/Utilities/Core.h"


namespace YAML
{
    class Node;
    class Emitter;
}

namespace Mint::Core
{
    class DestroySceneSwitchingComponent;

    class DestroySceneSwitchingComponentSerializer
    {
        DEFINE_STATIC_LOG_CATEGORY(DestroySceneSwitchingComponentSerializer)

        public:

            static void Serialize(DestroySceneSwitchingComponent& InDestroySceneSwitchingComponent, YAML::Emitter& OutEmitter);
            static void Deserialize(DestroySceneSwitchingComponent& InDestroySceneSwitchingComponent, const YAML::Node& InNode);
    };
}
