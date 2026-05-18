
#include "Core/Renderer/Material/Material.h"
#include "Core/Assets/Shaders/Management/ShaderManager.h"
#include "Core/Assets/Shaders/Management/ShaderRegistry.h"


namespace Mint::Core
{
    void Material::Init(const ShaderHandle& InHandle)
    {
        m_ShaderHandle = ShaderManager::ResolveShaderHandle(InHandle);
        RecreateProperties();
    }

    void Material::Bind(const Shader* InShader)
    {
        ASSERT_MESSAGE_RETURN(InShader->GetHandleID() == m_ShaderHandle.GetID(), "Material bound with different shader!")

        for (int32 Index = 0; Index < m_MaterialProperties.Num(); Index++)
        {
            IMaterialProperty* CurrentProperty = m_MaterialProperties[Index].get();
            ASSERT_MESSAGE_RETURN(CurrentProperty != nullptr, "Null Material Property!");
            CurrentProperty->UploadProperty(InShader);
        }
    }

    void Material::RecreateProperties()
    {
        const TArray<ShaderPropertyTypeMetaData>& ShaderPropertiesMetaDatas =
            ShaderRegistry::GetShaderPropertiesMetaData(m_ShaderHandle);

        m_MaterialProperties = IMaterialProperty::CreateShaderProperties(ShaderPropertiesMetaDatas);
        const Shader* const ResolvedShader = ShaderManager::GetShader(m_ShaderHandle);

        for (const TUniquePtr<IMaterialProperty>& ShaderProperty : m_MaterialProperties)
        {
            ShaderProperty->Init(ResolvedShader);
        }
    }

    void Material::ClearProperties()
    {
        m_MaterialProperties.Empty();
    }

    void Material::SetShaderHandle(const ShaderHandle& InShaderHandle)
    {
        m_ShaderHandle = ShaderManager::ResolveShaderHandle(InShaderHandle);
        ClearProperties();
        RecreateProperties();
    }

    void Material::SetBoolProperty(const String& InPropertyName, bool InValue)
    {
        SetPropertyValue<BoolShaderProperty, bool>(InPropertyName, MaterialPropertyType::Bool, InValue);
    }

    void Material::SetIntProperty(const String& InPropertyName, int32 InValue)
    {
        SetPropertyValue<IntShaderProperty, int32>(InPropertyName, MaterialPropertyType::Int, InValue);
    }

    void Material::SetFloatProperty(const String& InPropertyName, float32 InValue)
    {
        SetPropertyValue<FloatShaderProperty, float32>(InPropertyName, MaterialPropertyType::Float, InValue);
    }

    void Material::SetVector2Property(const String& InPropertyName, const Vector2& InValue)
    {
        SetPropertyValue<Vector2ShaderProperty, Vector2>(InPropertyName, MaterialPropertyType::Vec2, InValue);
    }

    void Material::SetVector3Property(const String& InPropertyName, const Vector3& InValue)
    {
        SetPropertyValue<Vector3ShaderProperty, Vector3>(InPropertyName, MaterialPropertyType::Vec3, InValue);
    }

    void Material::SetVector4Property(const String& InPropertyName, const Vector4& InValue)
    {
        SetPropertyValue<Vector4ShaderProperty, Vector4>(InPropertyName, MaterialPropertyType::Vec4, InValue);
    }

    void Material::SetMatrix3fProperty(const String& InPropertyName, const Matrix3& InValue)
    {
        SetPropertyValue<Matrix3ShaderProperty, Matrix3>(InPropertyName, MaterialPropertyType::Mat3, InValue);
    }

    void Material::SetMatrix4fProperty(const String& InPropertyName, const Matrix4& InValue)
    {
        SetPropertyValue<Matrix4ShaderProperty, Matrix4>(InPropertyName, MaterialPropertyType::Mat4, InValue);
    }

    void Material::SetTextureProperty(const String& InPropertyName, const TextureHandle& InValue)
    {
        SetPropertyValue<TextureShaderProperty, uint32>(InPropertyName, MaterialPropertyType::Texture, InValue.GetID());
    }

    TArray<IMaterialProperty*> Material::GetPropertiesRaw()
    {
        TArray<IMaterialProperty*> Properties;
        Properties.Reserve(m_MaterialProperties.Num());

        for (const TUniquePtr<IMaterialProperty>& ShaderProperty : m_MaterialProperties)
        {
            if (ShaderProperty.get())
            {
                Properties.Add(ShaderProperty.get());
            }
        }

        return Properties;
    }
}
