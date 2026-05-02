
#include "Core/Window.h"
#include "glad/glad.h"
#include "glfw/glfw3.h"


namespace Mint::Core
{
    Window::Window(const WindowProperties& InWindowProperties): m_WindowProperties(InWindowProperties)
    {
    }

    void Window::SetVsync(bool InVsync)
    {
        m_WindowProperties.bVsync = InVsync;
        glfwSwapInterval(m_WindowProperties.bVsync ? 1 : 0);
    }

    void Window::SetCursorEnabled(bool InEnabled)
    {
        if (m_IsCursorEnabled == InEnabled)
        {
            return;
        }

        m_IsCursorEnabled = InEnabled;

        if (InEnabled)
            { EnableCursor(); }
        else
            { DisableCursor(); }

        OnCursorVisibility.Broadcast(m_IsCursorEnabled);
    }

    void Window::RequestInitialInputPoll()
    {
        PollEvents();
    }

    void Window::Init()
    {
        const int32 InitializationSuccessGLFW = glfwInit();
        CHECK_MESSAGE(InitializationSuccessGLFW != GLFW_FALSE, "{}", "Could not initialize GLFW!");

        CreateGLFWWindow();

        glfwMakeContextCurrent(m_MainWindow);
        const int32 InitializationSuccessGLAD = gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
        CHECK_MESSAGE(InitializationSuccessGLAD != GLFW_FALSE, "{}", "Could not initialize GLAD!");

        SetInitialWindowPosition();

        glfwSetWindowUserPointer(m_MainWindow, this);
        SetVsync(m_WindowProperties.bVsync);
        MT_LOG_INFO("Init");

        BindGLFWCallbacks();
    }

    void Window::Update(float32 InDeltaTime)
    {
        PollEvents();
    }

    void Window::PostUpdate()
    {
        glfwSwapBuffers(m_MainWindow);
    }

    void Window::Shutdown()
    {
        glfwDestroyWindow(m_MainWindow);
        glfwTerminate();
    }

    void Window::PollEvents()
    {
        glfwPollEvents();
    }

    void Window::CreateGLFWWindow()
    {
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_SAMPLES, 4);

        m_MainWindow = glfwCreateWindow(static_cast<int>(m_WindowProperties.ResolutionWidth),
        static_cast<int>(m_WindowProperties.ResolutionHeight),
        m_WindowProperties.Title.c_str(),nullptr, nullptr);

