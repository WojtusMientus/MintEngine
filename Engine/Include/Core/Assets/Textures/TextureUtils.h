
#pragma once

#include "Core/Assets/Textures/Texture.h"
#include "Management/TextureMetaData.h"

namespace Mint::Core
{
    struct TextureUtils
    {
        public:

            static int32 ConvertToMinFilterInternal(TextureMinFiltering InMinFiltering);
            static int32 ConvertToMagFilterInternal(TextureMagFiltering InMagFiltering);

            static bool IsUsingMipmaps(TextureMinFiltering InMinFiltering);

            static int32 ConvertToWrappingInternal(TextureWrapping InWrapping);

            static uint32 ConvertToFormatInternal(TextureFormat InFormat);
            static int32 ConvertToInternalFormatInternal(TextureFormat InFormat);
            static uint32 ConvertToTypeInternal(TextureFormat InFormat);

            static TextureFormat ConvertChannelCountToFormatInternal(int32 InChannelCount);

            static uint32 ConvertToTextureSwizzleTargetInternal(TextureChannel InChannel);
            static int32 ConvertToTextureChannelInternal(TextureSwizzleValue InSwizzleValue);
    };
}
