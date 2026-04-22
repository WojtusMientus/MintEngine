#pragma once

#include "Core/Interfaces/ISubsystem.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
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
            void Update() override;
            void Shutdown() override;

            NO_DISCARD FORCEINLINE Window& GetWindow() const { return *m_Window; }

        private:

            void BindCallbacks();
            void OnEngineWindowClose();

            bool bIsRunning = true;
            TUniquePtr<Window> m_Window = nullptr;

            TUniquePtr<ShaderRegistry> m_ShaderRegistry = nullptr;
            TUniquePtr<ShaderManager> m_ShaderManager = nullptr;

            TUniquePtr<TextureRegistry> m_TextureRegistry = nullptr;
            TUniquePtr<TextureManager> m_TextureManager = nullptr;

            TUniquePtr<ModelRegistry> m_ModelRegistry = nullptr;
            TUniquePtr<ModelManager> m_ModelManager = nullptr;

            TUniquePtr<EditorUIManager> m_EditorUIManager = nullptr;
            TUniquePtr<Renderer> m_Renderer = nullptr;
            TUniquePtr<InputManager> m_InputManager = nullptr;

    };
}
