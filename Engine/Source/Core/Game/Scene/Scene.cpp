#include "Core/Game/Scene/Scene.h"
#include "Core/Game/Object/ObjectUtils.h"


namespace Mint::Core
{
    void Scene::InitPlay()
    {
        IGameLifecycle::InitPlay();

        m_SceneCameraObject.InitPlay();
        MarkObjectsPendingForInitGame();
        ClearPendingQueues();

        for (const TUniquePtr<GameObject>& CurrentGameObject: m_SceneGameObjects)
        {
            GameObject* CurrentObject = CurrentGameObject.get();

            if (IsValidInitGameRaw(CurrentObject))
            {
                CurrentObject->InitPlay();
                CurrentObject->SetState(LifecycleState::PendingStartGame);
            }
        }
    }

    void Scene::StartPlay()
    {
        IGameLifecycle::StartPlay();

        for (const TUniquePtr<GameObject>& CurrentGameObject: m_SceneGameObjects)
        {
            GameObject* CurrentObject = CurrentGameObject.get();

            if (IsValidStartGameRaw(CurrentObject))
            {
                CurrentObject->StartPlay();
                CurrentObject->SetState(LifecycleState::Active);
            }
        }
    }

    void Scene::Tick(float32 InDeltaTime)
    {
        IGameLifecycle::Tick(InDeltaTime);

        for (const TUniquePtr<GameObject>& CurrentGameObject: m_SceneGameObjects)
        {
            GameObject* CurrentObject = CurrentGameObject.get();

            if (IsValidGameRaw(CurrentObject))
            {
                CurrentObject->Tick(InDeltaTime);
            }
        }
    }

    void Scene::LateTick()
    {
        IGameLifecycle::LateTick();

        for (const TUniquePtr<GameObject>& CurrentGameObject: m_SceneGameObjects)
        {
            GameObject* CurrentObject = CurrentGameObject.get();

            if (IsValidGameRaw(CurrentObject))
            {
                CurrentObject->LateTick();
            }
        }
    }

    void Scene::EndPlay()
    {
        IGameLifecycle::EndPlay();

        for (const TUniquePtr<GameObject>& CurrentGameObject: m_SceneGameObjects)
        {
            GameObject* CurrentObject = CurrentGameObject.get();

            if (IsValidGameRaw(CurrentObject))
            {
                CurrentObject->EndPlay();
            }
        }

        m_SceneCameraObject.EndPlay();
    }

    void Scene::Init()
    {
        ILifecycle::Init();

        m_SceneCameraObject.Init(this);
        m_SceneCameraObject.SetState(LifecycleState::Initialized);
        m_SceneCameraObject.PostInit();

        for (const TUniquePtr<GameObject>& CurrentGameObject: m_SceneGameObjects)
        {
            GameObject* CurrentObject = CurrentGameObject.get();

            if (IsValidEditorRaw(CurrentObject))
            {
                CurrentObject->Init(this);
            }
        }
    }

    void Scene::PreUpdate()
    {
        ILifecycle::PreUpdate();
    }

    void Scene::Update(float32 InDeltaTime)
    {
        ILifecycle::Update(InDeltaTime);

        m_SceneCameraObject.EngineUpdate(InDeltaTime);
        for (const TUniquePtr<GameObject>& CurrentGameObject: m_SceneGameObjects)
        {
            GameObject* CurrentObject = CurrentGameObject.get();

            if (IsValidEditorRaw(CurrentObject))
            {
                CurrentObject->EngineUpdate(InDeltaTime);
            }
        }
    }

    void Scene::PostUpdate()
    {
        ILifecycle::PostUpdate();

        ResolvePendingDestroy();
    }

    void Scene::Shutdown()
    {
        ILifecycle::Shutdown();

        for (const TUniquePtr<GameObject>& CurrentGameObject: m_SceneGameObjects)
        {
            GameObject* CurrentObject = CurrentGameObject.get();

            if (IsValidRaw(CurrentObject))
            {
                CurrentObject->Shutdown();
            }
        }

        m_SceneCameraObject.Shutdown();
    }

    void Scene::EnqueueObjectInitialization(const TWeakObjectPtr<GameObject>& InObject)
    {
        if (!IsPlayLifecycleActive() || !IsInitialized(InObject))
        {
            return;
        }

        InObject.Get()->SetState(LifecycleState::PendingInitGame);
        m_PendingGameInitObjects.push(InObject);

        MT_LOG_INFO("Queued GameObject '{}' for InitGame", InObject.Get()->GetName());
    }

    void Scene::EnqueueComponentInitialization(const TWeakObjectPtr<IComponent>& InComponent)
    {
        if (!IsPlayLifecycleActive() || !IsInitialized(InComponent))
        {
            return;
        }

        InComponent.Get()->SetState(LifecycleState::PendingInitGame);
        m_PendingGameInitComponents.push(InComponent);

        MT_LOG_INFO("Queued Component '{}' for InitGame", InComponent.Get()->GetComponentTypeName());
    }

