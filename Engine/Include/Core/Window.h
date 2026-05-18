#pragma once

#include "Core/Utilities/Core.h"

struct GLFWwindow;
struct GLFWmonitor;


namespace Mint::Core
{
    struct WindowProperties
    {
        String Title = "MintEngine";
        int32 Width = 1600;
        int32 Height = 900;

        bool bVsync = false;
    };

    // struct ViewportProperties
    // {
    //     int32 StartX = 0;
    //     int32 StartY = 0;
    //
    //     int32 Width = 1600;
    //     int32 Height = 900;
    // };


    /**
     *
     */
    class Window: public ILifecycle, public ITrackedObject
    {
        DEFINE_LOG_CATEGORY(Window);

        public:

            DEFINE_MULTICAST_DELEGATE_TWO_PARAMS(OnWindowResize, int32 /* NewWidth */, int32 /* NewHeight */);
            DEFINE_MULTICAST_DELEGATE(OnWindowClosed);
            DEFINE_MULTICAST_DELEGATE_ONE_PARAM(OnWindowIconified, int32 /* IconifiedState */);

            DEFINE_MULTICAST_DELEGATE_FOUR_PARAMS(OnKeyEvent, int32 /* Key */, int32 /* ScanCode */,
                int32 /* Action */, int32 /* Mods */);
            DEFINE_MULTICAST_DELEGATE_ONE_PARAM(OnCharEvent, uint32 /* CodePoint */);
            DEFINE_MULTICAST_DELEGATE_THREE_PARAMS(OnMouseButton, int32 /* Button */, int32 /* Action */,
                int32 /* Mods */);

            DEFINE_MULTICAST_DELEGATE_TWO_PARAMS(OnMouseScrollEvent, float64 /* OffsetX */, float64 /* OffsetY */);
            DEFINE_MULTICAST_DELEGATE_TWO_PARAMS(OnMousePosition, float64 /* PositionX */, float64 /* PositionY */);

            DEFINE_MULTICAST_DELEGATE_ONE_PARAM(OnCursorVisibility, bool /* IsVisible */);

            Window(const WindowProperties& InWindowProperties = WindowProperties());
            ~Window() override = default;

            void Init() override;
            void Update(float32 InDeltaTime) override;
            void PostUpdate() override;
            void Shutdown() override;

            NO_DISCARD FORCEINLINE GLFWwindow* GetRawWindow() const
                { return m_MainWindow; }

            NO_DISCARD FORCEINLINE uint32 GetWindowWidth() const
                { return m_WindowProperties.Width; }
            NO_DISCARD FORCEINLINE uint32 GetWindowHeight() const
                { return m_WindowProperties.Height; }

            // NO_DISCARD FORCEINLINE uint32 GetViewportWidth() const
            //     { return m_ViewportProperties.Width; }
            // NO_DISCARD FORCEINLINE uint32 GetViewportHeight() const
            //     { return m_ViewportProperties.Height; }

            NO_DISCARD FORCEINLINE const WindowProperties& GetWindowProperties() const
                { return m_WindowProperties; }
            // NO_DISCARD FORCEINLINE const ViewportProperties& GetViewportProperties() const
            //     { return m_ViewportProperties; }


            NO_DISCARD FORCEINLINE bool IsVsync() const
                { return m_WindowProperties.bVsync; }
            void SetVsync(bool InVsync);

            void SetCursorEnabled(bool InEnabled);
            void RequestInitialInputPoll();

        private:

            void PollEvents();

            void CreateGLFWWindow();
            // void SetInitialProperties();
            void SetInitialWindowPosition();

            // NO_DISCARD ViewportProperties AdjustViewportSize(float32 InCurrentAspectRatio, float32 InTargetAspectRatio) const;


            void BindGLFWCallbacks() const;

            static void OnGLFWError(int32 InErrorCode, const char* InErrorDescription);

            static void OnWindowResizeCallback(GLFWwindow* InWindow, int32 InWidth, int32 InHeight);
            static void OnWindowClosedCallback(GLFWwindow* InWindow);
            static void OnWindowIconifyCallback(GLFWwindow* InWindow, int32 InIconified);

            static void OnKeyCallback(GLFWwindow* InWindow, int32 InKey, int32 InScancode, int32 InAction, int32 InMods);
            static void OnCharCallback(GLFWwindow* InWindow, uint32 InCodepoint);

            static void OnMouseButtonCallback(GLFWwindow* InWindow, int32 InButton, int32 InAction, int32 InMods);
            static void OnScrollCallback(GLFWwindow* InWindow, float64 InOffsetX, float64 InOffsetY);
            static void OnCursorPositionCallback(GLFWwindow* InWindow, float64 InPositionX, float64 InPositionY);

            void EnableCursor();
            void DisableCursor();


            GLFWwindow* m_MainWindow = nullptr;
            GLFWmonitor* m_MainMonitor = nullptr;

            WindowProperties m_WindowProperties;
            // ViewportProperties m_ViewportProperties;

            bool m_IsCursorEnabled = true;
    };
}
