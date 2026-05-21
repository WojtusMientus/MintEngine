#pragma once

#include "Core/Utilities/Core.h"


namespace YAML
{
    class Node;
    class Emitter;
}

namespace Mint::Core
{
    class SplinePointComponent;

    class SplinePointComponentSerializer
    {
        DEFINE_STATIC_LOG_CATEGORY(SplinePointComponentSerializer)

        public:

            static void Serialize(SplinePointComponent& InSplinePoint, YAML::Emitter& OutEmitter);
            static void Deserialize(SplinePointComponent& InSplinePoint, const YAML::Node& InNode);
    };
}
