
#include "Core/Utilities/Serialization/Components/RotatingComponentSerializer.h"
#include "Core/Game/Components/RotatingComponent.h"
#include "Core/Utilities/Serialization/Utilities/SerializationConversionUtils.h"
#include "Core/Utilities/Serialization/Utilities/SerializerUtils.h"
#include "yaml-cpp/yaml.h"


namespace Mint::Core
{
    void RotatingComponentSerializer::Serialize(RotatingComponent& InRotatingComponent, YAML::Emitter& OutEmitter)
    {
        OutEmitter << YAML::Key << "RotationAxis" << YAML::Value << InRotatingComponent.GetRotationAxis();
        OutEmitter << YAML::Key << "Speed" << YAML::Value << InRotatingComponent.GetRotationSpeed();
    }

    void RotatingComponentSerializer::Deserialize(RotatingComponent& InRotatingComponent, const YAML::Node& InNode)
    {
        const Vector3 RotationAxis = SerializationUtils::ReadValueOrDefault<Vector3>(InNode, "RotationAxis");
        InRotatingComponent.SetRotationAxis(RotationAxis);

        const float32 RotationSpeed = SerializationUtils::ReadValueOrDefault<float32>(InNode, "Speed");
        InRotatingComponent.SetRotationSpeed(RotationSpeed);
    }
}
