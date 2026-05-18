#pragma once

#include "Core/Assets/Textures/Texture.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    struct Texture2DInitData
    {
        uchar* TextureData = nullptr;

        int32 Width = 0;
        int32 Height = 0;

        TextureFormat Format = TextureFormat::RGB8;

        TextureMinFiltering MinFilter = TextureMinFiltering::LinearMipmapLinear;
        TextureMagFiltering MagFilter = TextureMagFiltering::Linear;

        TextureWrapping WrapS = TextureWrapping::Repeat;
        TextureWrapping WrapT = TextureWrapping::Repeat;

        bool GenerateMipMaps = true;
    };


    class Texture2D: public Texture
    {
        DEFINE_LOG_CATEGORY_OVERRIDE(Texture2D)

        public:
            Texture2D();
            ~Texture2D() override;

            void Init(const Texture2DInitData& InTextureInitData);

            NO_DISCARD FORCEINLINE int32 GetWidth() override { return m_Width; }
            NO_DISCARD FORCEINLINE int32 GetHeight() override { return m_Height; }

            void Bind(uint32 InTextureSlot) const override;
            void UnBind() const override;

            void SetMinFiltering(TextureMinFiltering InMinFiltering) override;
            void SetMagFiltering(TextureMagFiltering InMagFiltering) override;

            void SetChannelSwizzle(TextureChannel InTargetChannel, TextureSwizzleValue InSourceSwizzleValue);
            void SetBorderColor(const Vector3& InColor);

            void Resize(uint32 InWidth, uint32 InHeight);

            NO_DISCARD FORCEINLINE uint32 GetRendererID() const { return m_TextureID; }

            static void BindTexture(uint32 InTextureID, int32 InSlot = 0);

        private:

            void SetMinFilteringInternal(TextureMinFiltering InMinFiltering);
            void SetMagFilteringInternal(TextureMagFiltering InMagFiltering);

            uint32 m_TextureID = 0;

            int32 m_Width = 0;
            int32 m_Height = 0;
            TextureFormat m_Format = TextureFormat::RGB8;

            bool m_HasMipMaps = false;
    };
}