#pragma once

#include "Core/Interfaces/ISubsystem.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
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
    class EditorUIManager;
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

        private:

            void BindCallbacks();
            void OnEngineWindowClose();

            void InitializeTestScene();

            bool bIsRunning = true;
            TUniquePtr<Window> m_Window = nullptr;

            TUniquePtr<ShaderRegistry> m_ShaderRegistry = nullptr;
            TUniquePtr<ShaderManager> m_ShaderManager = nullptr;

            TUniquePtr<TextureRegistry> m_TextureRegistry = nullptr;
            TUniquePtr<TextureManager> m_TextureManager = nullptr;

            TUniquePtr<ModelRegistry> m_ModelRegistry = nullptr;
            TUniquePtr<ModelManager> m_ModelManager = nullptr;

            TUniquePtr<Renderer> m_Renderer = nullptr;
            TUniquePtr<CameraManager> m_CameraManager = nullptr;
            TUniquePtr<InputManager> m_InputManager = nullptr;

            TUniquePtr<SceneManager> m_SceneManager = nullptr;

            TUniquePtr<EditorUIManager> m_EditorUIManager = nullptr;
    };
}