    void Scene::EnqueueObjectDestroy(const TWeakObjectPtr<GameObject>& InObject)
    {
        if (!InObject.IsValid() || IsPendingDestroy(InObject))
        {
            return;
        }

        InObject.Get()->SetState(LifecycleState::PendingDestroy);
        m_PendingDestroyObjects.push(InObject);

        MT_LOG_INFO("Queued GameObject '{}' for Destroy", InObject.Get()->GetName());
    }

    void Scene::ResolvePendingInit()
    {
        ResolvePendingInitComponents();
        ResolvePendingInitObjects();

        ResolvePendingStartComponents();
        ResolvePendingStartObjects();
    }

    void Scene::EnqueueComponentDestroy(const TWeakObjectPtr<IComponent>& InComponent)
    {
        if (!InComponent.IsValid() || IsPendingDestroy(InComponent))
        {
            return;
        }

        InComponent.Get()->SetState(LifecycleState::PendingDestroy);
        m_PendingDestroyComponents.push(InComponent);

        MT_LOG_INFO("Queued Component '{}' for Destroy", InComponent.Get()->GetComponentTypeName());
    }

    void Scene::ResolvePendingInitObjects()
    {
        int32 CurrentQueueCount = m_PendingGameInitObjects.size();

        while (CurrentQueueCount-- > 0)
        {
            TWeakObjectPtr<GameObject> ObjectToInitialize = m_PendingGameInitObjects.front();
            m_PendingGameInitObjects.pop();

            if (!IsValidInitGame(ObjectToInitialize))
            {
                continue;
            }

            ObjectToInitialize.Get()->InitPlay();
            ObjectToInitialize.Get()->SetState(LifecycleState::PendingStartGame);
            m_PendingGameStartObject.push(ObjectToInitialize);

            MT_LOG_INFO("Initializing GameObject '{}'", ObjectToInitialize.Get()->GetName());
        }
    }

    void Scene::ResolvePendingInitComponents()
    {
        int32 CurrentQueueCount = m_PendingGameInitComponents.size();

        while (CurrentQueueCount-- > 0)
        {
            TWeakObjectPtr<IComponent> ComponentToInitialize = m_PendingGameInitComponents.front();
            m_PendingGameInitComponents.pop();

            if (!IsValidInitGame(ComponentToInitialize))
            {
                continue;
            }

            ComponentToInitialize.Get()->InitPlay();
            ComponentToInitialize.Get()->SetState(LifecycleState::PendingStartGame);
            m_PendingGameStartComponents.push(ComponentToInitialize);

            MT_LOG_INFO("Initializing Component '{}'", ComponentToInitialize.Get()->GetComponentTypeName());
        }
    }

    void Scene::ResolvePendingStartObjects()
    {
        int32 CurrentQueueCount = m_PendingGameStartObject.size();

        while (CurrentQueueCount-- > 0)
        {
            TWeakObjectPtr<GameObject> GameObjectToStart = m_PendingGameStartObject.front();
            m_PendingGameStartObject.pop();

            if (!IsValidStartGame(GameObjectToStart))
            {
                continue;
            }

            GameObjectToStart.Get()->StartPlay();
            GameObjectToStart.Get()->SetState(LifecycleState::Active);

            MT_LOG_INFO("Initializing GameObject '{}'", GameObjectToStart.Get()->GetName());
        }
    }

    void Scene::ResolvePendingStartComponents()
    {
        int32 CurrentQueueCount = m_PendingGameStartComponents.size();

        while (CurrentQueueCount-- > 0)
        {
            TWeakObjectPtr<IComponent> ComponentToStart = m_PendingGameStartComponents.front();
            m_PendingGameStartComponents.pop();

            if (!IsValidStartGame(ComponentToStart))
            {
                continue;
            }

            ComponentToStart.Get()->StartPlay();
            ComponentToStart.Get()->SetState(LifecycleState::Active);

            MT_LOG_INFO("Starting Component '{}'", ComponentToStart.Get()->GetComponentTypeName());
        }
    }

    void Scene::ResolvePendingDestroy()
    {
        ResolvePendingDestroyComponents();
        ResolvePendingDestroyObjects();
    }

