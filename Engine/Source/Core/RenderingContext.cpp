
#include "Core/RenderingContext.h"
#include "glad/glad.h"
#include "glfw/glfw3.h"

namespace Mint::Core
{
    RenderingContext::RenderingContext(GLFWwindow* InWindow): m_WindowHandle(InWindow)
    {
        CHECK(InWindow != nullptr);
    }

    void RenderingContext::Init()
    {
        glfwMakeContextCurrent(m_WindowHandle);
        const int32 InitializationSuccessGLAD = gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
        CHECK_MESSAGE(InitializationSuccessGLAD != GLFW_FALSE, "{}", "Could not initialize GLAD!");
    }

    void RenderingContext::SwapBuffers()
    {
        glfwSwapBuffers(m_WindowHandle);
    }
}
