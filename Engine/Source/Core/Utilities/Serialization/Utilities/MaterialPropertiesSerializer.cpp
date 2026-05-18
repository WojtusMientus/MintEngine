
#include "Core/Utilities/Serialization/Utilities/MaterialPropertiesSerializer.h"
#include "Core/Game/Components/MeshComponent.h"
#include "Core/Renderer/Material/Material.h"
#include "Core/Game/Object/ObjectUtils.h"
#include "Core/Utilities/ConversionUtils.h"


namespace Mint::Core
{
    void MaterialPropertiesSerializer::SerializeProperties(const TArray<IMaterialProperty*>& InMaterialPropertiesRaw,
        YAML::Emitter& OutEmitter)
    {
        OutEmitter << YAML::Key << "MaterialProperties";
        OutEmitter << YAML::Value << YAML::BeginSeq;

        for (IMaterialProperty* RawMaterialProperty : InMaterialPropertiesRaw)
        {
            if (!IsValidRaw(RawMaterialProperty))
            {
                continue;
            }

            SerializePropertyInternal(*RawMaterialProperty, OutEmitter);
        }

        OutEmitter << YAML::EndSeq;
    }

    void MaterialPropertiesSerializer::DeserializeProperties(MeshComponent& InMeshComponent, const YAML::Node& InNode)
    {
        YAML::Node MaterialPropertiesNode = InNode["MaterialProperties"];
        Material* MeshMaterial = InMeshComponent.GetMaterial();

        if (!IsValidRaw(MeshMaterial) || MaterialPropertiesNode.IsNull())
        {
            return;
        }

        for (YAML::Node MaterialPropertyNode: MaterialPropertiesNode)
        {
            DeserializePropertyInternal(*MeshMaterial, MaterialPropertyNode);
        }
    }

    void MaterialPropertiesSerializer::SerializePropertyInternal(IMaterialProperty& InMaterialProperty,
        YAML::Emitter& OutEmitter)
    {
        MaterialPropertyType Type = InMaterialProperty.GetPropertyType();

        auto MapIterator = m_MaterialPropertyRegistry.find(Type);
        if (MapIterator == m_MaterialPropertyRegistry.end())
        {
            MT_LOG_WARNING_RAW("MaterialPropertySerializer::SerializePropertyInternal - No matching property serializer in registry");
            return;
        }
        (MapIterator->second.SerializationFunction)(InMaterialProperty, OutEmitter);
    }

    void MaterialPropertiesSerializer::DeserializePropertyInternal(Material& InMaterial, const YAML::Node& InNode)
    {
        const String PropertyTypeName = SerializationUtils::ReadValueOrDefault<String>(InNode, "Type");
        MaterialPropertyType PropertyTypeFromString = ConversionUtils::StringToMaterialPropertyType(PropertyTypeName);

        auto MapIterator = m_MaterialPropertyRegistry.find(PropertyTypeFromString);
        if (MapIterator == m_MaterialPropertyRegistry.end())
        {
            MT_LOG_WARNING_RAW("MaterialPropertySerializer::DeserializePropertyInternal - No matching property serializer in registry");
            return;
        }

        (MapIterator->second.DeserializationFunction)(InMaterial, InNode);
    }

    TMap<MaterialPropertyType, MaterialSerializationEntry> MaterialPropertiesSerializer::m_MaterialPropertyRegistry =
        {
            {
                MaterialPropertyType::Bool,
                {
                    &MaterialPropertiesSerializer::SerializeMaterialPropertyInternalTemplate<BoolShaderProperty>,
                    &MaterialPropertiesSerializer::DeserializeMaterialPropertyInternalTemplate<BoolShaderProperty, bool>,
                }
            },
        {
                MaterialPropertyType::Int,
                {
                    &MaterialPropertiesSerializer::SerializeMaterialPropertyInternalTemplate<IntShaderProperty>,
                    &MaterialPropertiesSerializer::DeserializeMaterialPropertyInternalTemplate<IntShaderProperty, int32>,
                }
        },
        {
            MaterialPropertyType::Float,
            {
                &MaterialPropertiesSerializer::SerializeMaterialPropertyInternalTemplate<FloatShaderProperty>,
                &MaterialPropertiesSerializer::DeserializeMaterialPropertyInternalTemplate<FloatShaderProperty, float32>,
            }
        },
        {
            MaterialPropertyType::Vec2,
            {
                &MaterialPropertiesSerializer::SerializeMaterialPropertyInternalTemplate<Vector2ShaderProperty>,
                &MaterialPropertiesSerializer::DeserializeMaterialPropertyInternalTemplate<Vector2ShaderProperty, Vector2>,
            }
        },
        {
            MaterialPropertyType::Vec3,
            {
                &MaterialPropertiesSerializer::SerializeMaterialPropertyInternalTemplate<Vector3ShaderProperty>,
                &MaterialPropertiesSerializer::DeserializeMaterialPropertyInternalTemplate<Vector3ShaderProperty, Vector3>,
            }
        },
        {
            MaterialPropertyType::Vec4,
            {
                &MaterialPropertiesSerializer::SerializeMaterialPropertyInternalTemplate<Vector4ShaderProperty>,
                &MaterialPropertiesSerializer::DeserializeMaterialPropertyInternalTemplate<Vector4ShaderProperty, Vector4>,
            }
        },
        // {
        //     MaterialPropertyType::Mat3,
        //     {
        //         &MaterialPropertiesSerializer::SerializeMaterialPropertyInternalTemplate<Matrix3ShaderProperty>,
        //         &MaterialPropertiesSerializer::DeserializeMaterialPropertyInternalTemplate<Matrix3ShaderProperty, Matrix3>,
        //     }
        // },
        // {
        //     MaterialPropertyType::Mat4,
        //     {
        //         &MaterialPropertiesSerializer::SerializeMaterialPropertyInternalTemplate<Matrix4ShaderProperty>,
        //         &MaterialPropertiesSerializer::DeserializeMaterialPropertyInternalTemplate<Matrix4ShaderProperty, Matrix4>,
        //     }
        // },
        {
            MaterialPropertyType::Texture,
            {
                &MaterialPropertiesSerializer::SerializeMaterialPropertyInternalTemplate<TextureShaderProperty>,
                &MaterialPropertiesSerializer::DeserializeMaterialPropertyInternalTemplate<TextureShaderProperty, uint32>,
            }
        }
    };
};

