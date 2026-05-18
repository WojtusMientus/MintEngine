#pragma once

#include "Core/Assets/Utilities/AssetUtils.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class Texture2D;
    class Texture;
    struct TextureMetaData;

    class TextureLoader
    {
        DEFINE_STATIC_LOG_CATEGORY(TextureLoader)

        public:
            TextureLoader() = default;
            ~TextureLoader() = default;

            static TUniquePtr<Texture> LoadTexture(const TextureMetaData& InTextureToLoad);

        private:

            static TUniquePtr<Texture2D> LoadTexture2D(const TextureMetaData& InTextureToLoad);
    };
}
