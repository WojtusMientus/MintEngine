
#include "Core/Renderer/Utilities/FrameBufferUtils.h"
#include "Core/Assets/Textures/Texture2D.h"
#include "Core/Renderer/Buffers/FrameBuffer.h"
#include "glad/glad.h"


namespace Mint::Core
{
    Texture2DInitData FrameBufferUtils::CreateColorTextureAttachmentData(int32 InWidth, int32 InHeight)
    {
        Texture2DInitData ResultData;

        ResultData.TextureData = nullptr;

        ResultData.Width = InWidth;
        ResultData.Height = InHeight;

        ResultData.Format = TextureFormat::RGB8;

        ResultData.MinFilter = TextureMinFiltering::Linear;
        ResultData.MagFilter = TextureMagFiltering::Linear;

        ResultData.WrapS = TextureWrapping::ClampToEdge;
        ResultData.WrapT = TextureWrapping::ClampToEdge;

        ResultData.GenerateMipMaps = false;

        return ResultData;
    }

    Texture2DInitData FrameBufferUtils::CreateDepthTextureAttachmentData(int32 InWidth, int32 InHeight)
    {
        Texture2DInitData ResultData;

        ResultData.TextureData = nullptr;

        ResultData.Width = InWidth;
        ResultData.Height = InHeight;

        ResultData.Format = TextureFormat::Depth;

        ResultData.MinFilter = TextureMinFiltering::Nearest;
        ResultData.MagFilter = TextureMagFiltering::Nearest;

        ResultData.WrapS = TextureWrapping::ClampToBorder;
        ResultData.WrapT = TextureWrapping::ClampToBorder;

        ResultData.GenerateMipMaps = false;

        return ResultData;
    }

    uint32 FrameBufferUtils::ConvertToTextureAttachmentTypeInternal(TextureFormat InFormat)
    {
        switch (InFormat)
        {
            case TextureFormat::RGB8: return GL_COLOR_ATTACHMENT0;
            case TextureFormat::Depth: return GL_DEPTH_ATTACHMENT;
            case TextureFormat::Depth24Stencil8: return GL_DEPTH_STENCIL_ATTACHMENT;
            default: break;
        }
        ASSERT_MESSAGE(false, "FrameBufferUtils::ConvertToTextureAttachmentTypeInternal: Invalid TextureFormat");
        return 0;
    }

    uint32 FrameBufferUtils::ConvertToBufferAttachmentTypeInternal(RenderBufferType InBufferType)
    {
        switch (InBufferType)
        {
            case RenderBufferType::None: break;
            case RenderBufferType::Depth: return GL_DEPTH_ATTACHMENT;
            case RenderBufferType::DepthStencil: return GL_DEPTH_STENCIL_ATTACHMENT;
        }

        ASSERT_MESSAGE(false, "FrameBufferUtils::ConvertToAttachmentTypeInternal: Invalid RenderBufferType");
        return 0;
    }

    FrameBufferInitData FrameBufferUtils::CreateSceneFrameBufferInitData(int32 InWidth, int32 InHeight)
    {
        FrameBufferInitData ResultData;

        ResultData.Width = InWidth;
        ResultData.Height = InHeight;

        ResultData.HasTextureAttachment = true;
        ResultData.TextureAttachment = FrameBufferUtils::CreateColorTextureAttachmentData(InWidth, InHeight);

        ResultData.HasRenderBufferAttachment = true;
        ResultData.RenderBufferAttachment = RenderBufferType::DepthStencil;

        return ResultData;
    }

    FrameBufferInitData FrameBufferUtils::CreateShadowFrameBufferInitData(int32 InWidth, int32 InHeight)
    {
        FrameBufferInitData ResultData;

        ResultData.Width = InWidth;
        ResultData.Height = InHeight;

        ResultData.HasTextureAttachment = true;
        ResultData.TextureAttachment = FrameBufferUtils::CreateDepthTextureAttachmentData(InWidth, InHeight);

        ResultData.HasRenderBufferAttachment = false;
        ResultData.RenderBufferAttachment = RenderBufferType::None;

        return ResultData;
    }
}
