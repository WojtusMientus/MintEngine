#pragma once

#include "../../Renderer/Utilities/Vertex.h"
#include "Core/Renderer/Buffers/IndexBuffer.h"
#include "Core/Renderer/Buffers/VertexArray.h"
#include "Core/Renderer/Buffers/VertexBuffer.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{

    struct MeshInitData
    {
        TArray<Vertex> Vertices;
        TArray<uint32> Indices;
    };

    class Shader;

    class Mesh
    {
        DEFINE_LOG_CATEGORY(Mesh)

        public:
            Mesh() = default;
            ~Mesh() = default;

            void InitMesh(const MeshInitData& InInitMeshData);

            void BindMesh();
            void BindMesh() const;

            NO_DISCARD FORCEINLINE uint32 GetIndexCount() { return m_IndexBuffer->GetCount(); }
            NO_DISCARD FORCEINLINE uint32 GetIndexCount() const { return m_IndexBuffer->GetCount(); }

        private:

            TSharedPtr<VertexArray> m_VertexArrays;
            TSharedPtr<VertexBuffer> m_VertexBuffer;
            TSharedPtr<IndexBuffer> m_IndexBuffer;
    };
}