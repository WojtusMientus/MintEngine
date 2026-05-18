#pragma once

#include "Core/Game/Components/Component.h"
#include "Core/Game/Object/GameObject.h"
#include "Core/Utilities/Serialization/Utilities/SerializerUtils.h"
#include "Core/Utilities/Core.h"
#include "yaml-cpp/yaml.h"


namespace Mint::Core
{
    class IComponent;

    struct ComponentSerializationEntry
    {
        Function<void(IComponent&, YAML::Emitter&)> SerializationFunction;
        Function<void(GameObject&, const YAML::Node&)> DeserializationFunction;
    };

    class ComponentsSerializer
    {
        DEFINE_STATIC_LOG_CATEGORY(ComponentsSerializer)

        public:

            static void SerializeComponents(const TArray<TWeakObjectPtr<IComponent>>& InWeakComponents, YAML::Emitter& OutEmitter);
            static void DeserializeComponents(GameObject& InParentObject, const YAML::Node& InNode);

        private:


            static void SerializeComponentInternal(IComponent& InComponent, YAML::Emitter& OutEmitter);
            static void DeserializeComponentInternal(GameObject& InParentObject, const YAML::Node& InNode);

            template<typename ComponentClass, void(*ComponentSerializationFunction)(ComponentClass&, YAML::Emitter&)>
            static void SerializeComponentInternalTemplate(IComponent& InComponent, YAML::Emitter& OutEmitter)
            {
                static_assert(std::is_base_of_v<IComponent, ComponentClass>, "ComponentClass must derive from IComponent!");
                ASSERT_MESSAGE(InComponent.GetType() == ComponentClass::StaticType(),
                    "ComponentSerializationRegistry::SerializeComponentInternal - Invalid ComponentType");

                OutEmitter << YAML::BeginMap;
                OutEmitter << YAML::Key << "Type" << YAML::Value << InComponent.GetComponentTypeName();
                OutEmitter << YAML::Key << "Name" << YAML::Value << InComponent.GetName();

                ComponentSerializationFunction(static_cast<ComponentClass&>(InComponent), OutEmitter);

                OutEmitter << YAML::EndMap;
            }

            template<typename ComponentClass, void(*ComponentDeserializationFunction)(ComponentClass&, const YAML::Node&)>
            static void DeserializeComponentInternalTemplate(GameObject& InParentObject, const YAML::Node& InNode)
            {
                static_assert(std::is_base_of_v<IComponent, ComponentClass>, "ComponentClass must derive from IComponent!");

                TWeakObjectPtr<ComponentClass> CreatedWeakComponent = InParentObject.AddComponent<ComponentClass>();

                if (!CreatedWeakComponent.IsValid() || InNode.IsNull())
                {
                    return;
                }

                const String ComponentName = SerializationUtils::ReadValueOrDefault<String>(InNode, "Name");
                CreatedWeakComponent->SetName(ComponentName);

                ComponentDeserializationFunction(*CreatedWeakComponent.Get(), InNode);
            }


            static TMap<ComponentType, ComponentSerializationEntry> m_ComponentSerializerRegistry;
    };
}
