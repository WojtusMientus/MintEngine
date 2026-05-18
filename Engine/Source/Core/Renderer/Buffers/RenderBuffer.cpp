
#include "Core/Renderer/Buffers/RenderBuffer.h"
#include "Core/Renderer/Utilities/BufferUtils.h"
#include "glad/glad.h"


namespace Mint::Core
{
    RenderBuffer::~RenderBuffer()
    {
        glDeleteRenderbuffers(1, &m_RenderBufferID);
    }

    void RenderBuffer::InitBuffer(const RenderBufferInitData& InBufferInitData)
    {
        if (InBufferInitData.BufferType == RenderBufferType::None)
        {
            return;
        }

        glGenRenderbuffers(1, &m_RenderBufferID);
        glBindRenderbuffer(GL_RENDERBUFFER, m_RenderBufferID);

        m_Width = InBufferInitData.Width;
        m_Height = InBufferInitData.Height;
        m_BufferType = InBufferInitData.BufferType;

        int32 InternalFormat = BufferUtils::ConvertToInternalFormatInternal(InBufferInitData.BufferType);
        glRenderbufferStorage(GL_RENDERBUFFER, InternalFormat, m_Width, m_Height);

        glBindRenderbuffer( GL_RENDERBUFFER, 0 );
    }

    void RenderBuffer::Bind() const
    {
        glBindRenderbuffer(GL_RENDERBUFFER, m_RenderBufferID);
    }

    void RenderBuffer::Unbind() const
    {
        glBindRenderbuffer(GL_RENDERBUFFER, 0);
    }

    void RenderBuffer::Resize(int32 InWidth, int32 InHeight)
    {
        if ((m_Width == InWidth && m_Height == InHeight) || InWidth == 0 || InHeight == 0)
        {
            return;
        }

        m_Width = InWidth;
        m_Height = InHeight;
        int32 InternalFormat = BufferUtils::ConvertToInternalFormatInternal(m_BufferType);

        glBindRenderbuffer(GL_RENDERBUFFER, m_RenderBufferID);
        glRenderbufferStorage(GL_RENDERBUFFER, InternalFormat, m_Width, m_Height);
        glBindRenderbuffer(GL_RENDERBUFFER, 0);
    }
}
