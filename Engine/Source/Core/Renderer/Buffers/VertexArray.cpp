
#include "Core/Renderer/Buffers/VertexArray.h"
#include "../../../../Include/Core/Renderer/Vertex.h"
#include "Core/Renderer/Buffers/VertexBuffer.h"
#include "glad/glad.h"


namespace Mint::Core
{
    VertexArray::VertexArray()
    {
    }

    VertexArray::~VertexArray()
    {
        glDeleteVertexArrays(1, &m_VertexArrayID);
    }

    void VertexArray::BindBuffers(const TSharedPtr<VertexBuffer> &InVertexBuffer,
        const TSharedPtr<IndexBuffer> &InIndexBuffer)
    {
        Bind();
        m_VertexBuffer = InVertexBuffer;
        m_IndexBuffer = InIndexBuffer;

        m_VertexBuffer->Bind();
        m_IndexBuffer->Bind();

        BindVertexAttributes();
    }

    void VertexArray::InitBuffer()
    {
        glGenVertexArrays(1, &m_VertexArrayID);
        Bind();
    }

    void VertexArray::Bind() const
    {
        glBindVertexArray(m_VertexArrayID);
    }

    void VertexArray::Unbind() const
    {
        glBindVertexArray(0);
    }

    void VertexArray::BindVertexAttributes()
    {
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
            (void*)0);

        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
            (void*)offsetof(Vertex, Normal));

        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
            (void*)offsetof(Vertex, TexCoords));
    }
}
