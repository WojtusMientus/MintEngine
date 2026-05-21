#pragma once

#include "Core/Utilities/Core.h"


namespace YAML
{
    class Node;
    class Emitter;
}

namespace Mint::Core
{
    class SplineMovementComponent;

    class SplineMovementComponentSerializer
    {
        DEFINE_STATIC_LOG_CATEGORY(SplineMovementComponentSerializer)

        public:

            static void Serialize(SplineMovementComponent& InSplineMovementComponent, YAML::Emitter& OutEmitter);
            static void Deserialize(SplineMovementComponent& InSplineMovementComponent, const YAML::Node& InNode);
    };
}
