#pragma once

#include "Core/Utilities/Core.h"


namespace YAML
{
    class Node;
    class Emitter;
}

namespace Mint::Core
{
    class GameObject;
    class DirectionalLightComponent;

    class DirectionalLightComponentSerializer
    {
        DEFINE_STATIC_LOG_CATEGORY(DirectionalLightComponentSerializer)

        public:

            static void Serialize(DirectionalLightComponent& InDirectionalLightComponent, YAML::Emitter& OutEmitter);
            static void Deserialize(DirectionalLightComponent& InDirectionalLightComponent, const YAML::Node& InNode);
    };
}
