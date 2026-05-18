#pragma once

#include "RenderPass.h"
#include "Core/Assets/Shaders/Shader.h"
#include "Core/Renderer/Utilities/FullScreenQuad.h"


namespace Mint::Core
{
    class Shader;

    class FinalRenderPass: public IRenderPass
    {
        public:
            ~FinalRenderPass() override;

            void Init(int32 InStartWidth, int32 InStartHeight) override;
            void ExecutePass(RenderContext& InOutRenderContext) override;

        private:

           TUniquePtr<Shader> m_QuadShader;
           FullScreenQuad m_ScreenQuad;
    };
}