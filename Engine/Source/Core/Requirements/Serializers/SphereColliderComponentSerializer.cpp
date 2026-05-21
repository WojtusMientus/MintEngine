
#include "Core/Requirements/Serializers/SphereColliderComponentSerializer.h"
#include "Core/Requirements/Components/SphereColliderComponent.h"
#include "Core/Utilities/ConversionUtils.h"
#include "Core/Utilities/Serialization/Components/TransformSerializer.h"
#include "Core/Utilities/Serialization/Utilities/SerializerUtils.h"
#include "yaml-cpp/yaml.h"


namespace Mint::Core
{
    void SphereColliderComponentSerializer::Serialize(SphereColliderComponent& InSphereCollider, YAML::Emitter& OutEmitter)
    {
        TransformSerializer::SerializeComponent(static_cast<SceneComponent&>(InSphereCollider), OutEmitter);

        OutEmitter << YAML::Key << "Radius" << YAML::Value << InSphereCollider.GetRadius();
        OutEmitter << YAML::Key << "Channel" << YAML::Value << ConversionUtils::CollisionTypeToString(InSphereCollider.GetCollisionChannel());
    }

    void SphereColliderComponentSerializer::Deserialize(SphereColliderComponent& InSphereCollider, const YAML::Node& InNode)
    {
        TransformSerializer::DeserializeComponent(static_cast<SceneComponent&>(InSphereCollider), InNode);

        const float32 Radius = SerializationUtils::ReadValueOrDefault<float32>(InNode, "Radius");
        InSphereCollider.SetRadius(Radius);

        const String CollisionChannelName = SerializationUtils::ReadValueOrDefault<String>(InNode, "Channel");
        InSphereCollider.SetCollisionChannel(ConversionUtils::StringToCollisionType(CollisionChannelName));
    }
}
