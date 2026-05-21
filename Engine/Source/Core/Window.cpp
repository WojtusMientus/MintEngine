
#include "Core/Window.h"

#include "Core/Events/QueuedEvents/EventQueue.h"
#include "glad/glad.h"
#include "glfw/glfw3.h"


namespace Mint::Core
{
    Window::Window(const WindowProperties& InWindowProperties): m_WindowProperties(InWindowProperties) {}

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
        // SetInitialProperties();

        glfwMakeContextCurrent(m_MainWindow);
        const int32 InitializationSuccessGLAD = gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
        CHECK_MESSAGE(InitializationSuccessGLAD != GLFW_FALSE, "{}", "Could not initialize GLAD!");

        SetInitialWindowPosition();

        glfwSetWindowUserPointer(m_MainWindow, this);
        SetVsync(m_WindowProperties.bVsync);
        MT_LOG_INFO("Init");

        BindGLFWCallbacks();

        if (glfwRawMouseMotionSupported())
        {
            glfwSetInputMode(m_MainWindow, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
        }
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

        m_MainWindow = glfwCreateWindow(static_cast<int>(m_WindowProperties.Width),
        static_cast<int>(m_WindowProperties.Height),
        m_WindowProperties.Title.c_str(),nullptr, nullptr);

        CHECK_MESSAGE(m_MainWindow != nullptr, "{}", "Could not create window!");
    }

    // void Window::SetInitialProperties()
    // {
    //     m_ViewportProperties.StartX = 0;
    //     m_ViewportProperties.StartY = 0;
    //     m_ViewportProperties.Width = m_WindowProperties.Width;
    //     m_ViewportProperties.Height = m_WindowProperties.Height;
    // }

    void Window::SetInitialWindowPosition()
    {
        m_MainMonitor = glfwGetPrimaryMonitor();
        const GLFWvidmode* VideoMode = glfwGetVideoMode(m_MainMonitor);

        const int32 WindowPositionX = (VideoMode->width - m_WindowProperties.Width) / 2;
        const int32 WindowPositionY = (VideoMode->height - m_WindowProperties.Height) / 2;

        glfwSetWindowPos(m_MainWindow, WindowPositionX, WindowPositionY);
    }

    // ViewportProperties Window::AdjustViewportSize(float32 InCurrentAspectRatio, float32 InTargetAspectRatio) const
    // {
    //     ViewportProperties NewViewportProperties;
    //
    //     NewViewportProperties.StartX = 0;
    //     NewViewportProperties.StartY = 0;
    //     NewViewportProperties.Width = m_WindowProperties.Width;
    //     NewViewportProperties.Height = m_WindowProperties.Height;
    //
    //     // Window is too wide
    //     if (InCurrentAspectRatio > InTargetAspectRatio)
    //     {
    //         NewViewportProperties.StartY = 0;
    //         NewViewportProperties.Height = m_WindowProperties.Height;
    //
    //         NewViewportProperties.Width = static_cast<int32>(static_cast<float32>(NewViewportProperties.Height) * InTargetAspectRatio);
    //         NewViewportProperties.StartX = (m_WindowProperties.Width - NewViewportProperties.Width ) / 2;
    //     }
    //
    //     // Window is too tall
    //     else if (InCurrentAspectRatio < InTargetAspectRatio)
    //     {
    //         NewViewportProperties.StartX = 0;
    //         NewViewportProperties.Width = m_WindowProperties.Width;
    //
    //         NewViewportProperties.Height = static_cast<int32>(static_cast<float32>(NewViewportProperties.Width) / InTargetAspectRatio);
    //         NewViewportProperties.StartY = (m_WindowProperties.Height - NewViewportProperties.Height) / 2;
    //     }
    //
    //     return NewViewportProperties;
    // }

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

    void Window::OnWindowResizeCallback(GLFWwindow* InWindow, int32 InWidth, int32 InHeight)
    {
        Window& MainWindow = *(static_cast<Window*>(glfwGetWindowUserPointer(InWindow)));

        MainWindow.m_WindowProperties.Width = InWidth;
        MainWindow.m_WindowProperties.Height = InHeight;

        // float32 TargetAspectRatio = 16.0f / 9.0f;
        // float32 CurrentAspectRatio = static_cast<float32>(InWidth) / InHeight;

        // ViewportProperties NewProperties = MainWindow.AdjustViewportSize(CurrentAspectRatio, TargetAspectRatio);
        // MainWindow.m_ViewportProperties = NewProperties;

        // glViewport(NewProperties.StartX, NewProperties.StartY,
        //     NewProperties.Width, NewProperties.Height);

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

        EventQueue::Get().EnqueueRawMulticast(&MainWindow, &Window::OnWindowIconified, InIconified);
        // MainWindow.OnWindowIconified.Broadcast(InIconified);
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
