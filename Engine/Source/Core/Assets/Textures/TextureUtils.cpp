
#include "Core/Assets/Textures/TextureUtils.h"
#include "glad/glad.h"


namespace Mint::Core
{
    int32 TextureUtils::ConvertToMinFilterInternal(TextureMinFiltering InMinFiltering)
    {
        switch (InMinFiltering)
        {
            case TextureMinFiltering::Nearest: return GL_NEAREST;
            case TextureMinFiltering::Linear: return GL_LINEAR;
            case TextureMinFiltering::NearestMipmapNearest: return GL_NEAREST_MIPMAP_NEAREST;
            case TextureMinFiltering::LinearMipmapNearest: return GL_LINEAR_MIPMAP_NEAREST;
            case TextureMinFiltering::NearestMipmapLinear: return GL_NEAREST_MIPMAP_LINEAR;
            case TextureMinFiltering::LinearMipmapLinear: return GL_LINEAR_MIPMAP_LINEAR;
        }
        ASSERT_MESSAGE(false, "TextureUtils::ConvertToMinFilterInternal: Invalid TextureMinFiltering");
        return -1;
    }

    int32 TextureUtils::ConvertToMagFilterInternal(TextureMagFiltering InMagFiltering)
    {
        switch (InMagFiltering)
        {
            case TextureMagFiltering::Nearest: return GL_NEAREST;
            case TextureMagFiltering::Linear: return GL_LINEAR;
        }
        ASSERT_MESSAGE(false, "TextureUtils::ConvertToMagFilterInternal: Invalid TextureMagFiltering");
        return -1;
    }

    bool TextureUtils::IsUsingMipmaps(TextureMinFiltering InMinFiltering)
    {
        switch (InMinFiltering)
        {
            case TextureMinFiltering::Nearest: return false;
            case TextureMinFiltering::Linear: return false;
            case TextureMinFiltering::NearestMipmapNearest: return true;
            case TextureMinFiltering::LinearMipmapNearest: return true;
            case TextureMinFiltering::NearestMipmapLinear: return true;
            case TextureMinFiltering::LinearMipmapLinear: return true;
        }

        ASSERT_MESSAGE(false, "TextureUtils::UsesMipmaps: Invalid TextureMinFiltering");
        return false;
    }

    int32 TextureUtils::ConvertToWrappingInternal(TextureWrapping InWrapping)
    {
        switch (InWrapping)
        {
            case TextureWrapping::Repeat: return GL_REPEAT;
            case TextureWrapping::MirroredRepeat: return GL_MIRRORED_REPEAT;
            case TextureWrapping::ClampToEdge: return GL_CLAMP_TO_EDGE;
            case TextureWrapping::ClampToBorder: return GL_CLAMP_TO_BORDER;
        }
        ASSERT_MESSAGE(false, "TextureUtils::ConvertToWrappingInternal: Invalid TextureWrapping");
        return -1;
    }

    uint32 TextureUtils::ConvertToFormatInternal(TextureFormat InFormat)
    {
        switch (InFormat)
        {
            case TextureFormat::R8: return GL_RED;
            case TextureFormat::RGB8: return GL_RGB;
            case TextureFormat::RGBA8: return GL_RGBA;
            case TextureFormat::Depth: return GL_DEPTH_COMPONENT;
            case TextureFormat::Depth24Stencil8: return GL_DEPTH_STENCIL;
        }
        ASSERT_MESSAGE(false, "TextureUtils::ConvertToFormatInternal: Invalid TextureFormat");
        return 0;
    }

    int32 TextureUtils::ConvertToInternalFormatInternal(TextureFormat InFormat)
    {
        switch (InFormat)
        {
            case TextureFormat::R8: return GL_R8;
            case TextureFormat::RGB8: return GL_RGB8;
            case TextureFormat::RGBA8: return GL_RGBA8;
            case TextureFormat::Depth: return GL_DEPTH_COMPONENT;
            case TextureFormat::Depth24Stencil8: return GL_DEPTH24_STENCIL8;
        }
        ASSERT_MESSAGE(false, "TextureUtils::ConvertToInternalFormatInternal: Invalid TextureFormat");
        return -1;
    }

    uint32 TextureUtils::ConvertToTypeInternal(TextureFormat InFormat)
    {
        switch (InFormat)
        {
            case TextureFormat::R8: return GL_UNSIGNED_BYTE;
            case TextureFormat::RGB8: return GL_UNSIGNED_BYTE;
            case TextureFormat::RGBA8: return GL_UNSIGNED_BYTE;
            case TextureFormat::Depth: return GL_FLOAT;
            case TextureFormat::Depth24Stencil8: return GL_UNSIGNED_INT_24_8;
        }
        ASSERT_MESSAGE(false, "TextureUtils::ConvertToTypeInternal: Invalid TextureFormat");
        return 0;
    }

    TextureFormat TextureUtils::ConvertChannelCountToFormatInternal(int32 InChannelCount)
    {
        switch (InChannelCount)
        {
            case 1: return TextureFormat::R8;
            case 3: return TextureFormat::RGB8;
            case 4: return TextureFormat::RGBA8;
        }

        ASSERT_MESSAGE(false, "TextureUtils::ConvertChannelCountToFormatInternal: Invalid Channel Count");
        return TextureFormat::RGB8;
    }

    uint32 TextureUtils::ConvertToTextureSwizzleTargetInternal(TextureChannel InChannel)
    {
        switch (InChannel)
        {
            case TextureChannel::Red: return GL_TEXTURE_SWIZZLE_R;
            case TextureChannel::Green: return GL_TEXTURE_SWIZZLE_G;
            case TextureChannel::Blue: return GL_TEXTURE_SWIZZLE_B;
            case TextureChannel::Alpha: return GL_TEXTURE_SWIZZLE_A;
        }

        ASSERT_MESSAGE(false, "TextureUtils::ConvertToTextureSwizzleTargetInternal: Invalid Channel");
        return 0;
    }

    int32 TextureUtils::ConvertToTextureChannelInternal(TextureSwizzleValue InSwizzleValue)
    {
        switch (InSwizzleValue)
        {
            case TextureSwizzleValue::Zero: return GL_ZERO;
            case TextureSwizzleValue::One: return GL_ONE;
            case TextureSwizzleValue::Red: return GL_RED;
            case TextureSwizzleValue::Green: return GL_GREEN;
            case TextureSwizzleValue::Blue: return GL_BLUE;
            case TextureSwizzleValue::Alpha: return GL_ALPHA;
        }

        ASSERT_MESSAGE(false, "TextureUtils::ConvertToTextureChannelInternal: Invalid Channel");
        return 0;
    }
}
