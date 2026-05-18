#pragma once

#include "Core/Game/Object/GameObject.h"
#include "Core/Utilities/Core.h"


namespace YAML
{
    class Node;
    class Emitter;
}

namespace Mint::Core
{
    class ObjectSerializer
    {
        DEFINE_STATIC_LOG_CATEGORY(ObjectSerializer)

        public:

            static void Serialize(const TWeakObjectPtr<GameObject>& InWeakGameObject, YAML::Emitter& OutEmitter);
            static void Deserialize(Scene* InParentScene, YAML::Node& InObjectNode);

        private:

            static void SerializeInternal(const GameObject& InGameObject, YAML::Emitter& OutEmitter);
    };
}
