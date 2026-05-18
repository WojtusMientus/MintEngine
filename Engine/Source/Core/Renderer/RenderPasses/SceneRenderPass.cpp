
#include "Core/Renderer/RenderPasses/SceneRenderPass.h"
#include "Core/Renderer/Renderer.h"
#include "Core/Renderer/Utilities/FrameBufferUtils.h"


namespace Mint::Core
{
    SceneRenderPass::~SceneRenderPass() {}

    void SceneRenderPass::Init(int32 InStartWidth, int32 InStartHeight)
    {
        const FrameBufferInitData InitSceneFrameBufferData =
            FrameBufferUtils::CreateSceneFrameBufferInitData(InStartWidth, InStartHeight);
        m_SceneFrameBuffer.InitBuffer(InitSceneFrameBufferData);
    }

    void SceneRenderPass::Resize(int32 InWidth, int32 InHeight)
    {
        m_SceneFrameBuffer.Resize(InWidth, InHeight);
    }

    void SceneRenderPass::ExecutePass(RenderContext& InOutRenderContext)
    {
        m_SceneFrameBuffer.Bind();
        m_SceneFrameBuffer.SetViewportSizeToMatchFramebuffer();

        Renderer& MainRenderer = Renderer::Get();

        MainRenderer.EnableDepthTest();
        MainRenderer.EnableStencilTest();

        MainRenderer.EnableCulling();
        MainRenderer.CullBackFace();

        MainRenderer.SetClearColor(Vector4(0.1f, 0.1f, 0.1f, 1.0f));
        MainRenderer.ClearColorDepthStencil();

        MainRenderer.RenderScene();
        InOutRenderContext.FrameContext.SceneColorTextureID = m_SceneFrameBuffer.GetTextureAttachmentID();

        m_SceneFrameBuffer.Unbind();
    }
}
