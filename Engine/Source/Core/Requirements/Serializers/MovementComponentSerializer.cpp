
#include "Core/Requirements/Serializers/MovementComponentSerializer.h"
#include "Core/Requirements/Components/MovementComponent.h"
#include "Core/Utilities/Serialization/Utilities/SerializationConversionUtils.h"
#include "Core/Utilities/Serialization/Utilities/SerializerUtils.h"
#include "yaml-cpp/yaml.h"

namespace Mint::Core
{
    void MovementComponentSerializer::Serialize(MovementComponent& InMovementComponent, YAML::Emitter& OutEmitter)
    {
        OutEmitter << YAML::Key << "Direction" << YAML::Value << InMovementComponent.GetMovementDirection();
        OutEmitter << YAML::Key << "Speed" << YAML::Value << InMovementComponent.GetMovementSpeed();
    }

    void MovementComponentSerializer::Deserialize(MovementComponent& InMovementComponent, const YAML::Node& InNode)
    {
        const Vector3 MovementDirection = SerializationUtils::ReadValueOrDefault<Vector3>(InNode, "Direction");
        InMovementComponent.SetMovementDirection(MovementDirection);

        const float32 MovementSpeed = SerializationUtils::ReadValueOrDefault<float32>(InNode, "Speed");
        InMovementComponent.SetMovementSpeed(MovementSpeed);
    }
}
