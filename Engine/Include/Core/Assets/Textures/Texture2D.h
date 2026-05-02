#pragma once

#include "Texture.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{

    struct Texture2DInitData
    {
        uchar* LoadedTextureData;

        int32 Width;
        int32 Height;
        uint32 Format;

        int32 Wrapping;
        int32 Filtering;
    };


    class Texture2D: public Texture
    {
        DEFINE_LOG_CATEGORY_OVERRIDE(Texture2D)

        public:
            Texture2D();
            ~Texture2D() override;

            void Init(const Texture2DInitData& InTextureInitData);

            NO_DISCARD FORCEINLINE uint32 GetWidth() override { return m_Width; }
            NO_DISCARD FORCEINLINE uint32 GetHeight() override { return m_Height; }

            void Bind(uint32 InTextureSlot) const override;

        private:

            uint32 m_TextureID = 0;

            uint32 m_Width = 0;
            uint32 m_Height = 0;
    };
}