#pragma once

#include "SphereColliderComponent.h"
#include "Core/Game/Components/Component.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class DestroySceneSwitchingComponent: public IComponent
    {
        DECLARE_COMPONENT(DestroySceneSwitchingComponent);

        public:
            DestroySceneSwitchingComponent() = default;
            ~DestroySceneSwitchingComponent() override = default;

            void StartPlay() override;


            void SetDestroyObjectCollisionChannel(CollisionChannel InCollisionChannel)
            { m_DestroyObjectCollisionChannel = InCollisionChannel; }
            NO_DISCARD FORCEINLINE CollisionChannel GetDestroyObjectCollisionChannel() const
            { return m_DestroyObjectCollisionChannel; }

            void SetSceneSwitchCollisionChannel(CollisionChannel InCollisionChannel)
                { m_SceneSwitchCollisionChannel = InCollisionChannel; }
            NO_DISCARD FORCEINLINE CollisionChannel GetSceneSwitchCollisionChannel() const
            { return m_SceneSwitchCollisionChannel; }

            void SetSwitchSceneID(uint32 InSceneID) { m_SceneToSwitchID = InSceneID; }
            NO_DISCARD FORCEINLINE uint32 GetSwitchSceneID() const { return m_SceneToSwitchID; }


        private:

            void HandleCollision(CollisionChannel InOtherCollisionChannel);

            CollisionChannel m_DestroyObjectCollisionChannel = CollisionChannel::None;

            CollisionChannel m_SceneSwitchCollisionChannel = CollisionChannel::None;
            uint32 m_SceneToSwitchID = 1;
    };
}