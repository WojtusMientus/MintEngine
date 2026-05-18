#pragma once

#include "Core/Game/Components/Component.h"
#include "Core/Utilities/Core.h"
#include "yaml-cpp/node/node.h"


namespace YAML
{
    class Emitter;
}


namespace Mint::Core
{
    class IMaterialProperty;
    class IComponent;


    struct SerializationUtils
    {
        DEFINE_STATIC_LOG_CATEGORY(SerializationUtils)

        public:

            // static void SerializeMaterialProperty(IMaterialProperty& InProperty, YAML::Emitter& OutEmitter);

            static void DeserializeComponent(GameObject& InParentObject, const YAML::Node& InParentNode);

            template<typename T>
            static T ReadValueOrDefault(const YAML::Node& InNode, const char* InKey)
            {
                const YAML::Node& Node = InNode[InKey];

                if (!Node || Node.IsNull())
                {
                    return T();
                }

                return Node.as<T>();
            }
    };
}
