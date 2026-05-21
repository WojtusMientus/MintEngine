
#include "Core/Requirements/Serializers/SplineMovementComponentSerializer.h"
#include "Core/Requirements/Components/SplineMovementComponent.h"
#include "Core/Utilities/Serialization/Utilities/SerializerUtils.h"
#include "yaml-cpp/yaml.h"


namespace Mint::Core
{
    void SplineMovementComponentSerializer::Serialize(SplineMovementComponent& InSplineMovementComponent,
        YAML::Emitter& OutEmitter)
    {
        OutEmitter << YAML::Key << "Speed" << YAML::Value << InSplineMovementComponent.GetMovementSpeed();
    }

    void SplineMovementComponentSerializer::Deserialize(SplineMovementComponent& InSplineMovementComponent,
        const YAML::Node& InNode)
    {
        const float32 MovementSpeed = SerializationUtils::ReadValueOrDefault<float32>(InNode, "Speed");
        InSplineMovementComponent.SetMovementSpeed(MovementSpeed);
    }
}
