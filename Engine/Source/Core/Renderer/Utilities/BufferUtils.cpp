
#include "Core/Renderer/Utilities/BufferUtils.h"
#include "glad/glad.h"


namespace Mint::Core
{
    uint32 BufferUtils::ConvertToInternalFormatInternal(RenderBufferType InFormat)
    {
        switch (InFormat)
        {
            case RenderBufferType::None: break;
            case RenderBufferType::Depth: return GL_DEPTH_COMPONENT;
            case RenderBufferType::DepthStencil: return GL_DEPTH24_STENCIL8;
        }
        ASSERT_MESSAGE(false, "BufferUtils::ConvertToInternalFormatInternal: Invalid BufferType");
        return 0;
    }
}
