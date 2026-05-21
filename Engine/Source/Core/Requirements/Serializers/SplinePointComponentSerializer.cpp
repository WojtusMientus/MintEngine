
#include "Core/Requirements/Serializers/SplinePointComponentSerializer.h"

#include "Core/Requirements/Components/SplinePointComponent.h"
#include "Core/Utilities/Serialization/Components/TransformSerializer.h"
#include "Core/Utilities/Serialization/Utilities/SerializerUtils.h"
#include "Core/Utilities/Serialization/Utilities/SerializationConversionUtils.h"
#include "yaml-cpp/yaml.h"


namespace Mint::Core
{
    void SplinePointComponentSerializer::Serialize(SplinePointComponent& InSplinePoint, YAML::Emitter& OutEmitter)
    {
        TransformSerializer::SerializeComponent(static_cast<SceneComponent&>(InSplinePoint), OutEmitter);

        OutEmitter << YAML::Key << "Priority" << YAML::Value << InSplinePoint.GetPriority();
        OutEmitter << YAML::Key << "Previous Tangent" << YAML::Value << InSplinePoint.GetTangentToPreviousPoint();
        OutEmitter << YAML::Key << "Next Tangent" << YAML::Value << InSplinePoint.GetTangentToNextPoint();
    }

    void SplinePointComponentSerializer::Deserialize(SplinePointComponent& InSplinePoint, const YAML::Node& InNode)
    {
        TransformSerializer::DeserializeComponent(static_cast<SceneComponent&>(InSplinePoint), InNode);

        const uint32 Priority = SerializationUtils::ReadValueOrDefault<uint32>(InNode, "Priority");
        InSplinePoint.SetPriority(Priority);

        const Vector3 PreviousTangent = SerializationUtils::ReadValueOrDefault<Vector3>(InNode, "Previous Tangent");
        InSplinePoint.SetTangentToPreviousPoint(PreviousTangent);

        const Vector3 NextTangent = SerializationUtils::ReadValueOrDefault<Vector3>(InNode, "Next Tangent");
        InSplinePoint.SetTangentToNextPoint(NextTangent);
    }
}
