#pragma once

#include "Core/Utilities/Core.h"
#include "Core/Renderer/Buffers/IndexBuffer.h"

namespace Mint::Core
{
    class VertexBuffer;
    class IndexBuffer;

    class VertexArray
    {
        DEFINE_LOG_CATEGORY(VertexArray)

        public:
            VertexArray() = default;
            ~VertexArray();

            void BindBuffers(const TSharedPtr<VertexBuffer>& InVertexBuffer, const TSharedPtr<IndexBuffer>& InIndexBuffer);

            NO_DISCARD FORCEINLINE uint32 GetIndexCount() { return m_IndexBuffer->GetCount(); }
            NO_DISCARD FORCEINLINE uint32 GetIndexCount() const { return m_IndexBuffer->GetCount(); }

            void InitBuffer();
            void Bind() const;
            void Unbind() const;

        private:

            void BindVertexAttributes();

            uint32 m_VertexArrayID = 0;
            TSharedPtr<VertexBuffer> m_VertexBuffer;
            TSharedPtr<IndexBuffer> m_IndexBuffer;
    };
}