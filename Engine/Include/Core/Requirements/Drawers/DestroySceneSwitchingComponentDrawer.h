#pragma once

#include "Core/Utilities/Core.h"
#include "Core/Requirements/Components/SphereColliderComponent.h"


namespace Mint::Core
{
    class DestroySceneSwitchingComponent;

    class DestroySceneSwitchingComponentDrawer
    {
        DEFINE_LOG_CATEGORY(DestroySceneSwitchingComponentDrawer)

        public:

            static void DrawComponent(DestroySceneSwitchingComponent& InDestroySceneSwitchingComponent);

        private:

            static void DrawDestroyCollisionChannelUI(DestroySceneSwitchingComponent& InDestroySceneSwitchingComponent);

            static void DrawSceneSwitchCollisionChannelUI(DestroySceneSwitchingComponent& InDestroySceneSwitchingComponent);
            static void DrawSceneSwitchID_UI(DestroySceneSwitchingComponent& InDestroySceneSwitchingComponent);


            static void AddColumnSized();
            static void DrawLabelInternal(const char* InLabel);


            inline static TArray<CollisionChannel> m_CollisionChannels = { CollisionChannel::None, CollisionChannel::Player,
    CollisionChannel::PlayerProjectile, CollisionChannel::Enemy, CollisionChannel::Finish };

            inline static TArray<String> m_CollisionChannelsNames = {"None", "Player", "Player Projectile",
                "Enemy", "Finish"};
    };
}