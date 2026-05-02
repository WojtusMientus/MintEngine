#pragma once

#include "ShaderProperty.h"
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
            void Bind();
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

            NO_DISCARD TArray<IShaderProperty*> GetPropertiesRaw();

            NO_DISCARD FORCEINLINE ShaderHandle GetShaderHandle() const
                { return m_ShaderHandle; }
            NO_DISCARD FORCEINLINE Shader* GetUsedShader() const
                { return ShaderManager::GetShader(m_ShaderHandle); }



        private:

            template <typename PropertyClass, typename ValueType>
            void SetPropertyInternal(const String& InPropertyName, ShaderPropertyType InPropertyType, ValueType InValue);

            template <typename PropertyClass, typename ValueType>
            void SetPropertyInternalConst(const String& InPropertyName, ShaderPropertyType InPropertyType, const ValueType& InValue);

            template <typename PropertyClass>
            PropertyClass* FindProperty(const String& InPropertyName, ShaderPropertyType InPropertyType);

            ShaderHandle m_ShaderHandle = ShaderHandle::Default;
            TArray<TUniquePtr<IShaderProperty>> m_ShaderProperties;
    };

    template<typename PropertyClass, typename ValueType>
    void Material::SetPropertyInternal(const String& InPropertyName, ShaderPropertyType InPropertyType,
        ValueType InValue)
    {
        static_assert(std::is_base_of_v<IShaderProperty, PropertyClass>,
            "PropertyClass must be a subclass of IShaderProperty");

        PropertyClass* ShaderProperty = FindProperty<PropertyClass>(InPropertyName, InPropertyType);
        ASSERT_MESSAGE_RETURN(ShaderProperty != nullptr, "Couldn't find shader property - {}",  InPropertyName);
        ShaderProperty->SetPropertyValue(InValue);
    }

    template<typename PropertyClass, typename ValueType>
    void Material::SetPropertyInternalConst(const String& InPropertyName, ShaderPropertyType InPropertyType,
        const ValueType& InValue)
    {
        static_assert(std::is_base_of_v<IShaderProperty, PropertyClass>,
            "PropertyClass must be a subclass of IShaderProperty");

        PropertyClass* ShaderProperty = FindProperty<PropertyClass>(InPropertyName, InPropertyType);
        ASSERT_MESSAGE_RETURN(ShaderProperty != nullptr, "Couldn't find shader property - {}",  InPropertyName);
        ShaderProperty->SetPropertyValue(InValue);
    }

    template<typename PropertyClass>
    PropertyClass* Material::FindProperty(const String &InPropertyName, ShaderPropertyType InPropertyType)
    {
        for (int32 Index = 0; Index < m_ShaderProperties.Num(); Index++)
        {
            IShaderProperty* CurrentProperty = m_ShaderProperties[Index].get();

            if (CurrentProperty->GetName() == InPropertyName && CurrentProperty->GetPropertyType() == InPropertyType)
            {
                return dynamic_cast<PropertyClass*>(CurrentProperty);
            }
        }
        return nullptr;
    }
}
