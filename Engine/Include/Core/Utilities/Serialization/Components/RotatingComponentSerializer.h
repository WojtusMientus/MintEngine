#pragma once

#include "Core/Utilities/Core.h"


namespace YAML
{
    class Emitter;
    class Node;
}

namespace Mint::Core
{
    class RotatingComponent;
    class GameObject;

    class RotatingComponentSerializer
    {
        DEFINE_STATIC_LOG_CATEGORY(RotatingComponentSerializer);

        public:

            static void Serialize(RotatingComponent& InRotatingComponent, YAML::Emitter& OutEmitter);
            static void Deserialize(RotatingComponent& InRotatingComponent, const YAML::Node& InNode);
    };
}
