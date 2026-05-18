
#include "Core/Renderer/Buffers/FrameBuffer.h"

#include "Core/Game/Object/ObjectUtils.h"
#include "Core/Renderer/Utilities/FrameBufferUtils.h"
#include "glad/glad.h"


namespace Mint::Core
{
    FrameBuffer::~FrameBuffer()
    {
        glDeleteFramebuffers(1, &m_FrameBufferID);
    }

    void FrameBuffer::InitBuffer(const FrameBufferInitData& InFrameBufferData)
    {
        glGenFramebuffers(1, &m_FrameBufferID);
        glBindFramebuffer(GL_FRAMEBUFFER, m_FrameBufferID);

        m_Width = InFrameBufferData.Width;
        m_Height = InFrameBufferData.Height;

        CreateTextureAttachment(InFrameBufferData);
        CreateRenderBufferAttachment(InFrameBufferData);
        HandleFrameBufferStatusError();

        if (IsValidRaw(m_AttachedRenderedTexture.get()))
        {
            m_AttachedRenderedTexture->UnBind();
        }
        if (IsValidRaw(m_AttachedRenderBuffer.get()))
        {
            m_AttachedRenderBuffer->Unbind();
        }
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    void FrameBuffer::Bind() const
    {
        glBindFramebuffer(GL_FRAMEBUFFER, m_FrameBufferID);
    }

    void FrameBuffer::Unbind() const
    {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    void FrameBuffer::SetViewportSizeToMatchFramebuffer()
    {
        glViewport(0, 0, m_Width, m_Height);
    }

    void FrameBuffer::CreateTextureAttachment(const FrameBufferInitData& InFrameBufferData)
    {
        if (!InFrameBufferData.HasTextureAttachment)
        {
            return;
        }

        m_AttachedRenderedTexture = std::make_unique<Texture2D>();
        m_AttachedRenderedTexture->Init(InFrameBufferData.TextureAttachment);

        m_AttachedRenderedTexture->Bind(0);

        uint32 AttachmentFormat =  FrameBufferUtils::ConvertToTextureAttachmentTypeInternal(InFrameBufferData.TextureAttachment.Format);

        glFramebufferTexture2D(GL_FRAMEBUFFER, AttachmentFormat, GL_TEXTURE_2D,
            m_AttachedRenderedTexture->GetRendererID(), 0);

        if (InFrameBufferData.TextureAttachment.Format == TextureFormat::Depth)
        {
            glDrawBuffer(GL_NONE);
            glReadBuffer(GL_NONE);
        }
    }

    void FrameBuffer::CreateRenderBufferAttachment(const FrameBufferInitData& InFrameBufferData)
    {
        if (!InFrameBufferData.HasRenderBufferAttachment)
        {
            return;
        }

        RenderBufferInitData RenderBufferInitData;

        RenderBufferInitData.Width = InFrameBufferData.Width;
        RenderBufferInitData.Height = InFrameBufferData.Height;
        RenderBufferInitData.BufferType = InFrameBufferData.RenderBufferAttachment;

        m_AttachedRenderBuffer = std::make_unique<RenderBuffer>();
        m_AttachedRenderBuffer->InitBuffer(RenderBufferInitData);
        m_AttachedRenderBuffer->Bind();

        uint32 AttachmentFormat =  FrameBufferUtils::ConvertToBufferAttachmentTypeInternal(InFrameBufferData.RenderBufferAttachment);

        glFramebufferRenderbuffer(GL_FRAMEBUFFER, AttachmentFormat, GL_RENDERBUFFER,
            m_AttachedRenderBuffer->GetRendererID());
    }

    void FrameBuffer::HandleFrameBufferStatusError()
    {
        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        {
            CHECK_MESSAGE(false, "Framebuffer is not complete!");
            glBindFramebuffer(GL_FRAMEBUFFER, 0);
        }
    }

    void FrameBuffer::Resize(int32 InWidth, int32 InHeight)
    {
        if ((m_Width == InWidth && m_Height == InHeight) || InWidth == 0 || InHeight == 0)
        {
            return;
        }
        glBindFramebuffer(GL_FRAMEBUFFER, m_FrameBufferID);

        m_Width = InWidth;
        m_Height = InHeight;

        if (IsValidRaw(m_AttachedRenderedTexture.get()))
        {
            m_AttachedRenderedTexture->Resize(InWidth, InHeight);
        }
        if (IsValidRaw(m_AttachedRenderBuffer.get()))
        {
            m_AttachedRenderBuffer->Resize(InWidth, InHeight);
        }

        HandleFrameBufferStatusError();
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    void FrameBuffer::DisableColorBufferReadWrite()
    {
        glBindFramebuffer(GL_FRAMEBUFFER, m_FrameBufferID);

        glDrawBuffer(GL_NONE);
        glReadBuffer(GL_NONE);

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }
}