    void Scene::ResolvePendingDestroyObjects()
    {
        while (m_PendingDestroyObjects.empty() == false)
        {
            TWeakObjectPtr<GameObject> ObjectToDelete = m_PendingDestroyObjects.front();
            m_PendingDestroyObjects.pop();

            if (!IsPendingDestroy(ObjectToDelete))
            {
                continue;
            }

            GameObject* RawObjectToDelete = ObjectToDelete.Get();

            if (IsPlayLifecycleActive())
            {
                RawObjectToDelete->EndPlay();
            }
            RawObjectToDelete->Shutdown();

            MT_LOG_INFO("Destroying GameObject '{}'", RawObjectToDelete->GetName());
            RemoveGameObjectFromScene(RawObjectToDelete);
            OnObjectDeleted.Broadcast();
        }
    }

    void Scene::ResolvePendingDestroyComponents()
    {
        while (m_PendingDestroyComponents.empty() == false)
        {
            TWeakObjectPtr<IComponent> ComponentToDelete = m_PendingDestroyComponents.front();
            m_PendingDestroyComponents.pop();

            if (!IsPendingDestroy(ComponentToDelete))
            {
                continue;
            }

            IComponent* RawComponentToDelete = ComponentToDelete.Get();

            if (IsPlayLifecycleActive())
            {
                RawComponentToDelete->EndPlay();
            }
            RawComponentToDelete->Shutdown();

            GameObject* RawOwningObject = RawComponentToDelete->GetParentObjectRaw();

            if (IsValidRaw(RawOwningObject))
            {
                MT_LOG_INFO("Destroying Component '{}'", ComponentToDelete.Get()->GetComponentTypeName());
                RawOwningObject->RemoveComponentFromScene(ComponentToDelete);
            }
        }
    }

    TWeakObjectPtr<GameObject> Scene::AddGameObject()
    {
        TUniquePtr<GameObject> NewObject = std::make_unique<GameObject>();
        TWeakObjectPtr<GameObject> WeakGameObjectReference = TWeakObjectPtr<GameObject>(NewObject.get());
        GameObject* RawGameObject = NewObject.get();

        RawGameObject->Init(this);
        RawGameObject->SetState(LifecycleState::Initialized);
        RawGameObject->PostInit();

        m_SceneGameObjects.Add(std::move(NewObject));
        EnqueueObjectInitialization(WeakGameObjectReference);

        MT_LOG_INFO("Scene added GameObject: {}", RawGameObject->GetName());
        OnObjectAdded.Broadcast();

        return WeakGameObjectReference;
    }

    void Scene::DestroyScene()
    {
        for (const TUniquePtr<GameObject>& GameObject : m_SceneGameObjects)
        {
            if (IsValidRaw(GameObject.get()))
            {
                GameObject->Destroy();
            }
        }

        ResolvePendingDestroyObjects();
    }

    void Scene::MarkObjectsPendingForInitGame()
    {
        for (const TUniquePtr<GameObject>& CurrentGameObject: m_SceneGameObjects)
        {
            GameObject* CurrentObject = CurrentGameObject.get();

            if (IsValidEditorRaw(CurrentObject))
            {
                CurrentObject->MarkComponentsPendingInit();
                CurrentObject->SetState(LifecycleState::PendingInitGame);
            }
        }
    }

    void Scene::ClearPendingQueues()
    {
        ClearQueue(m_PendingGameInitComponents);
        ClearQueue(m_PendingGameInitObjects);

        ClearQueue(m_PendingGameStartObject);
        ClearQueue(m_PendingGameStartComponents);

        ClearQueue(m_PendingDestroyComponents);
        ClearQueue(m_PendingDestroyObjects);
    }

    int32 Scene::FindGameObjectIndex(const TWeakObjectPtr<GameObject>& InGameObjectToFind)
    {
        if (!InGameObjectToFind.IsValid())
        {
            return -1;
        }

        for (int32 Index = 0; Index < m_SceneGameObjects.Num(); Index++)
        {
            const GameObject* CurrentObject = m_SceneGameObjects[Index].get();

            if (IsValidRaw(CurrentObject) && CurrentObject == InGameObjectToFind.Get())
            {
                return Index;
            }
        }
        return -1;
    }

    void Scene::RemoveGameObjectFromScene(const TWeakObjectPtr<GameObject>& InObjectToRemove)
    {
        const int32 ComponentIndex = FindGameObjectIndex(InObjectToRemove);

        if (ComponentIndex != -1)
        {
            m_SceneGameObjects.RemoveAt(ComponentIndex);
        }
    }

    TArray<TWeakObjectPtr<GameObject>> Scene::GetWeakSceneObjects() const
    {
        TArray<TWeakObjectPtr<GameObject>> ResultedObjects;
        ResultedObjects.Reserve(m_SceneGameObjects.Num());

        for (const TUniquePtr<GameObject>& CurrentGameObject: m_SceneGameObjects)
        {
            if (CurrentGameObject.get() != nullptr)
            {
                ResultedObjects.Add(TWeakObjectPtr<GameObject>(CurrentGameObject.get()));
            }
        }

        return ResultedObjects;
    }
}
