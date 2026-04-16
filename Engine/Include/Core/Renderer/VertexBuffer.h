#pragma once

#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class VertexBuffer
    {
        DEFINE_LOG_CATEGORY(VertexBuffer)

        public:
            VertexBuffer();
            ~VertexBuffer();

            void InitBuffer(const float32* InVertexData, uint32 InVertexDataCount);
            void Bind() const;
            void Unbind() const;

        private:

            uint32 m_VertexBufferID = 0;
            uint32 m_VertexCount = 0;
    };
}