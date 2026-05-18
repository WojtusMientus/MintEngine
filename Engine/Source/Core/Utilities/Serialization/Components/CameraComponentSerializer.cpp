
#include "Core/Utilities/Serialization/Components/CameraComponentSerializer.h"
#include "Core/Camera/CameraUtils.h"
#include "Core/Game//Components/CameraComponent.h"
#include "Core/Utilities/Serialization/Components/TransformSerializer.h"
#include "Core/Utilities/Serialization/Utilities/SerializationConversionUtils.h"
#include "Core/Utilities/Serialization/Utilities/SerializerUtils.h"
#include "yaml-cpp/yaml.h"


namespace Mint::Core
{
    void CameraComponentSerializer::Serialize(CameraComponent& InCameraComponent, YAML::Emitter& OutEmitter)
    {
        TransformSerializer::SerializeComponent(static_cast<SceneComponent&>(InCameraComponent), OutEmitter);

        CameraProperties CameraProperties = InCameraComponent.GetCameraProperties();

        OutEmitter << YAML::Key << "CameraProperties";
        OutEmitter << YAML::Value << YAML::BeginMap;

        OutEmitter << YAML::Key << "Type" << YAML::Value << CameraUtils::TypeToString(CameraProperties.CameraType);

        OutEmitter << YAML::Key << "FOV" << YAML::Value << CameraProperties.PerspectiveProperties.FOV;
        OutEmitter << YAML::Key << "AspectRatio" << YAML::Value << CameraProperties.PerspectiveProperties.AspectRatio;

        OutEmitter << YAML::Key << "Size" << YAML::Value << CameraProperties.OrthographicProperties.Size;

        OutEmitter << YAML::Key << "NearPlane" << YAML::Value << CameraProperties.Near;
        OutEmitter << YAML::Key << "FarPlane" << YAML::Value << CameraProperties.Far;

        OutEmitter << YAML::EndMap;

        OutEmitter << YAML::Key << "Priority" << YAML::Value << InCameraComponent.GetPriority();
        OutEmitter << YAML::Key << "IsEnabled" << YAML::Value << InCameraComponent.IsCameraEnabledRaw();
    }

    void CameraComponentSerializer::Deserialize(CameraComponent& InCameraComponent, const YAML::Node& InNode)
    {
        TransformSerializer::DeserializeComponent(static_cast<SceneComponent&>(InCameraComponent), InNode);

        const uint32 Priority = SerializationUtils::ReadValueOrDefault<uint32>(InNode, "Priority");
        InCameraComponent.SetPriority(Priority);

        const bool IsCameraEnabled = SerializationUtils::ReadValueOrDefault<bool>(InNode, "IsEnabled");
        InCameraComponent.SetCameraEnabled(IsCameraEnabled);

        const YAML::Node& CameraPropertiesNode = InNode["CameraProperties"];

        if (CameraPropertiesNode.IsNull())
        {
            return;
        }

        const String CameraTypeName = SerializationUtils::ReadValueOrDefault<String>(CameraPropertiesNode, "Type");
        const CameraType CameraTypeFromString = CameraUtils::CameraTypeFromString(CameraTypeName);

        InCameraComponent.SetCameraType(CameraTypeFromString);

        const float32 FOV = SerializationUtils::ReadValueOrDefault<float32>(CameraPropertiesNode, "FOV");
        InCameraComponent.SetPerspectiveCameraFOV(FOV);

        const Vector2 AspectRatio = SerializationUtils::ReadValueOrDefault<Vector2>(CameraPropertiesNode, "AspectRatio");
        InCameraComponent.SetPerspectiveCameraAspectRatio(AspectRatio);

        const Vector2 Size = SerializationUtils::ReadValueOrDefault<Vector2>(CameraPropertiesNode, "Size");
        InCameraComponent.SetOrthoSize(Size);

        const float32 NearPlane = SerializationUtils::ReadValueOrDefault<float32>(CameraPropertiesNode, "NearPlane");
        InCameraComponent.SetCameraNearPlane(NearPlane);

        const float32 FarPlane = SerializationUtils::ReadValueOrDefault<float32>(CameraPropertiesNode, "FarPlane");
        InCameraComponent.SetCameraFarPlane(FarPlane);
    }
}
