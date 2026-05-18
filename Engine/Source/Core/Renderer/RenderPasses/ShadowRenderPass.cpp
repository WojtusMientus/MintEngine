
#include "Core/Renderer/RenderPasses/ShadowRenderPass.h"

#include "Core/Assets/Shaders/ShaderUtils.h"
#include "Core/Assets/Shaders/Management/ShaderLoader.h"
#include "Core/Assets/Shaders/Management/ShaderMetaData.h"
#include "Core/Camera/CameraUtils.h"
#include "Core/Renderer/Renderer.h"
#include "Core/Renderer/Light/LightManager.h"
#include "Core/Renderer/Utilities/FrameBufferUtils.h"


namespace Mint::Core
{
    ShadowRenderPass::~ShadowRenderPass() {}

    void ShadowRenderPass::Init(int32 InStartWidth, int32 InStartHeight)
    {
        const FrameBufferInitData InitShadowFrameBufferData =
            FrameBufferUtils::CreateShadowFrameBufferInitData(m_ShadowSettings.Resolution, m_ShadowSettings.Resolution);

        m_ShadowFrameBuffer.InitBuffer(InitShadowFrameBufferData);
        m_ShadowFrameBuffer.DisableColorBufferReadWrite();

        InitializeShadowTexture();
        InitializeShadowShader();
    }

    void ShadowRenderPass::ExecutePass(RenderContext& InOutRenderContext)
    {
        ShadowContext& ShadowContext = InOutRenderContext.ShadowContext;
        ResetShadowContextData(ShadowContext);

        if (!LightManager::Get().CanMainLightCastShadows())
        {
            return;
        }

        m_ShadowFrameBuffer.Bind();
        m_ShadowFrameBuffer.SetViewportSizeToMatchFramebuffer();

        Renderer& MainRenderer = Renderer::Get();

        MainRenderer.EnableDepthTest();
        MainRenderer.ClearDepth();

        MainRenderer.DisableStencilTest();

        MainRenderer.EnableCulling();
        MainRenderer.CullFrontFace();

        UpdateShadowContextData(ShadowContext);
        MainRenderer.RenderSceneDepth(m_ShadowShader.get());
        ShadowContext.MainLightShadowData.HasShadowMap = true;

        m_ShadowFrameBuffer.Unbind();
    }

    void ShadowRenderPass::InitializeShadowTexture()
    {
        Texture2D* RawTextureAttachment = m_ShadowFrameBuffer.GetTextureAttachmentRaw();

        if (IsValidRaw(RawTextureAttachment))
        {
            RawTextureAttachment->SetChannelSwizzle(TextureChannel::Red, TextureSwizzleValue::Red);
            RawTextureAttachment->SetChannelSwizzle(TextureChannel::Green, TextureSwizzleValue::Red);
            RawTextureAttachment->SetChannelSwizzle(TextureChannel::Blue, TextureSwizzleValue::Red);
            RawTextureAttachment->SetChannelSwizzle(TextureChannel::Alpha, TextureSwizzleValue::One);

            RawTextureAttachment->SetBorderColor(Color::White);
        }
    }

    void ShadowRenderPass::InitializeShadowShader()
    {
        ShaderMetaData ShadowShaderMetaData = ShaderUtils::CreateShadowPassShaderMetaData();
        m_ShadowShader = ShaderLoader::LoadShader(ShadowShaderMetaData);
    }

    void ShadowRenderPass::ResetShadowContextData(ShadowContext& InOutShadowContext)
    {
        InOutShadowContext.MainLightShadowData = MainLightShadowData();
    }

    void ShadowRenderPass::UpdateShadowContextData(ShadowContext& InOutShadowContext)
    {
        InOutShadowContext.MainLightShadowData.LightViewProjectionMat = CalculateDirectionalLightViewProjectionMatrix();
        InOutShadowContext.MainLightShadowData.ShadowBias = m_ShadowSettings.Bias;
        InOutShadowContext.MainLightShadowData.RadiusPCF = m_ShadowSettings.RadiusPCF;
        InOutShadowContext.MainLightShadowData.RadiusSquared = Math::Pow((2 * m_ShadowSettings.RadiusPCF) + 1, 2);

        InOutShadowContext.MainLightShadowData.ShadowMapTextureID = m_ShadowFrameBuffer.GetTextureAttachmentID();
    }

    Matrix4 ShadowRenderPass::CalculateDirectionalLightViewProjectionMatrix() const
    {
        Vector3 LightDirection = LightManager::Get().GetCurrentDirectionalLightForward();
        Vector3 LightPosition = -LightDirection * m_ShadowSettings.DistanceFromCenter;

        Matrix4 ViewLightMatrix = Math::LookAt(LightPosition, Vec3::Zero, Vec3::Up);

        Matrix4 OrthoLightProjection = CameraUtils::GetOrthographicProjectionMatrix(m_ShadowSettings.OrthoHalfSize,
            m_ShadowSettings.NearPlane, m_ShadowSettings.FarPlane);

        return OrthoLightProjection * ViewLightMatrix;
    }
}
