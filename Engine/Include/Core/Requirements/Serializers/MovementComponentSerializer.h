#pragma once

#include "Core/Utilities/Core.h"


namespace YAML
{
    class Node;
    class Emitter;
}

namespace Mint::Core
{
    class MovementComponent;

    class MovementComponentSerializer
    {
        DEFINE_STATIC_LOG_CATEGORY(MovementComponentSerializer)

        public:

            static void Serialize(MovementComponent& InMovementComponent, YAML::Emitter& OutEmitter);
            static void Deserialize(MovementComponent& InMovementComponent, const YAML::Node& InNode);
    };
}
