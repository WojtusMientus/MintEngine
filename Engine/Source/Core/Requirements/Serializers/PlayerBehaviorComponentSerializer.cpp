
#include "Core/Requirements/Serializers/PlayerBehaviorComponentSerializer.h"
#include "Core/Utilities/Serialization/Utilities/SerializerUtils.h"
#include "yaml-cpp/yaml.h"


namespace Mint::Core
{
    void PlayerBehaviorComponentSerializer::Serialize(PlayerBehaviorComponent& InPlayerBehavior,
        YAML::Emitter& OutEmitter)
    {
        OutEmitter << YAML::Key << "Projectile Speed" << YAML::Value << InPlayerBehavior.GetProjectileSpeed();
    }

    void PlayerBehaviorComponentSerializer::Deserialize(PlayerBehaviorComponent& InPlayerBehavior,
        const YAML::Node& InNode)
    {
        const float32 ProjectileSpeed = SerializationUtils::ReadValueOrDefault<float32>(InNode, "Projectile Speed");
        InPlayerBehavior.SetProjectileSpeed(ProjectileSpeed);
    }
}
