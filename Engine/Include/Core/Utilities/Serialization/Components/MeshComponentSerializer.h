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
    class MeshComponent;

    class MeshComponentSerializer
    {
        DEFINE_STATIC_LOG_CATEGORY(MeshComponentSerializer)

        public:
            static void Serialize(MeshComponent& InMeshComponent, YAML::Emitter& OutEmitter);
            static void Deserialize(MeshComponent& InMeshComponent, const YAML::Node& InNode);
    };
}
