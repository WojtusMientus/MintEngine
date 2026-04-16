
#include "Core/Renderer/VertexArray.h"
#include "Core/Renderer/IndexBuffer.h"
#include "Core/Renderer/VertexBuffer.h"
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

    uint32 VertexArray::GetIndexCount()
    {
        return m_IndexBuffer->GetCount();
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
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float32), nullptr);
        glEnableVertexAttribArray(0);
    }
}
