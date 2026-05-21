
#include "Core/Utilities/Serialization/Utilities/ComponentsSerializer.h"
#include "Core/Utilities/Serialization/Components/DirectionalLightComponentSerializer.h"
#include "Core/Utilities/Serialization/Components/MeshComponentSerializer.h"
#include "Core/Utilities/Serialization/Components/PointLightComponentSerializer.h"
#include "Core/Utilities/Serialization/Components/RotatingComponentSerializer.h"

#include "Core/Game/Components/MeshComponent.h"
#include "Core/Game/Components/CameraComponent.h"
#include "Core/Game/Components/Light/DirectionalLightComponent.h"
#include "Core/Game/Components/Light/PointLightComponent.h"
#include "Core/Game/Components/RotatingComponent.h"
#include "Core/Requirements/Components/DestroySceneSwitchingComponent.h"
#include "Core/Requirements/Components/MovementComponent.h"
#include "Core/Requirements/Components/PlayerBehaviorComponent.h"
#include "Core/Requirements/Components/SplineMovementComponent.h"
#include "Core/Requirements/Components/SplinePointComponent.h"
#include "Core/Requirements/Serializers/DestroySceneSwitchingComponentSerializer.h"
#include "Core/Requirements/Serializers/MovementComponentSerializer.h"
#include "Core/Requirements/Serializers/PlayerBehaviorComponentSerializer.h"
#include "Core/Requirements/Serializers/SphereColliderComponentSerializer.h"
#include "Core/Requirements/Serializers/SplineMovementComponentSerializer.h"
#include "Core/Requirements/Serializers/SplinePointComponentSerializer.h"
#include "Core/Utilities/ConversionUtils.h"
#include "Core/Utilities/Serialization/Components/CameraComponentSerializer.h"

#include "yaml-cpp/yaml.h"


namespace Mint::Core
{
    void ComponentsSerializer::SerializeComponents(const TArray<TWeakObjectPtr<IComponent>>& InWeakComponents, YAML::Emitter& OutEmitter)
    {
        OutEmitter << YAML::Key << "Components";
        OutEmitter << YAML::Value << YAML::BeginSeq;

        for (const TWeakObjectPtr<IComponent> CurrentComponent : InWeakComponents)
        {
            if (!CurrentComponent.IsValid())
            {
                continue;
            }

            IComponent& ComponentRef = *CurrentComponent.Get();
            SerializeComponentInternal(ComponentRef, OutEmitter);
        }

        OutEmitter << YAML::EndSeq;
    }

    void ComponentsSerializer::DeserializeComponents(GameObject& InParentObject, const YAML::Node& InNode)
    {
        YAML::Node AllComponentsNode = InNode["Components"];

        if (AllComponentsNode.IsNull())
        {
            return;
        }

        for (YAML::Node ComponentNode: AllComponentsNode)
        {
            DeserializeComponentInternal(InParentObject, ComponentNode);
        }
    }

    void ComponentsSerializer::SerializeComponentInternal(IComponent& InComponent, YAML::Emitter& OutEmitter)
    {
        ComponentType Type = InComponent.GetType();

        auto MapIterator = m_ComponentSerializerRegistry.find(Type);
        if (MapIterator == m_ComponentSerializerRegistry.end())
        {
            MT_LOG_WARNING_RAW("ComponentSerializerRegistry::GetSerializationFunction - No matching serializer in registry: {}",
                InComponent.GetComponentTypeName());
            return;
        }

        (MapIterator->second.SerializationFunction)(InComponent, OutEmitter);
    }

    void ComponentsSerializer::DeserializeComponentInternal(GameObject& InParentObject, const YAML::Node& InNode)
    {
        const String ComponentTypeName = SerializationUtils::ReadValueOrDefault<String>(InNode, "Type");
        ComponentType ComponentTypeFromString = ConversionUtils::StringToComponentType(ComponentTypeName);

        auto MapIterator = m_ComponentSerializerRegistry.find(ComponentTypeFromString);
        if (MapIterator == m_ComponentSerializerRegistry.end())
        {
            MT_LOG_WARNING_RAW("ComponentSerializerRegistry::GetDeserializationFunction - No matching serializer in registry {}",
                static_cast<uint8>(ComponentTypeFromString));
            return;
        }

        (MapIterator->second.DeserializationFunction)(InParentObject, InNode);
    }

