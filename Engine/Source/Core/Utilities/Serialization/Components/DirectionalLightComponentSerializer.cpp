
#include "Core/Utilities/Serialization/Components/DirectionalLightComponentSerializer.h"
#include "Core/Game//Components/Light/DirectionalLightComponent.h"
#include "Core/Utilities/Serialization/Components/TransformSerializer.h"
#include "Core/Utilities/Serialization/Utilities/SerializationConversionUtils.h"
#include "Core/Utilities/Serialization/Utilities/SerializerUtils.h"
#include "yaml-cpp/yaml.h"


namespace Mint::Core
{
    void DirectionalLightComponentSerializer::Serialize(DirectionalLightComponent& InDirectionalLightComponent,
        YAML::Emitter& OutEmitter)
    {
        TransformSerializer::SerializeComponent(static_cast<SceneComponent&>(InDirectionalLightComponent), OutEmitter);

        OutEmitter << YAML::Key << "AmbientColor" << YAML::Value << InDirectionalLightComponent.GetAmbientColor();
        OutEmitter << YAML::Key << "BaseColor" << YAML::Value << InDirectionalLightComponent.GetBaseColor();
        OutEmitter << YAML::Key << "CanCastShadows" << YAML::Value << InDirectionalLightComponent.CanCastShadows();
        OutEmitter << YAML::Key << "IsLightEnabled" << YAML::Value << InDirectionalLightComponent.IsLightEnabled();
    }

    void DirectionalLightComponentSerializer::Deserialize(DirectionalLightComponent& InDirectionalLightComponent,
        const YAML::Node& InNode)
    {
        TransformSerializer::DeserializeComponent(static_cast<SceneComponent&>(InDirectionalLightComponent), InNode);

        const Vector3 AmbientColor = SerializationUtils::ReadValueOrDefault<Vector3>(InNode, "AmbientColor");
        InDirectionalLightComponent.SetAmbientColor(AmbientColor);

        const Vector3 BaseColor = SerializationUtils::ReadValueOrDefault<Vector3>(InNode, "BaseColor");
        InDirectionalLightComponent.SetBaseColor(BaseColor);

        const bool CanCastShadows = SerializationUtils::ReadValueOrDefault<bool>(InNode, "CanCastShadows");
        InDirectionalLightComponent.SetCastShadowsEnabled(CanCastShadows);

        const bool IsLightEnabled = SerializationUtils::ReadValueOrDefault<bool>(InNode, "IsLightEnabled");
        InDirectionalLightComponent.SetLightEnabled(IsLightEnabled);
    }
}
