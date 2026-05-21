#pragma once

#include "Core/Interfaces/ISubsystem.h"
#include "Core/Requirements/Components/SphereColliderComponent.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    struct CollisionEntry
    {
        CollisionChannel FirstChannel = CollisionChannel::None;
        CollisionChannel SecondChannel = CollisionChannel::None;

        CollisionEntry(CollisionChannel InFirstCollisionChannel, CollisionChannel InSecondCollisionChannel)
        {
            if (InFirstCollisionChannel < InSecondCollisionChannel)
            {
                FirstChannel = InFirstCollisionChannel;
                SecondChannel = InSecondCollisionChannel;
            }
            else
            {
                FirstChannel = InSecondCollisionChannel;
                SecondChannel = InFirstCollisionChannel;
            }
        }

        bool operator==(const CollisionEntry& OtherEntry) const
        {
            return (FirstChannel == OtherEntry.FirstChannel && SecondChannel == OtherEntry.SecondChannel);
        }
    };

    struct CollisionEntryHasher
    {
        std::size_t operator()(const CollisionEntry& Entry) const
        {
            const auto First = static_cast<uint8>(Entry.FirstChannel);
            const auto Second = static_cast<uint8>(Entry.SecondChannel);

            return std::hash<uint8>{}(First) ^ (std::hash<uint8>{}(Second) << 1);
        }
    };


    struct ObjectCollisionEntry
    {
        SphereColliderComponent* FirstCollidingSphere = nullptr;
        SphereColliderComponent* SecondCollidingSphere = nullptr;

        ObjectCollisionEntry(SphereColliderComponent* A, SphereColliderComponent* B)
        {
            if (A < B)
            {
                FirstCollidingSphere = A;
                SecondCollidingSphere = B;
            }
            else
            {
                FirstCollidingSphere = B;
                SecondCollidingSphere = A;
            }
        }

        bool operator==(const ObjectCollisionEntry& OtherEntry) const
        {
            return (FirstCollidingSphere == OtherEntry.FirstCollidingSphere && SecondCollidingSphere == OtherEntry.SecondCollidingSphere);
        }
    };

    struct ObjectCollisionEntryHasher
    {
        std::size_t operator()(const ObjectCollisionEntry& Entry) const
        {
            return std::hash<SphereColliderComponent*>{}(Entry.FirstCollidingSphere) ^
                   std::hash<SphereColliderComponent*>{}(Entry.SecondCollidingSphere);
        }
    };


    class SphereCollisionManager:  public ISubsystem<SphereCollisionManager>
    {
        DEFINE_LOG_CATEGORY(SphereCollisionManager)

        public:
            SphereCollisionManager() = default;
            ~SphereCollisionManager() override;

            void Init() override;
            void Update(float32 InDeltaTime) override;

            void RegisterSphereCollider(SphereColliderComponent* InSphereColliderComponent);
            void UnRegisterSphereCollider(const SphereColliderComponent* InSphereColliderComponent);

        private:

            void HandleSphereCollidersCollision();

            TArray<TWeakObjectPtr<SphereColliderComponent>> m_RegisteredSphereColliders;
            inline static uint32 m_InitialCollisionArraySize = 10;


            TSet<ObjectCollisionEntry, ObjectCollisionEntryHasher> m_CurrentFrameCollidedObjects;

            static TSet<CollisionEntry, CollisionEntryHasher> m_RegisteredCollisionProfiles;

    };
}