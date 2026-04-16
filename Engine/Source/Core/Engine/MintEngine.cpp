
#include "Core/Engine/MintEngine.h"
#include "Core/Window.h"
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
        CHECK(m_Window.get() != nullptr);

        m_EditorUIManager = std::make_unique<EditorUIManager>();
        CHECK(m_EditorUIManager.get() != nullptr);

        m_Renderer = std::make_unique<TestRenderer>();
        CHECK(m_Renderer.get() != nullptr);

        m_InputManager = std::make_unique<InputManager>();
        CHECK(m_InputManager.get() != nullptr);

        m_Window->Init();

        m_EditorUIManager->Init();
        m_Renderer->Init();
        m_InputManager->Init();
    }

    void MintEngine::PostInit()
    {
        m_Window->PostInit();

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
        m_InputManager->Shutdown();
        m_Renderer->Shutdown();
        m_EditorUIManager->Shutdown();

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

