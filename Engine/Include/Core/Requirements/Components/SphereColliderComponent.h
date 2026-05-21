#pragma once

#include "Core/Game/Components/SceneComponent.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{

    enum class CollisionChannel: uint8
    {
        None,
        Player,
        PlayerProjectile,
        Enemy,
        Finish
    };


    class SphereColliderComponent: public SceneComponent
    {
        DECLARE_COMPONENT(SphereColliderComponent);

        public:

            DEFINE_MULTICAST_DELEGATE_ONE_PARAM(OnSphereCollision, CollisionChannel /* CollidedObjectChannel */);

            SphereColliderComponent() = default;
            ~SphereColliderComponent() override = default;

            void Init(GameObject* InGameObject) override;
            void Shutdown() override;


            void SetRadius(float32 InRadius) { m_Radius = InRadius; }
            NO_DISCARD FORCEINLINE float32 GetRadius() const { return m_Radius; }
            NO_DISCARD FORCEINLINE float32 GetRadiusSquared() const { return m_Radius * m_Radius; }

            void SetCollisionChannel(CollisionChannel InCollisionChannel) { m_CollisionChannel = InCollisionChannel; }
            NO_DISCARD FORCEINLINE CollisionChannel GetCollisionChannel() const { return m_CollisionChannel; }

        private:

            float32 m_Radius = 1;
            CollisionChannel m_CollisionChannel = CollisionChannel::None;
    };
}