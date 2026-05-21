
#include "Core/Requirements/Serializers/DestroySceneSwitchingComponentSerializer.h"

#include "Core/Requirements/Components/DestroySceneSwitchingComponent.h"
#include "Core/Utilities/ConversionUtils.h"
#include "Core/Utilities/Serialization/Utilities/SerializerUtils.h"
#include "yaml-cpp/yaml.h"


namespace Mint::Core
{
    void DestroySceneSwitchingComponentSerializer::Serialize(
        DestroySceneSwitchingComponent& InDestroySceneSwitchingComponent, YAML::Emitter& OutEmitter)
    {
        OutEmitter << YAML::Key << "Destroy Channel" << YAML::Value <<
            ConversionUtils::CollisionTypeToString(InDestroySceneSwitchingComponent.GetDestroyObjectCollisionChannel());

        OutEmitter << YAML::Key << "Switch Scene Channel" << YAML::Value <<
            ConversionUtils::CollisionTypeToString(InDestroySceneSwitchingComponent.GetSceneSwitchCollisionChannel());
        OutEmitter << YAML::Key << "Scene ID" << YAML::Value << InDestroySceneSwitchingComponent.GetSwitchSceneID();
    }

    void DestroySceneSwitchingComponentSerializer::Deserialize(
        DestroySceneSwitchingComponent& InDestroySceneSwitchingComponent, const YAML::Node& InNode)
    {
        const String DestroyCollisionChannelName = SerializationUtils::ReadValueOrDefault<String>(InNode, "Destroy Channel");
        InDestroySceneSwitchingComponent.SetDestroyObjectCollisionChannel(ConversionUtils::StringToCollisionType(DestroyCollisionChannelName));

        const String SceneSwitchCollisionChannelName = SerializationUtils::ReadValueOrDefault<String>(InNode, "Switch Scene Channel");
        InDestroySceneSwitchingComponent.SetSceneSwitchCollisionChannel(ConversionUtils::StringToCollisionType(SceneSwitchCollisionChannelName));

        const uint32 SwitchSceneID = SerializationUtils::ReadValueOrDefault<uint32>(InNode, "Scene ID");
        InDestroySceneSwitchingComponent.SetSwitchSceneID(SwitchSceneID);
    }
}
