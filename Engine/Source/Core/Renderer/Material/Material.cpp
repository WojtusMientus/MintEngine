
#include "Core/Renderer/Material/Material.h"
#include "Core/Assets/Shaders/Management/ShaderManager.h"
#include "Core/Assets/Shaders/Management/ShaderRegistry.h"


namespace Mint::Core
{
    void Material::Init(const ShaderHandle& InHandle)
    {
        m_ShaderHandle = InHandle;
        m_Shader = ShaderManager::GetShader(m_ShaderHandle);

        if (!m_Shader)
        {
            m_ShaderHandle = ShaderHandle::Default;
            m_Shader = ShaderManager::GetShader(m_ShaderHandle);
        }

        RecreateProperties();
    }

    void Material::Bind()
    {
        m_Shader->Use();

        for (int32 Index = 0; Index < m_ShaderProperties.Num(); Index++)
        {
            m_ShaderProperties[Index].get()->UploadProperty(m_Shader);
        }
    }

    void Material::RecreateProperties()
    {
        const TArray<ShaderPropertyTypeMetaData>& ShaderPropertiesMetaDatas =
            ShaderRegistry::GetShaderPropertiesMetaData(m_ShaderHandle);

        m_ShaderProperties = IShaderProperty::CreateShaderProperties(ShaderPropertiesMetaDatas);

        for (const TUniquePtr<IShaderProperty>& ShaderProperty : m_ShaderProperties)
        {
            ShaderProperty->Init(m_Shader);
        }
    }

    void Material::ClearProperties()
    {
        m_ShaderProperties.Empty();
    }

    void Material::SetBoolProperty(const String& InPropertyName, bool InValue)
    {
        SetPropertyInternal<BoolShaderProperty, bool>(InPropertyName, ShaderPropertyType::Bool, InValue);
    }

    void Material::SetIntProperty(const String& InPropertyName, int32 InValue)
    {
        SetPropertyInternal<IntShaderProperty, int32>(InPropertyName, ShaderPropertyType::Int, InValue);
    }

    void Material::SetFloatProperty(const String& InPropertyName, float32 InValue)
    {
        SetPropertyInternal<FloatShaderProperty, float32>(InPropertyName, ShaderPropertyType::Float, InValue);
    }

    void Material::SetVector2Property(const String& InPropertyName, const Vector2& InValue)
    {
        SetPropertyInternalConst<Vector2ShaderProperty, Vector2>(InPropertyName, ShaderPropertyType::Vec2, InValue);
    }

    void Material::SetVector3Property(const String& InPropertyName, const Vector3& InValue)
    {
        SetPropertyInternalConst<Vector3ShaderProperty, Vector3>(InPropertyName, ShaderPropertyType::Vec3, InValue);
    }

    void Material::SetVector4Property(const String& InPropertyName, const Vector4& InValue)
    {
        SetPropertyInternalConst<Vector4ShaderProperty, Vector4>(InPropertyName, ShaderPropertyType::Vec4, InValue);
    }

    void Material::SetMatrix3fProperty(const String& InPropertyName, const Matrix3& InValue)
    {
        SetPropertyInternalConst<Matrix3ShaderProperty, Matrix3>(InPropertyName, ShaderPropertyType::Mat3, InValue);
    }

    void Material::SetMatrix4fProperty(const String& InPropertyName, const Matrix4& InValue)
    {
        SetPropertyInternalConst<Matrix4ShaderProperty, Matrix4>(InPropertyName, ShaderPropertyType::Mat4, InValue);
    }

    void Material::SetTextureProperty(const String& InPropertyName, const TextureHandle& InValue)
    {
        SetPropertyInternalConst<TextureShaderProperty, TextureHandle>(InPropertyName, ShaderPropertyType::Texture, InValue);
    }
}