    TMap<ComponentType, ComponentSerializationEntry> ComponentsSerializer::m_ComponentSerializerRegistry =
    {
        {
            ComponentType::MeshComponent,
            {
                &ComponentsSerializer::SerializeComponentInternalTemplate<MeshComponent, &MeshComponentSerializer::Serialize>,
                &ComponentsSerializer::DeserializeComponentInternalTemplate<MeshComponent, &MeshComponentSerializer::Deserialize>,
            }
        },
        {
            ComponentType::CameraComponent,
            {
                &ComponentsSerializer::SerializeComponentInternalTemplate<CameraComponent, &CameraComponentSerializer::Serialize>,
                &ComponentsSerializer::DeserializeComponentInternalTemplate<CameraComponent, &CameraComponentSerializer::Deserialize>,
            }
        },
        {
            ComponentType::DirectionalLightComponent,
            {
                &ComponentsSerializer::SerializeComponentInternalTemplate<DirectionalLightComponent, &DirectionalLightComponentSerializer::Serialize>,
                &ComponentsSerializer::DeserializeComponentInternalTemplate<DirectionalLightComponent, &DirectionalLightComponentSerializer::Deserialize>,
            }
        },
        {
            ComponentType::PointLightComponent,
            {
                &ComponentsSerializer::SerializeComponentInternalTemplate<PointLightComponent, &PointLightComponentSerializer::Serialize>,
                &ComponentsSerializer::DeserializeComponentInternalTemplate<PointLightComponent, &PointLightComponentSerializer::Deserialize>,
            }
        },
        {
            ComponentType::RotatingComponent,
            {
                &ComponentsSerializer::SerializeComponentInternalTemplate<RotatingComponent, &RotatingComponentSerializer::Serialize>,
                &ComponentsSerializer::DeserializeComponentInternalTemplate<RotatingComponent, &RotatingComponentSerializer::Deserialize>,
            }
        },


        {
            ComponentType::SplinePointComponent,
            {
                &ComponentsSerializer::SerializeComponentInternalTemplate<SplinePointComponent, &SplinePointComponentSerializer::Serialize>,
                &ComponentsSerializer::DeserializeComponentInternalTemplate<SplinePointComponent, &SplinePointComponentSerializer::Deserialize>,
            }
        },
        {
            ComponentType::SphereColliderComponent,
            {
                &ComponentsSerializer::SerializeComponentInternalTemplate<SphereColliderComponent, &SphereColliderComponentSerializer::Serialize>,
                &ComponentsSerializer::DeserializeComponentInternalTemplate<SphereColliderComponent, &SphereColliderComponentSerializer::Deserialize>,
            }
        },
        {
            ComponentType::MovementComponent,
            {
                &ComponentsSerializer::SerializeComponentInternalTemplate<MovementComponent, &MovementComponentSerializer::Serialize>,
                &ComponentsSerializer::DeserializeComponentInternalTemplate<MovementComponent, &MovementComponentSerializer::Deserialize>,
            }
        },
        {
            ComponentType::SplineMovementComponent,
            {
                &ComponentsSerializer::SerializeComponentInternalTemplate<SplineMovementComponent, &SplineMovementComponentSerializer::Serialize>,
                &ComponentsSerializer::DeserializeComponentInternalTemplate<SplineMovementComponent, &SplineMovementComponentSerializer::Deserialize>,
            }
        },
        {
            ComponentType::DestroySceneSwitchingComponent,
            {
                &ComponentsSerializer::SerializeComponentInternalTemplate<DestroySceneSwitchingComponent, &DestroySceneSwitchingComponentSerializer::Serialize>,
                &ComponentsSerializer::DeserializeComponentInternalTemplate<DestroySceneSwitchingComponent, &DestroySceneSwitchingComponentSerializer::Deserialize>,
            }
        },
        {
            ComponentType::PlayerBehaviorComponent,
            {
                &ComponentsSerializer::SerializeComponentInternalTemplate<PlayerBehaviorComponent, &PlayerBehaviorComponentSerializer::Serialize>,
                &ComponentsSerializer::DeserializeComponentInternalTemplate<PlayerBehaviorComponent, &PlayerBehaviorComponentSerializer::Deserialize>,
            }
        }
    };

}
