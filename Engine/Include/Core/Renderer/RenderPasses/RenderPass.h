#pragma once

#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    struct RenderContext;

    class IRenderPass
    {
        public:
            virtual ~IRenderPass() = default;

            virtual void Init(int32 InStartWidth, int32 InStartHeight) = 0;
            virtual void Resize(int32 InWidth, int32 InHeight) {}
            virtual void ExecutePass(RenderContext& InOutRenderContext) = 0;
    };
}