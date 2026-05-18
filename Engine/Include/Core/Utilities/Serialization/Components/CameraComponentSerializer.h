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
    class CameraComponent;

    class CameraComponentSerializer
    {
        DEFINE_STATIC_LOG_CATEGORY(CameraComponentSerializer)

        public:
            static void Serialize(CameraComponent& InCameraComponent, YAML::Emitter& OutEmitter);
            static void Deserialize(CameraComponent& InCameraComponent, const YAML::Node& InNode);
    };
}
