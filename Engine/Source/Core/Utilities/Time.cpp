
#include "Core/Utilities/Time.h"
#include "glfw/glfw3.h"


namespace Mint::Core
{
    void Time::Init()
    {
        m_DeltaTime = 0.0f;
        m_LastFrameTime = 0.0f;
    }

    void Time::PreUpdate()
    {
        const float CurrentTime = glfwGetTime();
        m_DeltaTime = CurrentTime - m_LastFrameTime;
        m_LastFrameTime = CurrentTime;
    }
}
