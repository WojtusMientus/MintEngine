
#include "Core/Assets/Textures/Texture2D.h"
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

        glGenTextures(1, &m_TextureID);
        glBindTexture(GL_TEXTURE_2D, m_TextureID);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, InTextureInitData.Wrapping);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,  InTextureInitData.Wrapping);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, InTextureInitData.Filtering);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, InTextureInitData.Filtering);

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, m_Width, m_Height, 0,
            InTextureInitData.Format, GL_UNSIGNED_BYTE, InTextureInitData.LoadedTextureData);
        glGenerateMipmap(GL_TEXTURE_2D);
    }

    void Texture2D::Bind(uint32 InTextureSlot) const
    {
        glActiveTexture(GL_TEXTURE0 + InTextureSlot);
        glBindTexture(GL_TEXTURE_2D, m_TextureID);
    }
}
