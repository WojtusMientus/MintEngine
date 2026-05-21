#pragma once

#include "Core/Interfaces/ISubsystem.h"
#include "Core/Requirements/Managers/SphereCollisionManager.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class SplineManager;
    class SceneRegistry;
    class EventQueue;
    class LightManager;
    class CameraManager;
    class SceneManager;
    class ModelManager;
    class ModelRegistry;
    class TextureManager;
    class TextureRegistry;
    class ShaderManager;
    class ShaderRegistry;
    class Renderer;
    class InputManager;
    class EditorManager;
    class Window;

    class MintEngine: public ISubsystem<MintEngine>
    {
        DEFINE_LOG_CATEGORY_OVERRIDE(Engine)

        public:
            MintEngine();
            ~MintEngine() override;

            void Run();

            void Init() override;
            void PostInit() override;
            void Update(float32 InDeltaTime) override;
            void Shutdown() override;

            NO_DISCARD FORCEINLINE Window& GetWindow() const { return *m_Window; }

            void CloseEngine();

        private:

            void BindCallbacks();


            bool bIsRunning = true;
            TUniquePtr<Window> m_Window = nullptr;

            TUniquePtr<ShaderRegistry> m_ShaderRegistry = nullptr;
            TUniquePtr<ShaderManager> m_ShaderManager = nullptr;

            TUniquePtr<TextureRegistry> m_TextureRegistry = nullptr;
            TUniquePtr<TextureManager> m_TextureManager = nullptr;

            TUniquePtr<ModelRegistry> m_ModelRegistry = nullptr;
            TUniquePtr<ModelManager> m_ModelManager = nullptr;

            TUniquePtr<SceneRegistry> m_SceneRegistry = nullptr;


            TUniquePtr<Renderer> m_Renderer = nullptr;
            TUniquePtr<LightManager> m_LightManager = nullptr;
            TUniquePtr<CameraManager> m_CameraManager = nullptr;
            TUniquePtr<InputManager> m_InputManager = nullptr;

            TUniquePtr<SceneManager> m_SceneManager = nullptr;

            TUniquePtr<EventQueue> m_EventQueue = nullptr;

            TUniquePtr<EditorManager> m_EditorUIManager = nullptr;


            TUniquePtr<SplineManager> m_SplineManager = nullptr;
            TUniquePtr<SphereCollisionManager> m_CollisionManager = nullptr;

    };
}
