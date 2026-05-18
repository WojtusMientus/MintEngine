#pragma once

#include "MaterialProperty.h"
#include "Core/Assets/Shaders/Management/ShaderHandle.h"
#include "Core/Assets/Shaders/Management/ShaderManager.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    struct TextureHandle;
    class Shader;

    class Material
    {
        DEFINE_LOG_CATEGORY(Material)

        public:
            Material() = default;
            ~Material() = default;

            void Init(const ShaderHandle& InHandle);
            void Bind(const Shader* InShader);
            void RecreateProperties();
            void ClearProperties();

            void SetShaderHandle(const ShaderHandle& InShaderHandle);

            void SetBoolProperty(const String& InPropertyName, bool InValue);
            void SetIntProperty(const String& InPropertyName, int32 InValue);
            void SetFloatProperty(const String& InPropertyName, float32 InValue);

            void SetVector2Property(const String& InPropertyName, const Vector2& InValue);
            void SetVector3Property(const String& InPropertyName, const Vector3& InValue);
            void SetVector4Property(const String& InPropertyName, const Vector4& InValue);

            void SetMatrix3fProperty(const String& InPropertyName, const Matrix3& InValue);
            void SetMatrix4fProperty(const String& InPropertyName, const Matrix4& InValue);

            void SetTextureProperty(const String& InPropertyName, const TextureHandle& InValue);

            template <typename PropertyClass, typename ValueType>
            void SetPropertyValue(const String& InPropertyName, MaterialPropertyType InPropertyType, ValueType InValue);


            NO_DISCARD TArray<IMaterialProperty*> GetPropertiesRaw();

            NO_DISCARD FORCEINLINE ShaderHandle GetShaderHandle() const
                { return m_ShaderHandle; }
            NO_DISCARD FORCEINLINE Shader* GetUsedShader() const
                { return ShaderManager::GetShader(m_ShaderHandle); }


        private:

            template <typename PropertyClass>
            PropertyClass* FindProperty(const String& InPropertyName, MaterialPropertyType InPropertyType);

            ShaderHandle m_ShaderHandle = ShaderHandle::Lit;
            TArray<TUniquePtr<IMaterialProperty>> m_MaterialProperties;
    };

    template<typename PropertyClass, typename ValueType>
    void Material::SetPropertyValue(const String& InPropertyName, MaterialPropertyType InPropertyType,
        ValueType InValue)
    {
        static_assert(std::is_base_of_v<IMaterialProperty, PropertyClass>,
            "PropertyClass must be a subclass of IShaderProperty");

        PropertyClass* ShaderProperty = FindProperty<PropertyClass>(InPropertyName, InPropertyType);
        ASSERT_MESSAGE_RETURN(ShaderProperty != nullptr, "Couldn't find shader property - {}",  InPropertyName);
        ShaderProperty->SetPropertyValue(InValue);
    }

    template<typename PropertyClass>
    PropertyClass* Material::FindProperty(const String &InPropertyName, MaterialPropertyType InPropertyType)
    {
        for (int32 Index = 0; Index < m_MaterialProperties.Num(); Index++)
        {
            IMaterialProperty* CurrentProperty = m_MaterialProperties[Index].get();

            if (CurrentProperty->GetName() == InPropertyName && CurrentProperty->GetPropertyType() == InPropertyType)
            {
                return static_cast<PropertyClass*>(CurrentProperty);
            }
        }
        return nullptr;
    }
}
