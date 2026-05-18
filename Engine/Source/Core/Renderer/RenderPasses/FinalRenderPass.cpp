
#include "Core/Renderer/RenderPasses/FinalRenderPass.h"
#include "imgui_impl_opengl3_loader.h"
#include "Core/Assets/Shaders/ShaderUtils.h"
#include "Core/Assets/Shaders/Management/ShaderLoader.h"
#include "Core/Game/Object/ObjectUtils.h"
#include "Core/Renderer/Renderer.h"


namespace Mint::Core
{
    FinalRenderPass::~FinalRenderPass() {}

    void FinalRenderPass::Init(int32 InStartWidth, int32 InStartHeight)
    {
        ShaderMetaData ScreenQuadMetaData = ShaderUtils::CreateFinalScenePassShaderMetaData();
        m_QuadShader = ShaderLoader::LoadShader(ScreenQuadMetaData);

        m_ScreenQuad.Init();
    }

    void FinalRenderPass::ExecutePass(RenderContext& InOutRenderContext)
    {
        if (!IsValidRaw(m_QuadShader.get()))
        {
            return;
        }

        Renderer& MainRenderer = Renderer::Get();

        MainRenderer.BindDefaultFrameBuffer();
        // MainRenderer.SetFullWindowViewport();

        MainRenderer.SetClearColor(Vector4(Color::Black, 1.0f));
        MainRenderer.ClearColor();

        // MainRenderer.SetViewportWithAspectRatio();

        MainRenderer.DisableCulling();
        MainRenderer.DisableDepthTest();
        MainRenderer.DisableStencilTest();

        m_QuadShader->Use();
        // m_QuadShader->UploadUniforms(MainRenderer.GetSceneContext());

        m_ScreenQuad.Bind();
        glDrawElements(GL_TRIANGLES, m_ScreenQuad.GetIndexCount(), GL_UNSIGNED_INT, nullptr);
        m_ScreenQuad.Unbind();
    }
}
