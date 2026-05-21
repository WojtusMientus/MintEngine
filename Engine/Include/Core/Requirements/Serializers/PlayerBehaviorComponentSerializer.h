#pragma once

#include "Core/Requirements/Components/PlayerBehaviorComponent.h"
#include "Core/Utilities/Core.h"


namespace YAML
{
    class Node;
    class Emitter;
}

namespace Mint::Core
{
    class PlayerBehaviorComponentSerializer
    {
        DEFINE_STATIC_LOG_CATEGORY(PlayerBehaviorComponentSerializer)

        public:

            static void Serialize(PlayerBehaviorComponent& InPlayerBehavior, YAML::Emitter& OutEmitter);
            static void Deserialize(PlayerBehaviorComponent& InPlayerBehavior, const YAML::Node& InNode);
    };
}
