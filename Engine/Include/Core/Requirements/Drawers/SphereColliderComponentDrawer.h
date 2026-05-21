#pragma once

#include "Core/Requirements/Components/SphereColliderComponent.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class SphereColliderComponent;

    class SphereColliderComponentDrawer
    {
        DEFINE_LOG_CATEGORY(SphereColliderComponentDrawer)

        public:

            static void DrawComponent(SphereColliderComponent& InSphereColliderComponent);

        private:

            static void DrawRadiusUI(SphereColliderComponent& InSphereColliderComponent);
            static void DrawCollisionChannelUI(SphereColliderComponent& InSphereColliderComponent);

            static void AddColumnSized();
            static void DrawLabelInternal(const char* InLabel);

            inline static TArray<CollisionChannel> m_CollisionChannels = { CollisionChannel::None, CollisionChannel::Player,
                CollisionChannel::PlayerProjectile, CollisionChannel::Enemy, CollisionChannel::Finish };

            inline static TArray<String> m_CollisionChannelsNames = {"None", "Player", "Player Projectile",
                "Enemy", "Finish"};
    };
}