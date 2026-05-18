#pragma once

#include "Core/Utilities/Core.h"
#include "TextureMetaData.h"


namespace Mint::Core
{
    struct TextureHandle
    {
        static constexpr uint32 InvalidTextureHandle = 0;

        public:

            TextureHandle() = default;
            ~TextureHandle() = default;

            static TextureHandle CreateHandleFromMetaData(const TextureMetaData& InMetadata)
                { return TextureHandle(InMetadata.ID); }

            static TextureHandle CreateHandleFromID(uint32 InTextureHandleID)
                { return TextureHandle(InTextureHandleID); }

            NO_DISCARD bool operator==(const TextureHandle& OtherHandle) const
                { return m_TextureHandleID == OtherHandle.m_TextureHandleID; }

            NO_DISCARD FORCEINLINE uint32 GetID() { return m_TextureHandleID; }
            NO_DISCARD FORCEINLINE uint32 GetID() const { return m_TextureHandleID; }


            static TextureHandle DefaultAlbedo;
            static TextureHandle DefaultSpecular;

            static TextureHandle BrickAlbedo;
            static TextureHandle BrickSpecular;

            static TextureHandle StoneAlbedo;
            static TextureHandle StoneSpecular;

            static TextureHandle CrateAlbedo;
            static TextureHandle CrateSpecular;

        private:

            TextureHandle(uint32 InTextureHandleID): m_TextureHandleID(InTextureHandleID) {}

            uint32 m_TextureHandleID = 0;
    };

    inline TextureHandle TextureHandle::DefaultAlbedo = TextureHandle(InvalidTextureHandle);
    inline TextureHandle TextureHandle::DefaultSpecular = TextureHandle(InvalidTextureHandle);

    inline TextureHandle TextureHandle::BrickAlbedo = TextureHandle(InvalidTextureHandle);
    inline TextureHandle TextureHandle::BrickSpecular = TextureHandle(InvalidTextureHandle);

    inline TextureHandle TextureHandle::StoneAlbedo = TextureHandle(InvalidTextureHandle);
    inline TextureHandle TextureHandle::StoneSpecular = TextureHandle(InvalidTextureHandle);

    inline TextureHandle TextureHandle::CrateAlbedo = TextureHandle(InvalidTextureHandle);
    inline TextureHandle TextureHandle::CrateSpecular = TextureHandle(InvalidTextureHandle);
}
