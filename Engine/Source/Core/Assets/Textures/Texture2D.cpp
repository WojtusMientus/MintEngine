
#include "Core/Assets/Textures/Texture2D.h"

#include "Core/Assets/Textures/TextureUtils.h"
#include "glad/glad.h"
#include "stbi/stb_image.h"


namespace Mint::Core
{
    Texture2D::Texture2D()
    {
    }

    Texture2D::~Texture2D()
    {
        glDeleteTextures(1, &m_TextureID);
    }

    void Texture2D::Init(const Texture2DInitData& InTextureInitData)
    {
        m_Width = InTextureInitData.Width;
        m_Height = InTextureInitData.Height;
        m_Format = InTextureInitData.Format;

        glGenTextures(1, &m_TextureID);
        glBindTexture(GL_TEXTURE_2D, m_TextureID);

        int32 InternalWrappingS = TextureUtils::ConvertToWrappingInternal(InTextureInitData.WrapS);
        int32 InternalWrappingT = TextureUtils::ConvertToWrappingInternal(InTextureInitData.WrapT);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, InternalWrappingS);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,  InternalWrappingT);

        SetMinFilteringInternal(InTextureInitData.MinFilter);
        SetMagFilteringInternal(InTextureInitData.MagFilter);

        int32 InternalFormat = TextureUtils::ConvertToInternalFormatInternal(InTextureInitData.Format);
        uint32 Format = TextureUtils::ConvertToFormatInternal(InTextureInitData.Format);
        uint32 DataType = TextureUtils::ConvertToTypeInternal(InTextureInitData.Format);

        glTexImage2D(GL_TEXTURE_2D, 0, InternalFormat, m_Width, m_Height, 0,
            Format, DataType, InTextureInitData.TextureData);

        if (InTextureInitData.GenerateMipMaps)
        {
            glGenerateMipmap(GL_TEXTURE_2D);
            m_HasMipMaps = true;
        }
    }

    void Texture2D::Bind(uint32 InTextureSlot) const
    {
        glActiveTexture(GL_TEXTURE0 + InTextureSlot);
        glBindTexture(GL_TEXTURE_2D, m_TextureID);
    }

    void Texture2D::UnBind() const
    {
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void Texture2D::SetMinFiltering(TextureMinFiltering InMinFiltering)
    {
        glBindTexture(GL_TEXTURE_2D, m_TextureID);
        SetMinFilteringInternal(InMinFiltering);
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void Texture2D::SetMagFiltering(TextureMagFiltering InMagFiltering)
    {
        glBindTexture(GL_TEXTURE_2D, m_TextureID);
        SetMagFilteringInternal(InMagFiltering);
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void Texture2D::SetChannelSwizzle(TextureChannel InTargetChannel, TextureSwizzleValue InSourceSwizzleValue)
    {
        glBindTexture(GL_TEXTURE_2D, m_TextureID);

        uint32 TextureSwizzleChannel = TextureUtils::ConvertToTextureSwizzleTargetInternal(InTargetChannel);
        int32 SourceChannel = TextureUtils::ConvertToTextureChannelInternal(InSourceSwizzleValue);

        glTexParameteri(GL_TEXTURE_2D, TextureSwizzleChannel, SourceChannel);
        glBindTexture(GL_TEXTURE_2D, 0);

    }

    void Texture2D::SetBorderColor(const Vector3& InColor)
    {
        glBindTexture(GL_TEXTURE_2D, m_TextureID);

        float32 BorderColor[] = {InColor.r, InColor.g, InColor.b, 1.0f};
        glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, BorderColor);

        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void Texture2D::Resize(uint32 InWidth, uint32 InHeight)
    {
        if ((m_Width == InWidth && m_Height == InHeight) || InWidth == 0 || InHeight == 0)
        {
            return;
        }

        m_Width = InWidth;
        m_Height = InHeight;

        int32 InternalFormat = TextureUtils::ConvertToInternalFormatInternal(m_Format);
        uint32 Format = TextureUtils::ConvertToFormatInternal(m_Format);
        uint32 DataType = TextureUtils::ConvertToTypeInternal(m_Format);

        glBindTexture(GL_TEXTURE_2D, m_TextureID);
        glTexImage2D(GL_TEXTURE_2D, 0, InternalFormat, m_Width, m_Height, 0,
                Format, DataType, nullptr);
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void Texture2D::BindTexture(uint32 InTextureID, int32 InSlot)
    {
        glActiveTexture(GL_TEXTURE0 + InSlot);
        glBindTexture(GL_TEXTURE_2D, InTextureID);
    }

    void Texture2D::SetMinFilteringInternal(TextureMinFiltering InMinFiltering)
    {
        int32 InternalMinFilter = TextureUtils::ConvertToMinFilterInternal(InMinFiltering);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, InternalMinFilter);

        if (TextureUtils::IsUsingMipmaps(InMinFiltering) && !m_HasMipMaps)
        {
            glGenerateMipmap(GL_TEXTURE_2D);
            m_HasMipMaps = true;
        }
    }

    void Texture2D::SetMagFilteringInternal(TextureMagFiltering InMagFiltering)
    {
        int32 InternalMagFilter = TextureUtils::ConvertToMagFilterInternal(InMagFiltering);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, InternalMagFilter);
    }
}
