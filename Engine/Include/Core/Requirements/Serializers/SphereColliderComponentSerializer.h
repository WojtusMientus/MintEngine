#pragma once

#include "Core/Utilities/Core.h"


namespace YAML
{
    class Node;
    class Emitter;
}

namespace Mint::Core
{
	class SphereColliderComponent;

    class SphereColliderComponentSerializer
    {
        DEFINE_STATIC_LOG_CATEGORY(SphereColliderComponentSerializer)

        public:

            static void Serialize(SphereColliderComponent& InSphereCollider, YAML::Emitter& OutEmitter);
            static void Deserialize(SphereColliderComponent& InSphereCollider, const YAML::Node& InNode);
    };
}
