
#include "Core/Renderer/Material/MaterialProperty.h"
#include "Core/Assets/Shaders/Shader.h"
#include "Core/Assets/Textures/Texture.h"
#include "Core/Assets/Textures/Management/TextureManager.h"


namespace Mint::Core
{
    void IMaterialProperty::Init(const Shader* InShader)
    {
        m_UniformLocation = InShader->GetUniformLocation(GetName());
    }

    TArray<TUniquePtr<IMaterialProperty>> IMaterialProperty::CreateShaderProperties(
        const TArray<ShaderPropertyTypeMetaData>& InShaderPropertiesMetaData)
    {
        TArray<TUniquePtr<IMaterialProperty>> CreatedProperties;
        CreatedProperties.Reserve(InShaderPropertiesMetaData.Num());
        m_CurrentTextureSlot = 0;

        for (const ShaderPropertyTypeMetaData& PropertyMetaData : InShaderPropertiesMetaData)
        {
            CreatedProperties.Add(CreateShaderProperty(PropertyMetaData));
        }

        return CreatedProperties;
    }

    TUniquePtr<IMaterialProperty> IMaterialProperty::CreateShaderProperty(const ShaderPropertyTypeMetaData& InMetaData)
    {
        switch (InMetaData.Type)
        {
            case MaterialPropertyType::Bool: return std::make_unique<BoolShaderProperty>(InMetaData.Name);
            case MaterialPropertyType::Int: return std::make_unique<IntShaderProperty>(InMetaData.Name);
            case MaterialPropertyType::Float: return std::make_unique<FloatShaderProperty>(InMetaData.Name);

            case MaterialPropertyType::Vec2: return std::make_unique<Vector2ShaderProperty>(InMetaData.Name);
            case MaterialPropertyType::Vec3: return std::make_unique<Vector3ShaderProperty>(InMetaData.Name);
            case MaterialPropertyType::Vec4: return std::make_unique<Vector4ShaderProperty>(InMetaData.Name);

            case MaterialPropertyType::Mat3: return std::make_unique<Matrix3ShaderProperty>(InMetaData.Name);
            case MaterialPropertyType::Mat4: return std::make_unique<Matrix4ShaderProperty>(InMetaData.Name);

            case MaterialPropertyType::Texture: return std::make_unique<TextureShaderProperty>(InMetaData.Name);
            default: return nullptr;
        }
    }

    void BoolShaderProperty::UploadProperty(const Shader* InShader)
    {
        InShader->SetUniformInt(m_UniformLocation, m_Value);
    }

    void IntShaderProperty::UploadProperty(const Shader* InShader)
    {
        InShader->SetUniformInt(m_UniformLocation, m_Value);
    }

    void FloatShaderProperty::UploadProperty(const Shader* InShader)
    {
        InShader->SetUniformFloat(m_UniformLocation, m_Value);
    }

    void Vector2ShaderProperty::UploadProperty(const Shader* InShader)
    {
        InShader->SetUniformVector2f(m_UniformLocation, m_Value);
    }

    void Vector3ShaderProperty::UploadProperty(const Shader* InShader)
    {
        InShader->SetUniformVector3f(m_UniformLocation, m_Value);
    }

    void Vector4ShaderProperty::UploadProperty(const Shader* InShader)
    {
        InShader->SetUniformVector4f(m_UniformLocation, m_Value);
    }

    void Matrix3ShaderProperty::UploadProperty(const Shader* InShader)
    {
        InShader->SetUniformMatrix3f(m_UniformLocation, m_Value);
    }

    void Matrix4ShaderProperty::UploadProperty(const Shader* InShader)
    {
        InShader->SetUniformMatrix4f(m_UniformLocation, m_Value);
    }

    TextureShaderProperty::TextureShaderProperty(const String &InName): IMaterialProperty(InName)
    {
        m_TextureSlot = m_CurrentTextureSlot;
        m_CurrentTextureSlot++;
        m_Handle = TextureHandle::DefaultAlbedo;
    }

    void TextureShaderProperty::Init(const Shader* InShader)
    {
        IMaterialProperty::Init(InShader);
        SetDefaultValue();
    }

    void TextureShaderProperty::UploadProperty(const Shader* InShader)
    {
        InShader->SetUniformInt(m_UniformLocation, m_TextureSlot);
        const Texture* const ResolvedTexture = TextureManager::GetTexture(m_Handle);
        ResolvedTexture->Bind(m_TextureSlot);
    }

    void TextureShaderProperty::SetPropertyValue(uint32 InHandleID)
    {
        m_Handle = TextureManager::ResolveTextureHandle(TextureHandle::CreateHandleFromID(InHandleID));
    }

    void TextureShaderProperty::SetPropertyHandle(const TextureHandle& InHandle)
    {
        m_Handle = TextureManager::ResolveTextureHandle(InHandle);
    }

    void TextureShaderProperty::SetDefaultValue()
    {
        m_Handle = TextureManager::ResolveTextureHandle(TextureHandle::DefaultAlbedo);
    }
}
