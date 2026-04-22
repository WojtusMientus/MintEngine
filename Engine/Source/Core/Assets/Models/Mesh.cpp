
#include "Core/Assets/Models/Mesh.h"

#include "Core/Assets/Shaders/Shader.h"


namespace Mint::Core
{
    void Mesh::InitMesh(const MeshInitData& InInitMeshData)
    {
        m_VertexArrays = std::make_shared<VertexArray>();
        m_VertexBuffer = std::make_shared<VertexBuffer>();
        m_IndexBuffer = std::make_shared<IndexBuffer>();

        m_VertexArrays->InitBuffer();
        m_VertexBuffer->InitBuffer(InInitMeshData.Vertices);
        m_IndexBuffer->InitBuffer(InInitMeshData.Indices);

        m_VertexArrays->BindBuffers(m_VertexBuffer, m_IndexBuffer);
    }

    void Mesh::BindMesh()
    {
        m_VertexArrays->Bind();
    }

    void Mesh::BindMesh() const
    {
        m_VertexArrays->Bind();
    }
}
