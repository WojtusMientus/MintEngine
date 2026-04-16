#pragma once

#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class VertexBuffer;
    class IndexBuffer;

    class VertexArray
    {
        DEFINE_LOG_CATEGORY(VertexArray)

        public:
            VertexArray();
            ~VertexArray();

            void BindBuffers(const TSharedPtr<VertexBuffer>& InVertexBuffer, const TSharedPtr<IndexBuffer>& InIndexBuffer);
            NO_DISCARD uint32 GetIndexCount();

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