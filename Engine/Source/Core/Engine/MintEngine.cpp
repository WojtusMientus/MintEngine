
#include "Core/Engine/MintEngine.h"
#include "Core/Window.h"
#include "Core/Assets/Shaders/Management/ShaderManager.h"
#include "Core/Assets/Shaders/Management/ShaderRegistry.h"
#include "Core/Assets/Textures/Management/TextureManager.h"
#include "Core/Assets/Textures/Management/TextureRegistry.h"
#include "Core/Assets/Models/Management/ModelManager.h"
#include "Core/Assets/Models/Management/ModelRegistry.h"
#include "Core/Assets/Scenes/Management/SceneRegistry.h"
#include "Core/Camera/CameraManager.h"
#include "Core/Editor/EditorManager.h"
#include "Core/Events/QueuedEvents/EventQueue.h"
#include "Core/Input/InputManager.h"
#include "Core/Game/Scene/SceneManager.h"
#include "Core/Renderer/Renderer.h"
#include "Core/Renderer/Light/LightManager.h"
#include "Core/Events/QueuedEvents/EventQueue.h"
#include "Core/Requirements/Managers/SplineManager.h"


namespace Mint::Core
{
    MintEngine::MintEngine(): ISubsystem<Mint::Core::MintEngine>() {}
    MintEngine::~MintEngine() {}

    void MintEngine::Run()
    {
        Init();
        PostInit();
        Update(Time::GetDeltaTime());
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

        m_SceneRegistry = std::make_unique<SceneRegistry>();

        m_Renderer = std::make_unique<Renderer>();
        m_LightManager = std::make_unique<LightManager>();
        m_CameraManager = std::make_unique<CameraManager>();
        m_InputManager = std::make_unique<InputManager>();

        m_SceneManager = std::make_unique<SceneManager>();

        m_EventQueue = std::make_unique<EventQueue>();

        m_EditorUIManager = std::make_unique<EditorManager>();



        m_SplineManager = std::make_unique<SplineManager>();
        m_CollisionManager = std::make_unique<SphereCollisionManager>();

        MT_LOG_INFO_RAW("---------------- INIT ----------------");

        m_Window->Init();

        m_ShaderRegistry->Init();
        m_ShaderManager->Init();

        m_TextureRegistry->Init();
        m_TextureManager->Init();

        m_ModelRegistry->Init();
        m_ModelManager->Init();

        m_SceneRegistry->Init();

        m_Renderer->Init();
        m_LightManager->Init();
        m_CameraManager->Init();
        m_InputManager->Init();

        m_SceneManager->Init();

        m_EventQueue->Init();

        m_EditorUIManager->Init();


        m_SplineManager->Init();
        m_CollisionManager->Init();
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

        m_SceneRegistry->PostInit();


        m_Renderer->PostInit();
        m_LightManager->PostInit();
        m_CameraManager->PostInit();
        m_InputManager->PostInit();

        m_SceneManager->PostInit();

        m_EventQueue->PostInit();

        m_EditorUIManager->PostInit();


        m_SplineManager->PostInit();
        m_CollisionManager->PostInit();


        BindCallbacks();
    }

    void MintEngine::Update(float32 InDeltaTime)
    {
        while (bIsRunning)
        {
            Time::PreUpdate();

            m_Renderer->PreUpdate();
            m_InputManager->PreUpdate();
            m_SceneManager->PreUpdate();

            m_EventQueue->Update(Time::GetDeltaTime());

            m_Window->Update(Time::GetDeltaTime());
            m_InputManager->Update(Time::GetDeltaTime());
            m_SceneManager->Update(Time::GetDeltaTime());

            m_Renderer->Update(Time::GetDeltaTime());
            m_EditorUIManager->Update(Time::GetDeltaTime());

            m_Window->PostUpdate();
        }
    }

    void MintEngine::Shutdown()
    {
        MT_LOG_INFO_RAW("---------------- SHUTDOWN ----------------");

        m_CollisionManager->Shutdown();
        m_SplineManager->Shutdown();


        m_EditorUIManager->Shutdown();

        m_EventQueue->Shutdown();

        m_SceneManager->Shutdown();

        m_InputManager->Shutdown();
        m_Renderer->Shutdown();

        m_ModelManager->Shutdown();
        m_ModelRegistry->Shutdown();

        m_TextureManager->Shutdown();
        m_TextureRegistry->Shutdown();

        m_ShaderManager->Shutdown();
        m_ShaderRegistry->Shutdown();

        m_Window->Shutdown();
    }

    void MintEngine::CloseEngine()
    {
        bIsRunning = false;
    }

    void MintEngine::BindCallbacks()
    {
        m_Window->OnWindowClosed.BindRaw(this, &MintEngine::CloseEngine);

        InputManager::Get().BindOnKeyEvent( { InputKey::Escape, KeyState::Started}, InputLayer::Editor,
            this,  &MintEngine::CloseEngine);
    }

}

