
#include "Core/Engine/MintEngine.h"
#include "Core/Window.h"
#include "../../../Include/Core/Assets/Shaders/Management/ShaderManager.h"
#include "../../../Include/Core/Assets/Shaders/Management/ShaderRegistry.h"
#include "../../../Include/Core/Assets/Textures/Management/TextureManager.h"
#include "../../../Include/Core/Assets/Textures/Management/TextureRegistry.h"
#include "Core/Assets/Models/Management/ModelManager.h"
#include "Core/Assets/Models/Management/ModelRegistry.h"
#include "Core/Editor/EditorUIManager.h"
#include "Core/Input/InputManager.h"
#include "Core/Renderer/TestRenderer.h"


namespace Mint::Core
{

    MintEngine::MintEngine(): ISubsystem<MintEngine>()
    {

    }

    MintEngine::~MintEngine()
    {
    }

    void MintEngine::Run()
    {
        Init();
        PostInit();
        Update();
        Shutdown();
    }

    void MintEngine::Init()
    {
        Log::Init();
        Time::Init();

        m_Window = std::make_unique<Window>();

        m_ShaderRegistry = std::make_unique<ShaderRegistry>();
        m_ShaderManager = std::make_unique<ShaderManager>();

        m_TextureRegistry = std::make_unique<TextureRegistry>();
        m_TextureManager = std::make_unique<TextureManager>();

        m_ModelRegistry = std::make_unique<ModelRegistry>();
        m_ModelManager = std::make_unique<ModelManager>();

        m_EditorUIManager = std::make_unique<EditorUIManager>();
        m_Renderer = std::make_unique<TestRenderer>();
        m_InputManager = std::make_unique<InputManager>();

        MT_LOG_INFO_RAW("---------------- INIT ----------------");

        m_Window->Init();

        m_ShaderRegistry->Init();
        m_ShaderManager->Init();

        m_TextureRegistry->Init();
        m_TextureManager->Init();

        m_ModelRegistry->Init();
        m_ModelManager->Init();

        m_EditorUIManager->Init();
        m_Renderer->Init();
        m_InputManager->Init();
    }

    void MintEngine::PostInit()
    {
        MT_LOG_INFO_RAW("---------------- POST INIT ----------------");

        m_Window->PostInit();

        m_ShaderRegistry->PostInit();
        m_ShaderManager->PostInit();

        m_TextureRegistry->PostInit();
        m_TextureManager->PostInit();

        m_ModelRegistry->PostInit();
        m_ModelManager->PostInit();

        m_EditorUIManager->PostInit();
        m_Renderer->PostInit();
        m_InputManager->PostInit();

        BindCallbacks();
    }

    void MintEngine::Update()
    {
        while (bIsRunning)
        {
            Time::PreUpdate();

            m_Renderer->PreUpdate();
            m_InputManager->PreUpdate();

            m_Window->Update();
            m_InputManager->Update();
            m_Renderer->Update();
            m_EditorUIManager->Update();

            m_Window->PostUpdate();
        }
    }

    void MintEngine::Shutdown()
    {
        MT_LOG_INFO_RAW("---------------- SHUTDOWN ----------------");

        m_InputManager->Shutdown();
        m_Renderer->Shutdown();
        m_EditorUIManager->Shutdown();

        m_ModelManager->Shutdown();
        m_ModelRegistry->Shutdown();

        m_TextureManager->Shutdown();
        m_TextureRegistry->Shutdown();

        m_ShaderManager->Shutdown();
        m_ShaderRegistry->Shutdown();

        m_Window->Shutdown();
    }

    void MintEngine::BindCallbacks()
    {
        m_Window->OnWindowClosed.BindRaw(this, &MintEngine::OnEngineWindowClose);
    }

    void MintEngine::OnEngineWindowClose()
    {
        bIsRunning = false;
    }
}

