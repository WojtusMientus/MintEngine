#pragma once

#include "Core/Game/Object/FlyingEditorCamera.h"
#include "Core/Game/Object/GameObject.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class MeshComponent;

    enum class SceneState
    {
        None,
        Editing,
        PendingInitPlay,
        PendingStartPlay,
        Playing,
        ExitingPlay
    };


    class Scene: public ITrackedObject, public ILifecycle, public IGameLifecycle, public INameable
    {
        DEFINE_LOG_CATEGORY(Scene)

        public:

            DEFINE_MULTICAST_DELEGATE(OnObjectAdded);
            DEFINE_MULTICAST_DELEGATE(OnObjectDeleted);

            Scene() = default;
            ~Scene() override = default;

            void InitPlay() override;
            void StartPlay() override;
            void Tick(float32 InDeltaTime) override;
            void LateTick() override;
            void EndPlay() override;

            void Init() override;
            void PreUpdate() override;
            void Update(float32 InDeltaTime) override;
            void PostUpdate() override;
            void Shutdown() override;

            NO_DISCARD FORCEINLINE bool IsPendingInitPlay() const { return m_SceneState == SceneState::PendingInitPlay; }
            NO_DISCARD FORCEINLINE bool IsPendingStartPlay() const { return m_SceneState == SceneState::PendingStartPlay; }
            NO_DISCARD FORCEINLINE bool IsPlaying() const { return m_SceneState == SceneState::Playing; }

            NO_DISCARD FORCEINLINE bool IsPlayLifecycleActive() const
                { return IsPendingInitPlay() || IsPendingStartPlay() || IsPlaying(); }
            NO_DISCARD FORCEINLINE bool IsEditing() const { return m_SceneState == SceneState::Editing; }


            NO_DISCARD FORCEINLINE SceneState GetCurrentSceneState() const { return m_SceneState; }

            NO_DISCARD FORCEINLINE bool IsValidSceneID() const { return m_SceneID != INVALID_ID; }


            void EnqueueObjectInitialization(const TWeakObjectPtr<GameObject>& InObject);
            void EnqueueComponentInitialization(const TWeakObjectPtr<IComponent>& InComponent);

            void EnqueueComponentDestroy(const TWeakObjectPtr<IComponent>& InComponent);
            void EnqueueObjectDestroy(const TWeakObjectPtr<GameObject>& InObject);

            void ResolvePendingInit();

            void ResolvePendingInitObjects();
            void ResolvePendingInitComponents();

            void ResolvePendingStartObjects();
            void ResolvePendingStartComponents();


            void ResolvePendingDestroy();

            void ResolvePendingDestroyObjects();
            void ResolvePendingDestroyComponents();

            NO_DISCARD TWeakObjectPtr<GameObject> AddGameObject();

            template<typename ComponentType>
            NO_DISCARD TArray<TWeakObjectPtr<ComponentType>> GetAllComponentsOfType()
            {
                static_assert(std::is_base_of_v<IComponent, ComponentType>,
                    "Component must be a subclass of IComponent");

                TArray<TWeakObjectPtr<ComponentType>> ResultedComponents;

                for (const TUniquePtr<GameObject>& CurrentObject: m_SceneGameObjects)
                {
                    if (!IsValidRaw(CurrentObject.get()))
                    {
                        continue;
                    }

                    ResultedComponents.Add(CurrentObject.get()->GetComponents<ComponentType>());
                }

                return ResultedComponents;
            }

            NO_DISCARD FORCEINLINE uint64 GetID() const { return m_SceneID; }


        private:

            void DestroyScene();

            void MarkObjectsPendingForInitGame();
            void ClearPendingQueues();

            template<typename T>
            void ClearQueue(TQueue<T>& InQueueToEmpty);


            int32 FindGameObjectIndex(const TWeakObjectPtr<GameObject>& InGameObjectToFind);
            void RemoveGameObjectFromScene(const TWeakObjectPtr<GameObject>& InGameObject);

            void SetState(SceneState InState) { m_SceneState = InState; }

            void SetID(uint64 InID) { m_SceneID = InID; }

            NO_DISCARD FORCEINLINE const FlyingEditorCamera& GetFlyingEditorCameraObject() const
                { return m_SceneCameraObject; }

            NO_DISCARD TArray<TWeakObjectPtr<GameObject>> GetWeakSceneObjects() const;




            uint64 m_SceneID = INVALID_ID;

            TArray<TUniquePtr<GameObject>> m_SceneGameObjects;
            FlyingEditorCamera m_SceneCameraObject;

            SceneState m_SceneState = SceneState::None;

            TQueue<TWeakObjectPtr<GameObject>> m_PendingGameInitObjects;
            TQueue<TWeakObjectPtr<IComponent>> m_PendingGameInitComponents;

            TQueue<TWeakObjectPtr<GameObject>> m_PendingGameStartObject;
            TQueue<TWeakObjectPtr<IComponent>> m_PendingGameStartComponents;

            TQueue<TWeakObjectPtr<GameObject>> m_PendingDestroyObjects;
            TQueue<TWeakObjectPtr<IComponent>> m_PendingDestroyComponents;


            friend class SceneManager;
            friend struct SceneUtils;
            friend class HierarchyPanel;
            friend class SceneSerializer;
    };

    template<typename T>
    void Scene::ClearQueue(TQueue<T>& InQueueToEmpty)
    {
        while (!InQueueToEmpty.empty())
        {
            InQueueToEmpty.pop();
        }
    }
}
