#pragma once

#include "Core/Interfaces/ISubsystem.h"
#include "Core/Utilities/Core.h"
#include "Core/Assets/Textures/Texture.h"


namespace Mint::Core
{
    struct TextureMetaData;
    struct TextureHandle;

    class TextureManager: public ISubsystem<TextureManager>
    {
        DEFINE_LOG_CATEGORY_OVERRIDE(TextureManager)

        public:
            TextureManager() = default;
            ~TextureManager() override {}

            void PostInit() override;

            static TextureHandle ResolveTextureHandle(const TextureHandle& InTextureHandle);
            static void EnsureTextureLoaded(const TextureHandle& InTextureHandle);
            static Texture* GetTexture(const TextureHandle& InTextureHandle);

            NO_DISCARD static bool IsLoaded(const TextureHandle& InTextureHandle);

            void UpdateMinFiltering(TextureMinFiltering InMinFiltering);
            void UpdateMagFiltering(TextureMagFiltering InMagFiltering);

        private:

            TMap<uint32, TUniquePtr<Texture>> m_LoadedTextures;
    };
}
