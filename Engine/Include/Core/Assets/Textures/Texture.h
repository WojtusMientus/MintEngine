#pragma once

#include "Core/Utilities/Core.h"

namespace Mint::Core
{
    enum class TextureMinFiltering: uint8
    {
        Nearest,
        Linear,
        NearestMipmapNearest,
        LinearMipmapNearest,
        NearestMipmapLinear,
        LinearMipmapLinear,
    };

    enum class TextureMagFiltering: uint8
    {
        Nearest,
        Linear,
    };

    enum class TextureWrapping: uint8
    {
        Repeat,
        MirroredRepeat,
        ClampToEdge,
        ClampToBorder
    };

    enum class TextureFormat: uint8
    {
        R8,
        RGB8,
        RGBA8,
        Depth,
        Depth24Stencil8
    };

    enum class TextureChannel: uint8
    {
        Red,
        Green,
        Blue,
        Alpha
    };

    enum class TextureSwizzleValue: uint8
    {
        Zero,
        One,
        Red,
        Green,
        Blue,
        Alpha
    };


    class Texture
    {
        DEFINE_VIRTUAL_LOG_CATEGORY(Texture)

        public:
            Texture() = default;
            virtual ~Texture() {};

            NO_DISCARD FORCEINLINE virtual int32 GetWidth() = 0;
            NO_DISCARD FORCEINLINE virtual int32 GetHeight() = 0;

            virtual void Bind(uint32 InTextureSlot) const = 0;
            virtual void UnBind() const = 0;

            virtual void SetMinFiltering(TextureMinFiltering InMinFiltering) = 0;
            virtual void SetMagFiltering(TextureMagFiltering InMagFiltering) = 0;
    };
}