#pragma once

#include "Core/Renderer/Buffers/IndexBuffer.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class IndexBuffer;
    class VertexBuffer;
    class VertexArray;

    class FullScreenQuad
    {
        public:
            FullScreenQuad() = default;
            ~FullScreenQuad() = default;

            void Init();
            void Bind();
            void Unbind();

            NO_DISCARD FORCEINLINE uint32 GetIndexCount() { return m_IndexBuffer->GetCount(); }
            NO_DISCARD FORCEINLINE uint32 GetIndexCount() const { return m_IndexBuffer->GetCount(); }

        private:

            TSharedPtr<VertexArray> m_VertexArrays;
            TSharedPtr<VertexBuffer> m_VertexBuffer;
            TSharedPtr<IndexBuffer> m_IndexBuffer;
    };
}