
#include "Core/Game/Scene/SceneManager.h"
#include "Core/Assets/Scenes/Management/SceneMetaData.h"
#include "Core/Assets/Scenes/Management/SceneRegistry.h"
#include "Core/Game/Utility/GameDelegates.h"
#include "Core/Requirements/Managers/SphereCollisionManager.h"
#include "Core/Utilities/Serialization/SceneSerializer.h"


namespace Mint::Core
{
    void SceneManager::Init()
    {
        ISubsystem<SceneManager>::Init();

        m_CurrentScene = std::make_unique<Scene>();
        m_CurrentScene->Init();
    }

    void SceneManager::PostInit()
    {
        ISubsystem<SceneManager>::PostInit();

        if (!IsValidRaw(m_CurrentScene.get()))
        {
            return;
        }

        Scene* CurrentScene = m_CurrentScene.get();

        CurrentScene->PostInit();
        CurrentScene->SetState(SceneState::Editing);

        BindCallbacks();
    }

    void SceneManager::PreUpdate()
    {
        ISubsystem<SceneManager>::PreUpdate();

        if (!IsCurrentSceneValid() || m_CurrentScene.get()->IsPlaying())
        {
            return;
        }

        m_CurrentScene.get()->PreUpdate();
    }

    void SceneManager::Update(float32 InDeltaTime)
    {
        ISubsystem<SceneManager>::Update(InDeltaTime);

        if (!IsCurrentSceneValid())
        {
            return;
        }

        Scene& CurrentScene = *m_CurrentScene.get();

        if (CurrentScene.IsPlaying())
        {
            CurrentScene.ResolvePendingInit();

            CurrentScene.Tick(InDeltaTime);
            CurrentScene.LateTick();

            SphereCollisionManager::Get().Update(InDeltaTime);

            CurrentScene.ResolvePendingDestroy();
        }
        else if (CurrentScene.IsEditing())
        {
            CurrentScene.Update(InDeltaTime);
            CurrentScene.PostUpdate();
        }
    }

    void SceneManager::Shutdown()
    {
        ISubsystem<SceneManager>::Shutdown();

        if (!IsCurrentSceneValid())
        {
            return;
        }

        m_CurrentScene.get()->Shutdown();
    }

    void SceneManager::BindCallbacks()
    {
        GameDelegates::OnWorldPreInitPlay.BindRaw(this, &SceneManager::HandleOnGamePreInit);
        GameDelegates::OnWorldPreEndPlay.BindRaw(this, &SceneManager::HandleOnGamePreEndPlay);
    }

    void SceneManager::SaveScene()
    {
        if (!IsCurrentSceneValid())
        {
            return;
        }

        const SceneMetaData& CurrentSceneMetaData = SceneRegistry::GetSceneMetaData(m_CurrentScene.get()->GetID());
        SceneSerializer::Serialize(m_CurrentScene.get(), CurrentSceneMetaData.Path);
    }

    void SceneManager::LoadScene(const SceneMetaData& InMetaData)
    {
        if (!IsValidRaw(m_CurrentScene.get()))
        {
            return;
        }

        bool IsScenePlaying = m_CurrentScene.get()->IsPlayLifecycleActive();

        OnSceneDeletionStart.Broadcast();
        m_CurrentScene->DestroyScene();
        OnSceneDeletionEnd.Broadcast();

        SceneSerializer::Deserialize(m_CurrentScene.get(), InMetaData.Path);
        OnSceneLoaded.Broadcast();

        if (IsScenePlaying)
        {
            Scene& CurrentScene = *m_CurrentScene.get();

            CurrentScene.SetState(SceneState::PendingInitPlay);
            CurrentScene.InitPlay();

            CurrentScene.SetState(SceneState::PendingStartPlay);
            CurrentScene.StartPlay();

            CurrentScene.SetState(SceneState::Playing);
        }
    }

    void SceneManager::HandleOnGamePreInit()
    {
        if (!IsCurrentSceneValid())
        {
            return;
        }

        Scene* CurrentScene = m_CurrentScene.get();
        m_StartingSceneID = CurrentScene->GetID();

        CurrentScene->SetState(SceneState::PendingInitPlay);
        CurrentScene->InitPlay();
        GameDelegates::OnWorldInitPlay.Broadcast();

        CurrentScene->SetState(SceneState::PendingStartPlay);
        CurrentScene->StartPlay();
        GameDelegates::OnWorldStartPlay.Broadcast();

        CurrentScene->SetState(SceneState::Playing);
    }

    void SceneManager::HandleOnGamePreEndPlay()
    {
        if (!IsCurrentSceneValid())
        {
            return;
        }

        Scene* CurrentScene = m_CurrentScene.get();

        GameDelegates::OnWorldEndPlay.Broadcast();
        CurrentScene->SetState(SceneState::ExitingPlay);
        CurrentScene->EndPlay();

        GameDelegates::OnWorldPostEndPlay.Broadcast();

        CurrentScene->SetState(SceneState::Editing);

        LoadScene(SceneRegistry::Get().GetSceneMetaData(m_StartingSceneID));
    }
}
