
#include "Core/Renderer/IndexBuffer.h"
#include "glad/glad.h"


namespace Mint::Core
{
    IndexBuffer::IndexBuffer()
    {
    }

    IndexBuffer::~IndexBuffer()
    {
        glDeleteBuffers(1, &m_IndexBufferID);
    }

    void IndexBuffer::InitBuffer(const uint32* InIndexData, uint32 InIndexDataCount)
    {
        m_IndexBufferCount = InIndexDataCount;

        glGenBuffers(1, &m_IndexBufferID);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_IndexBufferID);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_IndexBufferCount * sizeof(uint32), InIndexData, GL_STATIC_DRAW);
    }

    void IndexBuffer::Bind() const
    {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_IndexBufferID);
    }

    void IndexBuffer::Unbind() const
    {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    }
}
