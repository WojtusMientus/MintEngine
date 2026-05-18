
#include "Core/Utilities/Serialization/SceneSerializer.h"
#include "Core/Game/Object/ObjectUtils.h"
#include "Core/Game/Scene/Scene.h"
#include "Core/Utilities/Serialization/ObjectSerializer.h"
#include "yaml-cpp/yaml.h"
#include <fstream>

#include "Core/Utilities/Serialization/Utilities/SerializerUtils.h"


namespace Mint::Core
{
    void SceneSerializer::Serialize(Scene* InScene, const String& InFilePath)
    {
        if (!IsValidRaw(InScene))
        {
            return;
        }

        YAML::Emitter Emitter;

        Emitter << YAML::BeginMap;

        Emitter << YAML::Key << "Scene" << YAML::Value << InScene->GetName();
        Emitter << YAML::Key << "ID" << YAML::Value << InScene->GetID();
        Emitter << YAML::Key << "GameObjects";
        Emitter << YAML::Value << YAML::BeginSeq;

        const TArray<TWeakObjectPtr<GameObject>> WeakSceneObjects = InScene->GetWeakSceneObjects();

        for (const TWeakObjectPtr<GameObject>& CurrentWeakObject: WeakSceneObjects)
        {
            ObjectSerializer::Serialize(CurrentWeakObject, Emitter);
        }

        Emitter << YAML::EndSeq;
        Emitter << YAML::EndMap;

        std::ofstream Output(InFilePath);
        Output << Emitter.c_str();
    }

    void SceneSerializer::Deserialize(Scene* InEmptyScene, const String& InFilePath)
    {
        if (!IsValidRaw(InEmptyScene))
        {
            return;
        }

        std::ifstream Input(InFilePath);
        std::stringstream StringStream;
        StringStream << Input.rdbuf();

        YAML::Node RootNode = YAML::Load(StringStream);

        if (!RootNode || !RootNode["Scene"])
        {
            return;
        }

        const String DeserializedSceneName = SerializationUtils::ReadValueOrDefault<String>(RootNode, "Scene");
        InEmptyScene->SetName(DeserializedSceneName);

        const uint64 DeserializedSceneID = SerializationUtils::ReadValueOrDefault<uint64>(RootNode, "ID");
        InEmptyScene->SetID(DeserializedSceneID);

        YAML::Node AllSceneGameObjects = RootNode["GameObjects"];

        if (AllSceneGameObjects.IsNull())
        {
            return;
        }

        for (YAML::Node ObjectNode: AllSceneGameObjects)
        {
            ObjectSerializer::Deserialize(InEmptyScene, ObjectNode);
        }
    }
}
