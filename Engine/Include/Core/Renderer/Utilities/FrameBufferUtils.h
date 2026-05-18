#pragma once


#include "Core/Assets/Textures/Texture.h"
#include "Core/Renderer/Buffers/RenderBuffer.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    struct Texture2DInitData;
    struct FrameBufferInitData;

    struct FrameBufferUtils
    {
        static Texture2DInitData CreateColorTextureAttachmentData(int32 InWidth, int32 InHeight);
        static Texture2DInitData CreateDepthTextureAttachmentData(int32 InWidth, int32 InHeight);

        static uint32 ConvertToTextureAttachmentTypeInternal(TextureFormat InFormat);
        static uint32 ConvertToBufferAttachmentTypeInternal(RenderBufferType InBufferType);

        static FrameBufferInitData CreateSceneFrameBufferInitData(int32 InWidth, int32 InHeight);
        static FrameBufferInitData CreateShadowFrameBufferInitData(int32 InWidth, int32 InHeight);
    };
}