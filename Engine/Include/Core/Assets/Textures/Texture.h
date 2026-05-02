#pragma once

#include "Core/Utilities/Core.h"

namespace Mint::Core
{
    class Texture
    {
        DEFINE_VIRTUAL_LOG_CATEGORY(Texture)

        public:
            Texture() = default;
            virtual ~Texture() {};

            NO_DISCARD FORCEINLINE virtual uint32 GetWidth() = 0;
            NO_DISCARD FORCEINLINE virtual uint32 GetHeight() = 0;

            virtual void Bind(uint32 InTextureSlot) const = 0;
    };
}