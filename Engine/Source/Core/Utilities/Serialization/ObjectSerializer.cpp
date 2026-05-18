
#include "Core/Utilities/Serialization/ObjectSerializer.h"
#include "Core/Game/Scene/Scene.h"
#include "../../../../Include/Core/Utilities/Serialization/Utilities/SerializerUtils.h"
#include "Core/Utilities/Serialization/Components/TransformSerializer.h"
#include "Core/Utilities/Serialization/Utilities/ComponentsSerializer.h"
#include "yaml-cpp/yaml.h"


namespace Mint::Core
{
    void ObjectSerializer::Serialize(const TWeakObjectPtr<GameObject>& InWeakGameObject, YAML::Emitter& OutEmitter)
    {
        if (!InWeakGameObject.IsValid())
        {
            return;
        }

        SerializeInternal(*InWeakGameObject.Get(), OutEmitter);
    }

    void ObjectSerializer::Deserialize(Scene* InParentScene, YAML::Node& InObjectNode)
    {
        if (!IsValidRaw(InParentScene) || InObjectNode.IsNull())
        {
            return;
        }

        TWeakObjectPtr<GameObject> DeserializedObject = InParentScene->AddGameObject();

        if (!DeserializedObject.IsValid())
        {
            return;
        }

        GameObject& DeserializedObjectRef = *DeserializedObject.Get();

        uint64 ObjectID = SerializationUtils::ReadValueOrDefault<uint64>(InObjectNode, "Object");
        DeserializedObject->SetID(ObjectID);

        String ObjectName = SerializationUtils::ReadValueOrDefault<String>(InObjectNode, "Name");;
        DeserializedObject->SetName(ObjectName);

        TransformSerializer::DeserializeObject(DeserializedObjectRef, InObjectNode);

        ComponentsSerializer::DeserializeComponents(DeserializedObjectRef, InObjectNode);
    }

    void ObjectSerializer::SerializeInternal(const GameObject& InGameObject, YAML::Emitter& OutEmitter)
    {
        OutEmitter << YAML::BeginMap;
        OutEmitter << YAML::Key << "Object" << YAML::Value << InGameObject.GetID();
        OutEmitter << YAML::Key << "Name" << YAML::Value << InGameObject.GetName();

        TransformSerializer::SerializeObject(InGameObject, OutEmitter);

         const TArray<TWeakObjectPtr<IComponent>> ObjectComponents = InGameObject.GetAllComponents();
        ComponentsSerializer::SerializeComponents(ObjectComponents, OutEmitter);

        OutEmitter << YAML::EndMap;
    }
}
