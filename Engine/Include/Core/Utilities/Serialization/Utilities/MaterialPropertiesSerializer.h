
#pragma once

// #include "Core/Assets/Shaders/Management/ShaderMetaData.h"
#include "SerializerUtils.h"
#include "Core/Renderer/Material/MaterialProperty.h"
#include "Core/Renderer/Material/Material.h"
#include "Core/Utilities/Serialization/Utilities/SerializationConversionUtils.h"
#include "Core/Utilities/Core.h"
#include "yaml-cpp/yaml.h"


namespace Mint::Core
{

    class GameObject;
    class MeshComponent;

    struct MaterialSerializationEntry
    {
        Function<void(IMaterialProperty&, YAML::Emitter&)> SerializationFunction;
        Function<void(Material&, const YAML::Node&)> DeserializationFunction;
    };

    class MaterialPropertiesSerializer
    {
        DEFINE_STATIC_LOG_CATEGORY(MaterialPropertiesSerializer)

        public:

            static void SerializeProperties(const TArray<IMaterialProperty*>& InMaterialPropertiesRaw, YAML::Emitter& OutEmitter);
            static void DeserializeProperties(MeshComponent& InMeshComponent, const YAML::Node& InNode);

        private:

            static void SerializePropertyInternal(IMaterialProperty& InMaterialProperty, YAML::Emitter& OutEmitter);
            static void DeserializePropertyInternal(Material& InMaterial, const YAML::Node& InNode);

            template<typename PropertyClass>
            static void SerializeMaterialPropertyInternalTemplate(IMaterialProperty& InMaterialProperty, YAML::Emitter& OutEmitter)
            {
                static_assert(std::is_base_of_v<IMaterialProperty, PropertyClass>, "PropertyClass must derive from IMaterialProperty!");
                ASSERT_MESSAGE(InMaterialProperty.GetPropertyType() == PropertyClass::StaticType(),
                    "MaterialPropertySerializer::SerializeMaterialPropertyInternal - Invalid PropertyType");

                PropertyClass& CastedProperty = static_cast<PropertyClass&>(InMaterialProperty);

                OutEmitter << YAML::BeginMap;
                OutEmitter << YAML::Key << "Type" << YAML::Value << CastedProperty.GetPropertyTypeName();
                OutEmitter << YAML::Key << "Name" << YAML::Value << CastedProperty.GetName();
                OutEmitter << YAML::Key << "Value" << YAML::Value << CastedProperty.GetPropertyValue();
                OutEmitter << YAML::EndMap;
            }

            template<typename PropertyClass, typename ValueType>
            static void DeserializeMaterialPropertyInternalTemplate(Material& InMaterial, const YAML::Node& InNode)
            {
                static_assert(std::is_base_of_v<IMaterialProperty, PropertyClass>, "PropertyClass must derive from IMaterialProperty!");

                const String PropertyName = SerializationUtils::ReadValueOrDefault<String>(InNode, "Name");
                ValueType SerializedValue = SerializationUtils::ReadValueOrDefault<ValueType>(InNode, "Value");

                InMaterial.SetPropertyValue<PropertyClass, ValueType>(PropertyName, PropertyClass::StaticType(), SerializedValue);
            }

            static TMap<MaterialPropertyType, MaterialSerializationEntry> m_MaterialPropertyRegistry;
    };
}
