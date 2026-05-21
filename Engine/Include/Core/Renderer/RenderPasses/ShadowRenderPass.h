#pragma once

#include "RenderPass.h"
#include "Core/Assets/Shaders/Shader.h"
#include "Core/Renderer/Buffers/FrameBuffer.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    struct ShadowContext;

    struct DirectionalShadowSettings
    {
        uint32 Resolution = 2048;

        float32 DistanceFromCenter = 160.0f;

        float32 OrthoHalfSize = 100.0f;
        float32 NearPlane = 0.1f;
        float32 FarPlane = 240.0f;

        float32 Bias = -0.0005f;
        int32 RadiusPCF = 1;
    };


    class ShadowRenderPass: public IRenderPass
    {
        public:
            ~ShadowRenderPass() override;

            void Init(int32 InStartWidth, int32 InStartHeight) override;
            void ExecutePass(RenderContext& InOutRenderContext) override;

        private:

            void InitializeShadowTexture();
            void InitializeShadowShader();

            void ResetShadowContextData(ShadowContext& InOutShadowContext);
            void UpdateShadowContextData(ShadowContext& InOutShadowContext);

            NO_DISCARD Matrix4 CalculateDirectionalLightViewProjectionMatrix() const;


            FrameBuffer m_ShadowFrameBuffer = FrameBuffer();
            TUniquePtr<Shader> m_ShadowShader;

            DirectionalShadowSettings m_ShadowSettings = DirectionalShadowSettings();
    };
}