        CHECK_MESSAGE(m_MainWindow != nullptr, "{}", "Could not create window!");
    }

    void Window::SetInitialWindowPosition()
    {
        m_MainMonitor = glfwGetPrimaryMonitor();
        const GLFWvidmode* VideoMode = glfwGetVideoMode(m_MainMonitor);

        const int32 WindowPositionX = (VideoMode->width - m_WindowProperties.ResolutionWidth) / 2;
        const int32 WindowPositionY = (VideoMode->height - m_WindowProperties.ResolutionHeight) / 2;

        glfwSetWindowPos(m_MainWindow, WindowPositionX, WindowPositionY);
    }

    void Window::BindGLFWCallbacks() const
    {
        glfwSetErrorCallback(&Window::OnGLFWError);

        glfwSetWindowSizeCallback(m_MainWindow, &Window::OnWindowResizeCallback);
        glfwSetWindowCloseCallback(m_MainWindow, &Window::OnWindowClosedCallback);
        glfwSetWindowIconifyCallback(m_MainWindow, &Window::OnWindowIconifyCallback);

        glfwSetKeyCallback(m_MainWindow, &Window::OnKeyCallback);
        glfwSetCharCallback(m_MainWindow, &Window::OnCharCallback);

        glfwSetMouseButtonCallback(m_MainWindow, &Window::OnMouseButtonCallback);
        glfwSetScrollCallback(m_MainWindow, &Window::OnScrollCallback);
        glfwSetCursorPosCallback(m_MainWindow, &Window::OnCursorPositionCallback);
    }

    void Window::OnGLFWError(int32 InErrorCode, const char *InErrorDescription)
    {
        MT_LOG_ERROR_RAW("[GLFW] Error {}: {}", InErrorCode, InErrorDescription);
    }

    void Window::OnWindowResizeCallback(GLFWwindow*  InWindow, int32 InWidth, int32 InHeight)
    {
        Window& MainWindow = *(static_cast<Window*>(glfwGetWindowUserPointer(InWindow)));

        MainWindow.m_WindowProperties.ResolutionWidth = InWidth;
        MainWindow.m_WindowProperties.ResolutionHeight = InHeight;

        // float32 TargetResolution = 16.0f/9.0f;
        // float32 CurrentResolution = (float32)InWidth/InHeight;

        float32 StartX = 0, StartY = 0, EndWidth = InWidth, EndHeight = InHeight;

        // // Za szerokie
        // if (CurrentResolution > TargetResolution)
        // {
        //     StartY = 0.0f;
        //     EndHeight = InHeight;
        //
        //     EndWidth = TargetResolution * EndHeight;
        //     StartX = (InWidth - EndWidth) / 2;
        // }
        //
        // // Za Wysokie
        // else if (CurrentResolution < TargetResolution)
        // {
        //     StartX = 0.0f;
        //     EndWidth = InWidth;
        //
        //     EndHeight = EndWidth / TargetResolution;
        //     StartY = (InHeight - EndHeight) / 2;
        // }

        glViewport(StartX, StartY, EndWidth, EndHeight);
        MainWindow.OnWindowResize.Broadcast(InWidth, InHeight);
    }

    void Window::OnWindowClosedCallback(GLFWwindow* InWindow)
    {
        Window& MainWindow = *(static_cast<Window*>(glfwGetWindowUserPointer(InWindow)));
        MainWindow.OnWindowClosed.Broadcast();
    }

    void Window::OnWindowIconifyCallback(GLFWwindow* InWindow, int32 InIconified)
    {
        Window& MainWindow = *(static_cast<Window*>(glfwGetWindowUserPointer(InWindow)));
        MainWindow.OnWindowIconified.Broadcast(InIconified);
    }

    void Window::OnKeyCallback(GLFWwindow* InWindow, int32 InKey, int32 InScancode, int32 InAction, int32 InMods)
    {
        Window& MainWindow = *(static_cast<Window*>(glfwGetWindowUserPointer(InWindow)));
        MainWindow.OnKeyEvent.Broadcast(InKey, InScancode, InAction, InMods);
    }

    void Window::OnCharCallback(GLFWwindow* InWindow, uint32 InCodepoint)
    {
        Window& MainWindow = *(static_cast<Window*>(glfwGetWindowUserPointer(InWindow)));
        MainWindow.OnCharEvent.Broadcast(InCodepoint);
    }

    void Window::OnMouseButtonCallback(GLFWwindow* InWindow, int32 InButton, int32 InAction, int32 InMods)
    {
        Window& MainWindow = *(static_cast<Window*>(glfwGetWindowUserPointer(InWindow)));
        MainWindow.OnMouseButton.Broadcast(InButton, InAction, InMods);
    }

    void Window::OnScrollCallback(GLFWwindow* InWindow, float64 InOffsetX, float64 InOffsetY)
    {
        Window& MainWindow = *(static_cast<Window*>(glfwGetWindowUserPointer(InWindow)));
        MainWindow.OnMouseScrollEvent.Broadcast(InOffsetX, InOffsetY);
    }

    void Window::OnCursorPositionCallback(GLFWwindow* InWindow, float64 InPositionX, float64 InPositionY)
    {
        Window& MainWindow = *(static_cast<Window*>(glfwGetWindowUserPointer(InWindow)));
        MainWindow.OnMousePosition.Broadcast(InPositionX, InPositionY);
    }

    void Window::EnableCursor()
    {
        glfwSetInputMode(m_MainWindow, GLFW_RAW_MOUSE_MOTION, GLFW_FALSE);
        glfwSetInputMode(m_MainWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }

    void Window::DisableCursor()
    {
        if (glfwRawMouseMotionSupported())
        {
            glfwSetInputMode(m_MainWindow, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
        }

        glfwSetInputMode(m_MainWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }
}
