
#include "Core/Game/Object/GameObject.h"
#include "Core/Game/Object/ObjectUtils.h"
#include "Core/Game/Scene/Scene.h"


namespace Mint::Core
{
    void GameObject::Init(Scene* InOwningScene)
    {
        IObject::Init(InOwningScene);
    }

    void GameObject::PostInit()
    {
        IObject::PostInit();
    }

    void GameObject::EngineUpdate(float32 InDeltaTime)
    {
        IObject::EngineUpdate(InDeltaTime);

        const int32 CurrentComponentCount = m_Components.Num();
        for (int32 Index = 0; Index < CurrentComponentCount; Index++)
        {
            IComponent* CurrentComponent = m_Components[Index].get();

            if (IsValidEditorRaw(CurrentComponent))
            {
                CurrentComponent->EngineUpdate(InDeltaTime);
            }
        }
    }

    void GameObject::Shutdown()
    {
        for (const TUniquePtr<IComponent>& Component : m_Components)
        {
            if (Component.get())
            {
                Component->Shutdown();
            }
        }

        m_Components.Empty();
        IObject::Shutdown();
    }

    void GameObject::InitPlay()
    {
        IObject::InitPlay();

        const int32 CurrentComponentCount = m_Components.Num();
        for (int32 Index = 0; Index < CurrentComponentCount; Index++)
        {
            IComponent* CurrentComponent = m_Components[Index].get();

            if (IsValidInitGameRaw(CurrentComponent))
            {
                CurrentComponent->InitPlay();
                CurrentComponent->SetState(LifecycleState::PendingStartGame);
            }
        }
    }

    void GameObject::StartPlay()
    {
        IObject::StartPlay();

        const int32 CurrentComponentCount = m_Components.Num();
        for (int32 Index = 0; Index < CurrentComponentCount; Index++)
        {
            IComponent* CurrentComponent = m_Components[Index].get();

            if (IsValidStartGameRaw(CurrentComponent))
            {
                CurrentComponent->StartPlay();
                CurrentComponent->SetState(LifecycleState::Active);
            }
        }
    }

    void GameObject::Tick(float32 InDeltaTime)
    {
        IObject::Tick(InDeltaTime);

        const int32 CurrentComponentCount = m_Components.Num();
        for (int32 Index = 0; Index < CurrentComponentCount; Index++)
        {
            IComponent* CurrentComponent = m_Components[Index].get();

            if (IsValidGameRaw(CurrentComponent))
            {
               CurrentComponent->Tick(InDeltaTime);
            }
        }
    }

    void GameObject::LateTick()
    {
        IObject::LateTick();

        const int32 CurrentComponentCount = m_Components.Num();
        for (int32 Index = 0; Index < CurrentComponentCount; Index++)
        {
            IComponent* CurrentComponent = m_Components[Index].get();

            if (IsValidGameRaw(CurrentComponent))
            {
                CurrentComponent->LateTick();
            }
        }
    }

    void GameObject::EndPlay()
    {
        IObject::EndPlay();

        const int32 CurrentComponentCount = m_Components.Num();
        for (int32 Index = 0; Index < CurrentComponentCount; Index++)
        {
            IComponent* CurrentComponent = m_Components[Index].get();

            if (IsValidGameRaw(CurrentComponent))
            {
                CurrentComponent->EndPlay();
            }
        }
    }

    void GameObject::Destroy()
    {
        if (!IsPendingDestroy() && IsValidParentScene())
        {
            GetParentSceneRaw()->EnqueueObjectDestroy(this);
        }
    }

    TArray<TWeakObjectPtr<IComponent>> GameObject::GetAllComponents() const
    {
        TArray<TWeakObjectPtr<IComponent>> AllWeakComponents;
        AllWeakComponents.Reserve(m_Components.Num());

        for (const TUniquePtr<IComponent>& CurrentComponent : m_Components)
        {
            if (CurrentComponent.get() && CurrentComponent.get()->IsAlive())
            {
                AllWeakComponents.Add(TWeakObjectPtr<IComponent>(CurrentComponent.get()));
            }
        }

        return AllWeakComponents;
    }

    void GameObject::MarkComponentsPendingInit()
    {
        const int32 CurrentComponentCount = m_Components.Num();
        for (int32 Index = 0; Index < CurrentComponentCount; Index++)
        {
            IComponent* CurrentComponent = m_Components[Index].get();

            if (IsValidEditorRaw(CurrentComponent))
            {
                CurrentComponent->SetState(LifecycleState::PendingInitGame);
            }
        }
    }

    void GameObject::DestroyComponent(const TWeakObjectPtr<IComponent>& InComponent)
    {
        if (InComponent.IsValid() && !InComponent.Get()->IsPendingDestroy() && IsValidParentScene())
        {
            InformSceneOnComponentDeletion(InComponent);
        }
    }

    void GameObject::InformSceneOnComponentInit(IComponent* InComponentToInitialize)
    {
        if (IsValidParentScene() && GetParentSceneRaw()->IsPlayLifecycleActive() && IsActive())
        {
            GetParentSceneRaw()->EnqueueComponentInitialization(InComponentToInitialize);
        }
    }

    void GameObject::InformSceneOnComponentDeletion(const TWeakObjectPtr<IComponent>& InComponentToDelete)
    {
        if (IsValidParentScene())
        {
            GetParentSceneRaw()->EnqueueComponentDestroy(InComponentToDelete);
        }
    }

    int32 GameObject::FindComponentIndex(const TWeakObjectPtr<IComponent>& InComponent)
    {
        if (!InComponent.IsValid())
        {
            return -1;
        }

        for (int32 Index = 0; Index < m_Components.Num(); Index++)
        {
            IComponent* CurrentComponent = m_Components[Index].get();

            if (IsValidRaw(CurrentComponent) && CurrentComponent == InComponent.Get())
            {
                return Index;
            }
        }
        return -1;
    }

    void GameObject::RemoveComponentFromScene(const TWeakObjectPtr<IComponent>& InComponentToRemove)
    {
        const int32 ComponentIndex = FindComponentIndex(InComponentToRemove);

        if (ComponentIndex != -1)
        {
            m_Components.RemoveAt(ComponentIndex);
        }
    }
}
