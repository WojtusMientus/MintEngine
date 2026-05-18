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
    class PointLightComponent;

    class PointLightComponentSerializer
    {
        DEFINE_STATIC_LOG_CATEGORY(PointLightComponentSerializer)

        public:

            static void Serialize(PointLightComponent& InPointLightComponent, YAML::Emitter& OutEmitter);
            static void Deserialize(PointLightComponent& InPointLightComponent, const YAML::Node& InNode);
    };
}
