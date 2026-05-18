
#include "Core/Utilities/Serialization/Components/MeshComponentSerializer.h"
#include "Core/Utilities/Serialization/Components/TransformSerializer.h"
#include "Core/Game/Components/MeshComponent.h"
#include "Core/Game/Object/GameObject.h"
#include "Core/Utilities/Serialization/Utilities/MaterialPropertiesSerializer.h"
#include "Core/Utilities/Serialization/Utilities/SerializerUtils.h"
#include "yaml-cpp/yaml.h"


namespace Mint::Core
{
    void MeshComponentSerializer::Serialize(MeshComponent& InMeshComponent, YAML::Emitter& OutEmitter)
    {
        TransformSerializer::SerializeComponent(static_cast<SceneComponent&>(InMeshComponent), OutEmitter);

        OutEmitter << YAML::Key << "Model ID" << YAML::Value << InMeshComponent.GetModelHandle().GetID();
        OutEmitter << YAML::Key << "CanCastShadows" << YAML::Value << InMeshComponent.CanCastShadows();

        Material* MeshMaterial = InMeshComponent.GetMaterial();

        if (!IsValidRaw(MeshMaterial))
        {
            return;
        }

        OutEmitter << YAML::Key << "Shader ID" << YAML::Value << MeshMaterial->GetShaderHandle().GetID();

        TArray<IMaterialProperty*> RawMaterialProperties = MeshMaterial->GetPropertiesRaw();
        MaterialPropertiesSerializer::SerializeProperties(RawMaterialProperties, OutEmitter);
    }

    void MeshComponentSerializer::Deserialize(MeshComponent& InMeshComponent, const YAML::Node& InNode)
    {
        TransformSerializer::DeserializeComponent(static_cast<SceneComponent&>(InMeshComponent), InNode);

        const uint32 ModelHandleID = SerializationUtils::ReadValueOrDefault<uint32>(InNode, "Model ID");
        InMeshComponent.SetModelHandle(ModelHandle::CreateHandleFromID(ModelHandleID));

        const bool CanCastShadows = SerializationUtils::ReadValueOrDefault<bool>(InNode, "CanCastShadows");
        InMeshComponent.SetCastShadowsEnabled(CanCastShadows);

        const uint32 ShaderHandleID = SerializationUtils::ReadValueOrDefault<uint32>(InNode, "Shader ID");
        InMeshComponent.SetShaderHandle(ShaderHandle::CreateHandleFromID(ShaderHandleID));

        MaterialPropertiesSerializer::DeserializeProperties(InMeshComponent, InNode);
    }
}
