#pragma once

#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    struct Vertex;

    class VertexBuffer
    {
        DEFINE_LOG_CATEGORY(VertexBuffer)

        public:
            VertexBuffer() = default;
            ~VertexBuffer();

            void InitBuffer(const TArray<Vertex>& InVertexData);
            void Bind() const;
            void Unbind() const;

        private:

            uint32 m_VertexBufferID = 0;
    };
}