#pragma once

#include "RenderBuffer.h"
#include "Core/Assets/Textures/Texture2D.h"
#include "Core/Assets/Textures/Management/TextureMetaData.h"
#include "Core/Game/Object/ObjectUtils.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{

    struct FrameBufferInitData
    {
        int32 Width = 1600;
        int32 Height = 900;

        bool HasTextureAttachment = true;
        Texture2DInitData TextureAttachment;

        bool HasRenderBufferAttachment = true;
        RenderBufferType RenderBufferAttachment = RenderBufferType::DepthStencil;
    };


    class FrameBuffer
    {
        DEFINE_LOG_CATEGORY(FrameBuffer)

        public:
            FrameBuffer() = default;
            ~FrameBuffer();

            void InitBuffer(const FrameBufferInitData& InFrameBufferData);
            void Bind() const;
            void Unbind() const;

            void SetViewportSizeToMatchFramebuffer();

            void Resize(int32 InWidth, int32 InHeight);

            void DisableColorBufferReadWrite();

            NO_DISCARD FORCEINLINE int32 GetWidth() const { return m_Width; }
            NO_DISCARD FORCEINLINE int32 GetHeight() const { return m_Height; }

            NO_DISCARD FORCEINLINE Texture2D* GetTextureAttachmentRaw() const
                { return IsValidRaw(m_AttachedRenderedTexture.get()) ?m_AttachedRenderedTexture.get(): nullptr; }

            NO_DISCARD FORCEINLINE uint32 GetTextureAttachmentID() const
                { return IsValidRaw(m_AttachedRenderedTexture.get()) ? m_AttachedRenderedTexture->GetRendererID(): 0; }

            NO_DISCARD FORCEINLINE uint32 GetRendererID() const { return m_FrameBufferID; }

        private:

            void CreateTextureAttachment(const FrameBufferInitData& InFrameBufferData);
            void CreateRenderBufferAttachment(const FrameBufferInitData& InFrameBufferData);

            void HandleFrameBufferStatusError();

            uint32 m_FrameBufferID = 0;

            int32 m_Width;
            int32 m_Height;

            TUniquePtr<Texture2D> m_AttachedRenderedTexture = nullptr;
            TUniquePtr<RenderBuffer> m_AttachedRenderBuffer = nullptr;
    };
}