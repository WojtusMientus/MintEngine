#pragma once

#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class IndexBuffer
    {
        DEFINE_LOG_CATEGORY(IndexBuffer)

        public:
            IndexBuffer();
            ~IndexBuffer();

            void InitBuffer(const uint32* InIndexData, uint32 InIndexDataCount);
            void Bind() const;
            void Unbind() const;

            NO_DISCARD FORCEINLINE uint32 GetCount() {return m_IndexBufferCount; }

        private:

            uint32 m_IndexBufferID = 0;
            uint32 m_IndexBufferCount = 0;
    };
}