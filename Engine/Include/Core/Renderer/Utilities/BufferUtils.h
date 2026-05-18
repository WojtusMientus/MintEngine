#pragma once

#include "../Buffers/RenderBuffer.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    struct BufferUtils
    {
        static uint32 ConvertToInternalFormatInternal(RenderBufferType InFormat);
    };
}