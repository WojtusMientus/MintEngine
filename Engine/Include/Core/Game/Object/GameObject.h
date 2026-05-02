#pragma once

#include "Core/Game/Components/Component.h"
#include "Object.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class SceneComponent;
    class IComponent;

    class GameObject: public IObject
    {
        DECLARE_OBJECT(GameObject)

        public:
            GameObject() = default;
            ~GameObject() override = default;

            void Init(Scene* InOwningScene) override;
            void PostInit() override;
            void EngineUpdate(float32 InDeltaTime) override;
            void Shutdown() override;

            void InitPlay() override;
            void StartPlay() override;
            void Tick(float32 InDeltaTime) override;
            void LateTick() override;
            void EndPlay() override;

            void Destroy() override;


            template <typename ComponentClass>
            TWeakObjectPtr<ComponentClass> AddComponent()
            {
                static_assert(std::is_base_of_v<IComponent, ComponentClass>,
                    "Component must be a subclass of IComponent");

                TUniquePtr<ComponentClass> NewComponent = std::make_unique<ComponentClass>();
                TWeakObjectPtr<ComponentClass> WeakComponentReference = TWeakObjectPtr<ComponentClass>(NewComponent.get());
                ComponentClass* RawComponentReference = NewComponent.get();

                RawComponentReference->Init(this);
                RawComponentReference->SetState(LifecycleState::Initialized);
                RawComponentReference->PostInit();
                m_Components.Add(std::move(NewComponent));

                InformSceneOnComponentInit(WeakComponentReference.Get());

                MT_LOG_INFO("GameObject ({}) added component ({})", GetName(), WeakComponentReference.Get()->GetComponentTypeName());

                return WeakComponentReference;
            }

            void DestroyComponent(const TWeakObjectPtr<IComponent>& InComponent);

            template <typename ComponentClass>
            NO_DISCARD TWeakObjectPtr<ComponentClass> GetComponent() const
            {
                static_assert(std::is_base_of_v<IComponent, ComponentClass>,
                    "Component must be a subclass of IComponent");

                for (int32 Index = 0; Index < m_Components.Num(); Index++)
                {
                    IComponent* RawCurrentComponent = m_Components[Index].get();

                    if (IsMatchingComponent<ComponentClass>(RawCurrentComponent))
                    {
                        return TWeakObjectPtr<ComponentClass>(dynamic_cast<ComponentClass*>(RawCurrentComponent));
                    }
                }
                return TWeakObjectPtr<ComponentClass>(nullptr);
            }

            template <typename ComponentClass>
            NO_DISCARD TArray<TWeakObjectPtr<ComponentClass>> GetComponents()
            {
                static_assert(std::is_base_of_v<IComponent, ComponentClass>,
                    "Component must be a subclass of IComponent");

                TArray<TWeakObjectPtr<ComponentClass>> FoundComponents;

                for (int32 Index = 0; Index < m_Components.Num(); Index++)
                {
                    IComponent* RawCurrentComponent = m_Components[Index].get();

                    if (IsMatchingComponent<ComponentClass>(RawCurrentComponent))
                    {
                        FoundComponents.Add(TWeakObjectPtr<ComponentClass>(
                            dynamic_cast<ComponentClass*>(RawCurrentComponent)));
                    }
                }

                return FoundComponents;
            }

            NO_DISCARD TArray<TWeakObjectPtr<IComponent>> GetAllComponents() const;

            template <typename ComponentClass>
            NO_DISCARD bool IsMatchingComponent(const IComponent* InComponent) const
            {
                static_assert(std::is_base_of_v<IComponent, ComponentClass>,
                    "Component must be a subclass of IComponent");

                return IsValidRaw(InComponent) && InComponent->IsAlive() &&
                       InComponent->GetType() == ComponentClass::StaticType();
            }

        private:

            void MarkComponentsPendingInit();

            void InformSceneOnComponentInit(IComponent *InComponentToInitialize);
            void InformSceneOnComponentDeletion(const TWeakObjectPtr<IComponent> &InComponentToDelete);

            int32 FindComponentIndex(const TWeakObjectPtr<IComponent> &InComponent);
            void RemoveComponentFromScene(const TWeakObjectPtr<IComponent> &InComponentToRemove);

            TArray<TUniquePtr<IComponent> > m_Components;

            friend class Scene;
    };
}


// template<typename ...Args>
// void CallFunctionOnComponents(void (IComponent::*InFunctionToCall)(Args...), Args... InArgs)
// {
//     for (int32 Index = 0; Index < m_Components.Num(); Index++)
//     {
//         IComponent* CurrentComponent = m_Components[Index].get();
//         CHECK_MESSAGE(CurrentComponent != nullptr, "Can't Initialize Component!");
//         (CurrentComponent->*InFunctionToCall)(std::forward<Args>(InArgs)...);
//     }
// }
