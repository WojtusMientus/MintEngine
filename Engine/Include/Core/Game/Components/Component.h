#pragma once


#include "Core/Game/Object/ObjectUtils.h"
#include "Core/Interfaces/ComponentLifecycle.h"
#include "Core/Interfaces/LifecycleState.h"
#include "Core/Interfaces/Nameable.h"
#include "Core/Utilities/Core.h"



namespace Mint::Core
{
    class GameObject;


    enum class ComponentType: uint8
    {
        None,
        SceneComponent,
        MeshComponent,
        CameraComponent,
        DirectionalLightComponent,
        PointLightComponent,
        RotatingComponent,

        SplinePointComponent,
        SphereColliderComponent,
        MovementComponent,
        SplineMovementComponent,
        DestroySceneSwitchingComponent,
        PlayerBehaviorComponent,
        ProjectileLifetimeComponent,

        EditorCameraMovementComponent,
    };

    class IComponent: public ITrackedObject, public IComponentLifecycle, public IGameLifecycle, public ILifecycleState, public INameable
    {
        DEFINE_VIRTUAL_LOG_CATEGORY(IObject);

        public:
            ~IComponent() override = default;

            void Init(GameObject* InParent) override;

            NO_DISCARD virtual ComponentType GetType() const = 0;
            NO_DISCARD virtual const char* GetComponentTypeName() const { return "IComponent"; }

            void PostInit() override {}
            void EngineUpdate(float32 InDeltaTime) override {}
            void Shutdown() override {}

            void InitPlay() override {}
            void StartPlay() override {}
            void Tick(float32 InDeltaTime) override {}
            void LateTick() override {}
            void EndPlay() override {}

            void Destroy();

        protected:
            NO_DISCARD FORCEINLINE bool IsValidParent() const { return IsValidRaw(m_Parent); }
            NO_DISCARD FORCEINLINE GameObject* GetParentObjectRaw() const { return m_Parent; }

        private:
            void SetParent(GameObject* InParentObject);
            void SetState(LifecycleState InObjectState) { SetStateInternal(InObjectState); }

            GameObject* m_Parent = nullptr;

            friend class GameObject;
            friend class Scene;
    };

#define DECLARE_COMPONENT(InComponentType)\
       public: \
            NO_DISCARD static constexpr ComponentType StaticType()\
            { \
                return Mint::Core::ComponentType::InComponentType; \
            } \
            \
            NO_DISCARD ComponentType GetType() const override \
            { \
                return StaticType(); \
            } \
            \
            NO_DISCARD static const char* StaticTypeName()\
            { \
                return #InComponentType; \
            } \
            NO_DISCARD const char* GetComponentTypeName() const override  \
            { \
                return StaticTypeName(); \
            } \
       private: \
            DEFINE_LOG_CATEGORY_OVERRIDE(InComponentType);



}
