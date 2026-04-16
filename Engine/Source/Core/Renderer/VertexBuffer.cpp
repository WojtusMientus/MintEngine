
#include "Core/Renderer/VertexBuffer.h"
#include "glad/glad.h"


namespace Mint::Core
{
    VertexBuffer::VertexBuffer()
    {
    }

    VertexBuffer::~VertexBuffer()
    {
        glDeleteBuffers(1, &m_VertexBufferID);
    }

    void VertexBuffer::InitBuffer(const float32* InVertexData, uint32 InVertexDataCount)
    {
        m_VertexCount = InVertexDataCount;

        glGenBuffers(1, &m_VertexBufferID);
        glBindBuffer(GL_ARRAY_BUFFER, m_VertexBufferID);
        glBufferData(GL_ARRAY_BUFFER, m_VertexCount * sizeof(float32), InVertexData, GL_STATIC_DRAW);
    }

    void VertexBuffer::Bind() const
    {
        glBindBuffer(GL_ARRAY_BUFFER, m_VertexBufferID);
    }

    void VertexBuffer::Unbind() const
    {
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }
}
