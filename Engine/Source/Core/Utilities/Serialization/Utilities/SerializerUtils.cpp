
#include "Core/Utilities/Serialization/Utilities/SerializerUtils.h"
#include "Core/Utilities/Serialization/Utilities/ComponentsSerializer.h"
#include "Core/Utilities/Serialization/Utilities/SerializationConversionUtils.h"
#include "yaml-cpp/yaml.h"


namespace Mint::Core
{
    // void SerializationUtils::SerializeMaterialProperty(IMaterialProperty& InProperty, YAML::Emitter& OutEmitter)
    // {
    //     OutEmitter << YAML::BeginMap;
    //     OutEmitter << YAML::Key << "Name" << YAML::Value << InProperty.GetName();
    //     OutEmitter << YAML::Key << "Value";
    //
    //     switch (InProperty.GetType())
    //     {
    //         case (MaterialPropertyType::Bool):
    //         {
    //             BoolShaderProperty* BoolProperty = dynamic_cast<BoolShaderProperty*>(&InProperty);
    //
    //             if (IsValidRaw(BoolProperty))
    //             {
    //                 OutEmitter << YAML::Value << BoolProperty->GetPropertyValue();
    //             }
    //             break;
    //         }
    //         case (MaterialPropertyType::Int):
    //         {
    //             IntShaderProperty* IntProperty = dynamic_cast<IntShaderProperty*>(&InProperty);
    //
    //             if (IsValidRaw(IntProperty))
    //             {
    //                 OutEmitter << YAML::Value << IntProperty->GetPropertyValue();
    //             }
    //             break;
    //         }
    //         case (MaterialPropertyType::Float):
    //         {
    //             FloatShaderProperty* FloatProperty = dynamic_cast<FloatShaderProperty*>(&InProperty);
    //
    //             if (IsValidRaw(FloatProperty))
    //             {
    //                 OutEmitter << YAML::Value << FloatProperty->GetPropertyValue();
    //             }
    //             break;
    //         }
    //         case (MaterialPropertyType::Vec2):
    //         {
    //             Vector2ShaderProperty* Vector2Property = dynamic_cast<Vector2ShaderProperty*>(&InProperty);
    //
    //             if (IsValidRaw(Vector2Property))
    //             {
    //                 OutEmitter << YAML::Value << Vector2Property->GetPropertyValue();
    //             }
    //             break;
    //         }
    //         case (MaterialPropertyType::Vec3):
    //         {
    //             Vector3ShaderProperty* Vector3Property = dynamic_cast<Vector3ShaderProperty*>(&InProperty);
    //
    //             if (IsValidRaw(Vector3Property))
    //             {
    //                 OutEmitter << YAML::Value << Vector3Property->GetPropertyValue();
    //             }
    //             break;
    //         }
    //         case (MaterialPropertyType::Vec4):
    //         {
    //             Vector4ShaderProperty* Vector4Property = dynamic_cast<Vector4ShaderProperty*>(&InProperty);
    //
    //             if (IsValidRaw(Vector4Property))
    //             {
    //                 OutEmitter << YAML::Value << Vector4Property->GetPropertyValue();
    //             }
    //             break;
    //         }
    //         case (MaterialPropertyType::Texture):
    //         {
    //             TextureShaderProperty* TextureProperty = dynamic_cast<TextureShaderProperty*>(&InProperty);
    //
    //             if (IsValidRaw(TextureProperty))
    //             {
    //                 OutEmitter << YAML::Value << TextureProperty->GetPropertyHandle().GetID();
    //             }
    //             break;
    //         }
    //         default:
    //         {
    //             ASSERT_MESSAGE(false, "SerializationUtils::SerializeMaterialProperty - Unknown Material Property!: {}", (uint8)InProperty.GetType());
    //             break;
    //         }
    //     }
    //
    //     OutEmitter << YAML::EndMap;
    // }

    void SerializationUtils::DeserializeComponent(GameObject& InParentObject, const YAML::Node& InParentNode)
    {
        if (InParentNode.IsNull())
        {
            return;
        }

        const String DeserializedComponentTypeName = ReadValueOrDefault<String>(InParentNode, "Type");
        const String DeserializedComponentName = ReadValueOrDefault<String>(InParentNode, "Name");



        // if (DeserializedComponentTypeName == MeshComponent::StaticTypeName())
        // {
        //     MeshComponentSerializer::Deserialize(InParentObject, InParentNode);
        // }
        // else if (DeserializedComponentTypeName == CameraComponent::StaticTypeName())
        // {
        //     CameraComponentSerializer::Deserialize(InParentObject, InParentNode);
        // }
        // else if (DeserializedComponentTypeName == DirectionalLightComponent::StaticTypeName())
        // {
        //     DirectionalLightComponentSerializer::Deserialize(InParentObject, InParentNode);
        // }
        // else if (DeserializedComponentTypeName == PointLightComponent::StaticTypeName())
        // {
        //     PointLightComponentSerializer::Deserialize(InParentObject, InParentNode);
        // }
        // else if (DeserializedComponentTypeName == RotatingComponent::StaticTypeName())
        // {
        //     RotatingComponentSerializer::Deserialize(InParentObject, InParentNode);
        // }
        // else
        // {
        //     MT_LOG_WARNING_RAW("SerializationUtils::DeserializeComponent - Unsupported Component Deserializer");
        // }
    }
}
