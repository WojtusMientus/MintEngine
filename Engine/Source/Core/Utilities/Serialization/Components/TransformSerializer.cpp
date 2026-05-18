
#include "Core/Utilities/Serialization/Components/TransformSerializer.h"
#include "Core/Game/Components/SceneComponent.h"
#include "Core/Game/Object/GameObject.h"
#include "Core/Utilities/Serialization/Utilities/SerializationConversionUtils.h"
#include "Core/Utilities/Serialization/Utilities/SerializerUtils.h"
#include "yaml-cpp/yaml.h"


namespace Mint::Core
{
    void TransformSerializer::SerializeObject(const GameObject& InGameObject, YAML::Emitter& OutEmitter)
    {
        SerializeTransformInternal(InGameObject.GetTransform(), OutEmitter);
    }

    void TransformSerializer::SerializeComponent(SceneComponent& InSceneComponent, YAML::Emitter& OutEmitter)
    {
        SerializeTransformInternal(InSceneComponent.GetLocalTransform(), OutEmitter);
    }

    void TransformSerializer::DeserializeObject(GameObject& InObject, const YAML::Node& InObjectNode)
    {
        if (InObjectNode.IsNull())
        {
            return;
        }

        YAML::Node TransformNode = InObjectNode["Transform"];

        if (TransformNode.IsNull())
        {
            return;
        }

        Vector3 DeserializedLocation = SerializationUtils::ReadValueOrDefault<Vector3>(TransformNode, "Translation");
        Quat DeserializedRotation = SerializationUtils::ReadValueOrDefault<Quat>(TransformNode, "Rotation");
        Vector3 DeserializedLScale = SerializationUtils::ReadValueOrDefault<Vector3>(TransformNode, "Scale");

        InObject.SetWorldLocation(DeserializedLocation);
        InObject.SetWorldRotation(DeserializedRotation);
        InObject.SetWorldScale(DeserializedLScale);
    }

    void TransformSerializer::DeserializeComponent(SceneComponent& InComponent, const YAML::Node& InComponentNode)
    {
        if (InComponentNode.IsNull())
        {
            return;
        }

        YAML::Node TransformNode = InComponentNode["Transform"];

        if (TransformNode.IsNull())
        {
            return;
        }

        Vector3 DeserializedLocation = SerializationUtils::ReadValueOrDefault<Vector3>(TransformNode, "Translation");
        Quat DeserializedRotation = SerializationUtils::ReadValueOrDefault<Quat>(TransformNode, "Rotation");
        Vector3 DeserializedLScale = SerializationUtils::ReadValueOrDefault<Vector3>(TransformNode, "Scale");

        InComponent.SetLocalLocation(DeserializedLocation);
        InComponent.SetLocalRotationQuat(DeserializedRotation);
        InComponent.SetLocalScale(DeserializedLScale);
    }


    void TransformSerializer::SerializeTransformInternal(const Transform& InTransform, YAML::Emitter& OutEmitter)
    {
        OutEmitter << YAML::Key << "Transform" << YAML::Value;

        OutEmitter << YAML::BeginMap;

        OutEmitter << YAML::Key << "Translation" << YAML::Value << InTransform.GetLocation();
        OutEmitter << YAML::Key << "Rotation" << YAML::Value << InTransform.GetRotationQuat();
        OutEmitter << YAML::Key << "Scale" << YAML::Value << InTransform.GetScale();

        OutEmitter << YAML::EndMap;
    }
}
