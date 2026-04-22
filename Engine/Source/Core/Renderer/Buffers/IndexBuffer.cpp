
#include "Core/Renderer/Buffers/IndexBuffer.h"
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

    void IndexBuffer::InitBuffer(const TArray<uint32>& InIndexData)
    {
        m_IndexBufferCount = InIndexData.Num();

        glGenBuffers(1, &m_IndexBufferID);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_IndexBufferID);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, InIndexData.GetDataSizeInBytes(), &InIndexData[0], GL_STATIC_DRAW);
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
