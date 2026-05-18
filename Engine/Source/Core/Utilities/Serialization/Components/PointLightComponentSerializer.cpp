
#include "Core/Utilities/Serialization/Components/PointLightComponentSerializer.h"
#include "Core/Game//Components/Light/PointLightComponent.h"
#include "Core/Utilities/Serialization/Components/TransformSerializer.h"
#include "Core/Utilities/Serialization/Utilities/SerializationConversionUtils.h"
#include "Core/Utilities/Serialization/Utilities/SerializerUtils.h"
#include "yaml-cpp/yaml.h"


namespace Mint::Core
{
    void PointLightComponentSerializer::Serialize(PointLightComponent& InPointLight, YAML::Emitter& OutEmitter)
    {
        TransformSerializer::SerializeComponent(static_cast<SceneComponent&>(InPointLight), OutEmitter);

        OutEmitter << YAML::Key << "BaseColor" << YAML::Value << InPointLight.GetBaseColor();
        OutEmitter << YAML::Key << "Radius" << YAML::Value << InPointLight.GetRadius();
        OutEmitter << YAML::Key << "IsLightEnabled" << YAML::Value << InPointLight.IsLightEnabled();
    }

    void PointLightComponentSerializer::Deserialize(PointLightComponent& InPointLightComponent, const YAML::Node& InNode)
    {
        TransformSerializer::DeserializeComponent(static_cast<SceneComponent&>(InPointLightComponent), InNode);

        const Vector3 BaseColor = SerializationUtils::ReadValueOrDefault<Vector3>(InNode, "BaseColor");
        InPointLightComponent.SetBaseColor(BaseColor);

        const float32 Radius = SerializationUtils::ReadValueOrDefault<float32>(InNode, "Radius");
        InPointLightComponent.SetRadius(Radius);

        const bool IsLightEnabled = SerializationUtils::ReadValueOrDefault<bool>(InNode, "IsLightEnabled");
        InPointLightComponent.SetLightEnabled(IsLightEnabled);
    }
}
