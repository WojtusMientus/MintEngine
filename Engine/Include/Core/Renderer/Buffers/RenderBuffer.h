#pragma once

#include "Core/Utilities/Core.h"


namespace Mint::Core
{

    enum class RenderBufferType: uint8
    {
        None,
        Depth,
        DepthStencil,
    };

    struct RenderBufferInitData
    {
        RenderBufferType BufferType;

        int32 Width;
        int32 Height;
    };


    class RenderBuffer
    {
        DEFINE_LOG_CATEGORY(RenderBuffer)

        public:
            RenderBuffer() = default;
            ~RenderBuffer();

            void InitBuffer(const RenderBufferInitData& InBufferInitData);
            void Bind() const;
            void Unbind() const;

            void Resize(int32 InWidth, int32 InHeight);

            NO_DISCARD FORCEINLINE uint32 GetRendererID() const { return m_RenderBufferID; }

        private:

            uint32 m_RenderBufferID = 0;

            uint32 m_Width = 0;
            uint32 m_Height = 0;
            RenderBufferType m_BufferType = RenderBufferType::None;
    };
}