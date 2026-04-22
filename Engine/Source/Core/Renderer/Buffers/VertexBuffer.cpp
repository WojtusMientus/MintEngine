
#include "Core/Renderer/Buffers/VertexBuffer.h"
#include "../../../../Include/Core/Renderer/Vertex.h"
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

    void VertexBuffer::InitBuffer(const TArray<Vertex>& InVertexData)
    {
        glGenBuffers(1, &m_VertexBufferID);
        glBindBuffer(GL_ARRAY_BUFFER, m_VertexBufferID);
        glBufferData(GL_ARRAY_BUFFER, InVertexData.GetDataSizeInBytes(), &InVertexData[0], GL_STATIC_DRAW);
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
