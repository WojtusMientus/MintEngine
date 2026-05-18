
#include "Core/Renderer/Utilities/FullScreenQuad.h"
#include "Core/Renderer/Buffers/VertexArray.h"
#include "Core/Renderer/Buffers/VertexBuffer.h"
#include "Core/Renderer/Utilities/Vertex.h"


namespace Mint::Core
{
    void FullScreenQuad::Init()
    {
        m_VertexArrays = std::make_shared<VertexArray>();
        m_VertexBuffer = std::make_shared<VertexBuffer>();
        m_IndexBuffer = std::make_shared<IndexBuffer>();

        TArray<Vertex> QuadVertices = {
            {Vector3(-1.0, -1.0, 0.0), Vector3(0.0f, 0.0f, 1.0f), Vector2(0.0f, 0.0f)},
            {Vector3(1.0, -1.0, 0.0), Vector3(0.0f, 0.0f, 1.0f), Vector2(1.0f, 0.0f)},
            {Vector3(1.0, 1.0, 0.0), Vector3(0.0f, 0.0f, 1.0f), Vector2(1.0f, 1.0f)},
            {Vector3(-1.0, 1.0, 0.0), Vector3(0.0f, 0.0f, 1.0f), Vector2(0.0f, 1.0f)},
        };

        TArray<uint32> QuadIndices = { 0, 1, 2, 0, 2, 3};

        m_VertexArrays->InitBuffer();
        m_VertexBuffer->Bind();

        m_VertexBuffer->InitBuffer(QuadVertices);
        m_IndexBuffer->InitBuffer(QuadIndices);

        m_VertexArrays->BindBuffers(m_VertexBuffer, m_IndexBuffer);
    }

    void FullScreenQuad::Bind()
    {
        m_VertexArrays->Bind();
    }

    void FullScreenQuad::Unbind()
    {
        m_VertexArrays->Unbind();
    }
}
