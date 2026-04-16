#pragma once

#include "Core/Utilities/Core.h"

struct GLFWwindow;


namespace Mint::Core
{
    class RenderingContext
    {
        public:
            RenderingContext() = delete;
            RenderingContext(GLFWwindow* InWindow);
            ~RenderingContext() = default;

            void Init();
            void SwapBuffers();

        private:

            GLFWwindow* m_WindowHandle = nullptr;
    };
}