#pragma once

#include "RenderPass.h"
#include "Core/Renderer/Buffers/FrameBuffer.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class SceneRenderPass: public IRenderPass
    {
        public:
            ~SceneRenderPass() override;

            void Init(int32 InStartWidth, int32 InStartHeight) override;
            void Resize(int32 InWidth, int32 InHeight) override;
            void ExecutePass(RenderContext& InOutRenderContext) override;

        private:

            FrameBuffer m_SceneFrameBuffer = FrameBuffer();
    };
}