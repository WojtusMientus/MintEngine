#pragma once

#include "Core/Utilities/Core.h"


namespace YAML
{
    class Node;
    class Emitter;
}

namespace Mint::Core
{
    class SceneComponent;
    class GameObject;

    class TransformSerializer
    {
        DEFINE_STATIC_LOG_CATEGORY(TransformSerializer)

        public:

            static void SerializeObject(const GameObject& InGameObject, YAML::Emitter& OutEmitter);
            static void SerializeComponent(SceneComponent& InSceneComponent, YAML::Emitter& OutEmitter);

            static void DeserializeObject(GameObject& InObject, const YAML::Node& InObjectNode);
            static void DeserializeComponent(SceneComponent& InComponent, const YAML::Node& InComponentNode);

        private:

            static void SerializeTransformInternal(const Transform& InTransform, YAML::Emitter& OutEmitter);

    };
}
